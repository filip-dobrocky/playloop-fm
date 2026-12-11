/* SPDX-License-Identifier: GPL-3.0-only
 * PlayLoop FM: the randomizer. Operations on a track's pattern, each with an amount 1..8: write a new one,
 * add or thin out hits, repeat a segment, shuffle, rotate, reverse or invert it, vary the notes, ratchet
 * them, mix the sound slots, draw new sounds from the bank, change the length (polymeter). */
#include "pl_app.h"
#include "pl_port.h"

enum { OP_NEW, OP_ADD, OP_THIN, OP_REPEAT, OP_SHUFFLE, OP_ROTATE, OP_REVERSE, OP_INVERT,
       OP_VARY, OP_RATCHET, OP_SLOTS, OP_SOUNDS, OP_LENGTH, OP_N };
static const char *const OP_NAME[OP_N] = {"new", "add", "thin", "repeat", "shuffle", "rotate", "reverse",
                                          "invert", "vary", "ratchet", "slots", "sounds", "length"};
const int NOPS = OP_N;
const char *rnd_op_name(int i) { return OP_NAME[pl_clampi(i, 0, OP_N - 1)]; }

static int rnd(int lo, int hi) { return pl_rng_range(&RNG, lo, hi); }
static int chance(int pct) { return rnd(1, 100) <= pct; }

static step_t hit(int ch)                  /* a new note: mostly slot 1, a little softer now and then */
{
    step_t x = step_default(ch);
    x.vol = (int8_t)pl_clampi(x.vol - rnd(0, 2), 1, 8);
    x.snd = (int8_t)(chance(60) ? 0 : rnd(1, 3));
    return x;
}

static void op_new(track_t *tr, int ch, int len, int a)
{
    static const int8_t BASE[NTRK] = {2, 1, 3, 1};
    int hits = pl_clampi(BASE[ch] + a * (ch == 2 ? 1 : 2) / 3, 1, len), rot = ch == 0 ? 0 : rnd(0, len - 1), s;
    for (s = 0; s < STEPS; s++) tr->s[s].on = 0;
    for (s = 0; s < len; s++) {
        if (((s - rot + len) % len * hits) % len < hits) tr->s[s] = hit(ch);
        else if (chance(a * 3)) { tr->s[s] = hit(ch); tr->s[s].vol = (int8_t)pl_clampi(tr->s[s].vol - 3, 1, 8); }
    }
    if (ch == 0) tr->s[0] = hit(0), tr->s[0].snd = 0;
}

static void op_add(track_t *tr, int ch, int len, int a)
{
    int n = pl_clampi(a * len / 16, 1, len), tries = 64;
    while (n > 0 && tries--) {
        int s = rnd(0, len - 1);
        if (tr->s[s].on) continue;
        tr->s[s] = hit(ch);
        n--;
    }
}

static void op_thin(track_t *tr, int ch, int len, int a)
{
    int s, gone = 0, last = -1;
    for (s = 0; s < len; s++) {
        if (!tr->s[s].on || (ch == 0 && s == 0)) continue;
        last = s;
        if (chance(a * 10)) { tr->s[s].on = 0; gone++; }
    }
    if (!gone && last >= 0) tr->s[last].on = 0;
}

static void op_repeat(track_t *tr, int len, int a)   /* one segment over the whole track */
{
    int L = a <= 2 ? 8 : a <= 5 ? 4 : a <= 7 ? 2 : 1, start = 0, s, k, tries;
    step_t src[STEPS];
    while (L > 1 && L * 2 > len) L /= 2;
    for (tries = 0; tries < 8; tries++) {          /* a segment with something in it */
        start = rnd(0, len / L - 1) * L;
        for (k = 0; k < L && !tr->s[start + k].on; k++) {}
        if (k < L) break;
    }
    pl_memcpy(src, tr->s, sizeof src);
    for (s = 0; s < len; s++) tr->s[s] = src[start + (s - start % L + L * STEPS) % L];
}

static void op_shuffle(track_t *tr, int len, int a)  /* blocks of 4 (or 2) steps in a new order */
{
    int B = a <= 4 ? 4 : 2, nb = len / B, b, k;
    step_t src[STEPS];
    int8_t ord[STEPS];
    pl_memcpy(src, tr->s, sizeof src);
    for (b = 0; b < nb; b++) ord[b] = (int8_t)b;
    for (b = nb - 1; b > 0; b--) { int j = rnd(0, b); int8_t t = ord[b]; ord[b] = ord[j]; ord[j] = t; }
    for (b = 0; b < nb; b++)
        for (k = 0; k < B; k++) tr->s[b * B + k] = src[ord[b] * B + k];
}

static void op_rotate(track_t *tr, int len, int a)
{
    int r = rnd(1, pl_mini(a, len - 1)), s;
    step_t src[STEPS];
    if (rnd(0, 1)) r = len - r;
    pl_memcpy(src, tr->s, sizeof src);
    for (s = 0; s < len; s++) tr->s[(s + r) % len] = src[s];
}

static void op_reverse(track_t *tr, int len, int a)  /* retrograde: the whole track, or each half / beat */
{
    int B = a <= 4 ? len : a <= 6 ? 8 : 4, b, k;
    for (b = 0; b + B <= len; b += B)
        for (k = 0; k < B / 2; k++) { step_t t = tr->s[b + k]; tr->s[b + k] = tr->s[b + B - 1 - k]; tr->s[b + B - 1 - k] = t; }
}

static void op_invert(track_t *tr, int ch, int len, int a)   /* hits and rests swap places (8: all of them) */
{
    int s;
    for (s = 0; s < len; s++) {
        if (!chance(a * 100 / 8)) continue;
        if (tr->s[s].on) tr->s[s].on = 0;
        else { tr->s[s] = hit(ch); tr->s[s].vol = (int8_t)pl_clampi(tr->s[s].vol - 1, 1, 8); }
    }
}

static void op_vary(track_t *tr, int len, int a)     /* volume, then pitch, timing and chance as it grows */
{
    int s;
    for (s = 0; s < len; s++) {
        step_t *x = &tr->s[s];
        if (!x->on || !chance(30 + a * 8)) continue;
        x->vol = (int8_t)pl_clampi(x->vol + rnd(-2, 1), 1, 8);
        if (a >= 3 && chance(50)) x->pit = (int8_t)pl_clampi(x->pit + rnd(-a / 2, a / 2), -24, 24);
        if (a >= 5 && chance(40)) x->dly = (int8_t)rnd(0, 3);
        if (a >= 6 && chance(30)) x->prob = (int8_t)(rnd(3, 9) * 10);
        if (a >= 8 && chance(25)) x->len = (int8_t)rnd(1, 4);
    }
}

static void op_ratchet(track_t *tr, int ch, int len, int a)
{
    static const int8_t RAT[4] = {2, 3, 4, 6};
    int s;
    for (s = 0; s < len; s++)
        if (tr->s[s].on && !(ch == 0 && s == 0) && chance(a * 8)) tr->s[s].rat = RAT[rnd(0, a >= 5 ? 3 : 1)];
}

static void op_slots(track_t *tr, int len, int a)
{
    int s;
    for (s = 0; s < len; s++) if (tr->s[s].on && chance(a * 100 / 8)) tr->s[s].snd = (int8_t)rnd(0, 3);
}

static void op_sounds(int ch, int a)               /* new sounds from the bank in some of the track's slots */
{
    int first = lab_first(ch), n = 0, k, done = 0;
    for (k = first; k < LAB_NF && lab_family(LAB_F[k].fam) == ch; k++) n++;
    for (k = 0; k < 4; k++) {
        shape_t *sh = &SHAPE(ch, k);
        if (!chance(a * 100 / 8) && (done || k < 3)) continue;
        KIT(ch, k) = lab_factory(first + rnd(0, n - 1));
        sh->tune = (int8_t)rnd(-a / 2, a / 2);
        sh->dec = (int8_t)rnd(-a / 3, a / 3);
        sh->tone = 0;
        done = 1;
    }
    S.kown[Q.cur_slot] = 1;
    kit_send_slot(Q.cur_slot);
}

void rnd_apply(int op, int ch)
{
    track_t *tr = &S.pat[Q.cur_slot].t[ch];
    int a = pl_clampi(SET.rnd_amount, 1, 8), len = tr->len ? tr->len : STEPS;
    switch (pl_clampi(op, 0, OP_N - 1)) {
    case OP_NEW: op_new(tr, ch, len, a); break;
    case OP_ADD: op_add(tr, ch, len, a); break;
    case OP_THIN: op_thin(tr, ch, len, a); break;
    case OP_REPEAT: op_repeat(tr, len, a); break;
    case OP_SHUFFLE: op_shuffle(tr, len, a); break;
    case OP_ROTATE: op_rotate(tr, len, a); break;
    case OP_REVERSE: op_reverse(tr, len, a); break;
    case OP_INVERT: op_invert(tr, ch, len, a); break;
    case OP_VARY: op_vary(tr, len, a); break;
    case OP_RATCHET: op_ratchet(tr, ch, len, a); break;
    case OP_SLOTS: op_slots(tr, len, a); break;
    case OP_SOUNDS: op_sounds(ch, a); break;
    case OP_LENGTH: tr->len = (uint8_t)rnd(pl_clampi(STEPS - a * 2, 3, STEPS), STEPS); break;
    }
}

/* ------------------------------------------------------------ evolve
 * A drummer, not a dice: every 1, 2, 4 or 8 bars the pattern gets a few small changes, as a layer over it
 * (the saved notes stay, edits are heard at once). Ghost notes come and go, a kick slips a step, hats
 * ratchet or thin out, accents move; the kick on 1 stays. The changes half carry over and half fade, and
 * now and then it all comes home to the pattern as written; the last bar of a phrase may be a fill. */
enum { EV_NONE, EV_GHOST, EV_DROP, EV_FROM_L, EV_FROM_R, EV_RAT, EV_ACC };

static int ev_has_notes(const track_t *tr, int len)
{
    int s;
    for (s = 0; s < len; s++) if (tr->s[s].on) return 1;
    return 0;
}

/* one change on track i (0 if none fitted) */
static int ev_mutate(const pattern_t *pat, int i)
{
    const track_t *tr = &pat->t[i];
    int len = tr->len ? tr->len : STEPS, tries, s;
    if (!ev_has_notes(tr, len)) return 0;
    for (tries = 0; tries < 6; tries++) {
        int kind = rnd(0, 99);
        s = rnd(0, len - 1);
        if (Q.ev[i][s].op != EV_NONE) continue;
        if (i == 0 && s == 0) continue;                       /* the kick on 1 holds the floor */
        if (tr->s[s].on) {                                    /* a note: thin, ratchet, accent, slip */
            if (i == 0 ? kind < 45 : i == 2 ? kind < 25 : kind < 30) {   /* slip one step (kick, perc) or drop */
                int d = rnd(0, 1) ? 1 : -1, t = (s + d + len) % len;
                if ((i == 0 || i == 3) && !tr->s[t].on && Q.ev[i][t].op == EV_NONE && !(i == 0 && t == 0)) {
                    Q.ev[i][s].op = EV_DROP;
                    Q.ev[i][t].op = d > 0 ? EV_FROM_L : EV_FROM_R;
                    return 1;
                }
                if (i != 0 || rnd(0, 2) == 0) { Q.ev[i][s].op = EV_DROP; return 1; }
            } else if (kind < 70 && (i == 2 || (i == 1 && s >= len - 4) || i == 3)) {
                Q.ev[i][s].op = EV_RAT;                       /* hats roll, a snare flams at the bar's end */
                Q.ev[i][s].arg = (int8_t)(i == 2 && rnd(0, 2) == 0 ? 3 : 2);
                return 1;
            } else {
                Q.ev[i][s].op = EV_ACC;
                Q.ev[i][s].arg = (int8_t)(rnd(0, 1) ? 2 : -2);
                return 1;
            }
        } else {                                              /* a rest: a ghost note */
            int near = tr->s[(s + len - 1) % len].on || tr->s[(s + 1) % len].on;
            if (i == 0 && (s % 2 == 0 || rnd(0, 2))) continue;       /* a ghost kick only off the beat, seldom */
            if (i == 1 && !near && rnd(0, 1)) continue;               /* snare ghosts hug the backbeat */
            Q.ev[i][s].op = EV_GHOST;
            Q.ev[i][s].arg = (int8_t)(i == 0 ? rnd(3, 4) : rnd(2, 3));
            return 1;
        }
    }
    return 0;
}

static const int EV_WEIGHT[NTRK] = {15, 30, 35, 20};          /* K S H P: where changes go */

void ev_bar(uint32_t bar)
{
    const pattern_t *pat = &S.pat[Q.cur_slot];
    int every = 1 << Q.ev_every, phrase = every < 4 ? 4 : every * 2, i, s, n;
    if (!Q.ev_amt) { Q.ev_fill = 0; return; }
    if (Q.ev_slot != Q.cur_slot) { pl_memset(Q.ev, 0, sizeof Q.ev); Q.ev_slot = Q.cur_slot; }
    /* the last bar of a phrase: a fill, the more evolve the likelier */
    Q.ev_fill = (int)(bar % (uint32_t)phrase) == phrase - 1 && Q.ev_amt >= 20 && rnd(1, 100) <= Q.ev_amt;
    if (bar == 0 || bar % (uint32_t)every) return;
    /* home now and then (less, the more evolve); else half the changes carry on */
    if (rnd(1, 100) <= 30 - Q.ev_amt / 5) pl_memset(Q.ev, 0, sizeof Q.ev);
    else
        for (i = 0; i < NTRK; i++)
            for (s = 0; s < STEPS; s++)
                if (Q.ev[i][s].op != EV_NONE && rnd(0, 1)) {
                    int o = Q.ev[i][s].op;
                    Q.ev[i][s].op = EV_NONE;
                    if (o == EV_FROM_L || o == EV_FROM_R) {   /* a slip goes back as a whole */
                        int len = pat->t[i].len ? pat->t[i].len : STEPS, f = (s + (o == EV_FROM_L ? -1 : 1) + len) % len;
                        if (Q.ev[i][f].op == EV_DROP) Q.ev[i][f].op = EV_NONE;
                    }
                }
    n = 1 + Q.ev_amt * 6 / 100;
    while (n-- > 0) {
        int r = rnd(0, 99), t = 0;
        while (t < NTRK - 1 && r >= EV_WEIGHT[t]) { r -= EV_WEIGHT[t]; t++; }
        if (CH[t].mute) continue;
        ev_mutate(pat, t);
    }
    {   /* the die shows a new face */
        int f = Q.ev_face;
        while (f == Q.ev_face) f = rnd(1, 6);
        Q.ev_face = f;
    }
}

/* the note before s on the track (a ghost's model), or 0 */
static const step_t *ev_model(const track_t *tr, int s, int len)
{
    int k;
    for (k = 1; k <= len; k++) { const step_t *m = &tr->s[(s - k + len * 2) % len]; if (m->on) return m; }
    return 0;
}

const step_t *ev_step(int ch, const track_t *tr, int play, int len)
{
    static step_t v;
    const step_t *o = &tr->s[play];
    int op = Q.ev_slot == Q.cur_slot ? Q.ev[ch][play].op : EV_NONE, arg = Q.ev[ch][play].arg;
    if (Q.ev_fill && play >= len - 4 && (ch == 1 || ch == 2)) {   /* a fill: the snare builds, the hats roll */
        const step_t *m = o->on ? o : ev_model(tr, play, len);
        if (!m) return o;
        v = *m;
        v.on = 1; v.prob = 100; v.met = 1;
        if (ch == 1) { v.vol = (int8_t)pl_clampi(3 + (play - (len - 4)) * 2, 1, 8); v.rat = play == len - 1 ? 2 : 1; }
        else if (o->on) v.rat = 2;
        else return o;
        return &v;
    }
    switch (op) {
    case EV_DROP: return 0;
    case EV_GHOST: {
        const step_t *m;
        if (o->on) return o;                                  /* (a note came since) */
        if (!(m = ev_model(tr, play, len))) return o;
        v = *m; v.on = 1; v.vol = (int8_t)arg; v.prob = 100; v.met = 1; v.rat = 1; v.dly = 0;
        return &v;
    }
    case EV_FROM_L: case EV_FROM_R: {
        const step_t *m = &tr->s[(play + (op == EV_FROM_L ? -1 : 1) + len) % len];
        return m->on && !o->on ? m : o;
    }
    case EV_RAT:
        if (!o->on) return o;
        v = *o; v.rat = (int8_t)arg;
        return &v;
    case EV_ACC:
        if (!o->on) return o;
        v = *o; v.vol = (int8_t)pl_clampi(o->vol + arg, 1, 8);
        return &v;
    default:
        return o;
    }
}

int ev_any(void)
{
    int i, s;
    if (!Q.ev_amt || Q.ev_slot != Q.cur_slot) return 0;
    for (i = 0; i < NTRK; i++) for (s = 0; s < STEPS; s++) if (Q.ev[i][s].op != EV_NONE) return 1;
    return 0;
}

static int ev_commit(int dst, int clear)
{
    const pattern_t *src = &S.pat[Q.cur_slot];
    pattern_t *out;
    static step_t nt[STEPS];
    int i, s;
    if (!ev_any()) return 0;
    if (dst != Q.cur_slot) pattern_copy(dst, Q.cur_slot);   /* a new pattern: the notes and the kit, then the variation on top */
    out = &S.pat[dst];
    for (i = 0; i < NTRK; i++) {
        const track_t *tr = &src->t[i];
        int len = tr->len ? tr->len : STEPS, f = Q.ev_fill;
        Q.ev_fill = 0;                                        /* a fill is a moment, not the pattern */
        for (s = 0; s < STEPS; s++) {
            const step_t *e = s < len ? ev_step(i, tr, s, len) : &tr->s[s];
            if (e) nt[s] = *e;
            else { nt[s] = tr->s[s]; nt[s].on = 0; }
        }
        Q.ev_fill = f;
        for (s = 0; s < STEPS; s++) out->t[i].s[s] = nt[s];
    }
    if (clear) pl_memset(Q.ev, 0, sizeof Q.ev);
    return 1;
}

int ev_keep(void) { return ev_commit(Q.cur_slot, 1); }

int ev_save_new(void)                                         /* -1: nothing to keep, -2: no free pattern */
{
    int k, dst = -1;                                          /* the variation if one runs, else the pattern as it is
                                                               * (a roll on the RANDOM page, kept as a new pattern) */
    if (!ev_any() && !pattern_has_notes(Q.cur_slot)) return -1;
    for (k = 1; k < SLOTS; k++) {
        int c = (Q.cur_slot + k) % SLOTS;
        if (!pattern_has_notes(c)) { dst = c; break; }
    }
    if (dst < 0) return -2;
    undo_touch(U_PATTERN, dst, 0);
    if (ev_any()) ev_commit(dst, 0);
    else pattern_copy(dst, Q.cur_slot);
    return dst;
}

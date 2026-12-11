/* binaural placement: one snare per place, each ear's level and onset. cc -O2 -o bin_test bin_test.c ../app/pl_engine.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>
#include "../app/pl_engine.h"

#define SR 44100
#define GAP SR                          /* one second per case */

void plat_midi_rt(uint8_t st) { (void)st; }   /* the engine's MIDI clock out: not here */

static float L[8 * GAP], R[8 * GAP];
static float KIT[ENG_NCH * ENG_NSND][ENG_NPARAM] = {   /* S 1: a broadband snare, whatever the factory kit holds */
    [ENG_NSND] = {1, 185, 0, 0.22f, 0, 0.12f, 8, 2, 1800, 0.8f, 0, 0, 0.30f, 0.55f, 0.30f, 220, 3, 0.90f},
};

static void ear(const float *x, double *en, int *on)
{
    int i;
    float pk = 0.0f;
    *en = 0.0;
    for (i = 0; i < GAP / 2; i++) { *en += (double)x[i] * (double)x[i]; if (fabsf(x[i]) > pk) pk = fabsf(x[i]); }
    for (*on = 0; fabsf(x[*on]) < 0.1f * pk; (*on)++) {}
}

int main(void)
{
    /* az, el: front, right, left, behind, overhead, inside, no 3D (plain pan) */
    static const int AZ[7] = {0, 6, 18, 12, 0, 0, 0}, EL[7] = {2, 2, 2, 2, 6, 7, -1};
    double el_[7], er_[7];
    int ol[7], or_[7], c, i;
    eng_init(SR);
    eng_set_kit_source(KIT, sizeof KIT[0], 0);
    eng_set_mix(1.0f, 0.0f, 0.0f, 0.0f);
    for (c = 0; c < 7; c++) eng_trigger(1, 0, (uint32_t)(c * GAP + 64), 0.8f, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, AZ[c], EL[c]);
    for (i = 0; i < 7 * GAP; i += 128) eng_render(L + i, R + i, 128);
    for (c = 0; c < 7; c++) {
        ear(L + c * GAP, &el_[c], &ol[c]);
        ear(R + c * GAP, &er_[c], &or_[c]);
        printf("az %2d el %2d: L/R %+5.1f dB, left ear %+d samples\n", AZ[c], EL[c],
               10.0 * log10(el_[c] / er_[c]), ol[c] - or_[c]);
    }
    assert(fabs(10.0 * log10(el_[0] / er_[0])) < 1.0 && ol[0] == or_[0]);   /* front: both ears alike */
    assert(er_[1] > 4.0 * el_[1] && ol[1] - or_[1] >= 15);                 /* right: right ear louder, left later */
    assert(el_[2] > 4.0 * er_[2] && or_[2] - ol[2] >= 15);                 /* left: the mirror */
    assert(fabs(10.0 * log10(el_[4] / er_[4])) < 1.0);                     /* overhead: centred */
    assert(el_[5] == er_[5] && el_[6] == er_[6]);                           /* inside, plain: one signal */
    assert(fabs(10.0 * log10((el_[0] + er_[0]) / (el_[6] + er_[6]))) < 3.0);   /* 3D about as loud as plain */
    printf("ok\n");
    return 0;
}

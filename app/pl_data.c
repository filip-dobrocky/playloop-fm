/* SPDX-License-Identifier: GPL-3.0-only
 * PlayLoop FM: the constant tables, transcribed from PlayLoop's main.lua: the 40 factory sounds,
 * the sound lab's value specs, the punch-in effects and the randomizer's eight styles. */
#include "pl_app.h"

/* family, name, then wave, freq, oAtk, oDec, mMode, mRate, mAmt, fMode, nFreq, nQ, nShape, nAtk,
 * nDec, mix, dist, eqFreq, eqGain, level */
const factory_t LAB_F[] = {
    /* microsound: short, quiet clicks and knocks. Each track's first four are the default kit (lab_default) */
    {'K', "low tap", {0, 48, 0, 0.16f, 0, 0.018f, 16, 0, 1200, 0.7f, 0, 0, 0.004f, 0.03f, 0, 80, 2, 0.8f}},
    {'K', "felt kick", {0, 56, 0.002f, 0.09f, 0, 0.01f, 10, 0, 900, 0.7f, 0, 0, 0.006f, 0.04f, 0.05f, 0, 0, 0.75f}},
    {'K', "click kick", {1, 66, 0, 0.06f, 0, 0.004f, 36, 1, 4200, 1.2f, 0, 0, 0.003f, 0.12f, 0, 0, 0, 0.6f}},
    {'K', "tick kick", {0, 88, 0, 0.04f, 0, 0.002f, 48, 2, 7000, 0.8f, 0, 0, 0.002f, 0.1f, 0, 0, 0, 0.55f}},
    {'K', "soft thud", {0, 42, 0, 0.35f, 0, 0.03f, 12, 0, 1000, 0.7f, 0, 0, 0.005f, 0.02f, 0, 70, 2, 0.8f}},
    {'K', "pillow", {0, 50, 0.004f, 0.25f, 0, 0.02f, 6, 0, 400, 0.7f, 0, 0.002f, 0.03f, 0.08f, 0, 0, 0, 0.8f}},
    {'K', "pulse kick", {0, 60, 0, 0.12f, 1, 90, 0.3f, 0, 1000, 0.7f, 0, 0, 0.004f, 0.02f, 0, 0, 0, 0.7f}},
    {'K', "pop", {0, 120, 0, 0.025f, 0, 0.003f, 24, 0, 2000, 0.7f, 0, 0, 0.003f, 0.05f, 0, 0, 0, 0.55f}},
    {'K', "deep tick", {0, 40, 0, 0.5f, 0, 0.002f, 60, 2, 6000, 0.7f, 0, 0, 0.002f, 0.06f, 0, 0, 0, 0.7f}},
    {'K', "rubber", {1, 75, 0, 0.15f, 0, 0.04f, -5, 0, 800, 0.7f, 0, 0, 0.005f, 0.03f, 0, 0, 0, 0.6f}},
    {'S', "wood knock", {1, 720, 0, 0.045f, 0, 0.006f, 7, 1, 1450, 2, 0, 0, 0.006f, 0.2f, 0, 0, 0, 0.45f}},
    {'S', "ceramic", {0, 2100, 0, 0.08f, 1, 2950, 0.35f, 2, 9000, 0.7f, 0, 0, 0.003f, 0.06f, 0, 0, 0, 0.35f}},
    {'S', "knuckle", {0, 260, 0, 0.04f, 0, 0.004f, 10, 0, 900, 0.7f, 0, 0, 0.01f, 0.25f, 0, 0, 0, 0.5f}},
    {'S', "crackle", {0, 200, 0, 0.01f, 0, 0.01f, 0, 1, 2600, 3, 2, 0, 0.015f, 1, 0, 0, 0, 0.35f}},
    {'S', "bamboo", {1, 540, 0, 0.09f, 0, 0.008f, 3, 1, 1100, 3, 0, 0, 0.01f, 0.15f, 0, 0, 0, 0.45f}},
    {'S', "stone", {0, 1350, 0, 0.05f, 1, 1890, 0.5f, 1, 2700, 2, 0, 0, 0.004f, 0.2f, 0, 0, 0, 0.4f}},
    {'S', "teacup", {0, 2650, 0, 0.35f, 1, 3710, 0.18f, 2, 9000, 0.7f, 0, 0, 0.003f, 0.04f, 0, 0, 0, 0.25f}},
    {'S', "tap", {0, 400, 0, 0.02f, 0, 0.002f, 18, 0, 2000, 0.7f, 0, 0, 0.005f, 0.3f, 0, 0, 0, 0.45f}},
    {'S', "paper", {0, 200, 0, 0.01f, 0, 0.01f, 0, 1, 1800, 0.8f, 1, 0.004f, 0.06f, 1, 0, 0, 0, 0.3f}},
    {'S', "gravel", {0, 200, 0, 0.01f, 0, 0.01f, 0, 1, 4500, 1.5f, 2, 0, 0.08f, 1, 0, 0, 0, 0.3f}},
    {'H', "tick", {0, 8000, 0, 0.005f, 0, 0.01f, 0, 2, 9000, 0.7f, 0, 0, 0.012f, 1, 0, 0, 0, 0.5f}},
    {'H', "glass tick", {0, 6200, 0, 0.02f, 1, 8700, 0.4f, 2, 10000, 0.7f, 0, 0, 0.004f, 0.3f, 0, 0, 0, 0.3f}},
    {'H', "grain", {0, 1000, 0, 0.005f, 0, 0.01f, 0, 1, 6000, 4, 0, 0.001f, 0.008f, 1, 0, 0, 0, 0.35f}},
    {'H', "dust", {0, 4000, 0, 0.03f, 2, 3000, 0.8f, 2, 8000, 0.7f, 0, 0, 0.003f, 0.2f, 0, 0, 0, 0.3f}},
    {'H', "fizz", {0, 1000, 0, 0.01f, 0, 0.01f, 0, 2, 7000, 0.7f, 0, 0, 0.08f, 1, 0, 0, 0, 0.25f}},
    {'H', "needle", {0, 9000, 0, 0.004f, 0, 0.01f, 0, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.5f}},
    {'H', "chirp", {0, 5000, 0, 0.015f, 0, 0.01f, 12, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.3f}},
    {'H', "sand", {0, 1000, 0, 0.01f, 0, 0.01f, 0, 1, 5000, 1, 1, 0.01f, 0.06f, 1, 0, 0, 0, 0.25f}},
    {'H', "spark", {0, 7000, 0, 0.06f, 2, 6000, 1.5f, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.22f}},
    {'H', "ice", {0, 7400, 0, 0.18f, 1, 10360, 0.3f, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.2f}},
    {'P', "woodblock", {0, 1150, 0, 0.035f, 0, 0.004f, 4, 1, 2300, 3, 0, 0, 0.005f, 0.15f, 0, 0, 0, 0.45f}},
    {'P', "porcelain", {0, 3100, 0, 0.12f, 1, 4340, 0.25f, 2, 9000, 0.7f, 0, 0, 0.003f, 0.05f, 0, 0, 0, 0.3f}},
    {'P', "bead", {1, 1700, 0, 0.015f, 0, 0.01f, 0, 1, 3400, 1, 0, 0, 0.003f, 0.05f, 0, 0, 0, 0.4f}},
    {'P', "hollow", {0, 480, 0, 0.06f, 0, 0.003f, 12, 1, 960, 4, 0, 0, 0.02f, 0.25f, 0, 0, 0, 0.45f}},
    {'P', "marimba", {0, 880, 0, 0.3f, 1, 3520, 0.15f, 1, 1760, 1, 0, 0, 0.003f, 0.03f, 0, 0, 0, 0.35f}},
    {'P', "glass", {0, 1900, 0, 0.5f, 1, 5130, 0.2f, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.22f}},
    {'P', "drop", {0, 1400, 0, 0.06f, 0, 0.03f, -12, 1, 2800, 1, 0, 0, 0.003f, 0, 0, 0, 0, 0.35f}},
    {'P', "click", {1, 3000, 0, 0.003f, 0, 0.01f, 0, 2, 9000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.55f}},
    {'P', "temple", {0, 640, 0, 0.12f, 0, 0.005f, 5, 1, 1280, 5, 0, 0, 0.02f, 0.12f, 0, 0, 0, 0.45f}},
    {'P', "gong tick", {0, 320, 0, 0.8f, 1, 452, 0.6f, 0, 1000, 0.7f, 0, 0, 0.003f, 0, 0, 0, 0, 0.25f}},
};
const int LAB_NF = (int)(sizeof LAB_F / sizeof LAB_F[0]);

/* ------------------------------------------------------------ the sound lab's values */
static const char *const L_WAVE[] = {"sine", "tri", "saw"};
static const char *const L_MOD[] = {"sweep", "fm", "noise"};
static const char *const L_FILT[] = {"low", "band", "high"};
static const char *const L_SHAPE[] = {"exp", "linear", "clap"};
#define ST12 1.0594631f            /* 2^(1/12) */
#define ST6 1.1224620f             /* 2^(1/6) */
/* rate and amount: per mod mode (sweep, fm, noise) */
static const labp_t RATE_ALT[3] = {
    {5, "RATE", "speed of the mod", 0, 0, 0.005f, 1.5f, 1.15f, 0, 0, 1, 0},
    {5, "RATE", "speed of the mod", 0, 0, 20, 12000, ST6, 0, 0, 0, 0},
    {5, "RATE", "speed of the mod", 0, 0, 20, 12000, ST6, 0, 0, 0, 0},
};
static const labp_t AMT_ALT[3] = {
    {6, "AMOUNT", "depth of the mod", 0, 0, -48, 72, 0, 1, 0, 3, 0},
    {6, "AMOUNT", "depth of the mod", 0, 0, 0, 3, 0, 0.05f, 0, 2, 0},
    {6, "AMOUNT", "depth of the mod", 0, 0, 0, 3, 0, 0.05f, 0, 2, 0},
};
const labp_t LABP[ENG_NPARAM] = {
    {0, "WAVE", "sine, triangle or saw", L_WAVE, 3, 0, 2, 0, 0, 0, 6, 0},
    {1, "PITCH", "body frequency in hz", 0, 0, 20, 9000, ST12, 0, 0, 0, 0},
    {2, "ATTACK", "fade in of the body", 0, 0, 0.001f, 0.3f, 1.25f, 0, 1, 1, 0},
    {3, "DECAY", "length of the body", 0, 0, 0.01f, 4, 1.12f, 0, 0, 1, 0},
    {4, "MOD", "pitch sweep, fm or noise", L_MOD, 3, 0, 2, 0, 0, 0, 6, 0},
    {5, "RATE", "speed of the mod", 0, 0, 0, 0, 0, 0, 0, 0, RATE_ALT},
    {6, "AMOUNT", "depth of the mod", 0, 0, 0, 0, 0, 0, 0, 0, AMT_ALT},
    {7, "FILTER", "noise filter type", L_FILT, 3, 0, 2, 0, 0, 0, 6, 0},
    {8, "CUTOFF", "noise filter in hz", 0, 0, 60, 16000, ST6, 0, 0, 0, 0},
    {9, "RESO", "filter resonance", 0, 0, 0.3f, 6, 1.12f, 0, 0, 5, 0},
    {10, "SHAPE", "noise envelope", L_SHAPE, 3, 0, 2, 0, 0, 0, 6, 0},
    {11, "ATTACK", "fade in of the noise", 0, 0, 0.001f, 0.3f, 1.25f, 0, 1, 1, 0},
    {12, "DECAY", "length of the noise", 0, 0, 0.005f, 4, 1.12f, 0, 0, 1, 0},
    {13, "NOISE", "body to noise", 0, 0, 0, 1, 0, 0.05f, 0, 2, 0},
    {14, "DRIVE", "saturation", 0, 0, 0, 1, 0, 0.05f, 0, 2, 0},
    {15, "EQ HZ", "eq band in hz", 0, 0, 40, 12000, ST6, 0, 0, 0, 0},
    {16, "EQ DB", "eq boost or cut", 0, 0, -12, 12, 0, 1, 0, 4, 0},
    {17, "LEVEL", "volume of the sound", 0, 0, 0, 1.5f, 0, 0.05f, 0, 2, 0},
};
/* the edit grid: five columns along the signal path (indexes into LABP, 255 = empty) */
const uint8_t LAB_COLS[5][4] = {
    {0, 1, 2, 3}, {4, 6, 5, 255}, {13, 7, 8, 9}, {10, 11, 12, 255}, {15, 16, 14, 17},
};
const char *const LAB_COLNAME[5] = {"OSC", "MOD", "NOISE", "ENV", "OUT"};

/* ------------------------------------------------------------ punch-in effects */
static const float L_REP[] = {1, 2, 3, 4, 6, 8};
static const float L_ROLL[] = {1, 2, 3, 4, 6};
static const float L_REV[] = {1, 2, 4, 8, 16};
static const float L_ECHO[] = {1, 2, 3, 4, 6};
static const float L_SWEEP[] = {32, 16, 8, 4, 2};
static const char *const T_SWEEP[] = {"2 bar", "1 bar", "1/2", "1/4", "1/8"};
const fxdef_t FXDEF[NFX] = {
    /* name     label      kind lo   hi    list    n  txt      unit     bi sg d1  def  engine */
    {"REPEAT", "length",  0, 0, 0, L_REP, 6, 0, "/16", 0, 0, 0, 2, 0},
    {"ROLL", "ratchet",   0, 0, 0, L_ROLL, 5, 0, "x", 0, 0, 0, 1, 0},
    {"HALF", "tape",      1, -24, 0, 0, 0, 0, "st", 0, 0, 0, -12, 0},
    {"SKIP", "chance",    1, 10, 100, 0, 0, 0, "%", 0, 0, 0, 50, 0},
    {"REVERSE", "length", 0, 0, 0, L_REV, 5, 0, "/16", 0, 0, 0, 4, FXE_REV},
    {"TAPE", "brake",     1, 0.1f, 2.0f, 0, 0, 0, "s", 0, 0, 1, 0.6f, FXE_TAPE},
    {"ECHO", "time",      0, 0, 0, L_ECHO, 5, 0, "/16", 0, 0, 0, 3, FXE_ECHO},
    {"SPEW", "feedback",  1, 0, 125, 0, 0, 0, "%", 0, 0, 0, 90, FXE_SPEW},   /* 1.1: replaces GATE */
    {"FILTER", "cutoff",  1, -100, 100, 0, 0, 0, "", 1, 0, 0, -60, 0},
    {"SWEEP", "rate",     0, 0, 0, L_SWEEP, 5, T_SWEEP, "", 0, 0, 0, 8, FXE_SWEEP},
    {"CRUSH", "grit",     1, 0, 100, 0, 0, 0, "%", 0, 0, 0, 18, FXE_CRUSH},
    {"FUZZ", "gain",      1, 0, 100, 0, 0, 0, "%", 0, 0, 0, 50, FXE_FUZZ},
    {"RING", "pitch",     2, 30, 2000, 0, 0, 0, "hz", 0, 0, 0, 220, FXE_RING},
    {"FM", "amount",      1, 2, 100, 0, 0, 0, "%", 0, 0, 0, 25, 0},
    {"PITCH", "shift",    1, -24, 24, 0, 0, 0, "st", 0, 1, 0, 12, 0},
    {"MORPH", "depth",    1, 0, 100, 0, 0, 0, "%", 0, 0, 0, 100, 0},
};

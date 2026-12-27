/* SPDX-License-Identifier: GPL-3.0-only
 * Breath control (CC2) for FMini-1: one wind controller moves the volume and the filter cutoff together, on top of
 * the patch. The behaviour (CC2, a short smoothing, no breath = silence, the panel's keys as if blown at full) follows
 * FM-1 Windsynth (https://github.com/jcroft/fm1-windsynth); the code is new, integer only.
 *
 *   level    0..127 -> silent .. the patch's own level, in proportion
 *   cutoff   0 -> BR_CUT_OCT octaves below the patch's cutoff .. 127 -> the patch's cutoff
 *
 * The preset's BREATH CURVE (PRESET SETTINGS, fm_breath_curve, saved with the patch) bends the way between the two ends
 * for both: 0 in proportion, + opens with less breath, - asks for more. No breath and full breath stay what they are.
 *
 * At 127 the patch sounds exactly as it is stored; breath only takes away, so it never adds level or changes the patch.
 * Asleep until the first CC2 above 0: without a breath controller nothing changes. CC121 (Reset All Controllers) and a
 * restart put it back to sleep. It plays the notes that came in by MIDI (and what the ARP makes of them); the panel's
 * keys and the SEQ sound at full breath.
 *
 * Included by voice.c. The audio ISR writes (br_cc from midi_control.c) and reads all of it. */
#if FELUCCA_FMINI_ONLY
#define BR_CC 2u                                        /* the breath controller's CC */
#define BR_FULL 32767
#define BR_CUT_OCT 4
#define BR_CUT_STEPS (BR_CUT_OCT * 192 * 1024 / 55)     /* in vmod_t.cutoff's unit (eng_fmini.c: x 55 / 1024 = 1/16 semitones) */
#define BR_SMOOTH 3u                                    /* 1/8 of the way each block of 32 samples: ~6 ms */

static uint8_t br_on, br_raw;                           /* awake; the last CC2 */
static uint8_t br_src;                                  /* the note now starting came by MIDI (midi_play, ARP) */
static uint8_t br_last[NTRK];                           /* .. the last note played into the part (what the ARP follows) */
static uint32_t br_notes[NTRK][4];                      /* bit n: note n of the part was last started by MIDI */
static uint8_t br_voice[NTRK][NVOICE];                  /* the voice plays such a note */
static int32_t br_off[NTRK];                            /* smoothed: how far below full breath, 0 .. BR_FULL << 8 */

/* d, how far below full breath (0 .. BR_FULL), bent by the curve c (-10 .. +10; 0: d as it is). x + k x (1 - x), twice:
 * the ends stay put and it never turns back. Half breath gives 0.94 of full at +10, 0.06 at -10 */
static int32_t br_curve(int32_t d, int32_t c)
{
    d -= (d * (BR_FULL - d) >> 15) * c / 10;
    d -= (d * (BR_FULL - d) >> 15) * c / 10;
    return d < 0 ? 0 : d > BR_FULL ? BR_FULL : d;
}
static int32_t br_want(void) { return br_on ? br_curve((127 - (int32_t)br_raw) * BR_FULL / 127, fm_breath_curve) << 8 : 0; }
static void br_cc(uint32_t v)
{
    uint32_t i, wake = v && !br_on;
    br_raw = (uint8_t)(v & 127u);
    if (wake) {                                         /* the first breath: at once, no slide down from full (a loud blip) */
        br_on = 1;
        for (i = 0; i < NTRK; i++)
            br_off[i] = br_want();
    }
}
static void br_reset(void) { br_on = br_raw = 0; }

/* a note of part ti starts (note: as it sounds, transposed) */
static void br_note(uint32_t ti, uint32_t note)
{
    uint32_t bit = 1u << (note & 31u);
    if (br_src)
        br_notes[ti][(note & 127u) >> 5] |= bit;
    else
        br_notes[ti][(note & 127u) >> 5] &= ~bit;
}
static uint32_t br_is(uint32_t ti, uint32_t note) { return br_notes[ti][(note & 127u) >> 5] >> (note & 31u) & 1u; }

/* once a block and part: the smoothing. -> how far below full breath, Q15 (0: full, or asleep) */
static int32_t br_block(uint32_t ti)
{
    int32_t want = br_want(), d = want - br_off[ti];
    if (d > -256 && d < 256)
        br_off[ti] = want;                              /* lands exactly */
    else
        br_off[ti] += d / (1 << BR_SMOOTH);
    return br_off[ti] >> 8;
}
#endif

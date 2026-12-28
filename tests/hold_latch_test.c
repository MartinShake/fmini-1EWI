/* SPDX-License-Identifier: GPL-3.0-only
 * HOLD without the arpeggiator (seq.c, the latch; Discussion #44): each key a drone's switch, MIDI IN left alone, the
 * MIDI OUT note-offs it holds back, HOLD off / the arpeggiator on letting go, the panics, and the arpeggiator's HOLD ADD. */
#define UI_TEST_NO_MAIN 1
#include "ui_test.c"
volatile uint8_t fm_bend_mode;               /* seq.c's (the firmware's; this test has no seq.c): the PITCH BEND range */
volatile uint8_t fm_vel_sens;                /* seq.c's too: VELOCITY SENS. (2.5.5) */

static void lt_test_reset(void)
{
    ui_power_on();
    memset(midi_ch, 0, sizeof midi_ch); memset(midi_notes, 0, sizeof midi_notes);
    memset(midi_owners, 0, sizeof midi_owners);
    mi_r = mi_w = 0; midi_in_overflow = 0;
    fm1_in.notes = kb_prev = 0; fm1_ms = 0; song.sel = 0;
    memset(song.mch, 0, sizeof song.mch); song.g[G_ROUTE] = 0;
    hold_add = 0;
    trk[0].p[P_VOICE] = V_POLY;                    /* (the chords: every note its voice) */
    events_block(CTL);
}
static void q(uint32_t st, uint32_t d1, uint32_t d2)
{
    midi_enqueue(st >> 4 | st << 8 | d1 << 16 | d2 << 24, 1);
    events_block(CTL);
}
/* the panel's keys, by note (what key_on / key_off call) */
static void on(uint32_t n) { input_on(&trk[0], n, 100); events_block(CTL); }
static void off(uint32_t n) { input_off(&trk[0], n); events_block(CTL); }
static int gate(const track_t *t, uint32_t note)
{
    for (uint32_t i = 0; i < NVOICE; i++) if (t->v[i].active && t->v[i].gate && t->v[i].note == note) return 1;
    return 0;
}
static int held(const track_t *t, uint32_t note)
{
    for (uint32_t i = 0; i < t->nheld; i++) if (t->held[i] == note) return 1;
    return 0;
}

static int hold_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 0;
    on(60); off(60);
    bad += check("HOLD off: a note ends with its key, as before", !gate(t, 60));
    t->p[P_AHOLD] = 1; events_block(CTL);
    on(60); on(64); off(60); on(67); off(64); off(67);
    bad += check("keys that overlap: all three sound", gate(t, 60) && gate(t, 64) && gate(t, 67));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD off lets go of everything held", !gate(t, 67) && !gate(t, 71));
    on(60); t->p[P_AHOLD] = 1; events_block(CTL); t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD on and off while a key is down: the key still holds its note", gate(t, 60));
    off(60);
    bad += check("  and its key-up ends it", !gate(t, 60));
    return bad;
}

static int switch_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
    on(60); on(64); off(60); off(64);
    t->p[P_AMODE] = 1; events_block(CTL);
    bad += check("the arpeggiator on lets go of the latch", !gate(t, 60) && !gate(t, 64));
    t->p[P_AMODE] = 0; events_block(CTL);
    on(48); off(48); q(0xB0, 123, 0);
    on(50); off(50);
    bad += check("All Notes Off leaves nothing stale (a new note holds, the old one is gone)", !gate(t, 48) && gate(t, 50));
    q(0xB0, 120, 0);
    on(50);
    bad += check("All Sound Off forgets the latch: the next press of a held note sounds", gate(t, 50));
    off(50);
    return bad;
}

/* MIDI IN (a wind controller) plays over the drone: it neither latches, nor replaces, nor lets go */
static int midi_test(void)
{
    int bad = 0, m; track_t *t = &trk[0];
    for (m = 0; m < 4; m++) {
        lt_test_reset();
        t->p[P_VOICE] = m & 1 ? V_MONO : V_POLY; hold_add = m >> 1;
        t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
        on(48); on(55); off(48); off(55);
        printf("%s, the arpeggiator's way %s\n", m & 1 ? "MONO" : "POLY", hold_add ? "ADD" : "REPLACE");
        bad += check("two keys let go: both drones sound", gate(t, 48) && gate(t, 55));
        q(0x90, 60, 100);
        bad += check("a MIDI note joins, the drones stay", gate(t, 48) && gate(t, 55) && gate(t, 60));
        q(0x90, 62, 100); q(0x80, 60, 0);
        bad += check("a slurred MIDI note: the old one ends", gate(t, 48) && gate(t, 55) && !gate(t, 60) && gate(t, 62));
        q(0x80, 62, 0);
        bad += check("MIDI note-off: the note ends (no latch), the drones stay", gate(t, 48) && gate(t, 55) && !gate(t, 62));
        q(0x90, 48, 100); q(0x80, 48, 0);
        bad += check("the melody plays a drone's own note: the drone stays", gate(t, 48) && gate(t, 55));
        q(0xB0, 64, 127); q(0x90, 60, 100); q(0x80, 60, 0); q(0xB0, 64, 0);
        bad += check("MIDI sustain up: its note ends, no latch", !gate(t, 60) && gate(t, 48));
        on(50); q(0x90, 50, 100); off(50); q(0x80, 50, 0);
        bad += check("a key and MIDI on the same note at once: the key's drone holds", gate(t, 50));
        glo_transpose = 2; t->p[P_AHOLD] = 0; events_block(CTL); glo_transpose = 0;
        bad += check("HOLD off, TRANSPOSE moved meanwhile: every drone ends", !gate(t, 48) && !gate(t, 50) && !gate(t, 55));
        on(52); t->p[P_AHOLD] = 1; events_block(CTL); off(52);
        bad += check("HOLD on while a key is down: it becomes a drone", gate(t, 52));
        q(0x90, 64, 100); q(0x80, 64, 0);
        bad += check("  and the melody leaves it alone", gate(t, 52) && !gate(t, 64));
        on(53); t->p[P_AHOLD] = 0; events_block(CTL);
        bad += check("HOLD off while a key is down: its note stays, the drone ends", gate(t, 53) && !gate(t, 52));
        off(53);
        bad += check("  and its key-up ends it", !gate(t, 53));
    }
    return bad;
}

/* many notes, random: nothing may hang once HOLD is off and every key and MIDI note is up */
static int hang_test(void)
{
    uint32_t r = 1, i, k, hung = 0; track_t *t = &trk[0];
    static uint8_t kd[128], md[128];
    lt_test_reset(); t->p[P_AMODE] = 0;
    memset(kd, 0, 128); memset(md, 0, 128);
    for (i = 0; i < 200000u; i++) {
        uint32_t n = 48u + (r = r * 1664525u + 1013904223u) / 65536u % 10u, op = (r >> 9) % 100u;
        if (op < 40) { if (kd[n]) off(n); else on(n); kd[n] ^= 1; }
        else if (op < 90) { q(md[n] ? 0x80 : 0x90, n, md[n] ? 0 : 100); md[n] ^= 1; }
        else if (op < 94) t->p[P_AHOLD] ^= 1;
        else if (op < 96) hold_add ^= 1;
        else if (op < 98) t->p[P_VOICE] = t->p[P_VOICE] == V_POLY ? V_MONO : V_POLY;
        else glo_transpose = 0;
        events_block(CTL);
        if (i % 500u == 499u) {
            for (k = 0; k < 128u; k++) { if (kd[k]) off(k); if (md[k]) q(0x80, k, 0); kd[k] = md[k] = 0; }
            t->p[P_AHOLD] = 0; events_block(CTL);
            for (k = 0; k < NVOICE; k++) hung += t->v[k].active && t->v[k].gate;
        }
    }
    return check("200000 random keys, MIDI notes, HOLD, REPLACE / ADD and MODE changes: nothing hangs", !hung);
}

/* a chord of the keys holds until the next */
static int chord_mode_test(void)
{
    int bad = 0, m; track_t *t = &trk[0]; uint32_t i, n;
    for (m = 0; m < 2; m++) {
        lt_test_reset();
        t->p[P_VOICE] = m ? V_MONO : V_POLY;
        t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
        printf("CHORD, %s\n", m ? "MONO" : "POLY");
        on(48); on(52); on(55); off(52); off(48); off(55);
        bad += check("a chord let go holds", gate(t, 48) && gate(t, 52) && gate(t, 55));
        q(0x90, 72, 100);
        bad += check("the melody plays over it", gate(t, 48) && gate(t, 52) && gate(t, 55) && gate(t, 72));
        on(53);
        bad += check("the next chord's first key lets go of it, not of the melody", !gate(t, 48) && !gate(t, 52) && !gate(t, 55) && gate(t, 53) && gate(t, 72));
        on(57); on(60); off(53); off(57); off(60); q(0x80, 72, 0);
        bad += check("  its other keys join, and it holds", gate(t, 53) && gate(t, 57) && gate(t, 60) && !gate(t, 72));
        on(53); on(56); on(60); off(60); off(56); off(53);
        for (i = n = 0; i < NVOICE; i++) n += t->v[i].active && t->v[i].gate;
        bad += check("a chord sharing notes with the last: just its three notes", n == 3 && gate(t, 53) && gate(t, 56) && gate(t, 60));
        on(48); off(48);
        bad += check("a single key replaces it too", gate(t, 48) && !gate(t, 53) && !gate(t, 56) && !gate(t, 60));
        on(48); off(48);
        bad += check("  and again: it still sounds (no switch)", gate(t, 48));
        on(50); q(0xB0, 123, 0); off(50); on(52); off(52); on(55); off(55);
        bad += check("a panic with a key down: the next chords still replace", !gate(t, 50) && !gate(t, 52) && gate(t, 55));
        t->p[P_AHOLD] = 0; events_block(CTL);
        bad += check("HOLD off ends everything", !gate(t, 55) && !gate(t, 57));
    }
    lt_test_reset(); t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
    fm1_in.notes = 1u << 7 | 1u << 11 | 1u << 14; events_block(CTL); fm1_in.notes = 0; events_block(CTL);
    bad += check("the real keys, all in one block: three held, MIDI OUT's note-offs wait", gate(t, kb_chord[7][0]) && gate(t, kb_chord[11][0]) && gate(t, kb_chord[14][0]) && lt_get(lt_out[0], kb_chord[7][0]));
    fm1_in.notes = 1u << 5; events_block(CTL);
    bad += check("  the next key: they end, none is owed", gate(t, kb_chord[5][0]) && !gate(t, kb_chord[7][0]) && !gate(t, kb_chord[14][0]) && !lt_get(lt_out[0], kb_chord[7][0]));
    fm1_in.notes = 0; events_block(CTL);
    return bad;
}

static int arp_add_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    t->p[P_AMODE] = 1; t->p[P_AHOLD] = 1; hold_add = 0; events_block(CTL);
    on(60); off(60); on(64); off(64);
    bad += check("arpeggiator HOLD REPLACE (as before): the next chord replaces", t->nheld == 1 && held(t, 64));
    hold_add = 1;
    on(67); off(67);
    bad += check("arpeggiator HOLD ADD: notes add up", t->nheld == 2 && held(t, 64) && held(t, 67));
    on(64); off(64);
    bad += check("arpeggiator HOLD ADD: a held note again leaves the arpeggio", t->nheld == 1 && held(t, 67));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("arpeggiator HOLD off: the arpeggio stops", t->nheld == 0);
    return bad;
}

/* the keys (key_on / key_off): MIDI OUT's note-offs wait for the latch */
static int keys_test(void)
{
    int bad = 0; lt_test_reset(); track_t *t = &trk[0];
    uint32_t k = 12, n;
    t->p[P_AMODE] = 0; t->p[P_AHOLD] = 1; events_block(CTL);
    fm1_in.notes = 1u << k; events_block(CTL);
    n = kb_chord[k][0];
    bad += check("a key sounds", kb_chn[k] == 1 && gate(t, n));
    fm1_in.notes = 0; events_block(CTL);
    bad += check("its key-up: HOLD keeps it, MIDI OUT's note-off waits", gate(t, n) && lt_get(lt_pend[0], n) && lt_get(lt_out[0], n));
    t->p[P_AHOLD] = 0; events_block(CTL);
    bad += check("HOLD off: the note ends and MIDI OUT's note-off is no longer owed", !gate(t, n) && !lt_get(lt_out[0], n));
    return bad;
}

int main(void)
{
    int bad = hold_test() + switch_test() + chord_mode_test() + midi_test() + hang_test() + arp_add_test() + keys_test();
    printf("%s\n", bad ? "HOLD LATCH TEST FAILED" : "HOLD latch tests passed");
    return bad != 0;
}

/* SPDX-License-Identifier: GPL-3.0-only
 * NO MIDI IN, as heard: what comes in is shut out but the clock, the note that is down ends as it would, the drone, the
 * sequence, the arpeggiator and the panel's keys play on (midi_control.c nm_shut, seq.c events_block). */
#define BREATH_TEST_NO_MAIN 1
#include "breath_test.c"
#define S1 ((uint32_t)FS / CTL * CTL)                   /* about a second, whole blocks */
static uint32_t SRC;
static void in(uint32_t st, uint32_t d1, uint32_t d2) { midi_enqueue((st >> 4 & 15u) | st << 8 | d1 << 16 | d2 << 24, SRC); }
static void drone(uint32_t n) { input_on(&trk[0], n, 100); events_block(CTL); input_off(&trk[0], n); events_block(CTL); }
static uint32_t down(void) { uint32_t i, n = 0; for (i = 0; i < 128u; i++) n += midi_notes[0][i] != 0; return n; }
static uint32_t cc_any(void) { return fm_cc_pend[0] | fm_cc_pend[1] | fm_cc_pend[2] | fm_cc_pend[3]; }
static double L(uint32_t n) { run_(Z, n); return rms(Z, n / 2, n); }
static void start(void) { nm_on = 0; plain(90, 20, 1); fm_bt = 1; in(0xE0, 0, 64); in(0xB0, 1, 0); in(0xB0, 64, 0); run_(0, S1 / 4); memset(jk_down, 0, sizeof jk_down); }
static void blow(uint32_t cc) { in(0xB0, 2, cc); }
int main(void)
{
    double a, b, c;
    uint32_t i, k, m;
    dr_mix[1] = 100;
    for (SRC = 1; SRC <= 3u; SRC++) {
        printf("%s\n", SRC == 1u ? "USB" : SRC == 2u ? "the jack" : "Bluetooth");
        start(); blow(1); blow(100); in(0x90, 48, 100); a = L(S1); check("(open: the note sounds)", a > 50);
        nm_on = 1; b = L(S1); check("shut with a note down: it goes on as it was", fabs(20 * log10(b / a)) < .3);
        blow(30); c = L(S1); check("  it follows the breath", c < b * .7 && c > 5 && br_raw == 30);
        in(0xE0, 0, 100); run_(0, CTL); check("  and the bend", midi_channel(0)->bend > 4000);
        in(0x90, 55, 100); run_(0, CTL); check("  a new note is not heard", down() == 1u && !midi_notes[0][55]);
        in(0x80, 55, 0); run_(0, CTL); check("  nor its end", down() == 1u);
        in(0x90, 48, 0); run_(0, S1); check("  let go (note-on, velocity 0): it ends", !down() && L(S1) < 1);
        blow(90); run_(0, CTL); check("no note: breath is not heard", br_raw == 30);
        blow(0); run_(0, CTL); check("  but for its end", !br_raw);
        in(0xE0, 0, 20); run_(0, CTL); check("  a bend is not heard", midi_channel(0)->bend > 4000);
        in(0xE0, 0, 64); run_(0, CTL); check("  but for its centre", !midi_channel(0)->bend && !fm_wheel);
        for (i = 0; i < 20u; i++) { blow(100); in(0xE0, 0, 90); in(0xB0, 1, 99); in(0xB0, 64, 127); in(0x90, 50u + i, 100); run_(Z, S1 / 20); }
        check("a melody meant for the other one: silence", rms(Z, 0, S1 / 20) < 1 && !down() && !br_raw && !midi_channel(0)->bend && !midi_channel(0)->wheel && !midi_channel(0)->pedal);
        for (i = 0; i < 20u; i++) in(0x80, 50u + i, 0);
        run_(0, CTL); memset((void *)fm_cc_pend, 0, sizeof fm_cc_pend);
        for (k = 0; k < 128u; k++) { in(0xB0, k, 100); run_(0, CTL); }
        in(0xC0, 5, 0); in(0xD0, 90, 0); run_(0, CTL);
        check("every controller, Program Change, pressure: not heard", !cc_any() && !midi_channel(0)->bank_lsb && !br_raw && !(mpc_io && mpc_io[0]));
        in(0x90, 60, 100); run_(0, CTL); nm_on = 0; in(0x80, 60, 0); blow(100); in(0x90, 62, 100);
        check("open again: the next note sounds", L(S1) > 50 && down() == 1u);
        in(0x80, 62, 0); blow(0); run_(0, S1); check("  nothing hangs", L(S1) < 1 && !down());
        in(0xB0, 104, 64); run_(0, CTL); check("  the MIDI CC map is heard again", cc_any());
        /* the sustain pedal down as it is shut */
        start(); blow(1); blow(100); in(0xB0, 64, 127); in(0x90, 48, 100); run_(0, S1 / 4); nm_on = 1; in(0x80, 48, 0); run_(0, S1 / 4);
        check("the pedal down: its note is held", down() == 1u);
        in(0xB0, 64, 0); run_(0, S1); check("  the pedal up: it ends", !down() && L(S1) < 1);
        nm_on = 0;
    }
    SRC = 2;
    printf("the jack's safety net\n");
    start(); blow(1); blow(100); in(0x90, 48, 100); run_(0, S1 / 2); nm_on = 1; blow(0); run_(0, S1);
    check("the note-off lost while shut: let go after half a second without breath", !down() && !jk_down[48]);
    blow(100); in(0x90, 50, 100); run_(0, CTL); check("  a note that was shut out is not remembered", !jk_down[50]);
    for (m = 0; m < 2u; m++) {
        printf("%s\n", m ? "MONO" : "POLY");
        start(); trk[0].p[P_VOICE] = (int16_t)(m ? V_MONO : V_POLY); trk[0].p[P_AHOLD] = 1; events_block(CTL); drone(48); a = L(S1 * 2);
        blow(1); blow(100); in(0x90, 67, 100); run_(0, S1); nm_on = 1; in(0x80, 67, 0); blow(0); run_(0, S1);
        for (i = 0; i < 10u; i++) { blow(20u + i * 10u); in(0xE0, 0, 30u + i); in(0x90, 50u + i, 100); in(0xB0, 102u + i % 5u, 5); run_(0, S1 / 10); }
        b = L(S1 * 2); printf("        the drone alone %.0f, while the other one is played %.0f\n", a, b);
        check("the drone plays on as it was", a > 50 && fabs(20 * log10(b / a)) < .3);
        check("  and the drone's controls were not heard", !cc_any());
        /* the panel's keys */
        start(); trk[0].p[P_VOICE] = (int16_t)(m ? V_MONO : V_POLY); blow(1); blow(100); in(0x90, 48, 100); run_(0, S1 / 4); nm_on = 1; in(0x80, 48, 0); blow(0); run_(0, S1);
        fm1_in.notes = 1u << 5; check("the panel's keys are heard, with no breath", L(S1) > 50);
        fm1_in.notes = 0; run_(0, S1); check("  and end", L(S1) < 1);
        trk[0].p[P_AMODE] = 1; fm1_in.notes = 1u << 5 | 1u << 9; check("the arpeggiator too", L(S1) > 20); fm1_in.notes = 0; run_(0, S1); trk[0].p[P_AMODE] = 0;
    }
    /* the sequence; then a clock from outside */
    start(); for (i = 0; i < NSTEP; i++) { trk[0].step[i].n = 1; trk[0].step[i].note[0] = 48; trk[0].step[i].vel = 100; }
    nm_on = 1; transport_req = 1; run_(0, CTL); k = trk[0].seq_idx; for (i = 0, m = 0; i < 200u; i++) { run_(0, S1 / 50); m += trk[0].seq_idx != k; k = trk[0].seq_idx; }
    check("the sequence steps on", song.playing && m > 10u); transport_req = 2; run_(0, CTL);
    start(); nm_on = 1; song.g[G_CLOCK] = 2; run_(0, CTL); in(0xFA, 0, 0); run_(0, CTL); for (i = 0, m = 0, k = trk[0].seq_idx; i < 96u; i++) { in(0xF8, 0, 0); fm1_ms += 20u; run_(0, CTL * 27u); m += trk[0].seq_idx != k; k = trk[0].seq_idx; }
    printf("        %u steps in 96 clocks\n", m); check("MIDI clock and start are heard while shut", song.playing && m >= 14u);
    in(0xFC, 0, 0); run_(0, CTL); check("  and stop", !song.playing); song.g[G_CLOCK] = 0; nm_on = 0;
    printf(bad ? "NO MIDI IN: %d FAILED\n" : "NO MIDI IN: passed\n", bad);
    return bad != 0;
}

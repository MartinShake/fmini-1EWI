/* SPDX-License-Identifier: GPL-3.0-only
 * The DRONE MIXER by MIDI (EWI.5): LEAD DRONE MOTION SPEED BALANCE answer to CC 102 .. 106 as real messages, in the MIDI CC
 * list as any other control (learned, OFF, kept), and settings saved by EWI.1 load as they were. */
#define UI_TEST_NO_MAIN 1
#define FELUCCA_FMINI_ONLY 1
#include "ui_test.c"
#include "fmini_rec.c"
#include "fmini_bank.c"
#include "fmini_app.c"
#include <stdio.h>
#include <math.h>
static void dump(const char *dir, int n)
{
    char p[256];
    uint32_t i;
    FILE *f;
    snprintf(p, sizeof p, "%s/fa_%d.ppm", dir, n);
    f = fopen(p, "wb");
    fprintf(f, "P6\n240 240\n255\n");
    for (i = 0; i < 240u * 240u; i++) {
        uint16_t c = swap16(host_screen[i]);
        uint8_t b[3] = {(uint8_t)((c >> 11) * 255u / 31u), (uint8_t)(((c >> 5) & 63u) * 255u / 63u), (uint8_t)((c & 31u) * 255u / 31u)};
        fwrite(b, 1, 3, f);
    }
    fclose(f);
}
/* the FMini-1 loop's frame: fa_input is its input (ui_input is Felucca's) */
static void fframe(void) { host_ticks += 16000u; fm1_ms += 16u; fa_input(); }
static void fframes(uint32_t ms) { uint32_t i; for (i = 0; i < ms / 16u; i++) fframe(); }
static void fpress(uint32_t label)
{
    fm1_in.buttons |= 1u << panel.btn[label];
    host_pressed |= 1u << panel.btn[label];
    fframe();
    fm1_in.buttons &= ~(1u << panel.btn[label]);
    fframe();
}
static void fhold(uint32_t label)
{
    uint32_t k;
    fm1_in.buttons |= 1u << panel.btn[label];
    host_pressed |= 1u << panel.btn[label];
    for (k = 0; k < 52u; k++)
        fframe();
    fm1_in.buttons &= ~(1u << panel.btn[label]);
    fframe();
}
static void fturn(uint32_t role, int32_t d)
{
    host_enc[panel.enc[role]] += d * panel.dir[role];
    fframe();
    host_ticks += 200000u;
}

static void midi(uint32_t st, uint32_t d1, uint32_t d2) { midi_enqueue(st >> 4 | st << 8 | d1 << 16 | d2 << 24, 2); events_block(CTL); fframe(); }
static int fails;
static void say(const char *n, int ok) { printf("%s  %s\n", ok ? "ok  " : "FAIL", n); fails += !ok; }
static int mix(int a, int b, int c, int d) { return dr_mix[0] == a && dr_mix[1] == b && dr_mot[0] == c && dr_mot[1] == d; }
#define SEC 44100u
static int32_t out[2 * 3 * SEC + 2 * CTL];
static double level(void)                               /* two seconds, the second one's level */
{
    uint32_t i; double e = 0;
    for (i = 0; i < 2u * SEC; i += CTL) mix_block(out + 2 * i, CTL);
    for (i = SEC; i < 2u * SEC; i++) e += (double)out[2 * i] * out[2 * i];
    return sqrt(e / SEC);
}
static double play(int drone, int lead, uint32_t cc, uint32_t v)
{
    double l;
    midi(0xB0, 120, 0); TSEL->p[P_AMODE] = 0; TSEL->p[P_AHOLD] = 0; level();
    midi(0xB0, 102, 127); midi(0xB0, 103, 127); midi(0xB0, 104, 0);
    if (drone >= 0) { midi(0xB0, 60, 127); if (drone) { input_on(TSEL, 48, 100); events_block(CTL); input_off(TSEL, 48); } }
    if (lead) midi(0x90, 72, 100);
    if (cc) midi(0xB0, cc, v);
    l = level();
    midi(0x80, 72, 0); midi(0xB0, 120, 0); midi(0xB0, 60, 0);
    return l;
}
int main(int argc, char **argv)
{
    uint32_t v, k, bad; const char *tag; char nm[24];
    static uint8_t keep[96], cc53[FA_NCC];
    ui_power_on(); panel_init(); fa_init(); fframes(200); apply_preset_to(TSEL, 6); fframes(200);
    song.master_q12 = 2048;
    say("as it comes: LEAD 100, DRONE 35, MOTION off, SPEED 15", mix(100, 35, 0, 15));
    for (k = 0; k < 4; k++) {
        int last = -1; uint8_t was[4], p0[FG_SIZE]; int16_t t0[P_COUNT];
        memcpy(p0, fmini_patch[0], FG_SIZE); memcpy(t0, TSEL->p, sizeof t0);
        for (bad = v = 0; v < 128; v++) {
            uint32_t j; int x;
            for (j = 0; j < 4; j++) was[j] = *fa_dm_val(j);
            midi(0xB0, 102 + k, v); x = *fa_dm_val(k);
            bad += x < last || x % 5 || abs(x * 127 - (int)v * 100) > 320; last = x;
            for (j = 0; j < 4; j++) bad += j != k && was[j] != *fa_dm_val(j);
        }
        snprintf(nm, sizeof nm, "CC %u", 102 + k);
        printf("%s: 0 .. %d, ", nm, last); midi(0xB0, 102 + k, 0); bad += *fa_dm_val(k) != 0; midi(0xB0, 102 + k, 64); bad += *fa_dm_val(k) != 50;
        say("the whole range in steps of 5, nothing else moves, the patch is untouched", !bad && last == 100 && !memcmp(p0, fmini_patch[0], FG_SIZE) && !memcmp(t0, TSEL->p, sizeof t0));
    }
    for (bad = v = 0; v < 128; v++) {
        static int l0, d0; midi(0xB0, 106, v);
        bad += (v && (dr_mix[0] < l0 || dr_mix[1] > d0)) || (dr_mix[0] < 100 && dr_mix[1] < 100) || dr_mot[0] != 50 || dr_mot[1] != 50;
        l0 = dr_mix[0]; d0 = dr_mix[1];
        if (v == 0 || v == 32 || v == 64 || v == 105 || v == 96 || v == 127) printf("BALANCE %3u: LEAD %3d DRONE %3d\n", v, l0, d0);
    }
    say("BALANCE: one side at a time, never back, MOTION and SPEED alone", !bad);
    midi(0xB0, 106, 0); bad = !mix(0, 100, 50, 50); midi(0xB0, 106, 64); bad += !mix(100, 100, 50, 50); midi(0xB0, 106, 127); bad += !mix(100, 0, 50, 50);
    midi(0xB0, 106, 32); bad += !mix(50, 100, 50, 50); midi(0xB0, 106, 96); bad += !mix(100, 50, 50, 50); midi(0xB0, 106, 105); bad += !mix(100, 35, 50, 50);
    say("BALANCE: 0 drone, 32, 64 both, 96, 105 as it comes, 127 lead", !bad);
    for (bad = 0, k = 0; k < 7; k++) { fa_page = (uint8_t)k; fframe(); midi(0xB0, 102, k & 1 ? 0 : 127); bad += dr_mix[0] != (k & 1 ? 0 : 100) || fa_page != k; }
    say("from every page, which stays", !bad);
    {   double a[8];
        a[0] = play(1, 0, 106, 64); a[1] = play(1, 0, 106, 127); a[2] = play(1, 0, 106, 96);
        a[3] = play(0, 1, 106, 64); a[4] = play(0, 1, 106, 0); a[5] = play(0, 1, 106, 32); a[6] = play(-1, 1, 106, 64); a[7] = play(-1, 1, 106, 0);
        printf("drone %.0f, balance 127 %.0f, 96 %.0f | lead %.0f, balance 0 %.0f, 32 %.0f | drones off %.0f, balance 0 %.0f\n", a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
        say("heard: balance 127 silences the drone, 0 the lead, half way -12 dB", a[0] > 50 && a[3] > 50 && a[1] < a[0] / 100 && a[4] < a[3] / 100 && fabs(20 * log10(a[2] / a[0]) + 12) < 2.5 && fabs(20 * log10(a[5] / a[3]) + 12) < 2.5);
        /* (the VCOs drift at random: the same note twice is up to 1.5 dB apart; the mixer itself takes nothing) */
        midi(0xB0, 106, 0); level(); say("drones off: the lead stays whatever BALANCE is", dr_cut[0][0] == 0 && fabs(20 * log10(a[7] / a[6])) < 3);
    }
    /* the settings */
    midi(0xB0, 102, 127); midi(0xB0, 103, 32); midi(0xB0, 104, 90); midi(0xB0, 105, 20); fa_cfg_dirty = 1; fa_cfg_save();
    { int a = dr_mix[0], b = dr_mix[1], c = dr_mot[0], d = dr_mot[1]; fa_cfg_defaults(); fa_cfg_load(); say("kept with the settings", mix(a, b, c, d) && b == 25); }
    for (k = 0; k < 96; k++) keep[k] = *fa_cfg_byte(k);
    memcpy(cc53, fa_cc, sizeof cc53);
    for (v = 0; v < 2; v++) {                            /* settings from EWI.1: 0 or erased where the new five are */
        for (k = 0; k < 96; k++) *fa_cfg_byte(k) = k >= FA_CFG_DM ? (v ? 0xFF : 0) : keep[k];
        fa_cfg_load();
        say("EWI.1's settings: its 53 CCs as they were, the new ones 102 .. 106", !memcmp(cc53, fa_cc, sizeof cc53) && fa_cc[53] == 102 && fa_cc[54] == 103 && fa_cc[55] == 104 && fa_cc[56] == 105 && fa_cc[57] == 106 && dr_mix[1] == 25);
        *fa_cfg_byte(4u + 25u) = 104; fa_cfg_load();     /* CUTOFF had been learned to CC 104 */
        say("  a CC in use in EWI.1 stays where it was, the new control is OFF", fa_cc[25] == 104 && fa_cc[55] == 0 && fa_cc[53] == 102 && fa_cc[57] == 106);
    }
    for (k = 0; k < 96; k++) *fa_cfg_byte(k) = keep[k];
    fa_cfg_load();
    /* the list */
    for (bad = 0, k = 0; k < 5; k++) { static const char *const N[5] = {"LEAD", "DRONE", "MOTION", "SPEED", "BALANCE"}; fa_ctl_name(53 + k, &tag, nm); bad += strcmp(nm, N[k]) || strcmp(tag, "DRONE"); }
    say("their names", !bad);
    fa_gl = 2; fa_cc_i = 0; fturn(EN_SELECT, -1); say("the list goes round to BALANCE", fa_cc_i == 57);
    { int b = dr_mix[0]; midi(0xB0, 20, 0); say("learned: CC 20 is BALANCE's, TUNE is OFF, no level moved", fa_cc[57] == 20 && fa_cc[0] == 0 && dr_mix[0] == b); }
    fturn(EN_SELECT, -1); say("SPEED above it", fa_cc_i == 56);
    ui.force = 1; fa_draw(); if (argc > 1) dump(argv[1], 58);
    fpress(B_HOME); fframes(50); fa_gl = 0;
    midi(0xB0, 20, 0); say("CC 20 moves the balance", dr_mix[0] == 0 && dr_mix[1] == 100); midi(0xB0, 106, 127); say("CC 106 no longer", dr_mix[0] == 0);
    fa_cc[53] = 0; fa_cfg_dirty = 1; fa_cfg_save(); fa_cfg_defaults(); fa_cfg_load();
    say("a learned CC and an OFF are kept", fa_cc[57] == 20 && fa_cc[53] == 0 && fa_cc[0] == 0 && fa_cc[54] == 103);
    fa_cfg_defaults(); say("FACTORY RESET puts them back", !memcmp(fa_cc, FA_CC0, sizeof fa_cc) && mix(100, 35, 0, 15));
    /* the screen */
    TSEL->p[P_AMODE] = 0; midi(0xB0, 60, 127); fframes(3000); fpress(B_ARP); fframes(100); { int o = fa_ar; midi(0xB0, 106, 32); fframes(50); say("the DRONE MIXER open: it stays open and follows", o == 2 && fa_ar == 2 && dr_mix[0] == 50); }
    ui.force = 1; fa_draw(); if (argc > 1) dump(argv[1], 59);
    printf(fails ? "%d FAILED\n" : "all ok\n", fails);
    return fails != 0;
}

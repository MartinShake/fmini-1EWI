/* SPDX-License-Identifier: GPL-3.0-only
 * The sequence on voices of its own and the SEQ MIXER (fmini_app.c fa_sm_dialog, voice.c seq_voice_on): a melody over it in
 * MONO and POLY, breath and bend, LEAD, SEQ, TEMPO, TRANSPOSE with the loop, the button, what is kept; every factory patch. */
#define UI_TEST_NO_MAIN 1
#define FELUCCA_FMINI_ONLY 1
#include "ui_test.c"
#include "fmini_rec.c"
#include "fmini_bank.c"
static uint32_t lcd_bytes, lcd_blits;                    /* what fmini_app.c sends itself: the parts */
#define lcd_blit(x, y, w, h, p) (lcd_blits++, lcd_bytes += (w) * (h) * 2u, (lcd_blit)(x, y, w, h, p))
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
static uint32_t shown(void) { return fa_mo_was.note; }
static uint32_t patch_sum(void)
{
    uint32_t h = 0, i;
    for (i = 0; i < FG_SIZE; i++) h = h * 31u + fmini_patch[0][i];
    for (i = 0; i < P_COUNT; i++) h = h * 31u + (uint32_t)TSEL->p[i];
    return h * 31u + fa_page;
}
static void look(void) { fframes(64); fa_draw(); }
static uint16_t was[240u * 240u];
static int same_as_whole(void)                          /* the screen as the parts left it = a whole draw now */
{
    memcpy(was, host_screen, sizeof was);
    ui.force = 1; fa_draw();
    return !memcmp(was, host_screen, sizeof was);
}

#include <math.h>
static double pw;                                         /* the sum of squares of what run() rendered */
static uint32_t cuts;                                     /* blocks in which the melody's note was not held */
static int want_lead = -1;
static void run(uint32_t msn)
{
    static uint32_t due, fr;
    static int32_t o[2 * CTL + 8];
    uint32_t k, i;
    for (k = 0; k < msn; k++) {
        fm1_ms++;
        host_ticks += 1000u;
        if (++fr >= 16u) { fr = 0; fa_input(); }
        for (due += FS; due >= 1000u * CTL; due -= 1000u * CTL) {
            events_block(CTL);
            memset(o, 0, sizeof o);
            track_render(TSEL, o, CTL);
            for (i = 0; i < CTL; i++) pw += (double)o[i] * o[i];
            if (want_lead >= 0) {
                uint32_t ok = 0;
                for (i = 0; i < NVOICE; i++) ok |= TSEL->v[i].active && TSEL->v[i].gate && !dr_voice[0][i] && TSEL->v[i].note == want_lead;
                cuts += !ok;
            }
        }
    }
}
static void M(uint32_t a, uint32_t b, uint32_t c) { midi_enqueue(a >> 4 | a << 8 | b << 16 | c << 24, 2); run(3); }
static void down(uint32_t b, uint32_t t) { fm1_in.buttons |= 1u << panel.btn[b]; host_pressed |= 1u << panel.btn[b]; run(t); fm1_in.buttons &= ~(1u << panel.btn[b]); run(40); }
static void P(uint32_t b) { down(b, 40); }
static void rec(const uint8_t *n, uint32_t c) { uint32_t k; P(B_REC); for (k = 0; k < c; k++) { M(0x90, n[k], 100); run(50); M(0x80, n[k], 0); run(30); } P(B_REC); }
static int sn(void) { uint32_t i; for (i = 0; i < NVOICE; i++) if (TSEL->v[i].active && TSEL->v[i].gate && dr_voice[0][i] == DR_SEQ) return TSEL->v[i].note; return -1; }
static uint32_t held_n(void) { uint32_t i, n = 0; for (i = 0; i < NVOICE; i++) n += TSEL->v[i].active && TSEL->v[i].gate; return n; }
static int step_note(uint32_t s) { uint32_t k; for (k = 0; k < 4000u; k++) { run(1); if (TSEL->seq_idx == s && sn() >= 0) return sn(); } return -1; }
static double level(uint32_t ms) { pw = 0; run(ms); return sqrt(pw / ms); }
static void draw(const char *d, int n) { fa_draw(); if (d) dump(d, n); }
int main(int c, char **v)
{
    static const uint8_t N[4] = {48, 52, 55, 60};
    const char *dir = c > 1 ? v[1] : 0;
    uint32_t k, m;
    double a, b;
    ui_power_on(); panel_init(); fa_init(); fframes(200);
    apply_preset_to(TSEL, 4); TSEL->p[P_AMODE] = 0; run(500);           /* 004 SINE SOLO: MONO */
    M(0xB0, 2, 80); rec(N, 4);
    say("four steps", TSEL->p[P_SLEN] == 4 && !fa_sq_rec);
    down(B_SEQ, 600); say("stopped: SEQ held in the grid is the settings", fa_sc == 1);
    P(B_SEQ); say(".. SEQ: the grid", fa_sq && !fa_sc); P(B_SEQ); say(".. SEQ: closed", !fa_sq && !fa_sc);
    down(B_SEQ, 600); say("stopped, from outside: the grid only", fa_sq && !fa_sc); P(B_SEQ);
    P(B_PLAY); run(200); say("PLAY", song.playing);
    for (m = 0; m < 2u; m++) {
        if (m) { P(B_HOME); down(B_EDIT, 700); say("the MONITOR", fa_mo); }
        P(B_SEQ); say("playing: a tap opens the grid", fa_sq && !fa_sc); P(B_SEQ); say(".. a tap closes it", !fa_sq && !fa_sc && fa_mo == m);
        down(B_SEQ, 600); say("SEQ held from outside: the SEQ MIXER", fa_sc == 2 && !fa_sq && song.playing);
        P(B_SEQ); say(".. SEQ closes it, back to what was there", !fa_sc && !fa_sq && fa_mo == m);
        P(B_SEQ); down(B_SEQ, 600); say("held in the grid: the SEQ MIXER", fa_sc == 2); down(B_SEQ, 700); say(".. a long press closes it once", !fa_sc && !fa_sq && fa_mo == m);
    }
    down(B_SEQ, 600); P(B_HOME); say("HOME closes it, the MONITOR stays", !fa_sc && fa_mo); down(B_SEQ, 600); P(B_EDIT); say("EDIT too", !fa_sc && fa_mo);
    down(B_SEQ, 600);
    draw(dir, 60);
    /* the knobs */
    say("as it comes: LEAD 100, SEQ 35, TRANSPOSE 0", dr_mix[0] == 100 && dr_mix[2] == 35 && sq_tr_set == 0);
    { int8_t bc = fm_breath_curve; int bpm = song.g[G_BPM], dl = dr_mix[1];
      fturn(EN_K1, -4); say("KNOB 1: LEAD 80", dr_mix[0] == 80 && fm_breath_curve == bc); fturn(EN_K1, 9); say(".. no more than 100", dr_mix[0] == 100);
      fturn(EN_K1 + 1, 2); say("KNOB 2: SEQ 45, not the drones'", dr_mix[2] == 45 && dr_mix[1] == dl); fturn(EN_K1 + 1, -2);
      fturn(EN_K1 + 2, 1); say("KNOB 3: TEMPO", song.g[G_BPM] > bpm); draw(dir, 61); song.g[G_BPM] = 120; fmg_tempo_sync();
      fturn(EN_SELECT, 1); fturn(EN_ALGO, 2); say("SELECT, ALGORITHM: the next line", fa_sm_row == 3 && sq_tr_set == 2); fturn(EN_ALGO, -2); }
    /* TRANSPOSE: with the loop */
    step_note(1); fturn(EN_K1 + 3, 5); say("KNOB 4: +5, not yet", sq_tr_set == 5 && sq_tr == 0); draw(dir, 62);
    say(".. the loop goes on as it was", step_note(2) == 55 && step_note(3) == 60);
    say(".. the next one is 5 up", step_note(0) == 53 && step_note(1) == 57 && step_note(2) == 60 && step_note(3) == 65); draw(dir, 63);
    fturn(EN_K1 + 3, -40); say("no further than -12", sq_tr_set == -12); draw(dir, 64); say(".. an octave down", step_note(0) == 36);
    fturn(EN_K1 + 3, 40); step_note(1); say(".. and +12", sq_tr_set == 12 && step_note(0) == 60); fturn(EN_K1 + 3, -12); step_note(1); step_note(0);
    fturn(EN_K1 + 3, 7); P(B_PLAY); run(300); say("stopped: nothing hangs", !song.playing && !held_n()); P(B_PLAY); say("PLAY: it starts there", step_note(0) == 55);
    /* the main TRANSPOSE under it: 0 is the sequence as fingered, moved with the melody */
    step_note(1); fturn(EN_K1 + 3, -7); step_note(1); step_note(0); glo_transpose = -2; panic_req |= 1u; run(20); step_note(1);
    say("TR -2: C sounds Bb in the sequence", step_note(0) == 46); { uint32_t f = 0; M(0x90, 48, 100); run(20); for (k = 0; k < NVOICE; k++) f |= TSEL->v[k].gate && !dr_voice[0][k] && TSEL->v[k].note == 46; say(".. and from the EWI", f); M(0x80, 48, 0); }
    step_note(1); fturn(EN_K1 + 3, 5); step_note(1); say(".. +5: Eb", step_note(0) == 51); glo_transpose = 0; panic_req |= 1u; run(20);
    /* a preset, a new take */
    fa_sc = 0; fturn(EN_PRESET, 1); run(900); say("another preset: TRANSPOSE 0, the sequence plays on", !sq_tr_set && song.playing && step_note(0) == 48); fturn(EN_PRESET, -1); run(900);
    sq_tr_set = 3; P(B_PLAY); rec(N, 4); say("a new take: TRANSPOSE 0", !sq_tr_set && TSEL->step[0].note[0] == 48); fa_sq = 0;
    /* the melody over it */
    for (m = 0; m < 2u; m++) {
        apply_preset_to(TSEL, m ? 6 : 4); TSEL->p[P_AMODE] = 0; run(500); P(B_PLAY); run(300); M(0xB0, 2, 80); M(0x90, 72, 100); run(20);
        want_lead = 72; cuts = 0; run(3000); say(m ? "POLY: the melody's note holds" : "MONO: the melody's note holds, no step cuts it", !cuts);
        M(0x90, 74, 100); M(0x80, 72, 0); want_lead = 74; cuts = 0; run(1500); say(".. a slur too", !cuts);
        M(0x80, 74, 0); want_lead = 48; M(0x90, 48, 100); cuts = 0; run(1500); say(".. and the sequence's own note played", !cuts); want_lead = -1; M(0x80, 48, 0);
        P(B_PLAY); run(300); say("stopped: nothing hangs", !held_n()); run(3000);
    }
    /* levels: SEQ, LEAD, breath */
    apply_preset_to(TSEL, 4); TSEL->p[P_AMODE] = 0; run(500); dr_mix[2] = 100; P(B_PLAY); run(500); a = level(2000); dr_mix[2] = 50; run(200); b = level(2000);
    printf("      SEQ 50 %%: %.1f dB\n", 20 * log10(b / a)); say("SEQ 50 % is 12 dB down", fabs(20 * log10(b / a) + 12) < 0.7);
    M(0xB0, 2, 0); run(100); say("no breath: the sequence as loud", fabs(20 * log10(level(2000) / b)) < 0.3); M(0xB0, 2, 80);
    dr_mix[0] = 50; run(200); say("LEAD leaves it alone", fabs(20 * log10(level(2000) / b)) < 0.3); dr_mix[2] = 0; run(300); say("SEQ 0: silent", level(2000) < a / 1000);
    M(0xB0, 2, 127); dr_mix[0] = 100; M(0x90, 72, 100); run(300); a = level(2000); dr_mix[0] = 50; run(200); b = level(2000); say("LEAD 50 %: the melody 12 dB down", fabs(20 * log10(b / a) + 12) < 0.7);
    P(B_PLAY); run(300); say("stopped: the melody as it was", fabs(20 * log10(level(2000) / a)) < 0.7); M(0x80, 72, 0); dr_mix[0] = 100; dr_mix[2] = 50;
    /* kept */
    { static const uint8_t L[3] = {0, 60, 100}; for (k = 0, m = 0; k < 3u; k++) { dr_mix[2] = L[k]; fa_cfg_dirty = 1; fa_cfg_save(); dr_mix[2] = 5; fa_cfg_load(); m += dr_mix[2] == L[k]; } say("SEQ is kept", m == 3); }
    *fa_cfg_byte(30u + FA_NCC) = 0x8A; fa_cfg_load(); say("the EWI.0.8.3 test's 50 %: 35", dr_mix[2] == 35);
    *fa_cfg_byte(30u + FA_NCC) = 0xFF; fa_cfg_load(); say("settings from before it: 35", dr_mix[2] == 35); *fa_cfg_byte(30u + FA_NCC) = 0; fa_cfg_load(); say(".. (0 too)", dr_mix[2] == 35);
    /* with a drone */
    fm1_in.notes |= 1u << 5; run(30); down(B_ARP, 700); fm1_in.notes = 0; run(50); { uint32_t d = 0; for (k = 0; k < NVOICE; k++) d += TSEL->v[k].gate && dr_voice[0][k] && dr_voice[0][k] != DR_SEQ;
      P(B_PLAY); run(2000); M(0x90, 72, 100); want_lead = 72; cuts = 0; run(2000); for (m = 0, k = 0; k < NVOICE; k++) m += TSEL->v[k].gate && dr_voice[0][k] && dr_voice[0][k] != DR_SEQ;
      say("a drone, the sequence and a melody at once", d == 1 && m == 1 && !cuts && sn() + 1 >= 0); want_lead = -1; M(0x80, 72, 0); P(B_PLAY); run(300); say("the drone alone stays", held_n() == 1); down(B_ARP, 700); run(200); say(".. until HOLD ends", !held_n()); }
    /* every factory patch: the melody holds over the sequence and nothing hangs */
    { uint32_t bad = 0, hang = 0;
      for (k = 0; k < 200u; k++) {
        apply_preset_to(TSEL, k); fa_factory_extras(TSEL, k); TSEL->p[P_AMODE] = 0; run(60); M(0xB0, 2, 100); P(B_PLAY); run(300); M(0x90, 74, 100); run(10);
        want_lead = 74 ; cuts = 0; run(700); want_lead = -1; bad += cuts != 0; if (cuts) printf("      %u %s: %u\n", k, fb_name[k], cuts);
        M(0x80, 74, 0); P(B_PLAY); run(150); hang += held_n() != 0; }
      printf("      %u of 200 cut the melody, %u hang\n", bad, hang); say("every factory patch", !bad && !hang); }
    printf("%s\n", fails ? "seq mixer test FAILED" : "seq mixer test passed");
    return fails != 0;
}

/* SPDX-License-Identifier: GPL-3.0-only
 * The MONITOR (HOME held): how it opens and closes, the pop-ups over it, the note, the bend and the breath it shows, the
 * knobs asleep; the parts it sends to the LCD give the same picture as a whole draw, and are few enough. */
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
int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : 0;
    uint32_t i, k, sum, bad = 0, seed = 7;
    ui_power_on(); panel_init(); fa_init(); fframes(200);
    apply_preset_to(TSEL, 6); TSEL->p[P_E7] = 6; fframes(4000);
    fm_breath_curve = 5; TSEL->p[P_AMODE] = 0;
    fpress(B_HOME); say("a tap on HOME: no MONITOR", !fa_mo && fa_page == FA_HOME_PAGE);
    fpress(B_LFO); fhold(B_HOME); say("HOME held: no MONITOR", !fa_mo);
    fpress(B_LFO); fhold(B_EDIT); say("EDIT held: the MONITOR, over the page it was on", fa_mo == 1 && fa_page == 0u);
    look(); if (dir) dump(dir, 0);
    say("no breath yet", !fa_mo_v.on && !shown());
    fpress(B_HOME); say("a tap closes it: the first screen", !fa_mo && fa_page == FA_HOME_PAGE);
    fpress(B_SCL); i = fa_page; fhold(B_EDIT); fpress(B_EDIT); say("a tap on EDIT closes it: the page it was on", !fa_mo && fa_page == i && !fa_gl);
    /* EDIT's tap, as it is let go */
    fpress(B_LFO); fpress(B_EDIT); say("a tap on EDIT: FILT", fa_page == 3u && !fa_mo && !fa_gl);
    fpress(B_EDIT); say(".. again: PRESET SETTINGS", fa_gl == 7u && !fa_mo); fpress(B_EDIT); say(".. again: closed", !fa_gl);
    fpress(B_LFO); fm1_in.buttons |= 1u << panel.btn[B_EDIT]; host_pressed |= 1u << panel.btn[B_EDIT]; for (k = 0; k < 20u; k++) fframe();
    say("EDIT down: nothing yet", fa_page == 0u && !fa_mo); fpress(B_ENV);
    for (k = 0; k < 60u; k++) fframe();
    say(".. another button meanwhile: that one, no MONITOR", !fa_mo && fa_page >= 4u && fa_page <= 5u);
    fm1_in.buttons &= ~(1u << panel.btn[B_EDIT]); fframe(); fframe(); say(".. and EDIT let go does nothing", !fa_mo && fa_page >= 4u && fa_page <= 5u);
    fpress(B_EDIT); fpress(B_EDIT); fhold(B_EDIT); say("held over PRESET SETTINGS: they close, the MONITOR", fa_mo && !fa_gl); fpress(B_EDIT);
    fa_ar = 1; fa_tp = 1; fa_tp_n = 0; fm1_in.buttons |= 1u << panel.btn[B_EDIT]; host_pressed |= 1u << panel.btn[B_EDIT]; fframe();
    say("TAP TEMPO: EDIT taps as it goes down", fa_tp == 1u && fa_tp_n == 1u); for (k = 0; k < 60u; k++) fframe(); fm1_in.buttons &= ~(1u << panel.btn[B_EDIT]); fframe(); fframe();
    say(".. held there: no MONITOR", !fa_mo && fa_tp == 1u); fa_tp = 0; fa_ar = 0;
    fpress(B_HOME); fhold(B_EDIT);
    midi(0xB0, 2, 78); midi(0x90, 72, 100); look();
    say("CC2 and the note as they came", fa_mo_was.on && fa_mo_was.cc == 78 && shown() == 73);
    if (dir) { ui.force = 1; fa_draw(); dump(dir, 1); }
    midi(0x80, 72, 0); look(); say("the note let go: none", !shown());
    glo_transpose = -2; midi(0x90, 72, 100); look(); say("TRANSPOSE -2: C5 is shown as Bb4", shown() == 71);
    if (dir) { ui.force = 1; fa_draw(); dump(dir, 2); }
    midi(0xE0, 0, 40); look(); say("bent flat", fa_mo_was.bend < -20 && fa_mo_was.bend > -30);
    midi(0xB0, 2, 120); look(); if (dir) { ui.force = 1; fa_draw(); dump(dir, 3); }
    midi(0xE0, 0, 0); look(); say("the ends: -78", fa_mo_was.bend == -78);
    midi(0xE0, 127, 127); look(); say(".. and +78", fa_mo_was.bend == 78);
    midi(0xE0, 0, 64); midi(0x80, 72, 0); glo_transpose = 0;
    midi(0xB0, 2, 30); look(); if (dir) dump(dir, 7); say("the hardest breath stays", fa_mo_was.peak == 120 && fa_mo_was.cc == 30);
    for (i = 0; i < 40u; i++) look();
    say(".. for two seconds", fa_mo_was.peak == 30);
    /* the pop-ups over it */
    fhold(B_OCTUP); say("OCT+ held: TRANSPOSE over it", fa_mo && fa_ar == 3u);
    fpress(B_OCTDN); say(".. a semitone", glo_transpose == -1);
    look(); if (dir) dump(dir, 4);
    fpress(B_HOME); say("HOME: back to the MONITOR", fa_mo && !fa_ar);
    fhold(B_OCTUP); fpress(B_EDIT); say("EDIT too", fa_mo && !fa_ar);
    glo_transpose = 0;
    fpress(B_GLO); fhold(B_EDIT); say("GLO, EDIT held: closed once, the MONITOR stays", fa_mo && !fa_gl);
    fpress(B_GLO); fpress(B_HOME); say("GLO, HOME: back", fa_mo && !fa_gl);
    /* a drone */
    fhold(B_ARP); say("ARP held: a drone, the MONITOR stays", fa_mo && TSEL->p[P_AHOLD]);
    input_on(TSEL, 48, 100); events_block(CTL); input_off(TSEL, 48); events_block(CTL); look(); say("a drone's note is not shown", !shown());
    fframes(1600); fa_draw(); midi(0x90, 76, 100); look(); say("the melody over it is", shown() == 77);
    fpress(B_ARP); say("ARP: the DRONE MIXER over it", fa_mo && fa_ar == 2u); look(); if (dir) dump(dir, 5);
    fturn(EN_K1, -5); say("K1 is the mixer's LEAD there", fm_breath_curve == 5 && fa_mo); fturn(EN_K1, 5);
    fpress(B_ARP); say(".. and back", fa_mo && !fa_ar);
    midi(0x80, 76, 0); fhold(B_ARP); for (i = 0; i < 30u; i++) look();
    /* the knobs */
    sum = patch_sum();
    for (k = 1; k < 4u; k++) fturn(EN_K1 + k, 5);
    fturn(EN_SELECT, 3); fturn(EN_ALGO, 4);
    say("K2..K4, SELECT, ALGORITHM: nothing changes", sum == patch_sum() && fa_mo && fm_breath_curve == 5);
    fturn(EN_K1, 1); say("K1: the BREATH CURVE, a step a detent", fm_breath_curve == 6 && sum == patch_sum() && fa_mo);
    fturn(EN_K1, -9); look(); say(".. down to -3, its value lit", fm_breath_curve == -3 && fa_mo_was.curve == -3 && fa_mo_was.lit);
    midi(0xB0, 2, 80); look(); if (dir) dump(dir, 8); say("the parts = the whole picture", same_as_whole());
    midi(0xB0, 2, 30); for (i = 0; i < 40u; i++) look();
    say(".. then not lit", !fa_mo_was.lit && same_as_whole());
    fturn(EN_K1, -30); say("no further than -10", fm_breath_curve == -10); fturn(EN_K1, 60); say(".. and +10", fm_breath_curve == 10);
    { uint32_t g = fa_sig_prev; fturn(EN_K1, -2); look(); say("turning it sends the curve's box alone", g == fa_sig_prev && fa_mo_was.curve == 8 && same_as_whole()); }
    fpress(B_EDIT); fhold(B_EDIT); look(); say("closed and opened: the same curve", fa_mo && fm_breath_curve == 8 && same_as_whole());
    fturn(EN_PRESET, 1); look(); say("PRESETS: the next patch, the MONITOR stays", fa_mo && fa_cur_slot() == 7u);
    if (dir) dump(dir, 6);
    /* breath, notes and bends at random: the parts = a whole draw */
    for (i = 0; i < 60u; i++) look();
    { uint32_t n = 60;
      for (i = 0; i < 600u; i++) {
        seed = seed * 1664525u + 1013904223u;
        midi(0xB0, 2, seed >> 25);
        if (!(i % 5u)) { midi(0x80, n, 0); n = 40u + (seed >> 12) % 50u; if (i % 15u) midi(0x90, n, 100); }
        if (!(i % 3u)) midi(0xE0, 0, (seed >> 6) & 127u);
        if (!(i % 90u)) fm_breath_curve = (int8_t)((int32_t)((seed >> 9) % 21u) - 10);
        if (i % 17u == 3u) fturn(EN_K1, (seed >> 20 & 1u) ? 1 : -1);
        if (i % 90u > 50u) midi(0xB0, 2, 5u + (seed >> 28));   /* a soft stretch: the hardest breath's tick goes */
        if (i % 90u == 85u) { uint32_t q; for (q = 0; q < 34u; q++) look(); }
        look();
        if (!same_as_whole()) { if (!bad && dir) dump(dir, 90); bad++; }
      }
      midi(0x80, n, 0); midi(0xE0, 0, 64); }
    printf("      %u of 600 differ\n", bad); say("the parts sent = the whole picture", !bad);
    { uint32_t b0, d0, b, draws; look(); look(); b0 = lcd_bytes; d0 = lcd_blits;   /* four seconds of a swelling breath, a frame each 16 ms */
      for (i = 0; i < 250u; i++) { int32_t v = (int32_t)(i * 3u % 254u); midi(0xB0, 2, (uint32_t)(v > 127 ? 254 - v : v)); fa_draw(); }
      b = lcd_bytes - b0; draws = lcd_blits - d0;
      printf("      %u parts, %u bytes: %u %% of the LCD's 1.5 MB/s\n", draws, b, b / 60000u);
      say("the LCD is busy less than half the time", b / 60000u < 50u); }
    midi(0xB0, 121, 0); look(); say("Reset All Controllers: no breath yet, again", !fa_mo_v.on);
    fpress(B_ENV); say("a page button leaves", !fa_mo && fa_page == 4u);
    printf(fails ? "monitor test: %d FAILED\n" : "monitor test passed\n", fails);
    return fails != 0;
}

/* SPDX-License-Identifier: GPL-3.0-only
 * FAVOURITES: SAVE held stars the patch, FX held lets PRESETS go through the stars alone or through all; the taps of both
 * as they were; kept with the settings, written only in silence. And the top row: the star, TRANSPOSE, the larger tabs. */
#define UI_TEST_NO_MAIN 1
#define FELUCCA_FMINI_ONLY 1
#include "ui_test.c"
#include "fmini_rec.c"
#include "fmini_bank.c"
static uint32_t lcd_bytes, lcd_blits;                    /* what fmini_app.c sends itself: the parts */
#define lcd_blit(x, y, w, h, p) (lcd_blits++, lcd_bytes += (w) * (h) * 2u, (lcd_blit)(x, y, w, h, p))
static uint32_t saves;                                  /* writes of the settings */
#define settings_save() (saves++, (settings_save)())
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

static void down(uint32_t l) { fm1_in.buttons |= 1u << panel.btn[l]; host_pressed |= 1u << panel.btn[l]; fframe(); }
static void up(uint32_t l) { fm1_in.buttons &= ~(1u << panel.btn[l]); fframe(); fframe(); }
static void patch(uint32_t k) { apply_preset_to(TSEL, k); TSEL->p[P_E7] = (int16_t)k; fframes(64); }
static void turn1(int32_t d) { fturn(EN_PRESET, d); fframes(64); }
static uint32_t yellow(void)                            /* the star's pixels in the top left corner */
{
    uint32_t x, y, n = 0;
    ui.force = 1; fa_draw();
    for (y = 0; y < 23u; y++) for (x = 8; x < 32u; x++) { uint16_t c = swap16(host_screen[y * 240u + x]); n += (c >> 11) > 26u && ((c >> 5) & 63u) > 40u && (c & 31u) < 12u; }
    return n;
}
int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : 0;
    uint32_t i, k, n, sum; persist_t rec;
    ui_power_on(); panel_init(); fa_init(); fframes(200); patch(6); fframes(3000);
    say("none at first: all 200", !fv_on() && !fv_n());
    /* the taps, as they were */
    fpress(B_LFO); down(B_FX); say("FX down: nothing yet", fa_page == 0u); up(B_FX); say(".. let go: the FX page", fa_page == 6u && !fmg_fx);
    for (i = 1, k = 1; i < 6u; i++) { fpress(B_FX); fframe(); k &= fmg_fx == i % 5u; } say("FX again: round its pop-ups", k);
    down(B_SAVE); say("SAVE down: nothing yet", !fa_sv); up(B_SAVE); say(".. let go: the SAVE dialog", fa_sv == 1u && !fv_n());
    fpress(B_HOME); fframe(); say("HOME leaves it", !fa_sv);
    fpress(B_SAVE); fframe(); fhold(B_SAVE); say("SAVE held in its dialog: no star", !fv_n()); fpress(B_HOME); fframe(); fpress(B_HOME); fframes(2000);
    patch(6); k = fa_page;
    fhold(B_FX); say("FX held, none starred: NO FAVOURITES YET, all 200", !fv_on() && !strcmp(fa_msg, "NO FAVOURITES YET") && fa_page == k); if (dir) { ui.force = 1; fa_draw(); dump(dir, 0); }
    /* stars */
    fhold(B_SAVE); say("SAVE held: ADDED, no dialog", fv_has(6) && fv_n() == 1u && !fa_sv && !strcmp(fa_msg, "ADDED TO FAVOURITES")); if (dir) { ui.force = 1; fa_draw(); dump(dir, 1); }
    fhold(B_SAVE); say("again: REMOVED", !fv_n() && !strcmp(fa_msg, "REMOVED"));
    { static const uint8_t F[5] = {0, 7, 8, 143, 199}; for (i = 0; i < 5u; i++) { patch(F[i]); fhold(B_SAVE); } } say("five starred, 000 and 199 too", fv_n() == 5u);
    patch(143); turn1(1); say("the list still all: PRESETS goes to 144", fa_cur_slot() == 144u); turn1(-1);
    fframes(2000); say("no star on the screen", !yellow());
    fturn(EN_K1, 3); sum = patch_sum(); fhold(B_FX); say("FX held: FAVOURITES, the sound and the page as they were", fv_on() && sum == patch_sum() && !strcmp(fa_msg, "FAVOURITES"));
    fframes(2000); say("the star", yellow() > 40u); if (dir) dump(dir, 2);
    { static const uint8_t F[6] = {199, 0, 7, 8, 143, 199}; for (i = 0, k = 1; i < 6u; i++) { turn1(1); k &= fa_cur_slot() == F[i]; } say("PRESETS up: in number order, round", k); }
    { static const uint8_t F[6] = {143, 8, 7, 0, 199, 143}; for (i = 0, k = 1; i < 6u; i++) { turn1(-1); k &= fa_cur_slot() == F[i]; } say("down: the same back", k); }
    turn1(3); say("three detents at once: three on", fa_cur_slot() == 7u); turn1(-3); say(".. and back", fa_cur_slot() == 143u);
    patch(50); turn1(1); say("from a patch without a star: the next with one", fa_cur_slot() == 143u); patch(50); turn1(-1); say(".. or the one before", fa_cur_slot() == 8u);
    /* the MONITOR */
    fhold(B_EDIT); fhold(B_FX); say("on the MONITOR: all, the MONITOR stays", fa_mo && !fv_on() && !strcmp(fa_msg, "ALL PATCHES"));
    fhold(B_FX); fframes(2000); say(".. favourites again, the star there", fa_mo && fv_on() && yellow() > 40u); if (dir) dump(dir, 3);
    midi(0xB0, 2, 90); fframes(64); fa_draw(); say(".. the parts = the whole picture", same_as_whole());
    turn1(1); say(".. PRESETS: the next favourite", fa_mo && fa_cur_slot() == 143u); glo_transpose = -12; fframes(2000); if (dir) { ui.force = 1; fa_draw(); dump(dir, 4); } glo_transpose = 0; midi(0xB0, 121, 0); fpress(B_EDIT); fframe();
    /* the top row: the star and TRANSPOSE, every page */
    fframes(2000); glo_transpose = -12; say("TRANSPOSE beside the star", yellow() > 40u); if (dir) dump(dir, 5); fhold(B_FX); fframes(2000); say(".. alone: no star", !yellow()); if (dir) dump(dir, 6); glo_transpose = 0;
    if (dir) for (i = 0; i < FA_NPAGE; i++) { fa_page = (uint8_t)i; ui.force = 1; fa_draw(); dump(dir, 10 + (int)i); }
    fa_page = 3; fhold(B_FX);
    /* kept with the settings */
    settings_export(&rec); fv_clear(); k = !fv_n(); settings_import(&rec, sizeof rec); say("kept with the settings", k && fv_n() == 5u && fv_on() && fv_has(0) && fv_has(199));
    { uint8_t keep[32]; memcpy(keep, FV_ROW, 32); memset(FV_ROW, 0, 32); k = !fv_on() && !fv_n(); memset(FV_ROW, 0xFF, 32); k &= !fv_on() && !fv_n(); memcpy(FV_ROW, keep, 32); say("settings from before: none", k); }
    fa_cfg_dirty = 1; fa_cfg_save(); say("GLOBAL's settings leave the stars alone", fv_n() == 5u && fv_on());
    /* written in silence alone */
    fframes(3000); midi(0xB0, 2, 100); midi(0x90, 60, 100); saves = 0; fhold(B_SAVE); n = fv_n(); fframes(3000); say("a note sounds: not written", !saves && fv_dirty);
    midi(0x80, 60, 0); for (i = 0; i < 4000u && fv_dirty; i++) { static int32_t o[2 * CTL]; events_block(CTL); mix_block(o, CTL); fframe(); } say("silence: written once", saves == 1u && !fv_dirty && fv_n() == n);
    fframes(2000); say(".. only once", saves == 1u);
    song.playing = 1; fhold(B_SAVE); fframes(2000); say("the sequence plays: not written", saves == 1u && fv_dirty); song.playing = 0; fframes(1000); say(".. stopped: written", saves == 2u && !fv_dirty);
    /* one left, none left */
    memset(FV_ROW, 0, 25); patch(20); fhold(B_SAVE); FV_ROW[25] = 1; fturn(EN_K1, 2); sum = patch_sum(); turn1(1); turn1(-2); say("the only favourite: PRESETS leaves it and its edits", sum == patch_sum() && fa_cur_slot() == 20u);
    fhold(B_SAVE); say("the last one out: all 200 again", !fv_n() && !fv_on()); turn1(1); say(".. PRESETS: 021", fa_cur_slot() == 21u);
    /* two buttons, and where a button answers at once */
    fa_page = 0; down(B_SAVE); fpress(B_ENV); for (i = 0; i < 60u; i++) fframe(); up(B_SAVE); say("SAVE down, another button: no star", !fv_n());
    fpress(B_HOME); fframe(); fpress(B_HOME); fframe(); fa_ar = 1; fa_tp = 1; down(B_FX); say("TAP TEMPO: FX closes it at once", !fa_tp); up(B_FX); fa_ar = 0;
    /* FACTORY RESET */
    fpress(B_HOME); patch(9); fhold(B_SAVE); fhold(B_FX); k = fv_on(); fa_factory_reset(); say("FACTORY RESET: none, all 200", k && !fv_n() && !fv_on());
    printf(fails ? "favourites test: %d FAILED\n" : "favourites test passed\n", fails);
    return fails != 0;
}

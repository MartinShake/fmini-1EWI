/* SPDX-License-Identifier: GPL-3.0-only
 * NO MIDI IN on the panel: LFO held shuts MIDI IN and opens it, its tap as it was; the message, the tag on every page, the
 * MONITOR's line, the two mixers; the LFO light flashes, after a minute untouched too. */
#define UI_TEST_NO_MAIN 1
#define FELUCCA_FMINI_ONLY 1
#include "ui_test.c"
#include "fmini_rec.c"
#include "fmini_bank.c"
static uint32_t lcd_bytes, lcd_blits;                    /* what fmini_app.c sends itself: the parts */
#define lcd_blit(x, y, w, h, p) (lcd_blits++, lcd_bytes += (w) * (h) * 2u, (lcd_blit)(x, y, w, h, p))
#include "fmini_app.c"
#include <stdio.h>
#include <stdlib.h>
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
static int light(void)                                   /* the LFO light over two seconds: 0 off, 1 on, 2 flashes */
{
    uint32_t i, on = 0, ch = 0, l = 2; uint8_t q = led_pos[panel.btn[B_LFO]];
    for (i = 0; i < 125u; i++) { uint32_t b; fframe(); fa_leds(); b = fm1_led[q >> 3] >> (q & 7u) & 1u; on += b; ch += l != 2u && b != l; l = b; }
    return ch ? (ch >= 6u && ch <= 9u ? 2 : 9) : on ? 1 : 0;
}
static uint32_t red(int32_t x0, int32_t y0, int32_t x1, int32_t y1)
{
    uint32_t n = 0; int32_t x, y; uint16_t r = swap16(FA_RED);
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) n += host_screen[y * 240 + x] == r;
    return n;
}
static uint32_t specks(int32_t x0, int32_t y0, int32_t x1, int32_t y1)   /* pixels of a tile off the line from red to cream */
{
    uint32_t n = 0; int32_t x, y, k; const uint16_t a = FA_RED, b = FA_CR; int32_t A[3] = {a >> 11, a >> 5 & 63, a & 31}, D[3] = {(b >> 11) - A[0], (b >> 5 & 63) - A[1], (b & 31) - A[2]};
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) {
        uint16_t c = swap16(host_screen[y * 240 + x]); int32_t g = (c >> 5 & 63) - A[1], C[3] = {c >> 11, 0, c & 31}, off = 0;
        for (k = 0; k < 3; k += 2) off |= abs(C[k] - A[k] - D[k] * g / D[1]) > 2;
        n += off;
    }
    return n;
}
static void draw(void) { fframes(1700); fa_draw(); }      /* the message gone; drawn only if something changed */
int main(int argc, char **argv)
{
    const char *dir = argc > 1 ? argv[1] : 0;
    uint32_t i, k, bad = 0;
    ui_power_on(); panel_init(); fa_init(); fframes(200); fa_leds();
    for (i = 0; i < 41u; i++) led_pos[i] = (uint8_t)(i / 4u << 3 | (i % 4u + 1u));   /* (the host has no key map) */
    say("power-on: MIDI IN is open", !nm_on);
    fpress(B_HOME); fpress(B_LFO); say("a tap on LFO: its page", !nm_on && fa_page == 0u); fpress(B_HOME); draw();
    say("no tag, the LFO light off", !red(74, 22, 166, 36) && !light());
    fm1_in.buttons |= 1u << panel.btn[B_LFO]; host_pressed |= 1u << panel.btn[B_LFO]; fframes(400); say("LFO down 0.4 s: not yet", !nm_on);
    fframes(200); say("0.6 s: NO MIDI IN, the page stays", nm_on && fa_page == FA_HOME_PAGE && fa_nm_msg()); fa_draw(); if (dir) dump(dir, 0);
    say(".. the message in its red frame", red(18, 68, 222, 70) == 408u);
    fframes(800); fm1_in.buttons &= ~(1u << panel.btn[B_LFO]); fframe(); fframe(); say("let go: nothing more", nm_on && fa_page == FA_HOME_PAGE);
    draw(); say(".. the message goes", !red(18, 68, 222, 70)); if (dir) dump(dir, 1);
    for (i = 0; i < FA_NPAGE; i++) { fa_page = i; draw(); k = red(74, 22, 166, 36); bad += k < 600u || specks(74, 22, 166, 36); if (light() != 2) bad += 100u; }
    printf("      %u\n", bad); say("the tag and the flashing light on all seven pages", !bad);
    fa_page = 0; scrn.idle = fm1_ms - 59000u; fframes(3000); say("the light after a minute untouched", light() == 2 && !fm1_led_idle_on());
    fa_page = FA_HOME_PAGE; fhold(B_EDIT); draw(); say("the MONITOR's line", fa_mo && red(34, 221, 206, 236) > 800u && !specks(34, 221, 206, 237)); say(".. as a whole draw", same_as_whole()); if (dir) dump(dir, 2);
    fhold(B_LFO); fa_draw(); say("LFO held over the MONITOR: open", !nm_on && fa_mo && fa_nm_msg()); if (dir) dump(dir, 3); draw(); say(".. its line is back", !red(34, 221, 206, 236)); say(".. as a whole draw", same_as_whole());
    fhold(B_LFO); fpress(B_EDIT);
    for (i = 0; i < 4u; i++) { glo_transpose = i & 1u ? -12 : 0; fa_ar = i < 2u ? 2 : 0; fa_sc = i < 2u ? 0 : 2; ui.force = 1; draw(); say(i < 2u ? "the DRONE MIXER's tag" : "the SEQ MIXER's tag", nm_on && red(85, 3, 236, 23) > 900u && !(i & 1u ? specks(92, 3, 172, 23) : specks(154, 3, 234, 23))); if (dir) dump(dir, 10 + (int)i); }
    glo_transpose = 0; fa_ar = 2; fa_sc = 0; fhold(B_LFO); fa_draw(); say("LFO held over a mixer: open, the message over it", !nm_on && fa_ar == 2u && fa_nm_msg() && host_screen[68 * 240 + 100] == swap16(FA_OR) && host_screen[212 * 240 + 10] != 0 && red(85, 3, 236, 23) == 0u); if (dir) dump(dir, 14);
    { uint32_t x, y, n = 0; memcpy(was, host_screen, sizeof was); fa_msg_until = 0; ui.force = 1; fa_draw(); for (y = 0; y < 240u; y++) for (x = 0; x < 240u; x++) n += (y < 68u || y >= 154u) && was[y * 240u + x] != host_screen[y * 240u + x]; say(".. the mixer stays behind it", !n); }
    fa_ar = 0; draw(); say("the tag is gone, the light off", !red(74, 22, 166, 36) && !light());
    fpress(B_HOME); fm1_in.buttons |= 1u << panel.btn[B_LFO]; host_pressed |= 1u << panel.btn[B_LFO]; fframes(200); fpress(B_ENV); fframes(800); fm1_in.buttons &= ~(1u << panel.btn[B_LFO]); fframes(50);
    say("another button meanwhile: that one, MIDI IN stays open", !nm_on && fa_page >= 4u && fa_page <= 5u);
    fhold(B_SAVE); fframes(50); say("SAVE held, FX held: as before", !nm_on && !fa_sv); fhold(B_FX); say(".. ", !nm_on);
    printf(fails ? "no midi in, the panel: %d FAILED\n" : "no midi in, the panel: passed\n", fails);
    return fails != 0;
}

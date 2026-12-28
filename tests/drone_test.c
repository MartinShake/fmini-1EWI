/* SPDX-License-Identifier: GPL-3.0-only
 * The drone under a breath-controlled melody, as heard: keys latched by HOLD, a wind controller (MIDI, CC2, bend) over them. */
#define BREATH_TEST_NO_MAIN 1
#include "breath_test.c"
static void drone(uint32_t n) { input_on(&trk[0], n, 100); events_block(CTL); input_off(&trk[0], n); events_block(CTL); }
/* the strength of one frequency, in 0.1 s windows (the VCOs drift a few cents, at random: no two runs are the same samples) */
static double tone(const double *y, double hz, uint32_t a, uint32_t b)
{
    double e = 0; uint32_t w = SEC(.1), i, n = 0;
    for (; a + w <= b; a += w, n++) {
        double c = 0, s = 0;
        for (i = 0; i < w; i++) {
            double h = .5 - .5 * cos(2 * M_PI * i / w);
            c += y[a + i] * h * cos(2 * M_PI * hz * i / FS); s += y[a + i] * h * sin(2 * M_PI * hz * i / FS);
        }
        e += c * c + s * s;
    }
    return sqrt(e / n) * 4 / w;
}
#define S1 ((uint32_t)FS / CTL * CTL)                   /* about a second, whole blocks */
#define HZ(n) (440 * pow(2, ((n) - 69) / 12.0))
static int steady(double lev, double p0)                /* Z's second and third second: the drone as it was, within 0.3 dB and 10 cents */
{
    double l = rms(Z, S1, 3 * S1), p = pitch(Z, S1, 3 * S1);
    printf("        drone %.0f, %.2f Hz (alone %.0f, %.2f Hz)\n", l, p, lev, p0);
    return fabs(20 * log10(l / lev)) < .3 && fabs(1200 * log2(p / p0)) < 10;
}
static int steady_(double lev) { return fabs(20 * log10(rms(Z, S1, 2 * S1) / lev)) < .3; }
int main(void)
{
    uint32_t m;
    dr_mix[1] = 100;                                    /* (the levels as they are, then the mixer) */
    for (m = 0; m < 2; m++) {
        double lev, lo, hi, p0;
        printf("%s\n", m ? "MONO" : "POLY");
#define START() do { plain(90, 20, 1); midi(0xE0, 0, 0x40); run_(0, S1);   /* (the wheel back: it outlives a reset) */ trk[0].p[P_VOICE] = (int16_t)(m ? V_MONO : V_POLY); trk[0].p[P_AHOLD] = 1; events_block(CTL); } while (0)
        START(); drone(48); run_(Y, 3 * S1); lev = rms(Y, S1, 3 * S1); p0 = pitch(Y, S1, 3 * S1);
        check("the drone sounds after the key is let go", lev > 50);
        START(); drone(48); midi(0xB0, 2, 100); run_(Z, S1); midi(0xB0, 2, 0); run_(Z + S1, 2 * S1);
        check("breath blown, then none: the drone goes on as it was", steady(lev, p0));
        START(); drone(48); midi(0xB0, 2, 1); midi(0xB0, 2, 0); midi(0x90, 60, 100); run_(Z, 3 * S1);
        check("a melody note without breath adds nothing, the drone goes on", steady(lev, p0));
        START(); drone(48); midi(0xB0, 2, 1); midi(0xB0, 2, 40); midi(0x90, 66, 100); run_(Z, 2 * S1);
        lo = tone(Z, HZ(66), S1 / 2, 2 * S1);
        START(); drone(48); midi(0xB0, 2, 1); midi(0xB0, 2, 127); midi(0x90, 66, 100); run_(Z, 2 * S1);
        hi = tone(Z, HZ(66), S1 / 2, 2 * S1);
        printf("        melody over the drone: CC2 40 %.0f, 127 %.0f; the drone %.0f\n", lo, hi, lev);
        check("the melody over it follows the breath", hi > 2 * lo && lo > 50);
        START(); drone(48); midi(0xB0, 2, 1); midi(0xB0, 2, 0); midi(0xE0, 0, 0x60); run_(Z, 3 * S1);
        check("pitch bend leaves the drone where it is", steady(lev, p0));
        START(); midi(0x90, 60, 100); run_(Z, S1); lo = pitch(Z, S1 / 2, S1);
        midi(0xE0, 0, 0x7F); run_(Z, S1); hi = pitch(Z, S1 / 2, S1);
        check("  and still bends the melody", hi > lo * 1.05);
        {   static const uint8_t L[4] = {100, 50, 25, 0};
            uint32_t k, i; double g[4], j = 0, q = 0;
            for (k = 0; k < 4; k++) { dr_mix[1] = L[k]; START(); drone(48); run_(Z, 2 * S1); g[k] = rms(Z, S1, 2 * S1); }
            printf("        DRONE 100 %.0f, 50 %.0f, 25 %.0f, 0 %.0f\n", g[0], g[1], g[2], g[3]);
            check("DRONE's level: 50 % is -12 dB, 25 % -24 dB, 0 silent", fabs(20 * log10(g[1] / g[0]) + 12) < .5 && fabs(20 * log10(g[2] / g[0]) + 24) < .5 && g[3] < 1);
            dr_mix[1] = 0;
            for (k = 0; k < 2; k++) { dr_mix[0] = L[k]; START(); drone(48); midi(0x90, 66, 100); run_(Z, 2 * S1); g[k] = tone(Z, HZ(66), S1, 2 * S1); }
            check("  leaves the lead, and LEAD's level is the lead's", g[0] > 5000 && fabs(20 * log10(g[1] / g[0]) + 12) < .7);
            dr_mix[1] = 100; START(); drone(48); run_(Z, 2 * S1);
            check("  LEAD at 50 % leaves the drone", steady_(lev));
            START(); trk[0].p[P_AHOLD] = 0; midi(0x90, 66, 100); run_(Z, 2 * S1);
            check("  HOLD off: LEAD's level does nothing", fabs(20 * log10(tone(Z, HZ(66), S1, 2 * S1) / g[0])) < .3);
            dr_mix[0] = 100; START(); drone(48); run_(Z, S1);
            for (i = S1 / 2; i < S1; i++) j = fmax(j, fabs(Z[i] - Z[i-1]));
            for (k = 0; k < 40; k++) { dr_mix[1] = k & 1 ? 100 : 20; run_(Z + k * 1024, 1024); }
            for (i = 1; i < 40 * 1024; i++) q = fmax(q, fabs(Z[i] - Z[i-1]));
            check("  turning it makes no click", q < 1.2 * j);
            dr_mix[0] = dr_mix[1] = 100;
        }
        START(); drone(48); trk[0].p[P_AHOLD] = 0; run_(Z, S1);
        check("HOLD off: silence", rms(Z, S1 / 2, S1) < 1);
        {   /* MOTION and SPEED: the drone's cutoff only */
            double b0 = 9, b1 = 0, c, j = 0, q = 0; uint32_t i, k, d;
            static const uint8_t SP[2] = {15, 100};
#define MSTART() do { START(); trk[0].p[P_E0] = 40; dr_dep[0] = 0; dr_ph[0] = 0; } while (0)
            MSTART(); drone(48); run_(Y, 12 * S1);
            for (k = 1; k < 12; k++) { c = bright(Y, k * S1, (k + 1) * S1); b0 = fmin(b0, c); b1 = fmax(b1, c); }
            check("MOTION OFF: the drone's tone stands still", b1 / b0 < 1.1);
            dr_mot[0] = 75; dr_mot[1] = 15;
            MSTART(); drone(48); run_(Z, 12 * S1);
            for (b0 = 9, b1 = 0, k = 1; k < 12; k++) { c = bright(Z, k * S1, (k + 1) * S1); b0 = fmin(b0, c); b1 = fmax(b1, c); }
            printf("        MOTION 75: the tone moves %.2f to %.2f\n", b0, b1);
            check("MOTION: it opens and closes", b1 / b0 > 1.5);
            for (d = 0; d < 2; d++) {                    /* a turn's length, from the phase */
                uint32_t p0 = dr_ph[0]; double hz;
                dr_mot[1] = SP[d]; run_(0, CTL); p0 = dr_ph[0]; run_(0, CTL); hz = (dr_ph[0] - p0) / 4294967296. * FS / CTL;
                printf("        SPEED %d: %.2f s a turn\n", SP[d], 1 / hz);
                check("SPEED: as marked", d ? fabs(hz - 3) < .01 : fabs(1 / hz - 10.8) < .2);
            }
            dr_mot[0] = 0; MSTART(); midi(0x90, 66, 100); run_(Y, 3 * S1);
            dr_mot[0] = 100; MSTART(); midi(0x90, 66, 100); run_(Z, 3 * S1);
            check("MOTION leaves the melody alone", fabs(bright(Y, S1, 3 * S1) / bright(Z, S1, 3 * S1) - 1) < .05 && fabs(20 * log10(rms(Y, S1, 3 * S1) / rms(Z, S1, 3 * S1))) < .3);
            /* thrown about, against the same sweep left alone at each depth: an open filter has steeper edges than a closed one */
            dr_mot[1] = 100;
            for (k = 0; k < 2; k++) {
                double *w = k ? Z : Y;
                dr_mot[0] = 100; MSTART(); drone(48); run_(w, S1);
                for (d = 0; d < 120; d++) { dr_mot[0] = k && !(d & 1) ? 0 : 100; run_(w + d * 1024, 1024); }
            }
            for (i = 1; i < 120 * 1024; i++) { j = fmax(j, fabs(Y[i] - Y[i-1])); q = fmax(q, fabs(Z[i] - Z[i-1])); }
            printf("        steepest: the sweep alone %.0f, MOTION thrown about %.0f\n", j, q);
            check("turning MOTION makes no click", q < 1.1 * j);
            dr_mot[0] = 100; dr_mot[1] = 100;
            for (q = 0, k = 0; k < 3; k++) { MSTART(); trk[0].p[P_E0] = k ? k == 1 ? 127 : 0 : 64; trk[0].p[P_E1] = 127; drone(36); drone(84); run_(Z, 3 * S1); for (i = 0; i < 3 * S1; i++) q = fmax(q, fabs(Z[i])); }
            printf("        loudest at the filter's ends, EMPHASIS full: %.0f\n", q);
            check("the filter's ends at full MOTION, EMPHASIS full: nothing blows up", q < 100000);
            dr_mot[0] = 0; dr_mot[1] = DR_SPEED0;
        }
    }
    printf("%s\n", bad ? "DRONE TEST FAILED" : "drone tests passed");
    return bad != 0;
}

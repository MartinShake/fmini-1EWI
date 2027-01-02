/* SPDX-License-Identifier: GPL-3.0-only
 * Breath control (src/breath.h): CC2 through the real MIDI queue, note and voice code and the FMINI engine.
 *   build/host/breath_test [DEMO_DIR] */
#define FELUCCA_FMINI_ONLY 1
#define main hostsim_main
#include "hostsim.c"
#undef main
static void fa_seq_note(track_t *t, uint32_t note) { (void)t; (void)note; }   /* (the SEQ pop-up's step recording: no UI here) */
static int bad;
static void check(const char *w, int ok) { printf("breath: %-92s %s\n", w, ok ? "ok" : "FAIL"); bad += !ok; }
#define SEC(x) ((uint32_t)((x) * FS))
static double Y[FS * 14], Z[FS * 14];
static uint32_t blk;

static void fresh(uint32_t preset)
{
    uint32_t i;
    memset(trk, 0, sizeof trk);
    memset(eng_mem, 0, sizeof eng_mem);
    memset(fmini_eff, 0, sizeof fmini_eff);
    memset(fmini_sm, 0, sizeof fmini_sm);
    memset(fmini_pk, 0, sizeof fmini_pk);
    memset(glide_blk, 0, sizeof glide_blk);
    for (i = 0; i < NTRK; i++)
        fmini_nst[i] = 0x2F6E2B1 + (int32_t)i;
    fmini_sm_ok = 0;
    vage = 0;
    host_tracks_init();
    host_preset(&trk[0], ENGI_FMINI, preset);
    memset(midi_ch, 0, sizeof midi_ch); memset(midi_notes, 0, sizeof midi_notes);
    memset(midi_owners, 0, sizeof midi_owners); memset(midi_bend_q8, 0, sizeof midi_bend_q8);
    memset(midi_bend_target, 0, sizeof midi_bend_target);
    mi_r = mi_w = 0; midi_in_overflow = 0;
    fm1_in.notes = kb_prev = 0; song.sel = 0;
    fm_midi_ch = 0; fm_midi_src = 3;
    memset((void *)fm_cc_pend, 0, sizeof fm_cc_pend);
    br_reset();
    fm_breath_curve = 0;
    br_src = 0;
    memset(br_off, 0, sizeof br_off); memset(br_notes, 0, sizeof br_notes);
    memset(br_voice, 0, sizeof br_voice); memset(br_last, 0, sizeof br_last);
    events_block(CTL);
}
static void midi(uint32_t st, uint32_t d1, uint32_t d2) { midi_enqueue(st >> 4 | st << 8 | d1 << 16 | d2 << 24, 1); }
static void run_(double *y, uint32_t n)
{
    static int32_t b[CTL];
    uint32_t i, k;
    for (i = 0; i < n; i += CTL, blk++) {
        events_block(CTL);
        track_render(&trk[0], b, CTL);
        for (k = 0; k < CTL && i + k < n; k++)
            if (y) y[i + k] = b[k];
    }
}
static double rms(const double *y, uint32_t a, uint32_t b)
{
    double m = 0, e = 0; uint32_t i;
    for (i = a; i < b; i++) m += y[i];
    m /= b - a;
    for (i = a; i < b; i++) e += (y[i] - m) * (y[i] - m);
    return sqrt(e / (b - a));
}
static double bright(const double *y, uint32_t a, uint32_t b)     /* the slope's share: rises with the treble */
{
    double e = 0, d = 0; uint32_t i;
    for (i = a + 1; i < b; i++) { d += (y[i] - y[i-1]) * (y[i] - y[i-1]); e += y[i] * y[i]; }
    return e > 0 ? sqrt(d / e) : 0;
}
static double pitch(const double *y, uint32_t a, uint32_t b)
{
    double f = 0, l = 0, m = 0; uint32_t i, n = 0;
    for (i = a; i < b; i++) m += y[i];
    m /= b - a;
    for (i = a + 1; i < b; i++) if (y[i-1] < m && y[i] >= m) {
        double p = i - 1 + (m - y[i-1]) / (y[i] - y[i-1]); if (!n++) f = p; l = p; }
    return n > 2 ? (double)FS * (n - 1) / (l - f) : 0;
}
/* a plain held sound: SAW, sustain full, no contour, LFO, glide or ARP; cut / emph as given */
static void plain(int cut, int emph, uint32_t osc)
{
    static uint8_t g[FG_SIZE];
    uint32_t i;
    fresh(0);
    memset(g, 0, sizeof g);
    g[FG_R1] = g[FG_R2] = g[FG_R3] = 3; g[FG_W1] = 2; g[FG_L1] = 90;
    g[FG_SW1] = (uint8_t)(osc ? FS_O1 : 0); g[FG_TUNE] = g[FG_F2] = g[FG_F3] = 64;
    fmini_set_patch(0, g); fmini_slot[0] = FMINI_OWN;
    for (i = 0; i < 8u; i++) trk[0].p[P_E0 + i] = 0;
    trk[0].p[P_E0] = (int16_t)cut; trk[0].p[P_E1] = (int16_t)emph; trk[0].p[P_E4] = 64;
    trk[0].p[P_E5] = 127; trk[0].p[P_E7] = FMINI_OWN;
    trk[0].p[P_ATK] = trk[0].p[P_DEC] = trk[0].p[P_REL] = trk[0].p[P_GLIDE] = trk[0].p[P_AMODE] = 0;
    trk[0].p[P_SUS] = 127; trk[0].p[P_VOICE] = V_POLY;
    trk[0].p[P_LD_PIT] = trk[0].p[P_LD_AMP] = trk[0].p[P_LD_FLT] = trk[0].p[P_ED_FLT] = trk[0].p[P_ED_PIT] = 0;
    events_block(CTL);
}
static double level_at(uint32_t cc, double *br)
{
    plain(90, 20, 1);
    midi(0xB0, 2, 1); midi(0xB0, 2, cc); midi(0x90, 48, 100);
    run_(Y, SEC(0.5));
    if (br) *br = bright(Y, SEC(0.2), SEC(0.5));
    return rms(Y, SEC(0.2), SEC(0.5));
}

#ifndef BREATH_TEST_NO_MAIN                            /* (drone_test.c uses the helpers above) */
/* the MIDI IN jack's safety net (midi_control.c jk_net): a lost note-off is let go after 0.5 s without breath, nothing else is */
static void in_(uint32_t src, uint32_t st, uint32_t d1, uint32_t d2) { midi_enqueue(st >> 4 | st << 8 | d1 << 16 | d2 << 24, src); }
static int down(uint32_t n) { return midi_notes[0][n] != 0; }
static void start(void) { fresh(0); memset(jk_down, 0, sizeof jk_down); jk_still = 0; }
static void jack_net(void)
{
    uint32_t i;
    start(); in_(2, 0xB0, 2, 90); in_(2, 0x90, 60, 100); run_(0, SEC(1)); check("a blown note stays", down(60));
    in_(2, 0xB0, 2, 0); run_(0, SEC(.4)); check("its note-off lost: still down at 0.4 s", down(60));
    run_(0, SEC(.2)); check(".. let go by 0.6 s", !down(60) && !midi_owners[0]);
    in_(2, 0xB0, 2, 100); run_(Y, SEC(3)); check(".. and breath alone brings nothing back", rms(Y, SEC(2), SEC(3)) < 20);
    in_(2, 0x90, 62, 100); run_(Y, SEC(1)); check("the next note plays", down(62) && rms(Y, SEC(.5), SEC(1)) > 100);
    in_(2, 0x80, 62, 0); in_(2, 0xB0, 2, 0); run_(0, SEC(1)); check("an ordinary end: nothing left", !midi_owners[0]);
    start(); in_(2, 0xB0, 2, 90); in_(2, 0x90, 60, 100); in_(2, 0xB0, 2, 0); run_(0, SEC(.3)); in_(2, 0xB0, 2, 80); run_(0, SEC(2)); check("breath back after 0.3 s: the note stays", down(60));
    for (i = 0; i < 20; i++) { in_(2, 0xB0, 2, 0); run_(0, SEC(.2)); in_(2, 0xB0, 2, 50); run_(0, SEC(.05)); } check("tongued 20 times: it stays", down(60));
    start(); in_(2, 0xB0, 2, 90); in_(2, 0xB0, 2, 0); run_(0, SEC(.45)); in_(2, 0x90, 60, 100); run_(0, SEC(.3)); check("a note just before its breath has its own 0.5 s", down(60));
    start(); in_(2, 0x90, 60, 100); in_(2, 0x90, 64, 100); run_(0, SEC(3)); check("a keyboard alone (no breath ever): notes stay", down(60) && down(64));
    start(); in_(2, 0xB0, 2, 90); in_(2, 0xB0, 2, 0); in_(1, 0x90, 60, 100); run_(0, SEC(3)); check("USB's notes are left alone", down(60));
    start(); in_(2, 0xB0, 2, 90); fm1_in.notes = 1u << 5; run_(0, SEC(.2)); in_(2, 0x90, 60, 100); in_(2, 0xB0, 2, 0); run_(Y, SEC(1));
    check("a panel key held sounds on, the jack's note goes", !down(60) && (kb_prev & 1u << 5) && rms(Y, SEC(.8), SEC(1)) > 100); fm1_in.notes = 0; run_(0, SEC(.1));
    start(); in_(2, 0xB0, 2, 90); for (i = 0; i < 128; i += 9) in_(2, 0x90, i, 100); run_(0, SEC(.2)); in_(2, 0xB0, 2, 0); run_(0, SEC(1)); check("many lost at once: all go", !midi_owners[0]);
    start(); in_(2, 0xB0, 2, 90); in_(2, 0xB0, 64, 127); in_(2, 0x90, 60, 100); run_(0, SEC(.2)); in_(2, 0xB0, 2, 0); run_(0, SEC(1)); in_(2, 0xB0, 64, 0); run_(0, SEC(.1)); check("with the pedal down: goes when it comes up", !down(60));
}
int main(int argc, char **argv)
{
    uint32_t i, k, same = 1, silent = 1, params = 1, heard = 0;
    double r[6], b[6], base, bbase;
    static const uint32_t C[6] = {0, 16, 32, 64, 96, 127};
    /* every factory patch: 127 = the patch bit for bit; 0 = silence; the stored sound is untouched */
    for (i = 0; i < FMINI_NFACTORY; i++) {
        int16_t p0[P_COUNT];
        fresh(i); midi(0x90, 48, 100); run_(Y, SEC(0.12));
        fresh(i); memcpy(p0, trk[0].p, sizeof p0);
        midi(0xB0, 2, 127); midi(0x90, 48, 100); run_(Z, SEC(0.12));
        for (k = 0; k < SEC(0.12); k++) same &= Y[k] == Z[k];
        heard += rms(Y, 0, SEC(0.12)) > 50;
        fresh(i); midi(0xB0, 2, 1); midi(0xB0, 2, 0); run_(0, SEC(0.1)); midi(0x90, 48, 100); run_(Z, SEC(0.12));
        for (k = 0; k < SEC(0.12); k++) silent &= Z[k] == 0;
        params &= !memcmp(p0, trk[0].p, sizeof p0);
    }
    check("full breath = the patch bit for bit, all 200 factory patches (and they do sound)", same && heard == FMINI_NFACTORY);
    check("no breath = silence, all 200 factory patches", silent);
    check("breath never changes a stored knob value", params);

    plain(90, 20, 1); midi(0xB0, 2, 0); midi(0x90, 48, 100); run_(Y, SEC(0.5));
    base = rms(Y, SEC(0.2), SEC(0.5)); bbase = bright(Y, SEC(0.2), SEC(0.5));
    check("asleep until the first CC2 above 0 (a lone CC2 = 0 mutes nothing)", !br_on && base > 100);
    for (i = 0; i < 6; i++) {
        r[i] = level_at(C[i], &b[i]);
        printf("   CC2 %3u: level %6.1f dB, brightness %.0f %%\n", C[i], r[i] > 0 ? 20 * log10(r[i] / base) : -999.0, 100 * b[i] / bbase);
    }
    check("the harder the breath, the louder", r[0] == 0 && r[1] < r[2] && r[2] < r[3] && r[3] < r[4] && r[4] < r[5]);
    check("the harder the breath, the brighter", b[1] < b[2] && b[2] < b[3] && b[3] < b[4] && b[4] < b[5]);

    {   /* the cutoff alone: the filter singing with the mixer silent */
        double f[3]; static const uint32_t v[3] = {127, 64, 1};
        for (i = 0; i < 3; i++) {
            plain(80, 127, 0); midi(0xB0, 2, v[i]); midi(0x90, 48, 100); run_(Y, SEC(2)); f[i] = pitch(Y, SEC(1.2), SEC(2));
        }
        printf("   filter pitch: CC2 127 %.0f Hz, 64 %.0f Hz (%.2f oct), 1 %.0f Hz (%.2f oct)\n", f[0], f[1], log2(f[1]/f[0]), f[2], log2(f[2]/f[0]));
        check("cutoff: about 2 octaves down at half breath, 4 at the least", fabs(log2(f[1]/f[0]) + 1.984) < 0.08 && fabs(log2(f[2]/f[0]) + 3.97) < 0.12);
    }
    {   /* the preset's BREATH CURVE */
        int32_t c, d, ok = 1, up = 1, lin = 1; double q[3], w[3]; static const int V[3] = {-10, 0, 10};
        for (c = -10; c <= 10; c++) {
            ok &= br_curve(0, c) == 0 && br_curve(BR_FULL, c) == BR_FULL;
            for (d = 1; d <= BR_FULL; d++) up &= br_curve(d, c) >= br_curve(d - 1, c);
            for (d = 1; d < 127; d++) if (c < 10) up &= br_curve(d * BR_FULL / 127, c) >= br_curve(d * BR_FULL / 127, c + 1);
        }
        for (d = 0; d <= BR_FULL; d++) lin &= br_curve(d, 0) == d;
        check("curve: silence and full breath stay put at every setting", ok);
        check("curve: more breath is never less sound, a higher setting never needs more breath", up);
        check("curve 0 = the response as it was, exactly", lin);
        for (i = 0; i < 3; i++) {
            plain(90, 20, 1); fm_breath_curve = (int8_t)V[i];
            midi(0xB0, 2, 1); midi(0xB0, 2, 64); midi(0x90, 48, 100); run_(Y, SEC(0.5));
            q[i] = rms(Y, SEC(0.2), SEC(0.5)); w[i] = bright(Y, SEC(0.2), SEC(0.5));
            printf("   curve %+3d: half breath %6.1f dB, brightness %.0f %%\n", V[i], 20 * log10(q[i] / base), 100 * w[i] / bbase);
            midi(0xB0, 2, 127); run_(0, SEC(0.2)); run_(Y, SEC(0.3));
            check("   .. and full breath is the patch's own level", fabs(rms(Y, 0, SEC(0.3)) / base - 1) < 0.01);
            midi(0xB0, 2, 0); run_(0, SEC(0.2)); run_(Y, SEC(0.1));
            check("   .. and no breath is silent", rms(Y, 0, SEC(0.1)) == 0);
        }
        check("curve: half breath is louder and brighter from -10 to 0 to +10", q[0] < q[1] && q[1] < q[2] && w[0] < w[1] && w[1] < w[2]);
    }
    {   /* smooth: a full jump and a 7-bit ramp */
        double mx0 = 0, mx = 0, first = 0;
        plain(90, 20, 1); midi(0xB0, 2, 127); midi(0x90, 48, 100); run_(Y, SEC(0.5));
        for (i = SEC(0.2); i < SEC(0.5); i++) mx0 = fmax(mx0, fabs(Y[i] - Y[i-1]));
        for (k = 0; k < 40; k++) { midi(0xB0, 2, k & 1 ? 127 : 0); run_(Y, SEC(0.03));
            for (i = 1; i < SEC(0.03); i++) mx = fmax(mx, fabs(Y[i] - Y[i-1])); }
        check("no click: jumps of the breath never step more than the sound itself", mx <= mx0 * 1.1);
        mx = 0; midi(0xB0, 2, 64); run_(0, SEC(0.1));
        for (k = 0; k < 40; k++) { fm_breath_curve = k & 1 ? 10 : -10; run_(Y, SEC(0.03));
            for (i = 1; i < SEC(0.03); i++) mx = fmax(mx, fabs(Y[i] - Y[i-1])); }
        fm_breath_curve = 0;
        check("no click when the curve changes under a held note", mx <= mx0 * 1.1);
        midi(0xB0, 2, 0); run_(Y, SEC(0.12)); first = rms(Y, SEC(0.1), SEC(0.12));
        check("the breath stops: silent within 0.1 s, the note still held", first == 0 && trk[0].v[0].gate);
        plain(90, 20, 1); midi(0xB0, 2, 3); midi(0x90, 48, 100); run_(Y, SEC(0.05));
        base = 0; for (i = 0; i < SEC(0.05); i++) base = fmax(base, fabs(Y[i]));
        level_at(3, 0); mx = 0; for (i = SEC(0.2); i < SEC(0.5); i++) mx = fmax(mx, fabs(Y[i]));
        check("the very first soft breath after power-on has no loud blip", base <= mx * 1.5);
    }
    {   /* who follows the breath */
        double lk, lm;
        plain(90, 20, 1); midi(0xB0, 2, 1); midi(0xB0, 2, 0); run_(0, SEC(0.1));
        fm1_in.notes = 1u << 5; run_(Y, SEC(0.3)); lk = rms(Y, SEC(0.1), SEC(0.3));
        check("the FM-1's own keys sound with no breath", lk > 100);
        fm1_in.notes = 0; run_(0, SEC(0.3));
        midi(0x90, 48, 100); run_(Y, SEC(0.3)); lm = rms(Y, SEC(0.1), SEC(0.3));
        check("a MIDI note just after stays silent", lm == 0);
        for (k = V_POLY + 1; k <= V_UNISON; k++) {       /* a panel key over a held MIDI note and back */
            double a1, a2, a3;
            plain(90, 20, 1); trk[0].p[P_VOICE] = (int16_t)k; glo_note_prio = 0;
            midi(0xB0, 2, 1); midi(0xB0, 2, 0); midi(0x90, 48, 100); run_(0, SEC(0.2)); run_(Y, SEC(0.1)); a1 = rms(Y, 0, SEC(0.1));
            fm1_in.notes = 1u << 5; run_(0, SEC(0.2)); run_(Y, SEC(0.1)); a2 = rms(Y, 0, SEC(0.1));
            fm1_in.notes = 0; run_(0, SEC(0.2)); run_(Y, SEC(0.1)); a3 = rms(Y, 0, SEC(0.1));
            check(k == V_MONO ? "MONO: MIDI note, panel key over it, back: silent, full, silent" : k == V_UNISON ?
                  "UNISON: the same" : "LEGATO: the same", a1 == 0 && a2 > 100 && a3 == 0);
        }
        plain(90, 20, 1); trk[0].p[P_AMODE] = 1; trk[0].p[P_ARATE] = 6; trk[0].p[P_AGATE] = 100; trk[0].p[P_APROB] = 127;
        midi(0xB0, 2, 1); midi(0xB0, 2, 0); midi(0x90, 48, 100); run_(0, SEC(0.2)); run_(Y, SEC(1)); lm = rms(Y, 0, SEC(1));
        midi(0xB0, 2, 127); run_(0, SEC(0.2)); run_(Y, SEC(1));
        check("the ARP playing a MIDI note follows the breath", lm == 0 && rms(Y, 0, SEC(1)) > 100);
        midi(0x80, 48, 0); midi(0xB0, 2, 0); run_(0, SEC(0.4)); fm1_in.notes = 1u << 5; run_(Y, SEC(1));
        check("the ARP playing a panel key sounds without breath", rms(Y, 0, SEC(1)) > 100);
        fm1_in.notes = 0;
    }
    {   /* the sequencer: at full breath */
        static const uint8_t n1[1] = {48};
        plain(90, 20, 1); midi(0xB0, 2, 1); midi(0xB0, 2, 0); run_(0, SEC(0.1));
        trk[0].p[P_SLEN] = 16; for (i = 0; i < 16; i += 2) put_step(&trk[0], i, 1, n1, ST_NOTE, 0);
        seq_start(); run_(Y, SEC(1)); seq_stop();
        check("the SEQ sounds without breath", rms(Y, 0, SEC(1)) > 100);
    }
    {   /* the MIDI settings and the CC map */
        plain(90, 20, 1); fm_midi_ch = 3; midi(0xB0, 2, 50); run_(0, 64);
        check("breath on a channel the MIDI settings leave out is ignored", !br_on);
        midi(0xB2, 2, 50); run_(0, 64);
        check("breath on the chosen channel is heard", br_on && br_raw == 50);
        check("CC2 reaches no control of the MIDI CC page and can't be learned there", !(fm_cc_pend[0] & 4u) && !ml_free_cc(2));
        midi(0xB2, 74, 9); run_(0, 64);
        check("the other CCs still reach the MIDI CC page (74)", (fm_cc_pend[2] >> 10 & 1u) && fm_cc_rx[74] == 9);
        midi(0xB2, 121, 0); run_(0, SEC(0.1));
        check("Reset All Controllers puts breath back to sleep, at full", !br_on && !br_off[0]);
    }
    if (argc > 1) {      /* to listen to: a phrase, plain, then the same blown */
        static const uint8_t N[6] = {48, 51, 55, 58, 60, 55};
        double pk = 1; uint32_t pass, n = 0; char path[256]; FILE *f;
        for (pass = 0; pass < 2; pass++) {
            plain(82, 60, 1); trk[0].p[P_REL] = 30;
            for (k = 0; k < 6; k++) {
                uint32_t s, S = SEC(k == 5 ? 1.6 : 0.8) / 256;
                for (s = 0; s < S; s++) {
                    if (pass) midi(0xB0, 2, (uint32_t)(4 + 118 * pow(sin(M_PI * (s + 0.5) / S), k & 1 ? 1.6 : 0.8)));
                    if (!s) midi(0x90, N[k], 100);
                    if (s == S - 6) midi(0x80, N[k], 0);
                    run_(Y + n, 256); n += 256;
                }
            }
            run_(Y + n, SEC(0.4) / 256 * 256); n += SEC(0.4) / 256 * 256;
        }
        for (i = 0; i < n; i++) pk = fmax(pk, fabs(Y[i]));
        snprintf(path, sizeof path, "%s/breath_demo.wav", argv[1]);
        if ((f = fopen(path, "wb"))) { wav_hdr(f, n); for (i = 0; i < n; i++) { int32_t s = (int32_t)(Y[i] / pk * 24000); wav_put(f, s, s); } fclose(f); }
    }
    jack_net();
    printf("breath: %s\n", bad ? "FAILED" : "all passed");
    return bad != 0;
}
#endif

> [!WARNING]
> **Experimental firmware: download and install it with care.** It has had little testing and may have faults. **Back up your FM-1 before you install it**, and make sure you know how to restore that backup. You install it at your own risk; there is no warranty.

<p align="center">
  <img src="assets/readme/banner-ewi.png" alt="FMini_1EWI by Martin, with an EWI USB wind controller and the FMini-1 by Ruppert synthesizer" width="100%">
</p>

<p align="center">
  The emulation of the classic Minimoog Model D for the M-VAVE FM-1, with breath control and playable drones for the Akai EWI and other wind controllers, plus onboard effects, arpeggiator, sequencer and more.
</p>

<p align="center">
  <video src="docs/fmini-ad.mp4" poster="docs/fmini-ad-poster.jpg" controls width="100%"></video>
</p>

<p align="center">
  <a href="docs/fmini-ad.mp4">▶ Watch the video (30 s)</a> · <a href="https://martinshake.github.io/fmini-1EWI/">🎹 Try fmini-1EWI in your browser, with breath control and drones</a> · <a href="https://ruppert.github.io/fmini-1/editor/">🎛 Patch editor</a> · <a href="docs/fmini-1EWI-midi-map-ewi6.pdf">📄 MIDI map (PDF)</a>
</p>

> [!NOTE]
> **fmini-1EWI: an unofficial fork of FMini-1 2.6.8 with breath control (CC2), held drone chords and a quick transpose.** The current version is **EWI.6**. This is not an official FMini-1 release. The original project, by Guilherme Ruppert, is at [ruppert/fmini-1](https://github.com/ruppert/fmini-1); its web installer installs the official firmware, not this version. Please don't report problems with this version to the original author.

## Drones (new)

<p>
  <img src="assets/readme/screen-wind-splash.png" alt="The start-up screen" width="30%">
  <img src="assets/readme/screen-drone-mixer.png" alt="DRONE MIXER: LEAD 100%, DRONE 35%, MOTION off, SPEED 15%" width="30%">
</p>

Hold a drone on the FM-1's own keys and play the melody over it with a wind controller, like bagpipes.

1. Hold **ARP** for about half a second, with the arpeggiator off. The screen shows DRONE ON and the ARP button blinks.
2. Play a chord, or a single key, on the FM-1 and let go: it holds, with its keys lit. The next chord replaces it. Lift every finger between chords: a key played while another is still down joins the chord.
3. Play the melody on the wind controller. Breath and pitch bend move the melody only.
4. Tap **ARP** for the **DRONE MIXER**: KNOB 1 is the lead, KNOB 2 the drone, and KNOB 3 and KNOB 4 set the drone moving (below). Tap ARP again to close it. All four are remembered.
5. Hold **ARP** again to stop the drones.

> [!NOTE]
> **The mix starts with the drone at 35% and the lead at 100%**, so the drone sits well behind your playing. Up to EWI.1 the drone started at 70%.
> - **Updating from an earlier version?** The FM-1 may keep the mix it had saved. If the drone still shows 70%, turn KNOB 2 down to 35% and tap ARP to close the mixer, which saves it.
> - **To suit yourself:** KNOB 1 and KNOB 2 move in steps of 5%.

**Mix by MIDI (new in EWI.6):** the DRONE MIXER also answers to MIDI controls, so a slider on your controller can fade between the drone and the lead while you play. You can change the numbers in GLO > MIDI SETTINGS > MIDI CC.

| CC | Control | What it does |
|---|---|---|
| 102 | LEAD | 0 to 100% |
| 103 | DRONE | 0 to 100% |
| 104 | MOTION | OFF, then 5 to 100% |
| 105 | SPEED | 0 to 100% |
| 106 | BALANCE | 0 is the drone only, 64 both at full, 127 the lead only. About 105 is the 35/100 starting mix |

📄 **[MIDI map for EWI.6 (PDF)](docs/fmini-1EWI-midi-map-ewi6.pdf)**: every MIDI control the FM-1 answers to, with its number and values, and how to match them to your controller.

**Drone motion:** KNOB 3 (**MOTION**) opens and closes the drones' filter by itself, from OFF up to two octaves either way. KNOB 4 (**SPEED**) goes from one sweep in 20 seconds to three a second. Each note moves a little out of step with the others, and the melody is left alone. Try MOTION at 75% and SPEED at 15% on patch 006.

The patch can be MONO or POLY. A patch that fades away by itself (MINI LEAD, the first one, does) fades as a drone too. Loading another patch stops the drone. The arpeggiator can't be turned on while HOLD makes drones: hold ARP first.

The latch comes from [FMini-1 Plus](https://github.com/Marcos-A/fmini-1) by [Marcos-A](https://github.com/Marcos-A), changed here so that only the FM-1's keys latch, each new chord replaces the last, and each drone has its own voice.

## Quick transpose (new)

<img src="assets/readme/screen-transpose.png" alt="The TRANSPOSE screen at -2: C sounds B flat, with the TR -2 reminder in the top left corner" width="30%">

Hold **OCT-** or **OCT+** for half a second: the TRANSPOSE screen opens. Tap OCT- or OCT+ (or turn ALGORITHM) for a semitone at a time, up to 12 either way, and press **HOME**. It moves the whole instrument, the wind controller included, and is remembered. Set it before you play: a change stops the notes and drones that are sounding. It is the same setting as TRANSPOSE in the GLO list.

> [!NOTE]
> **Transpose is remembered when you switch the FM-1 off.** It does not go back to C by itself.
> - **To keep a setting:** press HOME to close the TRANSPOSE screen, stop all notes and drones, and wait a few seconds before switching off.
> - **To go back to normal pitch:** hold OCT- or OCT+, tap them until the screen shows **0** and "C SOUNDS C", then press HOME.
> - **Out of tune with other players?** Check this first. An orange box such as **TR -2** shows in the top left corner of the screen whenever transpose isn't 0.

## Breath control (this fork)

<img src="assets/readme/screen-breath.png" alt="BREATH CURVE in PRESET SETTINGS" width="30%">

- **CC2 moves the volume and the filter cutoff together**, on top of the patch. Full breath is the patch as it is stored; no breath is silent, with the cutoff 4 octaves lower.
- **BREATH CURVE, saved with each patch.** On the FILT page press EDIT (PRESET SETTINGS), move to the last line with SELECT and turn ALGORITHM: 0 is in proportion, up to +10 opens with less breath, down to -10 needs a harder blow. Save the patch to keep it.
- It sleeps until the first CC2 above 0, so nothing changes without a breath controller. CC121 or a restart puts it back to sleep.
- It plays the notes that arrive by MIDI, and the arpeggiator playing them. The FM-1's own keys and the sequencer sound at full breath.
- CC2 can no longer be assigned on the MIDI CC page.

**Try it first, without touching your FM-1:** [play fmini-1EWI in your browser](https://martinshake.github.io/fmini-1EWI/). Connect a wind controller that sends breath as CC2, open the page in Chrome or Edge, and allow MIDI when asked. The keys on the page itself always play at full breath. Keep only one synth page open at a time: a wind controller plays every open page at once, while the keys and buttons work only the page in front.

**Install (FM-1 only):** download the `.fwsc` file from [Releases](https://github.com/MartinShake/fmini-1EWI/releases/latest). Make a full backup of your FM-1 first, then flash the file with a tool that takes `.fwsc` packages, such as M-Flasher. The start-up screen then says `WIND SYNTH EDITION v2.6.8 EWI.6`. The previous version, EWI.1, has been tried on one real FM-1 with a wind controller. What is new in EWI.6 has been tested on a computer only, so it is still experimental: reports are welcome in [Issues](https://github.com/MartinShake/fmini-1EWI/issues). It comes with no warranty: use it at your own risk. There is no SMK-37 build.

The code is in [`firmware/src/breath.h`](firmware/src/breath.h), its test in [`tests/breath_test.c`](tests/breath_test.c). The behaviour follows [FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth); the code is new and was written with [Claude](https://claude.ai).

## 1. Screenshots

<p align="center">
  <img src="assets/readme/screens-ewi6.png" alt="Six screens of EWI.6: the opening screen, a patch, transpose, the arpeggiator, the drone mixer and breath control" width="100%">
</p>

## 2. Installation

**This is the version with Breath Control and drones.** Download it here: [fmini-1EWI firmware for the FM-1](https://github.com/MartinShake/fmini-1EWI/releases/latest) (the file `fmini-1-fm1-2.6.8-ewi.6.fwsc`, under Assets). The earlier versions are still available: [EWI.1](https://github.com/MartinShake/fmini-1EWI/releases/tag/v2.6.8-ewi.1), [DRONE.6](https://github.com/MartinShake/fmini-1EWI/releases/tag/v2.6.8-drone.6), where each key switches its own drone on and off, and breath control only, [CC2.2](https://github.com/MartinShake/fmini-1EWI/releases/tag/v2.6.8-cc2.2).

Back up your FM-1 first, then flash the file with a tool that takes `.fwsc` packages, such as M-Flasher.

Supports the new FM-1 versions (with the UC25HQ80 flash chip).

## 3. Things to Try

Five short recipes for EWI.6. You can try them all in the [browser version](https://martinshake.github.io/fmini-1EWI/) first, without touching your FM-1.

### Make it respond to your breath

1. On the **FILT** page, press **EDIT**.
2. Turn **SELECT** to the last line, **BREATH CURVE**.
3. Turn **ALGORITHM** up if you want the sound to open with less breath, or down if you like to blow harder.
4. Save the patch to keep it.

### Play over your own chords

1. Choose patch **006**.
2. Hold **ARP** until it blinks.
3. Play a chord on the FM-1 and let go. It holds.
4. Play a melody over it on your wind controller.
5. Lift your fingers, then play another chord. It replaces the first.
6. Hold **ARP** again to stop.

### Balance the chord and melody

1. With a chord holding, tap **ARP** to open the DRONE MIXER.
2. Set **KNOB 1** (LEAD) to 100%.
3. Set **KNOB 2** (DRONE) to 35%, then adjust by ear.

### Make the chord move

1. In the DRONE MIXER, set **KNOB 3** (MOTION) to 75%.
2. Set **KNOB 4** (SPEED) to 15% for a slow sweep.
3. Hold a long note over it on your wind controller. Only the chord moves.

### Play like bagpipes

1. Hold **ARP** until it blinks.
2. Play a low **A** and the **E** above it together, then let go.
3. Play a tune in A over the top.

## 4. Connecting an EWI USB

To connect an Akai EWI USB to an M-VAVE FM-1, you will need a USB MIDI host, as the FM-1 cannot directly act as a USB host for the EWI. There are a few options; I use a CME H4MIDI WC.

Connect the EWI USB to the host, then connect its MIDI output to the FM-1 using the appropriate MIDI connection. The host provides the USB connectivity and power required by the EWI, allowing you to use it as a wind controller to play the FM-1's synthesiser sounds, with breath and bite control.

- **Cable:** I use a BOSS BMIDI-1-35 (30 cm / 1 ft, 5-pin MIDI to 3.5 mm TRS). The 5-pin end goes into the host's MIDI OUT, and the 3.5 mm end into the FM-1's MIDI IN.
- **Breath setting:** the EWI USB sends breath as **CC2** automatically, so there's nothing to set. Other wind controllers may need setting to CC2.

## 5. Credits

FMini-1 was made by Guilherme Ruppert. It is inspired and partially based on the [Felucca](https://github.com/hugelton/Felucca) project by Leo Kuroshita (Hügelton Instruments).

**Breath control (this fork)** is based on the behaviour of [FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth) by [jcroft](https://github.com/jcroft), which was the reference for how CC2 breath plays the FM-1. Many thanks to jcroft for sharing that work.

**Drones (this fork)** are based on the HOLD latch of [FMini-1 Plus](https://github.com/Marcos-A/fmini-1) by [Marcos-A](https://github.com/Marcos-A). Many thanks to Marcos-A for sharing it.

**AI disclaimer:** this project was developed with the assistance of [Claude](https://claude.ai), an AI model by Anthropic.

<p align="center"><sub>Based on <a href="https://github.com/hugelton/Felucca">Felucca</a> by Leo Kuroshita · <a href="LICENSE">GPL-3.0-only</a></sub></p>

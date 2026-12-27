> [!WARNING]
> **Experimental firmware: download and install it with care.** It has had little testing and may have faults. **Back up your FM-1 before you install it**, and make sure you know how to restore that backup. You install it at your own risk; there is no warranty.

<p align="center">
  <img src="assets/readme/banner-ewi.png" alt="FMini_1EWI by Martin, with an EWI USB wind controller and the FMini-1 by Ruppert synthesizer" width="100%">
</p>

<p align="center">
  The emulation of the classic Minimoog Model D for the M-VAVE FM-1, with breath control for the Akai EWI and other wind controllers, plus onboard effects, arpeggiator, sequencer and more.
</p>

<p align="center">
  <video src="docs/fmini-ad.mp4" poster="docs/fmini-ad-poster.jpg" controls width="100%"></video>
</p>

<p align="center">
  <a href="docs/fmini-ad.mp4">▶ Watch the video (30 s)</a> · <a href="https://martinshake.github.io/fmini-1EWI/">🎹 Try fmini-1EWI in your browser, with breath control</a> · <a href="https://ruppert.github.io/fmini-1/editor/">🎛 Patch editor</a>
</p>

> [!NOTE]
> **fmini-1EWI: an unofficial fork of FMini-1 2.6.8 with breath control (CC2).** This is not an official FMini-1 release. The original project, by Guilherme Ruppert, is at [ruppert/fmini-1](https://github.com/ruppert/fmini-1); its web installer installs the official firmware, not this version. Please don't report problems with this version to the original author.

## Breath control (this fork)

<img src="assets/readme/screen-breath.png" alt="BREATH CURVE in PRESET SETTINGS" width="30%">

- **CC2 moves the volume and the filter cutoff together**, on top of the patch. Full breath is the patch as it is stored; no breath is silent, with the cutoff 4 octaves lower.
- **BREATH CURVE, saved with each patch.** On the FILT page press EDIT (PRESET SETTINGS), move to the last line with SELECT and turn ALGORITHM: 0 is in proportion, up to +10 opens with less breath, down to -10 needs a harder blow. Save the patch to keep it.
- It sleeps until the first CC2 above 0, so nothing changes without a breath controller. CC121 or a restart puts it back to sleep.
- It plays the notes that arrive by MIDI, and the arpeggiator playing them. The FM-1's own keys and the sequencer sound at full breath.
- CC2 can no longer be assigned on the MIDI CC page.

**Try it first, without touching your FM-1:** [play fmini-1EWI in your browser](https://martinshake.github.io/fmini-1EWI/). Connect a wind controller that sends breath as CC2, open the page in Chrome or Edge, and allow MIDI when asked. The keys on the page itself always play at full breath.

**Install (FM-1 only):** download the `.fwsc` file from [Releases](https://github.com/MartinShake/fmini-1EWI/releases). Make a full backup of your FM-1 first, then flash the file with a tool that takes `.fwsc` packages, such as M-Flasher. The splash screen then says `v2.6.8 CC2.2`. It has had little testing so far and comes with no warranty: use it at your own risk. There is no SMK-37 build.

The code is in [`firmware/src/breath.h`](firmware/src/breath.h), its test in [`tests/breath_test.c`](tests/breath_test.c). The behaviour follows [FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth); the code is new and was written with [Claude](https://claude.ai).

## 1. Screenshots

<p align="center">
  <img src="assets/readme/screen-splash.png" alt="Splash screen" width="23%">
  <img src="assets/readme/screen-osc.png" alt="OSC page" width="23%">
  <img src="assets/readme/screen-mix.png" alt="MIX page" width="23%">
  <img src="assets/readme/screen-filter.png" alt="FILTER page" width="23%">
</p>

<p align="center">
  <img src="assets/readme/screen-fx.png" alt="FX page" width="23%">
  <img src="assets/readme/screen-preset.png" alt="Preset pop-up, patch 00" width="23%">
  <img src="assets/readme/screen-arp.png" alt="ARP pop-up" width="23%">
  <img src="assets/readme/screen-seq.png" alt="SEQ pop-up" width="23%">
</p>

## 2. Installation

**This is the version with Breath Control.** Download it here: [fmini-1EWI firmware for the FM-1](https://github.com/MartinShake/fmini-1EWI/releases/tag/v2.6.8-cc2.2) (the file `fmini-1-fm1-2.6.8-cc2.2.fwsc`, under Assets).

Back up your FM-1 first, then flash the file with a tool that takes `.fwsc` packages, such as M-Flasher.

Supports the new FM-1 versions (with the UC25HQ80 flash chip).

## 3. Credits

FMini-1 was made by Guilherme Ruppert. It is inspired and partially based on the [Felucca](https://github.com/hugelton/Felucca) project by Leo Kuroshita (Hügelton Instruments).

**Breath control (this fork)** is based on the behaviour of [FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth) by [jcroft](https://github.com/jcroft), which was the reference for how CC2 breath plays the FM-1. Many thanks to jcroft for sharing that work.

**AI disclaimer:** this project was developed with the assistance of [Claude](https://claude.ai), an AI model by Anthropic.

<p align="center"><sub>Based on <a href="https://github.com/hugelton/Felucca">Felucca</a> by Leo Kuroshita · <a href="LICENSE">GPL-3.0-only</a></sub></p>

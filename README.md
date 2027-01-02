<p align="center">
  <img src="assets/readme/banner-wind-d.png" alt="WIND-D by Martin, with an EWI USB wind controller and the FMini-1 by Ruppert synthesizer" width="100%">
</p>

**WIND-D turns the M-VAVE FM-1 into a Minimoog-style wind synth.** Play it with an Akai EWI USB or another wind controller: your breath shapes the sound, over drones and sequences you set going on the FM-1. It is an unofficial version of [FMini-1](https://github.com/ruppert/fmini-1) 2.6.8 by Guilherme Ruppert.

<p align="center">
  <a href="https://martinshake.github.io/fmini-1EWI/"><b>🎹 Try it in your browser</b></a> · <a href="https://github.com/MartinShake/fmini-1EWI/releases/latest"><b>⬇ Download</b></a> · <a href="docs/fmini-1EWI-user-guide.pdf"><b>📖 User guide (PDF)</b></a> · <a href="docs/fmini-1EWI-midi-map.pdf"><b>📄 MIDI map (PDF)</b></a>
</p>

<p align="center"><b>WIND-D 0.9.8 (beta)</b> · Latest update: 2 January 2027</p>

<p align="center">
  <img src="assets/readme/screens.png" alt="Six screens of WIND-D: the opening screen, the Monitor, the drone mixer, the sequencer mixer, NO MIDI IN and favourites" width="100%">
</p>

## What it does

| Feature | What it's for | How to open it |
|---|---|---|
| [**Breath control**](#breath-control) | Your breath moves the volume and filter together | Just blow |
| [**Monitor**](#monitor) | See your breath, note and pitch bend as you play | Hold **EDIT** |
| [**Drones**](#drones) | Hold a chord and play over it, like bagpipes | Hold **ARP** |
| [**Sequencer mixer**](#sequencer-mixer) | Play over a looping sequence and change its key | Hold **SEQ** while it plays |
| [**Favourites**](#favourites) | Turn through only the patches you use | Hold **SAVE** to add one, **FX** to use them |
| [**Transpose**](#transpose) | Change key in a few taps | Hold **OCT-** or **OCT+** |
| [**NO MIDI IN**](#two-fm-1s-one-wind-controller) | Swap one wind controller between two FM-1s | Hold **LFO** |

Hold means press for about half a second, or a little longer for **SAVE** and **FX**. FMini-1's own patches, effects, arpeggiator and sequencer are all still there.

## Install

> [!WARNING]
> **This is beta firmware, with no warranty: you install it at your own risk.** Make a full backup of your FM-1 first, and make sure you know how to restore it.

1. Make a full backup of your FM-1.
2. Download `WIND-D-0.9.8.fwsc` from the [download page](https://github.com/MartinShake/fmini-1EWI/releases/latest).
3. Install it with a tool that takes `.fwsc` packages, such as M-Flasher. The original project's web installer won't install this version.
4. Check that the start-up screen says `WIND-D 0.9.8`.

It is for the FM-1 only, including newer ones with the UC25HQ80 flash chip. There is no SMK-37 version.

**Testing:** breath control, drones, the mixers and the Monitor have been tested on a real FM-1 with no firmware faults found. Favourites and NO MIDI IN are newer and have had less testing.

## Connect your wind controller

<p>
  <img src="assets/readme/connect-ewi.png" alt="Akai EWI USB to a USB MIDI host box by USB cable, then from its MIDI OUT to the MIDI IN of the FM-1. The host box has its own power supply, 9V DC or USB-C" width="100%">
</p>

The FM-1 can't power or run a USB wind controller directly, so an Akai EWI USB needs a USB MIDI host box in between. This is the set-up I use:

1. Power the host box. I use a **CME H4MIDI WC**, which takes either USB-C power or a 9V DC supply (1A, negative centre, like many guitar pedals).
2. Plug the EWI USB into the host box, which also powers the EWI.
3. Run a cable from the box's MIDI OUT to the FM-1's MIDI IN. I use a **BOSS BMIDI-1-35** (5-pin MIDI to 3.5 mm TRS, 30 cm / 1 ft).
4. Play. The EWI USB sends breath as **CC2** automatically, so there's nothing to set.

Other wind controllers may need setting to send breath as CC2.

## How to use it

These are the basics. The [user guide](docs/fmini-1EWI-user-guide.pdf) has every step, patches to try and ideas for playing.

### Breath control

<img src="assets/readme/screen-breath.png" alt="PRESET SETTINGS with BREATH CURVE at +5 and its curve" width="210" align="right" hspace="16">

Full breath plays the patch as it was made. Less breath is quieter and darker, and no breath is silent.

To change how hard you have to blow, open the [Monitor](#monitor) and turn **KNOB 1**: right for less breath, left for more. Each patch has its own setting, called **BREATH CURVE**. Save the patch to keep it.

The FM-1's own keys and the sequencer always play at full breath.

<br clear="all">

### Monitor

<img src="assets/readme/screen-monitor.png" alt="The MONITOR: patch 006 CS-80 BRASS, TR -2, the breath curve with a white dot, CC2 78, CURVE +5, NOTE B flat 4 and the pitch line" width="210" align="right" hspace="16">

Hold **EDIT** to open it, and tap **EDIT** to close it. It stays open while you play.

- **Curve:** the white dot follows your breath.
- **CC2:** your breath, from 0 to 127.
- **NOTE:** the note you hear. The line below it shows pitch bend.
- **SLIPS:** reading errors the FM-1 has put right on its MIDI jack. Normally 0.

**PRESETS**, **MASTER** and **KNOB 1** work here. The other knobs are locked.

<br clear="all">

### Drones

<img src="assets/readme/screen-drone-mixer.png" alt="DRONE MIXER: LEAD 100%, DRONE 35%, MOTION OFF, SPEED 15%" width="210" align="right" hspace="16">

1. Hold **ARP** until the screen says DRONE ON.
2. Play a chord on the FM-1's keys and let go. It carries on.
3. Play the melody on your wind controller.
4. To change chord, lift every finger, then play the next one.
5. Hold **ARP** again to stop.

**Drone mixer:** with drones on, tap **ARP**. The knobs set **LEAD** (your playing), **DRONE**, **MOTION** (how far the drone's tone moves) and **SPEED**. Tap **ARP** to close it.

<br clear="all">

### Sequencer mixer

<img src="assets/readme/screen-seq-mixer.png" alt="SEQ MIXER: LEAD 100%, SEQ 35%, TEMPO 120 BPM, TRANSPOSE 0" width="210" align="right" hspace="16">

1. Press **REC**, play some notes, then press **REC** again.
2. Press **PLAY** to start the loop, and play over it.
3. Hold **SEQ** to open the mixer. Tap **SEQ** to close it.

The knobs set **LEAD** (your playing), **SEQ**, **TEMPO** and **TRANSPOSE**. TRANSPOSE moves only the sequence, and changes when the loop next starts.

<br clear="all">

### Favourites

<img src="assets/readme/screen-favourites.png" alt="The FILTER page with a yellow star in the top left corner" width="210" align="right" hspace="16">

1. Choose a patch and hold **SAVE** to add it. Hold **SAVE** again to remove it.
2. Hold **FX**. A star appears, and **PRESETS** goes through only your favourites.
3. Hold **FX** again for all the patches.

They are remembered when you switch off. Stop all notes and wait a few seconds first, so that they save.

<br clear="all">

### Transpose

<img src="assets/readme/screen-transpose.png" alt="The TRANSPOSE screen at -2: C sounds B flat" width="210" align="right" hspace="16">

1. Hold **OCT-** or **OCT+**.
2. Tap them to move a semitone at a time, up to 12 either way.
3. Press **HOME**.

It moves everything you play. Set it before you start, because a change stops any notes and drones. An orange box such as **-2** reminds you that it's on, and it is remembered when you switch off.

<br clear="all">

### Two FM-1s, one wind controller

<img src="assets/readme/screen-no-midi-in.png" alt="The message NO MIDI IN, HOLD LFO TO PLAY AGAIN, in a red frame" width="210" align="right" hspace="16">

If your wind controller feeds two FM-1s, one can stop listening while you play the other.

1. Hold **LFO**. The screen says **NO MIDI IN** and the **LFO** light flashes.
2. Play the other FM-1. This one's drone or sequence carries on.
3. Hold **LFO** again to play this one.

Everything arriving by MIDI is ignored except the clock. The FM-1 always listens again after you switch it off and on.

<br clear="all">

### MIDI control

You can work the drone mixer from a MIDI controller: **CC102** LEAD, **CC103** DRONE, **CC104** MOTION, **CC105** SPEED, and **CC106** to fade between the drone and your playing. The [MIDI map](docs/fmini-1EWI-midi-map.pdf) lists all 58 controls and how to change their numbers.

## Help

| Problem | What to do |
|---|---|
| The wind controller does nothing and the LFO light flashes | NO MIDI IN is on. Hold **LFO**. |
| No sound, or NO BREATH YET on the Monitor | Blow, then check that your controller sends breath as CC2. |
| Silent after unplugging the wind controller | The FM-1 is still waiting for breath. Switch it off and on. |
| Everything is in the wrong key | Look for an orange number in the top left corner. Hold **OCT-**, tap **OCT-** or **OCT+** until the screen shows **0**, then press **HOME**. |
| PRESETS skips patches | A star means favourites only. Hold **FX**. |
| The drone stopped or faded away | Changing patch or transpose stops it, and some patches fade by themselves. Try patch 006. |
| The arpeggiator won't turn on | Drones are on. Hold **ARP** to stop them. |
| Extra, stuck or stray notes | Check your USB MIDI host box. To reset a CME H4MIDI WC, hold its button for more than 5 seconds with the power on. This erases your own settings on it. |

Found a fault? [Open an issue](https://github.com/MartinShake/fmini-1EWI/issues) here, not with FMini-1's author. Questions and ideas are welcome in [Discussions](https://github.com/MartinShake/fmini-1EWI/discussions).

## Credits

WIND-D is unofficial, and none of the people below are responsible for it.

- **[FMini-1](https://github.com/ruppert/fmini-1)** by Guilherme Ruppert is the firmware this is built on. See its [patch editor](https://ruppert.github.io/fmini-1/editor/).
- **[Felucca](https://github.com/hugelton/Felucca)** by Leo Kuroshita (Hügelton Instruments) is the project FMini-1 is inspired by and partly based on.
- **[FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth)** by [jcroft](https://github.com/jcroft) was the reference for how breath plays the FM-1. The code here is new.
- **[FMini-1 Plus](https://github.com/Marcos-A/fmini-1)** by [Marcos-A](https://github.com/Marcos-A) is where the drones began: they are based on its HOLD latch.

Many thanks to all four for sharing their work. This project was developed with the assistance of [Claude](https://claude.ai), an AI model by Anthropic.

To build it yourself, see [BUILDING.md](BUILDING.md). Licensed under [GPL-3.0-only](LICENSE); more detail is in [CREDITS.md](CREDITS.md).

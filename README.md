<p align="center">
  <img src="assets/readme/banner-wind-d.png" alt="WIND-D by Martin, with an EWI USB wind controller and the FMini-1 by Ruppert synthesizer" width="100%">
</p>

**WIND-D turns the M-VAVE FM-1 into a Minimoog-style wind synth.** It adds breath control, playable drones, a sequence you can play over, favourites and quick transpose to the FMini-1 firmware, for the Akai EWI USB and other wind controllers. **WIND-D 0.9.8 is a beta release.**

<p align="center">
  <a href="https://martinshake.github.io/fmini-1EWI/"><b>🎹 Try it in your browser</b></a> · <a href="https://github.com/MartinShake/fmini-1EWI/releases/latest"><b>⬇ Download WIND-D 0.9.8 (beta)</b></a> · <a href="docs/fmini-1EWI-user-guide.pdf"><b>📖 User guide (PDF)</b></a> · <a href="docs/fmini-1EWI-midi-map.pdf"><b>📄 MIDI map (PDF)</b></a>
</p>

<p align="center"><b>Latest update: 2 January 2027.</b> WIND-D 0.9.8 has <a href="#favourites">favourites</a>, <a href="#swap-between-two-fm-1s">NO MIDI IN</a> for swapping between two FM-1s, and screens that are easier to read.</p>

> [!WARNING]
> **This is beta firmware.** Back up your FM-1 before you install it: see [Install](#install).

This is an unofficial version of [FMini-1](https://github.com/ruppert/fmini-1) 2.6.8 by Guilherme Ruppert, who isn't responsible for it. Please report problems on [this project's Issues page](https://github.com/MartinShake/fmini-1EWI/issues), not to him.

## What it adds

- **Breath control:** your breath moves the volume and the filter together, with a response you can set for each patch.
- **Drones:** hold a chord on the FM-1's keys and play a melody over it, like bagpipes.
- **Drone mixer:** balance the drone against your playing with the knobs, or with a slider on your MIDI controller.
- **Sequencer mixer:** play over a looping sequence, balance the two, and transpose the sequence from its next loop.
- **Favourites:** star the patches you use, and turn through only those.
- **Two FM-1s, one wind controller:** stop one listening while its drone or sequence carries on, and play the other.
- **Quick transpose:** change key in a few taps, without opening a menu.
- **Monitor screen:** see your breath, note, pitch and patch name while you play, and adjust the breath curve with one knob.

Everything else in FMini-1 is still there, including its patches, effects, arpeggiator and sequencer.

<p align="center">
  <img src="assets/readme/screens.png" alt="Six screens of WIND-D: the opening screen, the Monitor, the drone mixer, the sequencer mixer, NO MIDI IN and favourites" width="100%">
</p>

## Install

<p>
  <img src="assets/readme/screen-wind-splash.png" alt="The start-up screen: WIND-D, WIND SYNTH EDITION, WIND-D 0.9.8 based on FMini-1 v2.6.8" width="34%">
</p>

You can [try it in your browser](https://martinshake.github.io/fmini-1EWI/) first, without touching your FM-1. Use Chrome or Edge, and allow MIDI when asked. Keep only one synth page open at a time.

> [!WARNING]
> **You install this at your own risk; there is no warranty.** Breath control, drones, the mixers and the Monitor have been tested on a real FM-1 with no firmware faults found. Favourites and NO MIDI IN are newer and have had less testing. It is a beta and may have faults. Make a full backup first, and make sure you know how to restore it.

1. Make a full backup of your FM-1.
2. Open the [download page](https://github.com/MartinShake/fmini-1EWI/releases/latest). Under Assets, choose `WIND-D-0.9.8.fwsc`.
3. Install the file with a tool that takes `.fwsc` packages, such as M-Flasher. The original project's web installer won't install this version.
4. Check that the start-up screen says `WIND-D 0.9.8`.

It is for the FM-1 only, including newer ones with the UC25HQ80 flash chip. There is no SMK-37 version.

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

### Breath control

<p>
  <img src="assets/readme/screen-breath.png" alt="PRESET SETTINGS with BREATH CURVE at +5 and its curve" width="34%">
</p>

Full breath plays the patch as it was made. Less breath makes it quieter and darker, and no breath is silent.

To change the response, set the **BREATH CURVE**:

1. On the **FILT** page, press **EDIT**.
2. Turn **SELECT** to the last line, **BREATH CURVE**.
3. Turn **ALGORITHM** up, to +10, to open the sound with less breath, or down, to -10, if you like to blow harder.
4. Save the patch to keep it.

You can also change it while you play, with **KNOB 1** on the [Monitor](#monitor-screen).

Breath affects notes from your wind controller, and the arpeggiator when it plays them. The FM-1's own keys and the sequencer always play at full breath.

### Drones

<p>
  <img src="assets/readme/screen-drone-on.png" alt="The screen says DRONE ON" width="34%">
</p>

1. With the arpeggiator off, hold **ARP** for about half a second. The screen shows DRONE ON and the button blinks.
2. Play a chord or a single key on the FM-1 and let go. It holds, and its keys stay lit.
3. Play the melody on your wind controller. Breath and pitch bend leave the drone alone.
4. To change chord, lift every finger, then play the next one. It replaces the last.
5. Hold **ARP** again to stop.

### Drone mixer

<p>
  <img src="assets/readme/screen-drone-mixer.png" alt="DRONE MIXER: LEAD 100%, DRONE 35%, MOTION OFF, SPEED 15%" width="34%">
</p>

With drones on, tap **ARP** to open the mixer, and tap it again to close and save it.

| Knob | Control | What it does |
|---|---|---|
| KNOB 1 | LEAD | How loud your playing is |
| KNOB 2 | DRONE | How loud the drone is |
| KNOB 3 | MOTION | How far the drone's tone moves by itself |
| KNOB 4 | SPEED | How fast it moves, from one sweep in 20 seconds to three a second |

**The mix starts with the lead at 100% and the drone at 35%**, so the drone sits well behind your playing. If yours shows something else, the FM-1 has kept a mix saved earlier.

### Sequencer mixer

<p>
  <img src="assets/readme/screen-seq-mixer.png" alt="SEQ MIXER: LEAD 100%, SEQ 35%, TEMPO 120 BPM, TRANSPOSE 0" width="34%">
  <img src="assets/readme/screen-seq-transpose.png" alt="SEQ MIXER with TRANSPOSE at +5, waiting for the next loop" width="34%">
</p>

Record a sequence, then play your wind controller over it:

1. Press **REC** and play some notes. Each one becomes an equal step, up to 64. Turn **SELECT** right to add a rest.
2. Press **REC** again to finish, then **PLAY** to start the loop.
3. While it plays, hold **SEQ** for about half a second to open the mixer. Tap **SEQ** to close it.

| Knob | Control | What it does |
|---|---|---|
| KNOB 1 | LEAD | How loud your playing is (the same setting as in the drone mixer) |
| KNOB 2 | SEQ | How loud the sequence is |
| KNOB 3 | TEMPO | How fast it plays |
| KNOB 4 | TRANSPOSE | Moves the sequence only, up to 12 semitones either way |

**TRANSPOSE waits for the loop.** The screen shows **NEXT** under the number, and the sequence changes key when it next starts from the top. It goes back to 0 when you change patch or record a new sequence.

The mix starts with the lead at 100% and the sequence at 35%. The sequence has its own voices, so your long notes carry on over it, even in MONO patches. Breath and pitch bend leave it alone. Your playing and the sequence share the same patch.

Press **PLAY** to stop. Recording again replaces the old sequence.

### Favourites

<p>
  <img src="assets/readme/screen-favourites.png" alt="The FILTER page with a yellow star in the top left corner" width="34%">
</p>

1. Choose a patch, then hold **SAVE** for about a second. The screen shows ADDED TO FAVOURITES. Do the same again to remove it.
2. Hold **FX** for about a second. A **star** appears in the top left corner, and **PRESETS** now goes through only your favourites.
3. Hold **FX** again to go back to all the patches.

Your favourites are remembered when you switch off. Stop all notes and wait a few seconds first, so that they save.

### Swap between two FM-1s

<p>
  <img src="assets/readme/screen-no-midi-in.png" alt="The message NO MIDI IN, HOLD LFO TO PLAY AGAIN, in a red frame" width="34%">
</p>

If one wind controller feeds two FM-1s, each can stop listening while you play the other:

1. Hold **LFO** for about half a second. The screen shows **NO MIDI IN** and the **LFO** light flashes.
2. Play the other FM-1. The drone, sequence or arpeggiator on this one carries on, and its own keys still play.
3. Hold **LFO** again to play this one with your wind controller.

A note that is sounding when you switch ends normally. While NO MIDI IN is on, everything arriving by MIDI is ignored except the clock. The FM-1 always listens again after you switch it off and on.

### Quick transpose

<p>
  <img src="assets/readme/screen-transpose.png" alt="The TRANSPOSE screen at -2: C sounds B flat" width="34%">
</p>

1. Hold **OCT-** or **OCT+** for half a second.
2. Tap **OCT-** or **OCT+** to move a semitone at a time, up to 12 either way.
3. Press **HOME**.

It moves everything, including your wind controller. Set it before you play, because a change stops any notes and drones. **It is remembered when you switch off:** an orange box such as **-2** shows in the top left corner whenever it isn't 0. Before switching off, stop all notes and wait a few seconds so that it saves.

### Monitor screen

<p>
  <img src="assets/readme/screen-monitor.png" alt="The MONITOR: patch 006 CS-80 BRASS, TR -2, the breath curve with a white dot, CC2 78, CURVE +5, NOTE B flat 4 and the pitch line" width="34%">
</p>

Hold **EDIT** for half a second to open it. It stays open while you play. Tap **EDIT** to close it.

- **The curve** is the patch's breath curve. The white dot moves along it as you blow, and a small white mark stays at your hardest breath for about two seconds.
- **CC2** is your breath, from 0 to 127.
- **NOTE** is the note you hear, after any transpose. It shows your melody, not the drone or the sequence.
- **The line at the bottom** shows how far you are bending the note, flat (b) or sharp (#).
- An orange box such as **TR -2** appears when transpose isn't 0.
- **SLIPS** counts how often the FM-1 has had to put right a reading error on its MIDI jack since you switched it on. It is normally 0.

**KNOB 1 changes the breath curve while you play.** Turn it right to need less breath, or left to blow harder. Save the patch to keep the new curve; otherwise the saved one comes back when you change patch.

**KNOB 2, KNOB 3 and KNOB 4 are locked while the Monitor is open**, so you can't change your sound by knocking one by accident. **SELECT** and **ALGORITHM** are locked too. **PRESETS** still changes the patch and **MASTER** still sets the volume. To use the other knobs, tap **EDIT** first.

Transpose and the two mixers open over the Monitor, and closing them brings you back to it. While a mixer is open, all four knobs work the mixer.

## Things to try

### Play over your own chords

1. Choose patch **006**.
2. Hold **ARP** until it blinks.
3. Play a chord on the FM-1 and let go.
4. Play a melody over it on your wind controller.

### Make the chord move

<p>
  <img src="assets/readme/screen-drone-motion.png" alt="DRONE MIXER with MOTION at 75% and SPEED at 15%" width="34%">
</p>

1. With the chord holding, tap **ARP** to open the drone mixer.
2. Set **KNOB 3** (MOTION) to 75% and **KNOB 4** (SPEED) to 15%.
3. Hold a long note over it. Only the chord moves.

### Play like bagpipes

1. Hold **ARP** until it blinks.
2. On the FM-1's keys, play a low **A** and the **E** above it together, then let go.
3. Play a tune in A over the top on your wind controller.

### Follow the chords of a song

1. Record a short sequence using **C**, the **G** above it and the **C** above that, then press **PLAY**.
2. Hold **SEQ** to open the sequencer mixer.
3. Play over it. Before the chord changes to F, turn **KNOB 4** to **+5**. For G, use **+7**, and for C, **0**.

### Fade between drone and melody

1. Set a slider on your MIDI controller to **CC106**.
2. With a chord holding, play a melody.
3. Move the slider: one end is the drone only, the middle is both at full, and the other end is your melody only.

## MIDI control

<p>
  <img src="assets/readme/screen-midi-cc.png" alt="The MIDI CC list: LEAD 102, DRONE 103, MOTION 104, SPEED 105, BALANCE 106" width="34%">
</p>

The drone mixer answers to these MIDI controls:

| CC | Control | Range |
|---|---|---|
| 102 | LEAD | 0 to 100% |
| 103 | DRONE | 0 to 100% |
| 104 | MOTION | OFF, then 5 to 100% |
| 105 | SPEED | 0 to 100% |
| 106 | BALANCE | 0 drone only, 64 both at full, 127 lead only |

CC60 turns drones on (64 to 127) and off (0 to 63) while the arpeggiator is off.

**To use a different number:** open **GLO** > MIDI SETTINGS > MIDI CC, turn **SELECT** to the control, then move the knob or slider on your controller. CC2 is kept for breath.

The [MIDI map](docs/fmini-1EWI-midi-map.pdf) lists all 58 controls you can map, and everything else the FM-1 sends and receives.

## Help

<p>
  <img src="assets/readme/screen-tr-box.png" alt="The FILTER page with the orange -2 box in the top left corner" width="34%">
</p>

- **Out of tune with other players?** Look for an orange box with a number, such as **-2**, in the top left corner. Hold **OCT-** or **OCT+**, tap until the screen shows **0**, then press **HOME**.
- **MIDI notes are silent?** If your wind controller was unplugged while you weren't blowing, the FM-1 is still waiting for breath. Restart it.
- **NO BREATH YET on the Monitor?** The FM-1 hasn't received any breath. Blow, then check that your wind controller sends CC2.
- **Your wind controller does nothing and the LFO light flashes?** NO MIDI IN is on. Hold **LFO** to play again.
- **PRESETS skips patches?** A star in the top left corner means it goes through only your favourites. Hold **FX** for all of them.
- **Extra, stuck or quiet stray notes?** If a note from the MIDI jack gets stuck, WIND-D lets it go after half a second without breath. If it keeps happening, check your USB MIDI host box. On a CME H4MIDI WC, hold its button for more than 5 seconds with the power on, then let go. This returns the box to its factory settings, so any of your own settings on it are lost.
- **The drone faded away?** Some patches fade by themselves, such as MINI LEAD (000). Try patch 006.
- **The drone stopped?** Loading another patch or changing the transpose stops it.
- **The arpeggiator won't turn on?** Drones are on. Hold **ARP** to stop them first.

Found a fault? [Open an issue](https://github.com/MartinShake/fmini-1EWI/issues). Questions and ideas are welcome in [Discussions](https://github.com/MartinShake/fmini-1EWI/discussions).

## Credits

<p>
  <img src="assets/readme/original-fmini-1.png" alt="The start-up screen of the original FMini-1 by Guilherme Ruppert" width="34%">
</p>

- **[FMini-1](https://github.com/ruppert/fmini-1)** by Guilherme Ruppert is the firmware this is built on. See its [patch editor](https://ruppert.github.io/fmini-1/editor/).
- **[Felucca](https://github.com/hugelton/Felucca)** by Leo Kuroshita (Hügelton Instruments) is the project FMini-1 is inspired by and partly based on.
- **[FM-1 Windsynth](https://github.com/jcroft/fm1-windsynth)** by [jcroft](https://github.com/jcroft) was the reference for how breath plays the FM-1. The code here is new.
- **[FMini-1 Plus](https://github.com/Marcos-A/fmini-1)** by [Marcos-A](https://github.com/Marcos-A) is where the drones began: they are based on its HOLD latch.

Many thanks to all four for sharing their work. This project was developed with the assistance of [Claude](https://claude.ai), an AI model by Anthropic.

To build it yourself, see [BUILDING.md](BUILDING.md). Licensed under [GPL-3.0-only](LICENSE); more detail is in [CREDITS.md](CREDITS.md).

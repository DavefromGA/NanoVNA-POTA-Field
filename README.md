# POTA Field

**Field antenna analyzer firmware for the NanoVNA-H4 and the 2.8" NanoVNA-H.**
Put up the antenna, find its dip on one sweep, walk it to the band you want, and
trim it on a big, easy-to-read screen. Made for portable operating: Parks on the
Air, Summits on the Air, Field Day, or anywhere you tune an antenna outdoors.

POTA Field is a fork of [DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick)
by Dude Tested and Friends, which is built on
[NanoVNA-D](https://github.com/DiSlord/NanoVNA-D) by DiSlord and the original
NanoVNA by edy555. It keeps DipStick's measuring and calibration code and
trims the menus down to what you use in the field, with a high-contrast console
look that is easy to read in sunlight.

> Not affiliated with or endorsed by the Parks on the Air program. "POTA" here
> just says what it is for.

![POTA Field on the NanoVNA-H4: main menu, HF Sweep, Antenna Check](docs/pota-field/h4-main.png)

---

## Contents

1. [Which file do I need?](#1-which-file-do-i-need)
2. [What it does](#2-what-it-does)
3. [What you need](#3-what-you-need)
4. [Install it, step by step](#4-install-it-step-by-step)
   - [Download](#step-1-download)
   - [Check the file (SHA-256)](#step-2-check-the-file-sha-256)
   - [Install dfu-util](#step-3-install-dfu-util)
   - [Put the unit in update mode](#step-4-put-the-unit-in-update-mode)
   - [Back up your unit](#step-5-back-up-your-unit)
   - [Flash POTA Field](#step-6-flash-pota-field)
   - [Calibrate](#step-7-calibrate)
5. [Using it](#5-using-it)
6. [Going back to your old firmware](#6-going-back-to-your-old-firmware)
7. [Your callsign in the top bar (build it yourself)](#7-your-callsign-in-the-top-bar-build-it-yourself)
8. [Troubleshooting](#8-troubleshooting)
9. [What changed from DipStick](#9-what-changed-from-dipstick)
10. [Credits and license](#10-credits-and-license)

---

## 1. Which file do I need?

| Your unit | Screen | File |
|---|---|---|
| **NanoVNA-H4** | 4" | `POTA-Field-1.0-NanoVNA-H4.bin` |
| **NanoVNA-H** | 2.8" | `POTA-Field-1.0-NanoVNA-H.bin` |

**Never put the H4 file on an H, or the H file on an H4.** The wrong file
gives a blank screen. That is not permanent (flash the right file and the unit
is back), but it is avoidable.

Not sure which you have? The H4 has the bigger 4" screen. Units sold as
"NanoVNA-H" with a 2.8" screen take the H file.

---

## 2. What it does

### NanoVNA-H4

| Main menu | What it does |
|---|---|
| **Antenna Check** | One band. A big SWR number at your target frequency, rated GOOD, OK or HIGH. Best SWR and where it is, the impedance, the 2:1 width, the band edges, and a trim hint: **SHORTEN** or **LENGTHEN**, with a percentage. **BAND** steps up one band and wraps from 10m back to 160m. **SWEEP** opens the sweep for the band. |
| **HF Sweep** | **1 to 30 MHz on one chart**, with every HF band shaded. The marker starts on the deepest dip. **DIP** jumps to the next dip, the jog moves the marker, and **CHECK** opens the band under the marker in Antenna Check. At the marker: frequency, SWR, R ± jX, and **+j INDUCTIVE** (long) or **−j CAPACITIVE** (short). |
| **Ranged Sweep** | The same chart in **15 MHz slices from 1 MHz up to 175 MHz**: 1–15, 15–30, 30–45 … 165–175. **6m** is in 45–60 and **2m** in 135–150. Each slice has a **CAL** key that runs the right calibration and comes back to the sweep. |
| **Cable Check** | Coax length, one-way loss on each band, and an open or shorted far end, with the distance to a short. Leave the far end open. |
| **Calibrate** | Two calibrations: **HF** (1–35 MHz) and **VHF** (30–175 MHz). |
| **Instructions** | The help pages on the unit itself. |
| **Settings** | **Sweep: FAST or CLEAN**, brightness, screen direction, jog direction, touch calibration. |

![Ranged Sweep slices, the 2m slice, and Cable Check](docs/pota-field/h4-ranged.png)

### NanoVNA-H (2.8")

The small screen gets a simpler set, laid out for its size:

| Main menu | What it does |
|---|---|
| **Antenna Check** | The big SWR at the target, BEST SWR, **ENTER TARGET** (tap it to type a frequency), and the trim advice in big bold type, with a tall graph. **The jog rocker moves the target 2 kHz a click**; hold it to scroll. **BAND** (or a push of the jog) steps up one band. **SWEEP** opens HF Low or HF High, whichever covers the band. |
| **HF Low** | **1.8 to 15 MHz** (160m to 20m) on the whole screen, with the marker, R ± jX, the trim hint, **DIP** and **CHECK**. |
| **HF High** | **15 to 30 MHz** (17m to 10m), the same way. |
| **Cable Check** | As on the H4. |
| **Calibrate** | One calibration: **HF ALL** (1.5–31 MHz). |
| **Instructions** | The help pages on the unit. |
| **Settings** | **Sweep: FAST or CLEAN** first, then the usual settings. **About** shows a start-up report (see [Troubleshooting](#8-troubleshooting)). |

![POTA Field on the NanoVNA-H: menu, HF Low, HF High, Antenna Check](docs/pota-field/h-screens.png)

### Both units

- **The console look:** a gold frame with a rail down the left, keys built into
  the bottom bar, dark blue panels, and a battery cell that turns **green** above
  50 %, **orange** from 25 to 50 % and **red** below 25 %.
- **Sweep: FAST** (the default) measures at 4 kHz bandwidth, about three times
  quicker than DipStick. **CLEAN** measures at 1 kHz, for near strong
  transmitters if the SWR jumps around. Calibration always measures at 1 kHz.
- **Your callsign** can go in the gold top bar if you build the firmware
  yourself ([section 7](#7-your-callsign-in-the-top-bar-build-it-yourself)).
  The ready-made files leave the bar plain.

---

## 3. What you need

- Your NanoVNA-H4 or NanoVNA-H, charged.
- A **USB cable that carries data**. Many phone-charging cables only carry
  power; if the computer never sees the unit, try another cable first.
- A computer running **Linux, macOS or Windows**.
- The **OPEN, SHORT and LOAD** from the calibration kit that came with the unit.
- About 15 minutes.

---

## 4. Install it, step by step

Every command below is typed in a terminal: **Terminal** on Linux and macOS, or
**PowerShell** on Windows. Type each one exactly, or copy and paste it.

### Step 1: Download

1. Open the **[Releases page](../../releases/latest)**.
2. Under **Assets**, download:
   - the `.bin` file for your unit (see [section 1](#1-which-file-do-i-need)), and
   - `SHA256SUMS.txt`.
3. Keep both in the same folder, for example your **Downloads** folder.
   **Don't rename the `.bin` file**: the commands below use its exact name. If
   your browser saved it as `... (1).bin`, rename it back.

### Step 2: Check the file (SHA-256)

This proves the file you downloaded is exactly the file that was published:
not damaged by a bad download, and not swapped for something else. It takes
a few seconds. **Don't flash a file whose check fails.**

`SHA256SUMS.txt` holds one line per file: a 64-character code (the file's
SHA-256 "fingerprint") and the file's name. You work out the fingerprint of the
file you downloaded and compare.

Open a terminal **in the folder with the files**:

```
cd ~/Downloads
```

(On Windows PowerShell: `cd $HOME\Downloads`)

**Linux** (checks every file listed, and tells you):

```
sha256sum --ignore-missing -c SHA256SUMS.txt
```

You want to see your file followed by **`OK`**, for example
`POTA-Field-1.0-NanoVNA-H4.bin: OK`. **`FAILED`** means don't use it:
download it again.

**macOS:**

```
shasum -a 256 --ignore-missing -c SHA256SUMS.txt
```

Same as Linux: you want **`OK`**. (If your macOS says `--ignore-missing` is
unknown, use the Windows-style comparison below with
`shasum -a 256 POTA-Field-1.0-NanoVNA-H4.bin`.)

**Windows (PowerShell):**

```
Get-FileHash .\POTA-Field-1.0-NanoVNA-H4.bin -Algorithm SHA256
```

(Use `POTA-Field-1.0-NanoVNA-H.bin` for the H.) It prints a long code under
**Hash**. Open `SHA256SUMS.txt` in Notepad and compare that code with the one on
your file's line. Every character must match. Capital and small letters don't
matter: `A1B2` is the same as `a1b2`.

To let PowerShell do the comparing:

```
$want = (Select-String -Path .\SHA256SUMS.txt -SimpleMatch -Pattern 'NanoVNA-H4.bin').Line.Split(' ')[0]
$got  = (Get-FileHash .\POTA-Field-1.0-NanoVNA-H4.bin -Algorithm SHA256).Hash
if ($got -eq $want) { 'OK: the file matches' } else { 'DOES NOT MATCH: download it again' }
```

(For the H, change both `NanoVNA-H4` to `NanoVNA-H`.)

### Step 3: Install dfu-util

dfu-util is the free program that copies firmware onto the unit over USB.

- **Linux:**
  `sudo apt install dfu-util` (Debian, Ubuntu, Linux Mint, Raspberry Pi OS),
  `sudo dnf install dfu-util` (Fedora), or `sudo pacman -S dfu-util` (Arch).
- **macOS:** with [Homebrew](https://brew.sh): `brew install dfu-util`
- **Windows:**
  1. Download the
     [dfu-util binaries](https://dfu-util.sourceforge.net/releases/dfu-util-0.11-binaries.tar.xz)
     and unpack them with [7-Zip](https://www.7-zip.org/). Copy your `.bin`
     file into the `win64` folder, and run the commands below in that folder
     (in PowerShell, put `.\` in front: `.\dfu-util ...`).
  2. Windows also needs a USB driver for update mode: put the unit in update mode
     ([step 4](#step-4-put-the-unit-in-update-mode)), run
     [Zadig](https://zadig.akeo.ie/), choose **STM32 BOOTLOADER**, select
     **WinUSB** and press **Install Driver**. You only do this once.

### Step 4: Put the unit in update mode

1. Switch the unit **off**.
2. **Hold the jog button pressed in** (push it like a button), and switch the
   unit **on** while still holding it.
3. Let go. **The screen stays dark**: that is update mode.
4. Connect it to the computer with the data cable.

(If the unit already runs DipStick or POTA Field, you can also use
Settings → **Firmware update** on the H4, or Settings → **Firmware** on the H:
press it twice.)

Check that the computer sees it:

```
dfu-util -l
```

It should list a device with **`[0483:df11]`**. If not:

- **Linux:** if it is listed but can't be opened (`LIBUSB_ERROR_ACCESS`), put
  `sudo` in front of this command and of the two in steps 5 and 6.
- **Windows:** install the WinUSB driver with Zadig (step 3), then try again.
- **Any system:** try another USB cable (it must carry data), and check the
  screen is dark.

### Step 5: Back up your unit

**Don't skip this.** The backup holds your unit's current firmware **and its
settings and calibrations**. With it you can always put the unit back exactly as
it was ([section 6](#6-going-back-to-your-old-firmware)).

**NanoVNA-H4:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:262144 -U h4-backup.bin
```

**NanoVNA-H:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:131072 -U h-backup.bin
```

Check the backup is complete. Its size must be exactly **262144** bytes for the
H4, or **131072** for the H:

- Linux and macOS: `ls -l h4-backup.bin` (or `h-backup.bin`)
- Windows: `(Get-Item .\h4-backup.bin).Length`

If it is smaller, run the backup again. Then **copy the backup somewhere safe**
(a USB stick, or another computer): it is the only copy of your unit's original
firmware and calibration.

> Linux: if you used `sudo`, the backup belongs to the root user. To make it
> yours: `sudo chown $USER:$USER h4-backup.bin`

### Step 6: Flash POTA Field

**NanoVNA-H4:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D POTA-Field-1.0-NanoVNA-H4.bin
```

**NanoVNA-H:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D POTA-Field-1.0-NanoVNA-H.bin
```

It takes about 10 to 20 seconds. **Don't unplug the cable or switch the unit off
while it runs.** When it finishes, the unit restarts on its own and shows the
POTA Field main menu.

- A line saying **`Invalid DFU suffix signature`** is normal for `.bin` files:
  ignore it.
- **macOS:** dfu-util can stop at `Transitioning to dfuMANIFEST state` and not
  return. If it showed `File downloaded successfully` and the unit's screen is
  back on, the flash is done: press Ctrl-C.

### Step 7: Calibrate

Calibration teaches the unit what its cable and connector look like, so the
readings are of your antenna and not of the adapter. Do it before you trust any
reading, and again whenever you change the cable or adapter on PORT 1.

1. Put the cable or adapter you will use in the field on **PORT 1**.
2. Main menu → **Calibrate** → pick the range → **START**.
3. Put on the **OPEN**, then the **SHORT**, then the **LOAD** when the screen
   asks, and push the jog after each one. The unit checks you fitted the right
   part.
4. It takes about a minute and is kept when the power is off.

- **H4:** do **HF** (1–35 MHz) first. Do **VHF** (30–175 MHz) too if you will
  use 6m, 2m or the Ranged Sweep slices above 30 MHz. Until you do, those slices
  run on a rough built-in starter calibration (the top bar says **STARTER**), or
  show **NO CAL**. The **CAL** key on a slice runs the right one and brings you
  back.
- **H:** do **HF ALL** (1.5–31 MHz). It covers everything on the H. An HF ALL
  calibration already on the unit from DipStick Lite carries over.

---

## 5. Using it

**Controls:** roll the jog to move, push it to select, hold the push to go back.
You can also tap rows and the keys in the bottom bar. On the H, holding the jog
left or right keeps it moving.

**The way to tune an antenna:**

1. Put the antenna up, connect it to PORT 1.
2. **HF Sweep** (H4), or **HF Low** / **HF High** (H): see where the dips are.
3. **DIP** until the marker sits on the dip you want. The hint shows which way
   the antenna is off: **+j INDUCTIVE** means long for that frequency,
   **−j CAPACITIVE** means short.
4. **CHECK** opens that band in **Antenna Check**.
5. Set your target (on the H, rock the jog, or tap **ENTER TARGET** and type it).
6. Trim the antenna until it says **ON TARGET**, or the SWR is where you want it.
   **SHORTEN** means the dip is below your target, so the antenna is too long.
   **LENGTHEN** means it is too short.

**Band edges** (H4 Antenna Check) are the SWR at the bottom and top edges of the
band: they show how much of the band the antenna covers.

**On the unit:** main menu → **Instructions** has a page for every screen.

---

## 6. Going back to your old firmware

Put the unit in update mode ([step 4](#step-4-put-the-unit-in-update-mode)) and
write your backup back:

**NanoVNA-H4:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D h4-backup.bin
```

**NanoVNA-H:**

```
dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D h-backup.bin
```

The unit restarts exactly as it was on the day of the backup, calibrations
included.

No backup? Flash an official release the same way: stock
[NanoVNA-D](https://github.com/DiSlord/NanoVNA-D/releases) or
[DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick/releases), using the
file for your exact unit. You will need to calibrate again.

---

## 7. Your callsign in the top bar (build it yourself)

The published files leave the gold top bar plain. To show your own callsign,
build the firmware on a Linux computer (or a Raspberry Pi). It takes about ten
minutes the first time.

1. Install the compiler and tools (Debian, Ubuntu, Linux Mint):

   ```
   sudo apt install git make gcc-arm-none-eabi libnewlib-arm-none-eabi
   ```

2. Get the source:

   ```
   git clone https://github.com/YOUR-GITHUB-NAME/NanoVNA-POTA-Field.git
   cd NanoVNA-POTA-Field
   ```

   (Use this repository's address: the green **Code** button on its GitHub page.)

3. Build. Put your callsign after `CALLSIGN=`: capital letters, digits and `/`
   only, up to 8 characters.

   **NanoVNA-H4:**

   ```
   make TARGET=F303 DT_FIELD=1 CALLSIGN=N0CALL
   ```

   The file is `build/H4.bin`.

   **NanoVNA-H:**

   ```
   make clean
   make TARGET=F072 DT_FIELD=1 CALLSIGN=N0CALL
   ```

   The file is `build/H.bin`.

   **`DT_FIELD=1` is what makes it POTA Field.** Without it you get plain
   DipStick.

4. Flash it as in [step 6](#step-6-flash-pota-field), using `build/H4.bin` or
   `build/H.bin` in place of the release file name. Always run `make clean`
   between an H4 build and an H build.

If the callsign doesn't fit next to a long screen name, the bar simply leaves
it out on that screen.

---

## 8. Troubleshooting

**`dfu-util -l` shows nothing.**
Another USB cable first (it must carry data). Check the screen is dark (update
mode). On Windows, install the WinUSB driver with Zadig. On Linux, try `sudo`.

**Blank or garbled screen after flashing.**
Probably the wrong file for the unit. Put it in update mode and flash the right
one. Nothing is damaged.

**NO CAL or STARTER in the top bar.**
That range isn't calibrated yet: run **Calibrate** ([step 7](#step-7-calibrate)).

**The SWR jumps around in the field.**
Strong signals nearby (a broadcast station, another operator's transmitter).
Settings → **Sweep: CLEAN** measures more slowly and rejects more of it.

**"No load" with the antenna connected.**
Check the coax and its connectors.

**The H takes a long time to start, or stays black.**
Settings → **About** has a start-up report, kept as long as the unit stays
powered:

| Line | Meaning |
|---|---|
| **Last start** | `OK`, or the step where the start before this one stopped |
| **Reset** | what restarted the unit (power, reset pin, software…) |
| **This start** | how long this start took: normally about **1 second** |
| **Slowest** | the slowest step of this start, normally the screen (0.5 s) |
| **I2C** | bus problems with the generator chip or the audio codec |

If a start is ever slow, **don't switch the unit off**: plug it into USB, open
About, and take a photo of these lines for your bug report.

**Reporting a problem:** open an issue on this repository with your unit (H4 or
H), the POTA Field version (Settings → About), what you did, what you expected,
and what happened. A photo of the screen helps.

---

## 9. What changed from DipStick

For the technically curious. Everything POTA Field adds is switched on by one
build option, `DT_FIELD=1`; without it, the code builds plain DipStick, unchanged
(the DipStick screen tests still pass pixel for pixel).

- **Menus trimmed for the field**: Antenna Check, HF Sweep, Ranged Sweep (H4),
  HF Low and High (H), Cable Check, Calibrate, Instructions, Settings. Tune
  Mode, Multi-band Scan, the separate SWR chart, Saved Results, Smith and R+jX
  charts and Coax Test are left out.
- **The console theme**: drawn with the existing graphics code; the H4 build
  gains a theme, the H's Lite screens are redrawn.
- **Faster sweeps**: 4 kHz measuring bandwidth (FAST), with 1 kHz (CLEAN) as a
  setting. Calibration always at 1 kHz.
- **H4**: HF Sweep 1–30 MHz; Ranged Sweep in 15 MHz slices to 175 MHz with a VHF
  calibration (30–175 MHz); Instructions on the menu; bigger key labels.
- **H: a random black screen at power-on is fixed.** The 2.8" H has no SD card
  fitted, but the start-up still checked for one. With nothing driving the
  shared SPI data line, noise that looked like a card could hold the start in
  the card's retry loop for seconds to minutes. Plugging in USB changed the
  noise and let it carry on. The H build now leaves the SD card code out
  (DipStick's H screens never used it). Alongside:
  - the screen is started with the waits its datasheet asks for, its ID read
    until two reads agree, and it is checked every 2 seconds and restarted if it
    has gone to sleep;
  - the I2C bus is freed at start-up if a chip holds it, and no I2C wait can
    hang the unit;
  - Settings → About has the start-up report.
- **H**: the jog rocker moves the target 2 kHz a click (hold to scroll); ENTER
  TARGET label; HF Low (1.8–15 MHz) and HF High (15–30 MHz); one calibration.

**Status:** tested by WK4DS on one NanoVNA-H4 and one NanoVNA-H (2.8"), and in
DipStick's PC screen simulators. Reports from other units are welcome.

---

## 10. Credits and license

- **POTA Field** by David Saylors, WK4DS.
- **[DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick)** by Dude Tested
  and Friends: the firmware this is built on. Its own README, with its many
  contributors, is kept here as [README-DipStick.md](README-DipStick.md).
- **[NanoVNA-D](https://github.com/DiSlord/NanoVNA-D)** by DiSlord, and the
  original **NanoVNA** by edy555 (Takahide Tamura).

POTA Field is free software under the **GNU General Public License, version 3**
([LICENSE](LICENSE)), like the firmware it comes from. You may use, share and
change it. If you share the firmware, or a changed version, share its source
code too, under the same license. The full source of every release is in this
repository.

There is no warranty. Flashing firmware is at your own risk; keep your backup.

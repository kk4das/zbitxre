# KK4DAS's build of zbitxre

This is Farhan's zbitxre with some additions, for the sBitx v3, and for
the zBitx to try. Most have been offered to him as [pull requests](https://github.com/afarhan/zbitxre/pulls).
Until he has decided on them, you can use them from here.

It is not Farhan's release. **If something goes wrong with it, tell KK4DAS,
not Farhan**, by opening an [issue](https://github.com/kk4das/zbitxre/issues).
Say what you did, what happened, and the mode and band you were on. Never post
your radio key.

## What it adds

- **Recording a contact**, both sides in one file, with RECORD.
- **A voice clip**: record it, hear it, and transmit it, with the three CLIP
  buttons beside RX.
- **DX cluster spots** in a tab beside the controls: tap one to tune to it. It
  is off until you choose a cluster.
- **A fuller logbook**: locator, state, town, name and comments, entries that
  can be opened and edited, and LOOKUP, which fills them in from QRZ.com with
  your own login there. FT8 contacts are looked up by themselves.
- **RADE2 on USB on every band**, as FreeDV 3.0 has it.
- **RADE1, RADE2 and VOIP keep hearing** when you tune across 10 MHz.
- **The crystal's calibration**, `[tcxo] cal` in `hw_settings.ini`, is used.

The buttons and settings are in the [manual](manual/02-modes-and-settings.md).

## What you need

An **sBitx v3 or a zBitx that already runs Farhan's zbitxre**. If yours does not yet,
install his first, from [his page](https://my.sbitx.net/upgrade).

### On a zBitx

**Nobody has used this build on a zBitx yet.** It has been tested as one only
with the hardware stood in for. If you try it, please say how it went, good or
bad.

- What is new is in the **window**, on a monitor or a remote desktop. The front
  panel looks and works as it did.
- Below 10 MHz the front panel shades RADE2 on the wrong side. What is sent and
  heard is right.
- SAVE and WIPE on the front panel's LOG screen may do nothing. That is so in
  Farhan's too, and is [reported to him](https://github.com/afarhan/zbitxre/issues/6).
  Log from the window.
- Building takes longer than on an sBitx.

## Install it

Open a terminal on the radio while it is receiving, and paste:

```bash
curl -fsSL https://raw.githubusercontent.com/kk4das/zbitxre/kk4das-release/setup/kk4das_build.sh | bash
```

It checks the radio, says what it will do, and asks before it changes
anything. Building takes several minutes. When it says it is done, close the
radio program and start it again.

After that, **SET**, then **UPDATE** brings this build's updates.

## Go back to Farhan's

```bash
~/zbitxre/setup/kk4das_build.sh --back
```

Then close the radio program and start it again. UPDATE brings Farhan's
updates again.

Your settings, calibration and logbook stay, both ways. A copy of the
settings and the calibration from before is kept in
`~/zbitxre/data/before_kk4das`.

## Check these first

- **Your frequency.** If your `hw_settings.ini` has a `[tcxo] cal`, this build
  uses it, and your frequency may move a little. Compare it with WWV.
- **Your microphone.** If CLIP REC records only hiss, your microphone's
  amplifier may have power only while transmitting. Holding the PTT does not
  help, because the radio stays in receive while it records.
- **Your first clip.** Send it into a dummy load.

## What has been tried

It is in use on one radio, KK4DAS's own sBitx v3, on a Raspberry Pi 4. There
have been contacts in SSB and RADE2, with the clip sent in both, and spots
from the VE7CC cluster. The logbook has been filled in from QRZ.com. RADE1 has
not been tried in a contact.

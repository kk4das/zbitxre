# KK4DAS's build of zbitxre

This is Farhan's zbitxre with some additions, for the sBitx v3 and the
zBitx. Most have been offered to him as [pull requests](https://github.com/afarhan/zbitxre/pulls).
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
- **FreeDV Reporter**: your station on [qso.freedv.org](https://qso.freedv.org)
  in RADE1 and RADE2, and the others there in a list beside the waterfall: tap one
  to tune to it. It is off until you turn it on.
- **FreeDV's calling frequencies**, a button for each band, in RADE1 and RADE2.
- **Callsigns in RADE2**: yours is sent with your voice, and the one you hear is
  shown, with its strength and how far off tune it is, and put in the log's CALL.
- **RADE2 stations more than 31 Hz off tune** are held, and no longer drop out.
- **RADE2 on USB on every band**, as FreeDV 3.0 has it.
- **RADE1, RADE2 and VOIP keep hearing** when you tune across 10 MHz.
- **COMPRESSION**, a speech compressor for USB and LSB, 0 to 10. It makes your
  voice stronger between its peaks and holds the peaks.
- **NR**, noise reduction, 0 to 10, turns down the steady hiss in USB, LSB, AM, CW
  and CWR.
- **NB**, a noise blanker, takes out clicks such as ignition, in every mode.
- **FREQ CAL**, in SET on the radio's own screen, checks the radio's frequency
  against WWV or CHU and corrects it if you say so. It is mostly for homebrew
  radios; one from HF Signals should not need it.
- **The crystal's calibration**, `[tcxo] cal` in `hw_settings.ini`, is used.

COMPRESSION, NR and NB are off until you set them, and FREQ CAL changes nothing
until you press UPDATE CAL and confirm it.

The buttons and settings are in the [manual](manual/02-modes-and-settings.md).

## What you need

An **sBitx v3 or a zBitx that already runs Farhan's zbitxre**. If yours does not yet,
install his first, from [his page](https://my.sbitx.net/upgrade).

### On a zBitx

One zBitx owner has tried most of what is new in this build, and reported on 30
December 2026:

- **FreeDV Reporter** works.
- **NR** works really well. A setting of 2 or 3 seemed best, and the sound did not
  break up.
- **NB** works, but there was no bad noise there to try it on.
- **COMPRESSION** works well, up to about 5.
- **FREQ CAL** ran, against another transceiver into a dummy load and not against WWV
  or CHU, so how exact it is on a zBitx is not known.
- **The voice clip** played no sound. Why is not known yet. If yours is silent, hold
  the PTT all the while CLIP REC records: some microphones are live only then, and the
  radio does not transmit.

If you try them too, please say how it went, good or bad.

What to know on a zBitx:

- What is new is in the **window**, on a monitor or a remote desktop. The front
  panel looks and works as it did, and does not have COMPRESSION, NR or NB. What
  you set in the window stays in force when you work the radio from the panel.
- **NR and NB are more work for the processor**, and a zBitx's is slower than an
  sBitx's. Turn on one at a time. If the sound breaks up, set NR to 0 or NB to OFF.
- **Try COMPRESSION into a dummy load first.** The transmitter runs warmer with it.
- RADE2 has a little more to do than in Farhan's when it receives. If the speech
  breaks up, say so.
- Below 10 MHz the front panel shades RADE2 on the wrong side. What is sent and
  heard is right.
- **Log from the window.** On the front panel's LOG screen SAVE and WIPE may do
  nothing. That is so in Farhan's too, and is
  [reported to him](https://github.com/afarhan/zbitxre/issues/6). In this build EXCH
  and NR, the number sent, are missing there too.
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
  amplifier may have power only while transmitting, as KK4DAS's did. Holding the
  PTT does not help then, because the radio stays in receive while it records. It
  does help with a microphone that is itself live only with the PTT held.
- **Your first clip.** Send it into a dummy load.
- **COMPRESSION.** Set MIC first, then try 3 to 6, into a dummy load. The peaks may
  read lower on the power meter than with it at 0. The transmitter runs warmer, and
  the noise of the room comes up with your voice.
- **NR.** Try 6, or 2 or 3 on a zBitx. At 10 a weak voice can sound hollow. Set it to 0
  if a program on a computer decodes signals from the radio's sound.
- **NB.** Turn it on for clicks, and off again if it makes no difference. If a very
  strong signal sounds rough, turn it off.
- **FREQ CAL.** Let the radio warm up for half an hour, and test two or three times
  before you change anything. PREVIOUS goes back.
- **Your callsign.** In RADE2 what you have in MYCALLSIGN, in SET, goes out with
  your voice. See that it is right.
- **FreeDV Reporter is public.** With FREEDV_REPORTER ON, in SET, CONNECTIONS, anybody
  can see your callsign, your grid as you typed it in MYGRID, your frequency, when
  you transmit and whom you hear. If it says that the radio's computer needs the
  package glib-networking, paste this in a terminal, and start the radio program again:

  ```bash
  sudo apt-get install glib-networking
  ```
- **The calling frequencies.** They are FreeDV's own list. Some are outside what your
  licence or your country allows: in the United States 7.174 and those on 80 metres
  below 3.800 are not for a General.

## What has been tried

It is in use on KK4DAS's own sBitx v3, on a Raspberry Pi 4. There
have been contacts in SSB and RADE2, with the clip sent in both, and spots
from the VE7CC cluster. The logbook has been filled in from QRZ.com. Other
stations have read its callsign in RADE2, it has been seen on qso.freedv.org, and
RADE2 stations off tune have been held. RADE1 has not been tried in a contact.

COMPRESSION has been used on the air, where a listener liked 6 better than none.
NR is left on at 6. NB sounds good, but whether it has met real clicks is not
known; it has been tested on made-up ones. FREQ CAL has set the crystal from WWV.

What has been tried on a zBitx is [above](#on-a-zbitx).

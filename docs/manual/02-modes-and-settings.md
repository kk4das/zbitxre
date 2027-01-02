# Mode by mode, and the settings

The list on the right of the main screen changes with the mode: it always
has the radio's own controls, and below them those of the mode in use. The
bottom row changes too. This chapter takes the modes one at a time, then
the logbook, SET and CONNECTIONS. Chapter 4 has every control in full.

Pick a mode with **MODE**: a tap or a press steps it through USB, LSB, CW,
CWR, AM, FT8, 2TONE, RADE1, RADE2 and VOIP. Changing the mode always takes
the radio back to receive first.

## Tuning, in every mode

- **The frequency** is changed by the tuning knob, or by the mouse wheel
  over the frequency, the spectrum or the waterfall. **STEP** sets how far
  a notch goes, and the dial moves onto a multiple of it.
- **VFO** chooses VFO A or B. Each keeps its own frequency. On the panel, a
  press of the knob while the frequency is selected also changes VFO.
- **OFFSET** is NORM, RIT or SPLIT, and is shown in red when it is not NORM.
  At **RIT** tuning moves only the receiver, up to 25 kHz either way, while
  the dial stays. At **SPLIT** the radio receives on VFO A and transmits on
  VFO B. It starts at NORM each time, so the radio never comes up with RIT
  on by surprise.
- **The band buttons** go to where you last were on that band. Tapping the
  band you are on steps through four places it remembers.
- **The spectrum** shows 25, 10, 6 or 2.5 kHz around your frequency; a tap
  on it, or on the waterfall, goes to the next width.

### Noise blanker

**NB**, in the list in every mode, takes out clicks: ignition, arcs on a power
line, an electric fence. At OFF, which is how it starts, the sound is as it always
was. Turn it ON when you hear clicks or a harsh buzz, and OFF again if it makes no
difference.

- It works before the receiver, so the volume no longer drops for a click, the
  spectrum and the S meter are without them too, and FT8 decodes through them.
- It does nothing for steady hiss: that is what **NR** is for. The two go well
  together. Nor does it take out the noise of most switching supplies.
- If a signal is very strong, 50 dB or more over the noise, and sounds rough,
  turn NB OFF.
- What you hear is 2.7 ms later. Your sidetone is not delayed, and what you
  transmit is not touched.

## Voice: USB, LSB and AM

![LSB on the 40 metre net, 7.150 MHz](images/window-lsb.png)

The list has **BW**, the width of what you hear: the low edge stays at
300 Hz and BW moves the top edge, from 300 to 3000 Hz. Under it are
**NR**, the noise reduction, **NB**, the noise blanker, and in USB and LSB
**COMPRESSION**, the speech compressor. The bottom row has
**MIC**, the microphone's gain, and **TX** and **RX**.

To talk, hold the microphone's PTT, or tap **TX**; let go, or tap **RX**, to
listen. While the radio transmits, the frequency is shown in red and the
meter shows the power and the SWR.

- **DRIVE** sets the power. The radio scales it for the band, so the same
  DRIVE gives about the same power on every band.
- **MIC** sets how hard your voice drives the transmitter. Raise it until
  the power meter peaks on your speech, and no further.
- **COMPRESSION**, or COMP for short, makes your voice stronger between its peaks, so that it is easier to
  copy, while the peaks stay where they are. At 0 it is off. Set MIC first, then
  try 3 to 6, and up to 10 for a weak path. From 1 up, the peaks are also held
  at a level the transmitter takes cleanly, so on the power meter the peaks may
  read lower than with COMP at 0. The noise of the room comes up with your
  voice, by about as many dB as the number, and the transmitter runs warmer. If
  you call close and loud, turn MIC down: COMP can hold such speech, but it
  sounds rough. It is for USB and LSB only.
- **AM** transmits a carrier with both sidebands, out to 3 kHz either side.
  The carrier alone is a quarter of the power at the peaks of full
  modulation, which is as far as MIC can take it.

### A voice clip

To the right of RX are three buttons for one voice clip, in USB, LSB, AM,
RADE1 and RADE2:

- **CLIP REC** records your microphone, for a minute at most. Tap it again to
  stop. Your voice is drawn where the spectrum was, as it is when you transmit,
  and as tall: set **MIC** by it. The speaker is silent meanwhile, and the PTT does not transmit: if
  your microphone is live only with the PTT held, hold it. A new clip takes
  the place of the last, unless it is shorter than half a second.
- **CLIP HEAR** plays the clip in the speaker, and not on the air.
- **CLIP SEND** transmits the clip, and goes back to receive at its end. It is
  red while it does. **RX** stops it at once. If you press the PTT, the clip
  stops and you are live.

While one of the three is at work it shows the seconds, and a tap on any of
them stops it. The clip is kept when the radio is switched off. It is as loud
on the air as you were when you recorded it: MIC counts then, and DRIVE and
COMP when it is sent. CLIP REC and CLIP HEAR show and play your voice as it is,
without COMP.

### Recording a contact

**RECORD**, the last button of the row, records both sides of a contact in one
file: what you hear while the radio receives, and your voice while it
transmits. Tap it again to stop. It is there in CW too, and a recording goes
on through any change of band or mode.

**SET**, then **RECORDINGS**, on the radio's own screen, lists them. A tap on
one plays it in the speaker and another tap stops it. **DELETE** asks
**SURE?**, and a tap on that deletes the file. Recordings cannot be
transmitted.

The files are in `data/recordings` in the radio's folder, and are named by the
time in UTC, the frequency and the mode: `20261226_143012_14249kHz_USB.wav`. An
hour takes 115 MB, and each hour has a file of its own. Recording stops when
less than 1 GB is free on the drive.

### Noise reduction

**NR**, in the list in USB, LSB, AM, CW and CWR, turns down the steady hiss
under a voice or CW. At 0 it is off, and the sound is as it always was. Try 6.
Higher numbers take away more: the hiss between overs falls by about 6 dB at
3, 11 dB at 6 and 15 dB at 10. A weak voice is turned down a little as well,
and at 10 it can sound hollow; then turn NR down.

- It works on steady noise. Clicks and ignition noise are for **NB**, the noise
  blanker, and neither removes another station.
- It takes a second or two to learn the noise when it is turned on or the
  mode is changed.
- What you hear is 32 ms later than with NR at 0. Your sidetone is not delayed.
- The S meter, the waterfall and the CW reader work from the signal before NR,
  and are the same at any setting.
- A recording, and the sound streamed to a phone or a computer, are as you hear
  them, with NR. If a program on a computer decodes signals from the radio's
  sound, set NR to 0. FT8, JTTY, RADE1 and RADE2 in the radio never use it.

## CW and CWR

![CW on 40 metres, with the macros on the bottom row](images/window-cw.png)

CWR is CW received on the other side of the signal, to step away from
interference.

The list has:

- **BW**, the width of the passband, centred on PITCH;
- **NR**, the noise reduction, described under "Noise reduction" above;
- **WPM**, the keyer's speed, 5 to 50 words a minute;
- **PITCH**, the tone you hear a signal at, and your sidetone;
- **NB**, the noise blanker, described under "Noise blanker" above;
- **SIDETONE**, how loud the sidetone is while you send;
- **CW_DELAY**, how long the radio stays in transmit after your last
  element, before it goes back to receive;
- **CW_INPUT**, what is plugged into the key jack: STRAIGHT, IAMBIC
  (iambic A), IAMBICB (iambic B), BUG, or ULTIMATIC.

**Keying.** Plug a straight key or a paddle into the key jack and set
CW_INPUT to match. The radio goes into transmit as you key, and back to
receive CW_DELAY after you stop. You do not touch TX in CW.

**What the radio copies.** CW read off the air is shown on the status line,
the newest at the right. Tune the signal onto the shaded passband and the
radio reads it. It learns the sender's speed from what it hears, within a
span around WPM, so set WPM near the speed you are listening to.

**Macros.** The bottom row has the first six macros: CQ, RST, End, Call,
QRZ and Chkin with the sample file. Tap one to send it. A touch of the
paddle, or a key typed, stops a macro at once. The macros are in the file
`data/cw.mc` on the radio, one to a line:

```
F1 CQ, cq cq cq de {MYCALL} {MYCALL} {MYCALL} ar k
F2 RST, {CALL} de * ur rst {SENTRST} {SENTRST} kn
```

The word before the comma is the button's label. In the text,
`{MYCALL}` (or `*`) is your callsign, `{CALL}` (or `!`) the other station's
from the logbook's CALL field, `{SENTRST}` your report, `{EXCH}` (or `#`) the
exchange, `{GRID}` your grid.

**Typing: KBD.** **KBD** in the left column brings up the keyboard over
the lower part of the screen, with a box above the keys for what is to be
sent. The column, with ESC, and the CW the radio reads off the air stay in
view.

![KBD in the GTK client: a message waiting in the box, ▶ at its right](images/window-kbd.png)

- KBD opens **paused**. What you type waits in the box, so you can make a
  message up while you listen to the band. The rub-out key, or Backspace
  on a keyboard plugged into the radio, takes back the last letter.
- **▶ (PLAY)**, at the right of the box, starts sending. Each letter leaves
  the box as the radio sends it, and what you type while it plays is sent
  as you type it. The button becomes **❚❚ (PAUSE)**.
- **PAUSE** stops sending after the letter under way. What was not sent
  stays in the box for the next PLAY.
- **ESC** in the column stops sending at once, empties the box and pauses.
- **CLOSE** puts the keyboard away.

A keyboard plugged into the radio types into the box while KBD is up, and
sends straight away, as you type, while it is not.

## FT8

![FT8: the messages copied on the left, the passband on the right](images/window-ft8.png)

In FT8 the spectrum and waterfall give way to the **list of messages** the
radio has copied, newest at the bottom: the second each was sent at, its
strength, and its text. Beside it is the graph and waterfall of FT8's part
of the band, with a red line where your own signal will go.

- A station calling **CQ** is in green.
- A message with **your callsign** in it is in yellow, so an answer stands
  out.
- What **your radio sent** is in red.

**Answering a station.** Tap its message to mark it; the list then holds
still. Tap it again, or press the knob, to answer. The radio then carries
the contact through by itself, and logs it at the end. A mark you leave
alone for thirty seconds is taken off.

**Calling CQ.** Tap **CQ** in the left column. **HALT** stops whatever is
being sent and ends the contact without logging it.

**Where you transmit.** Tap a clear place in the graph to move your pitch
there, or set **TX_PITCH**.

The list has:

- **FT8_SIDETONE**, how loud your own transmission is in the speaker;
- **TX_PITCH**, where in the passband you transmit;
- **FT8_AUTO**: ON answers a station that calls you by itself while no
  contact is under way. It starts OFF, so the radio never transmits on its
  own until you say it may;
- **FT8_REPEAT**, how many times a message is sent unanswered before the
  contact is given up;
- **FT8_TX1ST**, which slots your CQ goes in: ON for :00 and :30, OFF for
  :15 and :45.

How you work FT8 is set in SET: **FT8_OPS** is NORMAL, RUNNING (CQ again and
again, and again after each contact) or POUNCING (you only answer the CQs
you mark), and **FT8_REPLY** is what you send at the end, RR73 or RRR.

The radio needs **MYCALLSIGN** set, and the right time, for FT8. Its clock
is set from the network, or from SET on the panel.

## RADE1 and RADE2

RADE is FreeDV's digital voice made with machine learning: speech that
sounds natural down to a low signal to noise ratio. RADE1 is the first
version, RADE2 the second; both ends of a contact must use the same one, and
the one does not decode the other. Stations with FreeDV 3.0 use RADE2, and
those with FreeDV 2 use RADE1.

RADE2 is on the upper sideband on every band, as FreeDV asks. RADE1 is on the
upper from 10 MHz and on the lower below, as speech is.

You talk as in USB, with the PTT or **TX** and **RX**, and **MIC** on the
bottom row. The list has **SQUELCH**: ON keeps the speaker silent while no
RADE signal is heard; OFF lets the plain sideband through, which helps when
tuning a station in by ear.

While a signal is held the GTK client says above the spectrum how strong it is
and how far off tune, "RADE2: 12 dB -21 Hz". In RADE2, to centre the station,
tune up if the figure is plus and down if it is minus, by so many Hz; up to
some 80 Hz off it is held anyway. A warning, or for ten seconds any other
message, has the line first.

In RADE2 your callsign goes out with your voice, as it does from FreeDV 3.0:
set **MYCALLSIGN** in SET. The callsign of the station you hear is written
above the spectrum in the GTK client, "RADE2 heard: W1AW" and the same figures, about five seconds
into the over, and later if the signal is weak. It stays while the signal
fades and comes back. With MYCALLSIGN empty nothing
is sent. RADE1 has no callsigns here.

### FreeDV Reporter

[qso.freedv.org](https://qso.freedv.org) lists the stations that are on the
air with FreeDV. To be on it, turn **FREEDV_REPORTER** ON in SET, CONNECTIONS,
on the radio's own screen. It is OFF until you do, and stays as you leave it.

**The list is public.** While the radio is in RADE1 or RADE2 it shows your
callsign, your grid as you typed it in MYGRID, your frequency, when you
transmit, and in RADE2 whom you hear and how strongly. Six characters of a
grid place you within a few miles; type four in MYGRID if that is too close.

You are on the list a few seconds after choosing RADE1 or RADE2, and off it when
you leave them, close the GTK client, or turn the switch OFF. **FREEDV_STATUS**,
under the switch, says ON THE LIST when you are, and otherwise why not. If the
FreeDV program is reporting for you on another computer, use one or the other.

While it is ON, the stations on the list are at the left of the screen in RADE1
and RADE2, with the graph and the waterfall smaller beside them. Those on your
band come first, by frequency. Under each callsign is what the station is doing:

- **transmits**, on red;
- **hears W1AW +7 dB**: whom it hears, and how strongly. If it is you it hears,
  that is in yellow, and stays for a minute;
- otherwise its grid.

**Tap a station to tune to it.** The radio goes to its frequency, in RADE1 or
RADE2 as it is, and puts its callsign in CALL for the logbook. The status line
warns you if it is on the sideband the radio does not use. Nothing is tuned while
you transmit. If a station asks you to come to its frequency, the status line says
so, and you decide.

### FreeDV's calling frequencies

In RADE1 and RADE2 the buttons under SQUELCH, at the right, each go straight to
FreeDV's calling frequency on a band, and leave the mode as it is. They are there
whether FREEDV_REPORTER is ON or not. The one you are on is lit. Some bands have
more than one: press again for the next, as from 14.236 to 14.240.

| Band | RADE2 (USB) |
|---|---|
| 80M | 3.800, 3.622, 3.640, 3.690, 3.694 |
| 60M | 5.4035 |
| 40M | 7.174, 7.194 |
| 20M | 14.236, 14.240 |
| 17M | 18.118 |
| 15M | 21.313 |
| 12M | 24.933 |
| 10M | 28.330, 28.720 |

In RADE1 those below 10 MHz are 3 kHz higher, since it is on the lower sideband
there. **Check that your licence allows the one you use.** In the United States
7.174, for one, reaches below 7.175 and is not for a General; 7.194 is.

## VOIP

![VOIP: the switch VOIP and BREAK_IN in the list](images/window-voip.png)

VOIP is talking over the internet, through my.sbitx.net, to every radio
tuned to the same kilohertz as yours: **the dial is the room**. The
transmitter is never keyed in VOIP, and the speaker is silent but for
others speaking. Your radio has to be on line (chapter 3).

The list has:

- **VOIP**: ONLINE puts the radio in the room of its dial. It is kept when
  the radio is switched off, so others can reach you while you are away.
- **BREAK_IN**: ON, as it starts, lets speech over VoIP break in on every
  mode, so you hear the room while you listen to the band. OFF keeps it to
  the mode VOIP alone.

To speak, hold the PTT or tap **TX**: it is **blue** in VOIP, not red, as
your speech goes to the internet and not to the antenna. Who is speaking is
shown on the status line, in any mode, while BREAK_IN is ON.

## 2TONE

2TONE sends two steady tones, 700 Hz and 1900 Hz above the dial, for
testing and measuring the transmitter. Use **TX** and **RX**, and a dummy
load.

## The logbook

![The logbook, with made-up entries](images/window-log.png)

**LOG** opens the logbook. The newest entry is at the top.

To log a contact in CW or on the voice, fill in **CALL** (their callsign),
**SENT** and **RECV** (the reports), and if you like **EXCH** (what they
sent you: a serial number, a grid or a name) and **NR** (what you sent).
**SAVE** writes the entry, with the mode, the frequency and the radio's
time. **WIPE** clears the fields. **?** looks up CALL in the logbook, to see
whether you have worked them before.

In the GTK client a second line has the station's details: **GRID**,
**STATE**, **NAME**, **QTH** and **COMMENT**. An entry needs none of them.
Type them, or let **LOOKUP** at the end of the line fill them in from QRZ;
see "Details from QRZ.com" below.

**In RADE2 the GTK client fills in CALL** with the callsign it hears. Before a
contact it follows whoever is heard. The first station heard after you transmit
is taken to be the one answering you, and stays in CALL until you SAVE or WIPE, or
hear somebody on another frequency. A callsign you type is never replaced, and
nor is CALL once you have filled in a report or a name. Look at CALL before you
SAVE: if another station was heard first after your over, it is that one's. A
station still talking after you saved its entry is not put in again. SENT and RECV
are yours to fill in.

FT8 logs its contacts by itself.

**ADIF** saves the whole logbook, the details too, as a file that logging
programs, LoTW and QRZ read.

The front panel's LOG screen has the first line only. It lists, searches,
logs and deletes, but does not show the details or edit an entry.

### Opening and editing an entry

![An entry, open, with made-up details](images/window-log-entry.png)

In the GTK client, tap an entry to open it: everything about it is on one
page. **CANCEL** goes back to the list, where the search you made stays as
it was.

To change an entry, tick **EDIT** at the top, tap a field and type, then
press **SAVE**. If something is not right, such as a time of 2561, the radio
says so beside the title, and what you typed stays to be put right. EDIT is
not ticked when the radio starts, so that a stray touch changes nothing. It
stays ticked until you take the tick away or the radio is started again.

**DELETE** takes the entry out of the logbook, after asking. It works
whether or not EDIT is ticked. On the front panel, entries are deleted from
the LOG screen.

The first time the radio opens a logbook from before the details were
added, it keeps a copy of it, `~/zbitxre/data/sbitx.db.before-details`.

### Details from QRZ.com

![The page for the QRZ login](images/window-log-qrz.png)

The GTK client can fill in the details from QRZ.com. It needs an account
there; without a subscription QRZ leaves some of the details out. Press
**SETUP** at the top of the logbook, type your user name and password, and
press **SAVE AND TEST** beside them, which looks up your own callsign to see that the
login is good. The password is dots; tick **SHOW** to see it as you type. A
password already saved is never shown. **FORGET** deletes the login.

- **LOOKUP** asks about the callsign in CALL. An entry already in the
  logbook has a LOOKUP on its page too, for when EDIT is ticked. Nothing is
  in the logbook until you press SAVE.
- **FT8 contacts are looked up by themselves** once logged, while the GTK
  client is running; the logbook need not be open. If QRZ cannot be reached
  they wait, and are filled in later. FT8 contacts from before the details
  were added are left alone; LOOKUP does those.
- Only empty fields are filled. What you typed, or heard on the air, stays.
- If the station may be away from home, only the name is filled in: that is
  so for a callsign with a stroke, such as W1AW/4, and when the grid heard
  is not the one QRZ has.
- Accents are left off: José becomes Jose.

The password is kept on the computer the GTK client runs on, in
`~/.config/zbitx/qrz.ini`, as plain text that only your account there can
read. It is sent to QRZ and to nobody else, not even to the radio.

The same page has a box for a key from [HamQTH.com](https://www.hamqth.com),
a callbook that is free to all who register. Make the key in your account
there, under **Apps and API keys**, copy it, and press **PASTE** and then
**SAVE AND TEST**. So far the key can only be tried on this page; LOOKUP and
FT8 still ask QRZ alone. It is kept as the password is, in
`~/.config/zbitx/hamqth.ini`.

### On the front panel

In CW, the front panel's LOG screen also has the CW macros, to send while
you log, and **STOP**, which stops what is being sent.

![The logbook on the front panel](images/panel-log.png)

## SET

![SET](images/window-set.png)

**SET** opens the station's settings. Rows that open something, a
keyboard, a question or another screen, end in an arrow, **›**; the others
change where they are.

- **MYCALLSIGN** and **MYGRID**, your callsign and locator;
- **WIFI**, the network the radio is on. A press lists the networks it
  hears and joins the one you choose (chapter 1, "Join your WiFi"). In the
  GTK client it is there only on the radio's own screen;
- **UPDATE**, which brings the radio up to the newest zbitxre; see
  chapter 3;
- **FT8_OPS** and **FT8_REPLY**, how FT8 is worked;
- **FREQ CAL**, which checks the radio's frequency against WWV and corrects it;
  see below. It is only on the radio's own screen;
- **CONNECTIONS**, the next screen.

The front panel's SET also has **Date/Time**, to give the radio the time
when it has none from the network, the panel's firmware version, and
**BOOTSEL**, which, after asking, makes the panel a USB drive to copy new
firmware onto, with a USB cable in the micro-USB port marked CAT. Updates do not need it: they give the
panel its firmware by themselves.

![SET on the front panel](images/panel-set.png)

![The front panel's WiFi screen: the networks heard, the strongest first](images/panel-wifi.png)

## FREQ CAL

![FREQ CAL, after a test](images/window-freq-cal.png)

Every frequency in the radio comes from one crystal, and FREQ CAL finds what
that crystal really is. It listens to a carrier whose frequency is known, says
how far off the radio is, and corrects it if you say so. **SET**, then **FREQ
CAL**, on the radio's own screen.

Let the radio warm up for half an hour first.

1. **REFERENCE** opens a list: WWV on 2.5, 5, 10, 15 and 20 MHz, CHU on 3.330,
   7.850 and 14.670 MHz, and **TINYSA** and **OTHER**, for a frequency you type
   in MHz. Use the highest one that is strong and steady where you are.
2. **TEST** goes to that frequency and listens for a minute. You hear it in the
   speaker, so you can tell WWV from something else. Press TEST again to stop.
3. **RESULT** says how far off the radio reads, how strong the carrier was, and
   how steady: "reads 5.2 Hz high (0.52 ppm); 55 dB, ±0.08 Hz". Nothing has been
   changed so far.
4. **UPDATE CAL** shows the crystal it would set. Press it, and again at
   **SURE?**. It is used at once and kept.
5. **TEST** again, to see that it is right.

**PREVIOUS** goes back to the crystal before, also after a restart, and
pressing it once more undoes that.

Leaving the page puts the radio back where it was. It does not transmit from the
first TEST until you leave. If you or another client tunes it meanwhile, the
test ends.

**How good it is.** The ionosphere moves WWV by a few tenths of a hertz, and
sometimes by a hertz or more, so a change of 1 or 2 Hz is not worth making. Test
two or three times, and on two frequencies, and update only if they agree.

**The sound card has a clock of its own**, and it may be 200 parts per million
off, which moves everything you hear by 5 Hz. The test times it by the Pi's
clock and allows for it, so RESULT is about the crystal alone. Have the Pi on
the network, so that its clock is right. UPDATE CAL does not remove those few
hertz from what you hear.

**A signal generator, such as a tinySA**, is steady but may not be where it says.
Its own crystal may be worse than the radio's, and it can only move in steps of
tens of hertz: KK4DAS's was 24 Hz high at 10 MHz. So set the crystal by WWV, and
use the generator to see that the test works, or to learn how far off it is. **Take the antenna off first**:
if WWV is heard on the same frequency the test has both, and cannot tell apart
two carriers less than 20 Hz from each other. Give the generator an unmodulated
carrier at its lowest output, through an attenuator, into the antenna socket.
Choose **TINYSA** in REFERENCE and type the frequency. **Never connect a transmitter to the antenna socket**; one in the same
room, into a dummy load, is loud enough.

When a test is of no use it says why, and UPDATE CAL offers nothing:

- **too weak**: try another frequency, or another time of day;
- **another carrier near it**: it cannot tell which is the right one;
- **not steady**: the generator is warming up, or the band is disturbed;
- **too strong**: turn the generator down, or IF;
- **sound card not timed: test again**: the Pi was too busy during the test;
- **too far off: is the reference right?**: more than 10 parts per million from
  the crystal in use. Check the frequency you typed.

Each result is printed in the radio's terminal, and kept in `/tmp/sdr.out` until
the Pi is restarted. It ends with where the carrier was from, as you chose it in
REFERENCE: WWV, CHU, TINYSA or OTHER.

The crystal is kept in `data/hw_settings.ini`, as `cal` under `[tcxo]`, and the
file as it was before the last change in `data/hw_settings.ini.before_cal`.

## CONNECTIONS

![CONNECTIONS, with a made-up key](images/window-connections.png)

CONNECTIONS is what the radio has to do with the world outside it:

- **RADIO_KEY**, at the top: the radio's key for my.sbitx.net, twelve
  letters in fours such as `abcd-jklm-wxyz`. You type it at the website
  once, to add the radio. A press asks whether to make a **NEW KEY**, for
  when the old one has gone where it should not; the new key then has to be
  typed in at the website;
- **REMOTE**: ON lets the radio be operated from my.sbitx.net;
- **STREAMING**: ON lets anyone listen to the radio on the map, and see what
  it copies in FT8;
- **BLUETOOTH**: ON plays the radio's sound into a paired Bluetooth
  earphone or speaker;
- **CAT**: ON lets other programs on your network set the frequency and
  mode and key the radio, through Hamlib's NET rigctl;
- **FREEDV_REPORTER**: ON puts you on the public list at qso.freedv.org while
  you are in RADE1 or RADE2 (see FreeDV Reporter, above). It and
  **FREEDV_STATUS** are only on the radio's own screen.

Under the switches are what the radio has to say of each, which can be read
but not changed: **REMOTE_STATUS** (ONLINE and the radio's name when all is
well), **VOIP_STATUS**, **BLUETOOTH_STATUS**, **SOUND_CARD_STATUS** and
**CAT_STATUS**.

REMOTE and STREAMING start ON on a new radio. CONNECTIONS is set at the
radio only: the remote GTK client and the web page do not show it.

# ESP32 Bluetooth Audio Receiver

**Status:** Draft — Pending Review  
**Initiated:** 2026-12-20

## Objective
Develop a compact Bluetooth stereo audio receiver for a Toyota JZX100 Mark II with an existing AUX input. The receiver should automatically reconnect to a previously paired phone when the ignition accessory circuit is energized, enabling music playback without manually pairing on every trip or modifying the stereo.

## Proposed direction
Use an original ESP32-WROOM-32E (Bluetooth Classic A2DP sink) and an external PCM5102A I²S stereo DAC. Evaluate a protected, galvanically isolated DC/DC supply and local filtering to prevent ground-loop interference and alternator whine without adding transformers in the audio signal path. The AUX connection should be the only intentional reference to the vehicle ground on the isolated side. Prototype with commercial modules before perfboard integration; consider a custom KiCad PCB after validation.

## Project records
- [System requirements — draft](requirements.md)

## Current focus
Requirements review in accordance with the [Engineering Guide](../../ENGINEERING_GUIDE.md). Initial electronics budget estimate: $33–48, excluding any additional installation costs; component selection and actual cost remain TBD. No hardware, firmware or test results are claimed.

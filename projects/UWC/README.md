# Universal Wireless Controller (UWC)

**Status:** Draft — Pending Review  
**Initiated:** 2026-12-17

## Objective
Develop a reusable programmable controller from a white Xbox Series X/S controller, using an ESP32-S3 and standard offline Wi-Fi, Bluetooth LE and USB interfaces. The controller is independent of any specific vehicle or receiver manufacturer.

## Proposed direction
Retain the original shell, top input PCB, factory controls, USB-C connector, illuminated Xbox power button and existing rechargeable battery packs, subject to electrical compatibility. Replace the bottom processing PCB using the XBX-NRF design as a mechanical and electrical reference. Prototype externally on development boards/perfboard before designing a custom KiCad PCB. Evaluate two removable 2.4 GHz antennas with switched diversity against a single-antenna baseline. Configure via the original USB-C port; no onboard display, LoRa, ESP-NOW or custom charging circuit.

## Project records
- [System requirements — draft](requirements.md)
- [XBX-NRF reference project](https://github.com/zuidec/xbx-nrf)

## Current focus
Requirements review, followed by donor hardware characterization and reference design review in accordance with the [Engineering Guide](../../ENGINEERING_GUIDE.md). No capabilities have been verified. Target cumulative development budget: approximately $125, subject to actual component costs and PCB revisions.

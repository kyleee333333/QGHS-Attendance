# QGHS CONNECT — Two R307 feature update

This branch adds the new interface at [connect-v2.html](connect-v2.html) and a two-sensor ESP32 UART diagnostic scaffold.

## Sensor configuration
- Exactly 2 × R307.
- Sensor 1 = entrance.
- Sensor 2 = exit.
- ESP32 DevKit V1, separate hardware UART channels.
- Example UART pin map: S1 RX16/TX17; S2 RX26/TX27. Confirm board pin availability and exact sensor pinout/voltage/logic-level requirements before connecting. Do not rely on wire colors.
- No 74HC4067 multiplexer is required for this two-UART arrangement.
- Fingerprint templates remain on sensor modules. The web application must receive only verified template IDs and station metadata, never fingerprint images or templates.

## Features in the interface
Dashboard; student directory with LRN, grade/section, guardian details and profile-photo upload; two-station entrance/exit attendance; alternative verification workflow; attendance history; student portal preview; attendance-based early-warning/dropout-risk indicators; intervention and follow-up tracker; CSV import/export; device settings.

## Demo limitations
The HTML page currently stores demo records in browser localStorage. Fingerprint enrollment and attendance are simulations. The firmware file is a UART diagnostic scaffold only; it does not yet perform fingerprint matching, enroll templates, authenticate a device, or send events to a backend. The portal is an administrator preview, not a secure student login. The risk indicator is a simple explainable screening aid, not a validated AI model.

## Production requirements
Before using real students, implement secure accounts and roles, per-student portal authorization, a persistent database, authenticated sensor-to-server API, HTTPS, audit trails, access controls, backups, retention/deletion procedures, and a reviewed privacy/security plan. School staff must verify risk flags and decide supportive interventions; automated scores must not determine student outcomes. Obtain school approval and comply with applicable student privacy rules.

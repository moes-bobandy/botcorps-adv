# PLASMAadv v0.1.0 firmware (built, not flashed, not uploaded)

Target: M5Stack Cardputer ADV (ESP32-S3), built-in 240x135. BLE HID gamepad named "PLASMAadv" to the MyPlasm Windows PC.
Bin: /workspace/bins/plasmaadv/PLASMAadv-v0.1.0-app.bin (app-only, image magic 0xE9, 758048 B).

## Libraries
- M5Cardputer 1.1.1: Keyboard::begin picks TCA8418KeyboardReader when board == board_M5CardputerADV (utility/Keyboard/Keyboard.cpp:23), so the ADV keyboard is handled by the library.
- M5Unified 0.2.21 (detects board_M5CardputerADV), M5GFX 0.2.28.
- ESP32-BLE-Gamepad 0.8.0 + NimBLE-Arduino 2.6.0 from /workspace/plasma-cyd-remote/test-ble/libraries (the PLASMAcyd set).
- Arduino core esp32:esp32 3.3.13, FQBN esp32:esp32:m5stack_cardputer.
- UI helpers: BOTcorps v1.2.37 src (commit 5049370), copied to src/lvsrc. Two identifier renames only (RED -> PA_RED, TX -> PA_TX) to avoid M5GFX name clashes; gate still 0 px.

## BLE map (MyPlasm PLAN.md section 2, same HID choices as PLASMAcyd)
- left stick X/Y + hat = XY jog: , / . ;
- right stick Rz = Z: [ up, ] down
- SELECT 200 ms pulse = XY zero: O
- START held while ENTER held; ENTER released before 2 s = short START (200 ms pulse) = STOP; ESC (the key labelled esc, sends backtick) or SPACE = 200 ms START pulse = STOP
- L1 (BUTTON_5) = plasma, held while plasma is toggled on with L
- L2 (brake axis) = Z=0 while P held
- R1 (BUTTON_6) = max speed, R2 (accelerator) = 10%, sent while jogging, mode set by M / N
- K toggles the key map screen
- Key release returns sticks to centre. Disconnect clears state; nothing is sent while disconnected; reconnect sends a neutral report.

## UI
- Torch position is dead-reckoned: 2.0 in/s at 100%, 0.2 in/s at 10%, diagonal scaled by 1/sqrt(2), clamped to 120 x 60 in. Estimate only.
- Live trail recorded while auto-running with plasma on, kept after STOP, cleared by XY zero.
- Link state from bleGamepad.isConnected().
- Rain frozen at the mock phase (lv_now 2400).

## Gate
gate/gate_vs_rev0.3.txt: host render of the 12 gate states through src/plasmaadv_ui.h vs rev0.3 frames = 0 px each.

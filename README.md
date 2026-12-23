# PI Metal Detector: NUCLEO-F302R8 Serial Firmware

This sketch restores the detector for the **ST NUCLEO-F302R8**. It uses the
original STM32 Timer2 input-capture design, but has no LED strip, buzzer, or
rotary encoder. Serial Monitor prints a baseline-relative 0-100% reading once
per second.

## Wiring

| Nucleo pin | Connect to | Behaviour |
| --- | --- | --- |
| **PB8** | Coil-driver control input | Idle HIGH; driven LOW for 120 us per pulse |
| **PA0** | Conditioned response signal | Rising then falling 3.3 V logic pulse |
| **GND** | Front-end and driver ground | Common reference |

PA0 must receive a conditioned 0-3.3 V digital pulse. Never connect it to the
raw coil waveform, MOSFET drain, or a 5 V output. PB8 controls a transistor or
MOSFET driver input; it must not drive the coil directly.

## Behaviour

At boot, the sketch measures 20 valid no-target response pulses to establish a
baseline. Keep metal away from the coil during that time. Each later report
averages 20 captures and prints, for example:

```text
Detection: 43% | response: 128 ticks | baseline: 121 ticks | delta: 7 ticks
```

The percentage is relative signal strength, not calibrated depth, size, or
metal type. `FULL_SCALE_TICKS` in `detector_main.ino` controls sensitivity:
the default 16 Timer2 ticks above baseline is 100%. Increase it for a less
sensitive reading; decrease it for a more sensitive reading.

## Upload

1. Open `Code/metal_detector/detector_main/detector_main.ino` in Arduino IDE.
2. Select **Nucleo-64** / **Nucleo F302R8** in the STM32 board family used by
   your original reference code.
3. Select the Nucleo's upload port or ST-LINK programmer.
4. Open Serial Monitor at **115200 baud** after upload.

If no PA0 response is received within 2 ms after a coil pulse, the report says
`Detection: unavailable`. Check the coil driver, analogue front end, PA0
wiring, and common ground.

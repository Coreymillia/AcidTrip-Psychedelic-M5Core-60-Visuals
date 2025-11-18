# Installation Guide

## Prerequisites

- M5Stack Core ESP32 device
- USB cable
- Python 3.x (for esptool)
- OR PlatformIO IDE/CLI

## Option 1: Flash Pre-built Binary

1. Install esptool if not already installed:
```bash
pip install esptool
```

2. Connect M5Stack Core to your computer via USB

3. Flash the firmware:
```bash
esptool.py --chip esp32 --port /dev/ttyUSB0 --baud 921600 \
  write_flash -z 0x1000 .pio/build/m5stack-core-esp32/bootloader.bin \
  0x8000 .pio/build/m5stack-core-esp32/partitions.bin \
  0x10000 .pio/build/m5stack-core-esp32/firmware.bin
```

**Note:** Change `/dev/ttyUSB0` to your actual port:
- Linux: Usually `/dev/ttyUSB0` or `/dev/ttyACM0`
- macOS: Usually `/dev/cu.usbserial-*`
- Windows: Usually `COM3`, `COM4`, etc.

## Option 2: Build and Upload with PlatformIO

1. Install PlatformIO Core or IDE

2. Navigate to project directory:
```bash
cd /home/coreymillia/Documents/CoreScreens
```

3. Build the project:
```bash
pio run
```

4. Upload to device:
```bash
pio run -t upload
```

5. Monitor serial output (optional):
```bash
pio device monitor
```

## First Run

1. After flashing, the device will restart automatically
2. You should see "PLASMA" displayed briefly, then the plasma effect starts
3. Use the buttons to test:
   - **Button A** (left): Previous visual
   - **Button B** (center): Toggle auto-change
   - **Button C** (right): Next visual

## Troubleshooting

### Device not found
- Check USB cable connection
- Try a different USB port
- Make sure device drivers are installed
- Press the reset button on M5Stack

### Upload fails
- Try lower baud rate: `--baud 115200`
- Hold the download button during upload
- Verify correct port selection

### Blank screen
- Check device is powered on
- Try adjusting brightness in code
- Press reset button

## Building a Merged Binary

To create a single merged binary for distribution:

```bash
esptool.py --chip esp32 merge_bin -o CoreScreensavers_v1.0_MERGED.bin \
  --flash_mode dio --flash_freq 80m --flash_size 4MB \
  0x1000 .pio/build/m5stack-core-esp32/bootloader.bin \
  0x8000 .pio/build/m5stack-core-esp32/partitions.bin \
  0x10000 .pio/build/m5stack-core-esp32/firmware.bin
```

Flash merged binary:
```bash
esptool.py --chip esp32 --port /dev/ttyUSB0 --baud 921600 \
  write_flash -z 0x0 CoreScreensavers_v1.0_MERGED.bin
```

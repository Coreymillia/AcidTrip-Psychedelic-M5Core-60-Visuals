# M5Core Psychedelic AcidTrip Screensavers

Multi-visual psychedelic screensaver project for M5Stack Core ESP32 with **60 ULTIMATE visual effects!**

🎉 **LEGENDARY COLLECTION** - 60 unique visual modes including 9 never-before-seen hybrid effects!

## Features

- **60 Visual Modes - Complete Collection:**

### Classic Effects (1-7)
  1. 🌊 Plasma Field - Rainbow interference patterns
  2. 💚 Matrix Rain - Falling characters effect
  3. 🔥 Fire - Realistic flame simulation
  4. 🎨 Kaleidoscope - Geometric patterns
  5. ⚽ Bouncing Balls - Classic screensaver with colorful balls
  6. 🌀 Spirals - Triple rotating spirals
  7. 🌊 Waves - Sine wave interference

### Fractals (8-18)
  8. 🔺 Sierpinski Triangle - Chaos game fractal
  9. 🎭 Mandelbrot Set - Animated zoom fractal
  10. 🌟 Julia Set - Rotating fractal parameters
  11. 📐 Retro Geometry - Pulsing rotating squares
  12. ✨ Starfield - 3D perspective star warp
  13. 🧬 DNA Helix - Double helix animation
  14. 💎 Neon Rain - Cyberpunk neon drops
  15. ⛈️ Heavy Rain - Intense storm effects
  16. 🔮 Micro Dots - Wave pattern grid
  17. 💧 Raindrops - Calm gentle rain
  18. 🐉 Dragon Curve - L-system fractal

### Advanced Effects (19-22)
  19. 🌀 Tunnel - 3D perspective tunnel
  20. 〰️ Lissajous Curves - Mathematical curves
  21. 🎆 Fireworks - Particle explosions
  22. ⚡ Lightning - Thunderstorm bolts (removed due to crash)

### Psychedelic/Generative (23-27)
  23. 🌀💫 Hypno-Vortex - Polar Perlin flowfield
  24. 🌋 Voronoi Lava - Morphing lava cells
  25. 🌈 Aurora - Northern Lights curtains
  26. 🎯 Moiré Mandala - Rotating interference patterns
  27. 〰️💍 Interference Rings - Colliding ripples

### Art/Aesthetic (28-32)
  28. 📺 CRT Vector Beam - Glowing persistence trails
  29. 💚 Laser Show - Lissajous beam patterns
  30. 💨 Smoke Trails - Drifting wisps
  31. 🎨 Glitch Art - Cyberpunk corruption
  32. 🖌️ Watercolor Bloom - Ink diffusion

### Mathematical/Science (33-37)
  33. 🔮 Quasicrystal - Alien symmetries
  34. 🕸️ Hyperbolic Grid - Non-Euclidean space
  35. 🌀 Strange Attractor - Chaotic systems
  36. 🧬 Cellular Automata - Brian's Brain
  37. ❄️ Crystal Growth - Fractal snowflakes

### Optimized (38-42)
  38. 🌌 Quantum Tunnels - Feedback loop wormhole
  39. ✨ Fractal Sparks - Attractor particles
  40. 🔷 Voronoi Bloom - Moving seed cells
  41. 🌌 Perlin Nebula - Gaseous clouds
  42. 🎨 Fractal Mosaic - Tiled Julia sets

### More Effects (43-50)
  43. ❄️ Snowfall - Gentle falling particles
  44. ☄️ Meteor Shower - Streaking meteors
  45. ⬡ Hexagon Grid - Animated hex patterns
  46. 〰️ Sine Waves Grid - Overlapping waves
  47. 🌈 RGB Shift - Chromatic aberration
  48. 📺 TV Static - Old TV noise
  49. ⛲ Particle Fountain - Upward spray
  50. 🌈 Color Cycle Bars - Rotating bars

### 🔥 HYBRID SET 1 - Nature Fusion (51-53)
  51. 🔥🌈 **Aurora Fire** - Flames with northern lights colors
  52. ☄️🌊 **Meteor Plasma** - Meteors distort plasma fields
  53. ❄️💚 **Snow Matrix** - Matrix snowflakes with aurora glow

### 🔥 HYBRID SET 2 - Fractal Fusion (54-56)
  54. 🔥🌀 **Julia Fire** - Julia set boundaries made of flames
  55. ⚡📐 **Mandelbrot Lightning** - Lightning traces Mandelbrot edges
  56. 🐉🧬 **Dragon DNA** - Dragon curve morphs into DNA helix

### 🔥 HYBRID SET 3 + FINALE (57-60)
  57. 🌌⭐ **Voronoi Starfield** - Voronoi cells filled with stars
  58. 🎆🌀 **Firework Tunnel** - 3D tunnel from fireworks
  59. 🔥💨 **Smoke Lava** - Lava cells emit smoke trails
  60. 🎮🟦 **TETRIS RAIN** - Falling Tetris pieces! (All 7 tetrominos)

- **Controls:**
  - Button A: Previous visual
  - Button B: Toggle auto-change mode (30s intervals)
  - Button C: Next visual

## Hardware

- M5Stack Core ESP32
- 320x240 IPS display
- 3 physical buttons

## Performance

- **RAM Usage:** 31.1% (102KB / 327KB) - Optimized for 60 effects!
- **Flash Usage:** 34.2% (448KB / 1.3MB)
- **Frame Rate:** ~50 FPS (20ms delay)
- **Visual Modes:** 60 TOTAL - 9 unique hybrids never seen before!

## Installation

### Method 1: Flash with M5Burner (Recommended)
Use the JSON package for easy installation:
- `CoreScreens-v5.0-60EFFECTS-MERGED.json`
- `CoreScreens-v5.0-60EFFECTS-MERGED.bin`

### Method 2: Flash with esptool
```bash
esptool.py --chip esp32 --port /dev/ttyUSB0 --baud 921600 \
  write_flash -z 0x10000 M5Core_Screensavers_v5.0_60EFFECTS.bin
```

### Method 2: PlatformIO Upload
```bash
pio run -t upload
```

## Building from Source

```bash
pio run
```

## Available Binaries

- `M5Core_Screensavers_v1.0_STARTER.bin` - Initial starter version (465KB)
- `M5Core_Screensavers_v2.0_22EFFECTS.bin` - 22-effect version (477KB)
- `M5Core_Screensavers_v3.0_37EFFECTS.bin` - 37-effect version (486KB)
- `M5Core_Screensavers_v4.0_50EFFECTS.bin` - 50-effect version (494KB)
- `M5Core_Screensavers_v5.0_60EFFECTS.bin` - **ULTIMATE 60-effect version (438KB)** ⭐
- `CoreScreens-v5.0-60EFFECTS-MERGED.bin` - M5Burner package with bootloader (502KB)

## Project Structure

```
CoreScreens/
├── platformio.ini      # PlatformIO configuration
├── src/
│   └── main.cpp       # Main source code with all 22 visual effects
├── README.md          # This file
├── CHANGELOG.md       # Version history
├── INSTALLATION.md    # Detailed installation guide
└── *.bin             # Compiled binaries
```

## Based On

This project combines visual concepts from:
- Original screensavers project (Raspberry Pi/Waveshare)
- Psychedelic-AtomS3 conversion
- Psychedelic-M5StickC-Plus2
- Hector-Audio-M5Core (template)
- Heavy Psychedelic Research

## Version

**v5.0** - 🏆 ULTIMATE 60 Visual Effects Release (November 18, 2024)

### What's New in v5.0:
- 🎉 **60 total visual modes** - Ultimate collection!
- 🔥 **9 Unique Hybrid Effects** never seen before on microcontrollers
- 🎮 **Tetris Rain** - Falling tetrominos with all 7 pieces
- 🌌 **Advanced particle systems** - Voronoi Starfield, Firework Tunnel
- 📦 **M5Burner package** - Easy installation with JSON config
- 💪 **Still optimized** - Only 31% RAM, 34% Flash!

## License

MIT License

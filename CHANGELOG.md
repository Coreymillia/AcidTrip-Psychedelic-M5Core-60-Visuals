# Changelog

All notable changes to this project will be documented in this file.

## [2.0] - 2024-11-18

### Added - 22 VISUAL EFFECTS! 🎉
- Plasma field visual effect
- Matrix rain visual effect with falling characters
- Fire effect with realistic heat propagation
- Kaleidoscope geometric pattern effect
- Bouncing Balls - Classic screensaver with colorful balls
- Spirals - Triple rotating spirals
- Waves - Sine wave interference patterns
- Sierpinski Triangle - Chaos game fractal algorithm
- Mandelbrot Set - Animated zoom fractal
- Julia Set - Rotating fractal parameters
- Retro Geometry - Pulsing rotating squares (retro vibes!)
- Starfield - 3D perspective star warp with motion trails
- DNA Helix - Double helix rotation with base pairs
- Neon Rain - Cyberpunk green/blue neon drops with glow
- Heavy Rain - Intense storm with wind and splashes
- Micro Dots - Wave pattern grid animation
- Raindrops - Calm gentle rain with ripples
- Dragon Curve - L-system fractal generation
- Tunnel - 3D perspective checkerboard tunnel effect
- Lissajous Curves - Parametric mathematical curves with changing frequencies
- Fireworks - Full particle system with gravity and explosions
- Lightning - Dramatic thunderstorm with branching bolts (fixed freeze issue)

### Fixed
- Lightning effect infinite loop causing device freeze
- Replaced unsafe while loop with bounded for loop
- Added proper iteration limits and constrain() calls

### Technical
- Built with PlatformIO
- Uses M5Stack library v0.4.6
- Optimized for 320x240 IPS display
- ~422KB firmware size (32.2% of flash)
- 13.3% RAM usage (43.4KB)
- Frame rate: ~50 FPS

## [1.0.0] - 2024-11-18

### Added
- Initial release for M5Stack Core ESP32
- Plasma field visual effect
- Matrix rain visual effect with falling characters
- Fire effect with realistic heat propagation
- Kaleidoscope geometric pattern effect
- Button controls for manual mode switching
- Auto-change mode with 30-second intervals
- Mode indicators on screen

### Technical
- Built with PlatformIO
- Uses M5Stack library v0.4.6
- Optimized for 320x240 IPS display
- ~400KB firmware size
- 8.7% RAM usage

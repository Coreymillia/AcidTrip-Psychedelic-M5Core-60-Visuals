#include <M5Stack.h>

// Visual mode enumeration
enum VisualMode {
  PLASMA = 0,
  MATRIX_RAIN,
  FIRE,
  KALEIDOSCOPE,
  BOUNCING_BALLS,
  SPIRALS,
  WAVES,
  SIERPINSKI,
  MANDELBROT,
  JULIA,
  RETRO_GEOMETRY,
  STARFIELD,
  DNA_HELIX,
  NEON_RAIN,
  HEAVY_RAIN,
  MICRO_DOTS,
  RAINDROPS,
  DRAGON_CURVE,
  TUNNEL,
  LISSAJOUS,
  FIREWORKS,
  LIGHTNING,
  HYPNO_VORTEX,
  VORONOI_LAVA,
  AURORA,
  MOIRE_MANDALA,
  INTERFERENCE_RINGS,
  CRT_VECTOR,
  LASER_SHOW,
  SMOKE_TRAILS,
  GLITCH_ART,
  WATERCOLOR,
  QUASICRYSTAL,
  HYPERBOLIC_GRID,
  STRANGE_ATTRACTOR,
  CELLULAR_AUTOMATA,
  CRYSTAL_GROWTH,
  QUANTUM_TUNNELS,
  FRACTAL_SPARKS,
  VORONOI_BLOOM,
  PERLIN_NEBULA,
  FRACTAL_MOSAIC,
  SNOWFALL,
  METEOR_SHOWER,
  HEXAGON_GRID,
  SINE_WAVES_GRID,
  RGB_SHIFT,
  TV_STATIC,
  PARTICLE_FOUNTAIN,
  COLOR_CYCLE_BARS,
  AURORA_FIRE,
  METEOR_PLASMA,
  SNOW_MATRIX,
  JULIA_FIRE,
  MANDELBROT_LIGHTNING,
  DRAGON_DNA,
  VORONOI_STARFIELD,
  FIREWORK_TUNNEL,
  SMOKE_LAVA,
  TETRIS_RAIN,
  NUM_MODES
};

VisualMode currentMode = PLASMA;
unsigned long lastModeChange = 0;
const unsigned long AUTO_CHANGE_INTERVAL = 30000; // 30 seconds
bool autoChange = false;

// Display dimensions
const int SCREEN_WIDTH = 320;
const int SCREEN_HEIGHT = 240;

// Color helpers
uint16_t rainbow(byte value) {
  byte third = 85;
  if (value < third) {
    return M5.Lcd.color565(value * 3, 255 - value * 3, 0);
  } else if (value < third * 2) {
    value -= third;
    return M5.Lcd.color565(255 - value * 3, 0, value * 3);
  } else {
    value -= third * 2;
    return M5.Lcd.color565(0, value * 3, 255 - value * 3);
  }
}

// ============ PLASMA EFFECT ============
void drawPlasma() {
  static float phase = 0;
  phase += 0.03;
  
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      float value = sin(x * 0.04 + phase) + 
                    sin(y * 0.03 + phase * 0.7) +
                    sin((x + y) * 0.02 + phase * 1.3);
      
      byte color = (value + 3) * 42;
      M5.Lcd.fillRect(x, y, 2, 2, rainbow(color));
    }
  }
}

// ============ MATRIX RAIN EFFECT ============
#define MAX_DROPS 40
struct Drop {
  int x;
  int y;
  int speed;
  int length;
  bool active;
};

Drop drops[MAX_DROPS];

void initMatrixRain() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < MAX_DROPS; i++) {
    drops[i].active = false;
  }
}

void drawMatrixRain() {
  M5.Lcd.fillScreen(TFT_BLACK);
  
  for (int i = 0; i < MAX_DROPS; i++) {
    if (!drops[i].active && random(100) < 5) {
      drops[i].x = random(SCREEN_WIDTH / 8) * 8;
      drops[i].y = 0;
      drops[i].speed = random(2, 6);
      drops[i].length = random(10, 25);
      drops[i].active = true;
    }
    
    if (drops[i].active) {
      // Draw trail
      for (int j = 0; j < drops[i].length; j++) {
        int yPos = drops[i].y - j * 8;
        if (yPos >= 0 && yPos < SCREEN_HEIGHT) {
          byte brightness = 255 - (j * 255 / drops[i].length);
          M5.Lcd.setTextColor(M5.Lcd.color565(0, brightness, 0));
          M5.Lcd.setCursor(drops[i].x, yPos);
          M5.Lcd.print((char)random(33, 126));
        }
      }
      
      drops[i].y += drops[i].speed;
      
      if (drops[i].y - drops[i].length * 8 > SCREEN_HEIGHT) {
        drops[i].active = false;
      }
    }
  }
}

// ============ FIRE EFFECT ============
#define FIRE_WIDTH 80
#define FIRE_HEIGHT 60
byte fire[FIRE_HEIGHT][FIRE_WIDTH];

void initFire() {
  M5.Lcd.fillScreen(BLACK);
  memset(fire, 0, sizeof(fire));
}

void drawFire() {
  // Add heat at bottom
  for (int x = 0; x < FIRE_WIDTH; x++) {
    fire[FIRE_HEIGHT - 1][x] = random(200, 255);
  }
  
  // Propagate heat upward with cooling
  for (int y = 0; y < FIRE_HEIGHT - 1; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      int cooling = random(0, 5);
      int nextX = (x + random(3) - 1 + FIRE_WIDTH) % FIRE_WIDTH;
      
      fire[y][x] = max(0, (fire[y + 1][nextX] + fire[y + 1][x]) / 2 - cooling);
    }
  }
  
  // Draw to screen
  for (int y = 0; y < FIRE_HEIGHT; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      byte heat = fire[y][x];
      uint16_t color;
      
      if (heat < 85) {
        color = M5.Lcd.color565(heat * 3, 0, 0);
      } else if (heat < 170) {
        color = M5.Lcd.color565(255, (heat - 85) * 3, 0);
      } else {
        color = M5.Lcd.color565(255, 255, (heat - 170) * 3);
      }
      
      M5.Lcd.fillRect(x * 4, y * 4, 4, 4, color);
    }
  }
}

// ============ KALEIDOSCOPE EFFECT ============
void drawKaleidoscope() {
  static float angle = 0;
  static float radius = 0;
  angle += 0.05;
  radius = sin(angle * 0.5) * 30 + 40;
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  M5.Lcd.fillScreen(BLACK);
  
  for (int i = 0; i < 12; i++) {
    float a = angle + i * PI / 6;
    int x1 = centerX + cos(a) * radius;
    int y1 = centerY + sin(a) * radius;
    int x2 = centerX + cos(a + PI) * radius;
    int y2 = centerY + sin(a + PI) * radius;
    
    uint16_t color = rainbow((byte)(angle * 10 + i * 20));
    M5.Lcd.drawLine(x1, y1, x2, y2, color);
    M5.Lcd.fillCircle(x1, y1, 5, color);
  }
}

// ============ BOUNCING BALLS EFFECT ============
#define NUM_BALLS 6
struct Ball {
  float x, y;
  float vx, vy;
  int radius;
  uint16_t color;
};

Ball balls[NUM_BALLS];

void initBouncingBalls() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i].x = random(20, SCREEN_WIDTH - 20);
    balls[i].y = random(20, SCREEN_HEIGHT - 20);
    balls[i].vx = random(2, 5) * (random(2) ? 1 : -1);
    balls[i].vy = random(2, 5) * (random(2) ? 1 : -1);
    balls[i].radius = random(8, 15);
    balls[i].color = rainbow(random(256));
  }
}

void drawBouncingBalls() {
  M5.Lcd.fillScreen(BLACK);
  
  for (int i = 0; i < NUM_BALLS; i++) {
    // Update position
    balls[i].x += balls[i].vx;
    balls[i].y += balls[i].vy;
    
    // Bounce off walls
    if (balls[i].x - balls[i].radius <= 0 || balls[i].x + balls[i].radius >= SCREEN_WIDTH) {
      balls[i].vx *= -1;
      balls[i].x = constrain(balls[i].x, balls[i].radius, SCREEN_WIDTH - balls[i].radius);
    }
    if (balls[i].y - balls[i].radius <= 0 || balls[i].y + balls[i].radius >= SCREEN_HEIGHT) {
      balls[i].vy *= -1;
      balls[i].y = constrain(balls[i].y, balls[i].radius, SCREEN_HEIGHT - balls[i].radius);
    }
    
    // Draw ball with glow effect
    M5.Lcd.fillCircle(balls[i].x, balls[i].y, balls[i].radius, balls[i].color);
    M5.Lcd.drawCircle(balls[i].x, balls[i].y, balls[i].radius + 2, balls[i].color);
  }
}

// ============ SPIRALS EFFECT ============
void drawSpirals() {
  static float angle = 0;
  angle += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Draw multiple spirals
  for (int spiral = 0; spiral < 3; spiral++) {
    float spiralAngle = angle + spiral * (TWO_PI / 3);
    
    for (float t = 0; t < 4 * PI; t += 0.1) {
      float r = t * 8;
      int x = centerX + cos(t + spiralAngle) * r;
      int y = centerY + sin(t + spiralAngle) * r;
      
      if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        byte colorVal = (byte)(t * 20 + angle * 10);
        M5.Lcd.drawPixel(x, y, rainbow(colorVal));
      }
    }
  }
}

// ============ WAVES EFFECT ============
void drawWaves() {
  static float phase = 0;
  phase += 0.08;
  
  M5.Lcd.fillScreen(BLACK);
  
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    for (int x = 0; x < SCREEN_WIDTH; x += 3) {
      float wave1 = sin(x * 0.05 + phase) * 20;
      float wave2 = sin(y * 0.05 + phase * 1.3) * 20;
      float combined = wave1 + wave2;
      
      if (abs(y - SCREEN_HEIGHT / 2 - combined) < 3) {
        byte colorVal = (byte)(x + y + phase * 20);
        M5.Lcd.fillRect(x, y, 3, 3, rainbow(colorVal));
      }
    }
  }
}

// ============ SIERPINSKI TRIANGLE ============
struct Point {
  float x, y;
};

Point sierpinskiVertices[3] = {
  {SCREEN_WIDTH / 2, 20},
  {20, SCREEN_HEIGHT - 20},
  {SCREEN_WIDTH - 20, SCREEN_HEIGHT - 20}
};

void drawSierpinski() {
  static Point current = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
  static float colorPhase = 0;
  colorPhase += 0.02;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Chaos game algorithm - draw many points per frame
  for (int i = 0; i < 500; i++) {
    // Pick random vertex
    int vertexIdx = random(3);
    Point& vertex = sierpinskiVertices[vertexIdx];
    
    // Move halfway to that vertex
    current.x = (current.x + vertex.x) / 2;
    current.y = (current.y + vertex.y) / 2;
    
    // Color based on which vertex was chosen
    byte colorVal = (byte)(vertexIdx * 85 + colorPhase * 10);
    M5.Lcd.drawPixel(current.x, current.y, rainbow(colorVal));
  }
}

// ============ MANDELBROT SET ============
void drawMandelbrot() {
  static float zoom = 1.0;
  static float offsetX = -0.5;
  static float offsetY = 0;
  static bool zoomingIn = true;
  
  // Animate zoom
  if (zoomingIn) {
    zoom *= 1.02;
    if (zoom > 4.0) zoomingIn = false;
  } else {
    zoom *= 0.98;
    if (zoom < 1.0) zoomingIn = true;
  }
  
  for (int py = 0; py < SCREEN_HEIGHT; py += 2) {
    for (int px = 0; px < SCREEN_WIDTH; px += 2) {
      float x0 = (px - SCREEN_WIDTH / 2.0) / (SCREEN_WIDTH / 4.0) / zoom + offsetX;
      float y0 = (py - SCREEN_HEIGHT / 2.0) / (SCREEN_HEIGHT / 4.0) / zoom + offsetY;
      
      float x = 0, y = 0;
      int iteration = 0;
      int maxIter = 32;
      
      while (x*x + y*y <= 4 && iteration < maxIter) {
        float xtemp = x*x - y*y + x0;
        y = 2*x*y + y0;
        x = xtemp;
        iteration++;
      }
      
      if (iteration < maxIter) {
        byte colorVal = (byte)(iteration * 8);
        M5.Lcd.fillRect(px, py, 2, 2, rainbow(colorVal));
      } else {
        M5.Lcd.fillRect(px, py, 2, 2, BLACK);
      }
    }
  }
}

// ============ JULIA SET ============
void drawJulia() {
  static float angle = 0;
  angle += 0.02;
  
  // Animate Julia set parameters
  float cReal = 0.7885 * cos(angle);
  float cImag = 0.7885 * sin(angle);
  
  for (int py = 0; py < SCREEN_HEIGHT; py += 2) {
    for (int px = 0; px < SCREEN_WIDTH; px += 2) {
      float zReal = (px - SCREEN_WIDTH / 2.0) / (SCREEN_WIDTH / 4.0);
      float zImag = (py - SCREEN_HEIGHT / 2.0) / (SCREEN_HEIGHT / 4.0);
      
      int iteration = 0;
      int maxIter = 32;
      
      while (zReal*zReal + zImag*zImag <= 4 && iteration < maxIter) {
        float zRealTemp = zReal*zReal - zImag*zImag + cReal;
        zImag = 2*zReal*zImag + cImag;
        zReal = zRealTemp;
        iteration++;
      }
      
      if (iteration < maxIter) {
        byte colorVal = (byte)(iteration * 8 + angle * 20);
        M5.Lcd.fillRect(px, py, 2, 2, rainbow(colorVal));
      } else {
        M5.Lcd.fillRect(px, py, 2, 2, BLACK);
      }
    }
  }
}

// ============ RETRO GEOMETRY ============
void drawRetroGeometry() {
  static float angle = 0;
  static float pulsePhase = 0;
  angle += 0.03;
  pulsePhase += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  float pulse = sin(pulsePhase) * 30 + 60;
  
  // Draw rotating squares
  for (int i = 0; i < 5; i++) {
    float size = 40 + i * 20 + pulse;
    float rot = angle + i * 0.3;
    
    // Calculate corners
    float corners[4][2];
    for (int c = 0; c < 4; c++) {
      float a = rot + c * HALF_PI;
      corners[c][0] = centerX + cos(a) * size;
      corners[c][1] = centerY + sin(a) * size;
    }
    
    // Draw square
    uint16_t color = rainbow((byte)(i * 50 + angle * 10));
    for (int c = 0; c < 4; c++) {
      int nextC = (c + 1) % 4;
      M5.Lcd.drawLine(corners[c][0], corners[c][1], 
                      corners[nextC][0], corners[nextC][1], color);
    }
  }
  
  // Draw center circle
  M5.Lcd.fillCircle(centerX, centerY, 10, rainbow((byte)(angle * 20)));
}

// ============ STARFIELD ============
#define NUM_STARS 80
struct Star {
  float x, y, z;
  float speed;
};

Star stars[NUM_STARS];

void initStarfield() {
  for (int i = 0; i < NUM_STARS; i++) {
    stars[i].x = random(-SCREEN_WIDTH, SCREEN_WIDTH);
    stars[i].y = random(-SCREEN_HEIGHT, SCREEN_HEIGHT);
    stars[i].z = random(1, 100);
    stars[i].speed = random(1, 4);
  }
}

void drawStarfield() {
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  for (int i = 0; i < NUM_STARS; i++) {
    // Move star forward
    stars[i].z -= stars[i].speed;
    
    // Reset star if it goes past screen
    if (stars[i].z <= 0) {
      stars[i].x = random(-SCREEN_WIDTH, SCREEN_WIDTH);
      stars[i].y = random(-SCREEN_HEIGHT, SCREEN_HEIGHT);
      stars[i].z = 100;
    }
    
    // Project 3D to 2D
    float k = 128.0 / stars[i].z;
    int px = centerX + stars[i].x * k;
    int py = centerY + stars[i].y * k;
    
    // Draw star if on screen
    if (px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) {
      // Size and brightness based on distance
      int size = (100 - stars[i].z) / 25 + 1;
      byte brightness = map(stars[i].z, 1, 100, 255, 50);
      uint16_t color = M5.Lcd.color565(brightness, brightness, brightness);
      
      if (size > 1) {
        M5.Lcd.fillCircle(px, py, size, color);
      } else {
        M5.Lcd.drawPixel(px, py, color);
      }
      
      // Draw motion trail
      if (stars[i].z < 50) {
        float prevK = 128.0 / (stars[i].z + stars[i].speed);
        int prevPx = centerX + stars[i].x * prevK;
        int prevPy = centerY + stars[i].y * prevK;
        M5.Lcd.drawLine(px, py, prevPx, prevPy, color);
      }
    }
  }
}

// ============ DNA HELIX ============
void drawDNAHelix() {
  static float rotation = 0;
  rotation += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int baseY = 20;
  
  // Draw DNA strands
  for (float y = 0; y < SCREEN_HEIGHT - 40; y += 3) {
    float angle = y * 0.1 + rotation;
    
    // Calculate helix positions
    int x1 = centerX + sin(angle) * 40;
    int x2 = centerX - sin(angle) * 40;
    int py = baseY + y;
    
    // Color based on position
    byte colorVal = (byte)(y + rotation * 10);
    uint16_t color1 = rainbow(colorVal);
    uint16_t color2 = rainbow(colorVal + 128);
    
    // Draw backbone
    M5.Lcd.fillCircle(x1, py, 3, color1);
    M5.Lcd.fillCircle(x2, py, 3, color2);
    
    // Draw connecting base pairs every 10 pixels
    if ((int)y % 10 == 0) {
      M5.Lcd.drawLine(x1, py, x2, py, M5.Lcd.color565(100, 100, 100));
      // Draw base pair nodes
      int midX = (x1 + x2) / 2;
      M5.Lcd.fillCircle(midX, py, 2, rainbow(colorVal + 64));
    }
    
    // Connect to previous point (smooth strand)
    if (y > 0) {
      float prevAngle = (y - 3) * 0.1 + rotation;
      int prevX1 = centerX + sin(prevAngle) * 40;
      int prevX2 = centerX - sin(prevAngle) * 40;
      int prevY = baseY + y - 3;
      
      M5.Lcd.drawLine(x1, py, prevX1, prevY, color1);
      M5.Lcd.drawLine(x2, py, prevX2, prevY, color2);
    }
  }
}

// ============ NEON RAIN ============
#define NEON_DROPS 60
struct NeonDrop {
  int x;
  int y;
  int speed;
  byte brightness;
  bool isBlue;
  bool active;
};

NeonDrop neonDrops[NEON_DROPS];

void initNeonRain() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < NEON_DROPS; i++) {
    neonDrops[i].active = false;
  }
}

void drawNeonRain() {
  // Fade background slightly for trail effect
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 5, 10));
  
  for (int i = 0; i < NEON_DROPS; i++) {
    if (!neonDrops[i].active && random(100) < 8) {
      neonDrops[i].x = random(SCREEN_WIDTH);
      neonDrops[i].y = 0;
      neonDrops[i].speed = random(3, 8);
      neonDrops[i].brightness = random(150, 255);
      neonDrops[i].isBlue = random(10) < 3; // 30% blue, 70% green
      neonDrops[i].active = true;
    }
    
    if (neonDrops[i].active) {
      // Draw neon glow effect
      uint16_t color;
      if (neonDrops[i].isBlue) {
        color = M5.Lcd.color565(0, neonDrops[i].brightness / 2, neonDrops[i].brightness);
      } else {
        color = M5.Lcd.color565(0, neonDrops[i].brightness, neonDrops[i].brightness / 3);
      }
      
      // Draw with glow
      M5.Lcd.drawPixel(neonDrops[i].x, neonDrops[i].y, color);
      M5.Lcd.drawPixel(neonDrops[i].x, neonDrops[i].y + 1, color);
      if (neonDrops[i].brightness > 200) {
        M5.Lcd.drawPixel(neonDrops[i].x - 1, neonDrops[i].y, color);
        M5.Lcd.drawPixel(neonDrops[i].x + 1, neonDrops[i].y, color);
      }
      
      neonDrops[i].y += neonDrops[i].speed;
      
      if (neonDrops[i].y >= SCREEN_HEIGHT) {
        // Splash effect at bottom
        for (int s = 0; s < 3; s++) {
          int splashX = neonDrops[i].x + random(-5, 6);
          if (splashX >= 0 && splashX < SCREEN_WIDTH) {
            M5.Lcd.drawPixel(splashX, SCREEN_HEIGHT - 2, color);
          }
        }
        neonDrops[i].active = false;
      }
    }
  }
}

// ============ HEAVY RAIN ============
#define HEAVY_DROPS 100
struct HeavyDrop {
  float x;
  float y;
  float speed;
  float wind;
  byte length;
  bool active;
};

HeavyDrop heavyDrops[HEAVY_DROPS];

void initHeavyRain() {
  M5.Lcd.fillScreen(M5.Lcd.color565(10, 10, 20));
  for (int i = 0; i < HEAVY_DROPS; i++) {
    heavyDrops[i].active = false;
  }
}

void drawHeavyRain() {
  // Dark stormy background
  M5.Lcd.fillScreen(M5.Lcd.color565(10, 10, 20));
  
  for (int i = 0; i < HEAVY_DROPS; i++) {
    if (!heavyDrops[i].active && random(100) < 15) {
      heavyDrops[i].x = random(SCREEN_WIDTH);
      heavyDrops[i].y = -10;
      heavyDrops[i].speed = random(8, 15);
      heavyDrops[i].wind = random(-2, 3);
      heavyDrops[i].length = random(8, 18);
      heavyDrops[i].active = true;
    }
    
    if (heavyDrops[i].active) {
      // Draw heavy rain streak
      uint16_t rainColor = M5.Lcd.color565(160, 200, 220);
      
      int startY = heavyDrops[i].y;
      int endY = heavyDrops[i].y + heavyDrops[i].length;
      int startX = heavyDrops[i].x;
      int endX = heavyDrops[i].x + heavyDrops[i].wind;
      
      M5.Lcd.drawLine(startX, startY, endX, endY, rainColor);
      
      // Move drop
      heavyDrops[i].y += heavyDrops[i].speed;
      heavyDrops[i].x += heavyDrops[i].wind * 0.3;
      
      if (heavyDrops[i].y >= SCREEN_HEIGHT) {
        // Heavy splash
        for (int s = 0; s < 5; s++) {
          int splashX = heavyDrops[i].x + random(-8, 9);
          int splashY = SCREEN_HEIGHT - random(3, 8);
          if (splashX >= 0 && splashX < SCREEN_WIDTH) {
            M5.Lcd.drawPixel(splashX, splashY, M5.Lcd.color565(200, 220, 240));
          }
        }
        heavyDrops[i].active = false;
      }
    }
  }
}

// ============ MICRO DOTS ============
void drawMicroDots() {
  static float phase = 0;
  static byte dotGrid[60][80];
  phase += 0.1;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Update dot grid with wave patterns
  for (int y = 0; y < 60; y++) {
    for (int x = 0; x < 80; x++) {
      float dist = sqrt(pow(x - 40, 2) + pow(y - 30, 2));
      float wave = sin(dist * 0.3 - phase) * 127 + 128;
      dotGrid[y][x] = (byte)wave;
    }
  }
  
  // Draw micro dots (4x4 pixels each)
  for (int y = 0; y < 60; y++) {
    for (int x = 0; x < 80; x++) {
      byte brightness = dotGrid[y][x];
      
      if (brightness > 100) {
        uint16_t color = rainbow(brightness);
        M5.Lcd.fillRect(x * 4, y * 4, 3, 3, color);
      }
    }
  }
}

// ============ RAINDROPS ============
#define NUM_RAINDROPS 30
struct Raindrop {
  int x;
  int y;
  int speed;
  int length;
  bool active;
};

Raindrop raindrops[NUM_RAINDROPS];

void initRaindrops() {
  M5.Lcd.fillScreen(M5.Lcd.color565(20, 30, 50));
  for (int i = 0; i < NUM_RAINDROPS; i++) {
    raindrops[i].active = false;
  }
}

void drawRaindrops() {
  // Gentle fade for trails
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(20, 30, 50));
  
  for (int i = 0; i < NUM_RAINDROPS; i++) {
    if (!raindrops[i].active && random(100) < 3) {
      raindrops[i].x = random(SCREEN_WIDTH);
      raindrops[i].y = 0;
      raindrops[i].speed = random(2, 5);
      raindrops[i].length = random(5, 12);
      raindrops[i].active = true;
    }
    
    if (raindrops[i].active) {
      // Draw soft blue-white raindrop
      uint16_t dropColor = M5.Lcd.color565(150, 180, 220);
      
      for (int j = 0; j < raindrops[i].length; j++) {
        int py = raindrops[i].y - j;
        if (py >= 0 && py < SCREEN_HEIGHT) {
          byte alpha = 255 - (j * 255 / raindrops[i].length);
          uint16_t fadeColor = M5.Lcd.color565(alpha * 150 / 255, alpha * 180 / 255, alpha * 220 / 255);
          M5.Lcd.drawPixel(raindrops[i].x, py, fadeColor);
        }
      }
      
      raindrops[i].y += raindrops[i].speed;
      
      if (raindrops[i].y >= SCREEN_HEIGHT) {
        // Gentle ripple effect
        M5.Lcd.drawCircle(raindrops[i].x, SCREEN_HEIGHT - 2, 3, M5.Lcd.color565(100, 150, 200));
        M5.Lcd.drawCircle(raindrops[i].x, SCREEN_HEIGHT - 2, 5, M5.Lcd.color565(80, 120, 160));
        raindrops[i].active = false;
      }
    }
  }
}

// ============ DRAGON CURVE (L-System) ============
void drawDragonCurve() {
  static int iteration = 0;
  static float angle = 0;
  angle += 0.02;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Generate dragon curve using L-system
  String sequence = "F";
  int depth = 11; // Dragon curve iterations
  
  for (int i = 0; i < depth; i++) {
    String nextSeq = "";
    for (unsigned int j = 0; j < sequence.length(); j++) {
      if (sequence[j] == 'F') {
        nextSeq += "F+G";
      } else if (sequence[j] == 'G') {
        nextSeq += "F-G";
      } else {
        nextSeq += sequence[j];
      }
    }
    sequence = nextSeq;
  }
  
  // Draw the dragon curve
  float x = centerX - 60;
  float y = centerY;
  float dir = angle;
  float stepSize = 2;
  int colorIndex = 0;
  
  for (unsigned int i = 0; i < sequence.length() && i < 2000; i++) {
    char cmd = sequence[i];
    
    if (cmd == 'F' || cmd == 'G') {
      float newX = x + cos(dir) * stepSize;
      float newY = y + sin(dir) * stepSize;
      
      if (newX >= 0 && newX < SCREEN_WIDTH && newY >= 0 && newY < SCREEN_HEIGHT) {
        M5.Lcd.drawLine(x, y, newX, newY, rainbow(colorIndex));
        colorIndex = (colorIndex + 1) % 256;
      }
      
      x = newX;
      y = newY;
    } else if (cmd == '+') {
      dir += HALF_PI;
    } else if (cmd == '-') {
      dir -= HALF_PI;
    }
  }
}

// ============ TUNNEL EFFECT ============
void drawTunnel() {
  static float time = 0;
  time += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Draw tunnel with perspective
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      int dx = x - centerX;
      int dy = y - centerY;
      
      float distance = sqrt(dx * dx + dy * dy);
      float angle = atan2(dy, dx);
      
      if (distance > 0) {
        // Tunnel texture coordinates
        float u = angle / PI + time;
        float v = 32.0 / distance + time * 2;
        
        // Create checkerboard tunnel pattern
        int checkX = (int)(u * 8) % 2;
        int checkY = (int)(v * 8) % 2;
        
        if (checkX == checkY) {
          // Color based on depth
          byte colorVal = (byte)(v * 50 + time * 30);
          M5.Lcd.fillRect(x, y, 2, 2, rainbow(colorVal));
        }
      }
    }
  }
  
  // Draw center glow
  for (int r = 10; r > 0; r--) {
    byte brightness = 255 - (r * 20);
    M5.Lcd.drawCircle(centerX, centerY, r, M5.Lcd.color565(brightness, brightness, 255));
  }
}

// ============ LISSAJOUS CURVES ============
void drawLissajous() {
  static float phase = 0;
  static float aFreq = 3;
  static float bFreq = 2;
  phase += 0.02;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  int radius = 100;
  
  // Draw multiple Lissajous curves
  for (int curve = 0; curve < 3; curve++) {
    float phaseOffset = curve * TWO_PI / 3;
    float prevX = 0, prevY = 0;
    
    for (float t = 0; t < TWO_PI; t += 0.05) {
      float x = centerX + sin(aFreq * t + phase + phaseOffset) * radius;
      float y = centerY + sin(bFreq * t + phase * 0.7) * radius * 0.6;
      
      if (t > 0) {
        byte colorVal = (byte)(t * 40 + phase * 20 + curve * 85);
        M5.Lcd.drawLine(prevX, prevY, x, y, rainbow(colorVal));
      }
      
      prevX = x;
      prevY = y;
    }
  }
  
  // Slowly change frequencies
  if ((int)(phase * 10) % 100 == 0) {
    aFreq = random(2, 6);
    bFreq = random(2, 6);
  }
}

// ============ FIREWORKS ============
#define MAX_FIREWORKS 5
#define MAX_PARTICLES 40

struct Particle {
  float x, y;
  float vx, vy;
  byte life;
  uint16_t color;
  bool active;
};

struct Firework {
  float x, y;
  float vy;
  bool exploded;
  Particle particles[MAX_PARTICLES];
  uint16_t color;
  bool active;
};

Firework fireworks[MAX_FIREWORKS];

void initFireworks() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < MAX_FIREWORKS; i++) {
    fireworks[i].active = false;
    fireworks[i].exploded = false;
  }
}

void drawFireworks() {
  // Fade background
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 5));
  
  for (int i = 0; i < MAX_FIREWORKS; i++) {
    // Launch new firework
    if (!fireworks[i].active && random(100) < 2) {
      fireworks[i].x = random(60, SCREEN_WIDTH - 60);
      fireworks[i].y = SCREEN_HEIGHT;
      fireworks[i].vy = -random(8, 14);
      fireworks[i].exploded = false;
      fireworks[i].active = true;
      fireworks[i].color = rainbow(random(256));
    }
    
    if (fireworks[i].active && !fireworks[i].exploded) {
      // Draw rising firework
      M5.Lcd.fillCircle(fireworks[i].x, fireworks[i].y, 2, fireworks[i].color);
      
      fireworks[i].y += fireworks[i].vy;
      fireworks[i].vy += 0.3; // gravity
      
      // Explode when velocity reverses
      if (fireworks[i].vy > 0 || fireworks[i].y < 60) {
        fireworks[i].exploded = true;
        
        // Create explosion particles
        for (int p = 0; p < MAX_PARTICLES; p++) {
          float angle = (TWO_PI / MAX_PARTICLES) * p;
          float speed = random(2, 6);
          fireworks[i].particles[p].x = fireworks[i].x;
          fireworks[i].particles[p].y = fireworks[i].y;
          fireworks[i].particles[p].vx = cos(angle) * speed;
          fireworks[i].particles[p].vy = sin(angle) * speed;
          fireworks[i].particles[p].life = 255;
          fireworks[i].particles[p].color = fireworks[i].color;
          fireworks[i].particles[p].active = true;
        }
      }
    }
    
    if (fireworks[i].exploded) {
      bool anyActive = false;
      
      for (int p = 0; p < MAX_PARTICLES; p++) {
        if (fireworks[i].particles[p].active) {
          Particle* part = &fireworks[i].particles[p];
          
          // Draw particle
          if (part->life > 50) {
            M5.Lcd.drawPixel(part->x, part->y, part->color);
          }
          
          // Update position
          part->x += part->vx;
          part->y += part->vy;
          part->vy += 0.15; // gravity
          part->life -= 6;
          
          if (part->life <= 0 || part->y >= SCREEN_HEIGHT) {
            part->active = false;
          } else {
            anyActive = true;
          }
        }
      }
      
      if (!anyActive) {
        fireworks[i].active = false;
      }
    }
  }
}

// ============ LIGHTNING ============
void drawLightning() {
  static unsigned long lastStrike = 0;
  static bool striking = false;
  static int strikeFrame = 0;
  
  unsigned long now = millis();
  
  // Random lightning strikes
  if (!striking && random(100) < 3) {
    striking = true;
    strikeFrame = 0;
    lastStrike = now;
  }
  
  if (striking) {
    // Flash effect
    if (strikeFrame < 2) {
      M5.Lcd.fillScreen(M5.Lcd.color565(200, 200, 255));
    } else {
      M5.Lcd.fillScreen(M5.Lcd.color565(20, 20, 40));
    }
    
    // Draw lightning bolts with limited segments
    for (int bolt = 0; bolt < 2; bolt++) {
      int x = random(60, SCREEN_WIDTH - 60);
      int y = 0;
      
      // Draw bolt in segments with iteration limit
      for (int segment = 0; segment < 15 && y < SCREEN_HEIGHT - 10; segment++) {
        int nextX = x + random(-15, 16);
        int nextY = y + random(12, 22);
        
        // Bounds check
        nextX = constrain(nextX, 5, SCREEN_WIDTH - 5);
        nextY = constrain(nextY, y + 10, SCREEN_HEIGHT);
        
        // Main bolt
        M5.Lcd.drawLine(x, y, nextX, nextY, WHITE);
        
        // Glow effect
        if (nextX > 1 && nextX < SCREEN_WIDTH - 2) {
          M5.Lcd.drawLine(x - 1, y, nextX - 1, nextY, M5.Lcd.color565(150, 150, 255));
          M5.Lcd.drawLine(x + 1, y, nextX + 1, nextY, M5.Lcd.color565(150, 150, 255));
        }
        
        // Random branches (limited)
        if (random(100) < 25 && segment < 12) {
          int branchX = nextX + random(-20, 21);
          int branchY = nextY + random(8, 18);
          branchX = constrain(branchX, 0, SCREEN_WIDTH - 1);
          branchY = constrain(branchY, 0, SCREEN_HEIGHT - 1);
          M5.Lcd.drawLine(nextX, nextY, branchX, branchY, M5.Lcd.color565(180, 180, 255));
        }
        
        x = nextX;
        y = nextY;
      }
    }
    
    strikeFrame++;
    
    if (strikeFrame > 4) {
      striking = false;
    }
  } else {
    // Dark stormy sky
    M5.Lcd.fillScreen(M5.Lcd.color565(20, 20, 40));
    
    // Distant lightning glow
    if (random(100) < 3) {
      int glowX = random(40, SCREEN_WIDTH - 40);
      int glowY = random(20, SCREEN_HEIGHT / 2);
      M5.Lcd.fillCircle(glowX, glowY, 20, M5.Lcd.color565(40, 40, 80));
    }
  }
}

// ============ HYPNO-VORTEX (Polar Flowfield) ============
void drawHypnoVortex() {
  static float time = 0;
  static float rotation = 0;
  time += 0.05;
  rotation += 0.02;
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      int dx = x - centerX;
      int dy = y - centerY;
      
      float radius = sqrt(dx * dx + dy * dy);
      float angle = atan2(dy, dx);
      
      // Polar perlin-like noise
      float noise = sin(radius * 0.1 + time) * 
                    sin(angle * 3 + rotation) * 
                    cos(angle * 5 - time * 0.7);
      
      // Vortex distortion
      float vortexAngle = angle + radius * 0.01 + time + noise * 0.5;
      
      byte colorVal = (byte)((sin(vortexAngle * 2 + time) + 1) * 127);
      uint16_t color = rainbow(colorVal);
      
      M5.Lcd.fillRect(x, y, 2, 2, color);
    }
  }
}

// ============ VORONOI LAVA ============
#define VORONOI_POINTS 12
struct VoronoiPoint {
  float x, y;
  float vx, vy;
  uint16_t color;
};

VoronoiPoint voronoiPoints[VORONOI_POINTS];

void initVoronoiLava() {
  for (int i = 0; i < VORONOI_POINTS; i++) {
    voronoiPoints[i].x = random(SCREEN_WIDTH);
    voronoiPoints[i].y = random(SCREEN_HEIGHT);
    voronoiPoints[i].vx = random(-2, 3) * 0.5;
    voronoiPoints[i].vy = random(-2, 3) * 0.5;
    voronoiPoints[i].color = rainbow(random(256));
  }
}

void drawVoronoiLava() {
  static float pulsePhase = 0;
  pulsePhase += 0.03;
  
  // Update voronoi points
  for (int i = 0; i < VORONOI_POINTS; i++) {
    voronoiPoints[i].x += voronoiPoints[i].vx;
    voronoiPoints[i].y += voronoiPoints[i].vy;
    
    // Bounce off edges
    if (voronoiPoints[i].x < 0 || voronoiPoints[i].x >= SCREEN_WIDTH) {
      voronoiPoints[i].vx *= -1;
      voronoiPoints[i].x = constrain(voronoiPoints[i].x, 0, SCREEN_WIDTH - 1);
    }
    if (voronoiPoints[i].y < 0 || voronoiPoints[i].y >= SCREEN_HEIGHT) {
      voronoiPoints[i].vy *= -1;
      voronoiPoints[i].y = constrain(voronoiPoints[i].y, 0, SCREEN_HEIGHT - 1);
    }
  }
  
  // Draw voronoi cells
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      float minDist = 10000;
      int closestPoint = 0;
      
      // Find closest voronoi point
      for (int i = 0; i < VORONOI_POINTS; i++) {
        float dx = x - voronoiPoints[i].x;
        float dy = y - voronoiPoints[i].y;
        float dist = dx * dx + dy * dy;
        
        if (dist < minDist) {
          minDist = dist;
          closestPoint = i;
        }
      }
      
      // Lava-like pulsing
      float pulse = sin(sqrt(minDist) * 0.1 + pulsePhase) * 0.3 + 0.7;
      
      uint16_t baseColor = voronoiPoints[closestPoint].color;
      byte r = ((baseColor >> 11) & 0x1F) * pulse;
      byte g = ((baseColor >> 5) & 0x3F) * pulse;
      byte b = (baseColor & 0x1F) * pulse;
      
      uint16_t pulsedColor = ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
      M5.Lcd.fillRect(x, y, 2, 2, pulsedColor);
    }
  }
}

// ============ AURORA CURTAINS ============
void drawAurora() {
  static float time = 0;
  time += 0.03;
  
  M5.Lcd.fillScreen(M5.Lcd.color565(0, 0, 20));
  
  // Draw multiple aurora curtains
  for (int curtain = 0; curtain < 5; curtain++) {
    float curtainPhase = curtain * 0.7;
    
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      // Sine wave curtain position
      float wave1 = sin(x * 0.05 + time + curtainPhase) * 30;
      float wave2 = sin(x * 0.03 - time * 0.7 + curtainPhase) * 20;
      float baseY = 80 + curtain * 25 + wave1 + wave2;
      
      // Vertical spread with gradient
      for (int spread = -15; spread < 15; spread++) {
        int y = baseY + spread;
        if (y >= 0 && y < SCREEN_HEIGHT) {
          float intensity = 1.0 - abs(spread) / 15.0;
          intensity *= (sin(x * 0.1 + time + curtain) * 0.3 + 0.7);
          
          byte colorVal = (byte)(curtain * 50 + time * 20 + x * 0.5);
          uint16_t auroraColor = rainbow(colorVal);
          
          byte r = ((auroraColor >> 11) & 0x1F) * intensity;
          byte g = ((auroraColor >> 5) & 0x3F) * intensity;
          byte b = (auroraColor & 0x1F) * intensity;
          
          uint16_t fadedColor = ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F);
          M5.Lcd.drawPixel(x, y, fadedColor);
        }
      }
    }
  }
}

// ============ MOIRÉ MANDALA ============
void drawMoireMandala() {
  static float angle1 = 0;
  static float angle2 = 0;
  angle1 += 0.02;
  angle2 -= 0.015;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Draw first mandala layer
  for (int i = 0; i < 24; i++) {
    float a = angle1 + i * TWO_PI / 24;
    for (int r = 20; r < 120; r += 8) {
      int x1 = centerX + cos(a) * r;
      int y1 = centerY + sin(a) * r;
      int x2 = centerX + cos(a) * (r + 6);
      int y2 = centerY + sin(a) * (r + 6);
      
      M5.Lcd.drawLine(x1, y1, x2, y2, rainbow((byte)(i * 10 + r)));
    }
  }
  
  // Draw second mandala layer (creates Moiré)
  for (int i = 0; i < 24; i++) {
    float a = angle2 + i * TWO_PI / 24 + PI / 24;
    for (int r = 20; r < 120; r += 8) {
      int x1 = centerX + cos(a) * r;
      int y1 = centerY + sin(a) * r;
      int x2 = centerX + cos(a) * (r + 6);
      int y2 = centerY + sin(a) * (r + 6);
      
      M5.Lcd.drawLine(x1, y1, x2, y2, rainbow((byte)(i * 10 + r + 128)));
    }
  }
}

// ============ INTERFERENCE RINGS ============
#define NUM_RING_SOURCES 3
struct RingSource {
  int x, y;
  float phase;
  float speed;
};

RingSource ringSources[NUM_RING_SOURCES];

void initInterferenceRings() {
  for (int i = 0; i < NUM_RING_SOURCES; i++) {
    ringSources[i].x = random(60, SCREEN_WIDTH - 60);
    ringSources[i].y = random(60, SCREEN_HEIGHT - 60);
    ringSources[i].phase = random(100) / 100.0 * TWO_PI;
    ringSources[i].speed = random(5, 15) / 100.0;
  }
}

void drawInterferenceRings() {
  M5.Lcd.fillScreen(BLACK);
  
  // Update phases
  for (int i = 0; i < NUM_RING_SOURCES; i++) {
    ringSources[i].phase += ringSources[i].speed;
  }
  
  // Draw interference pattern
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      float totalWave = 0;
      
      // Sum waves from all sources
      for (int i = 0; i < NUM_RING_SOURCES; i++) {
        float dx = x - ringSources[i].x;
        float dy = y - ringSources[i].y;
        float distance = sqrt(dx * dx + dy * dy);
        
        totalWave += sin(distance * 0.2 - ringSources[i].phase);
      }
      
      // Normalize and colorize
      totalWave = (totalWave + NUM_RING_SOURCES) / (NUM_RING_SOURCES * 2);
      byte colorVal = (byte)(totalWave * 255);
      
      if (totalWave > 0.3) {
        M5.Lcd.fillRect(x, y, 2, 2, rainbow(colorVal));
      }
    }
  }
}

// ============ CRT VECTOR BEAM ============
void drawCRTVector() {
  static float angle = 0;
  static float scale = 1.0;
  static bool growing = true;
  angle += 0.03;
  
  // Fade background for trails
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 2, 0));
  
  scale += growing ? 0.02 : -0.02;
  if (scale > 1.5) growing = false;
  if (scale < 0.5) growing = true;
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Draw vector star with glow
  for (int i = 0; i < 8; i++) {
    float a1 = angle + i * TWO_PI / 8;
    float a2 = angle + (i + 1) * TWO_PI / 8;
    
    int x1 = centerX + cos(a1) * 80 * scale;
    int y1 = centerY + sin(a1) * 80 * scale;
    int x2 = centerX + cos(a2) * 80 * scale;
    int y2 = centerY + sin(a2) * 80 * scale;
    
    // Bright core
    M5.Lcd.drawLine(x1, y1, x2, y2, M5.Lcd.color565(0, 255, 0));
    
    // Glow effect
    M5.Lcd.drawLine(x1 + 1, y1, x2 + 1, y2, M5.Lcd.color565(0, 180, 0));
    M5.Lcd.drawLine(x1 - 1, y1, x2 - 1, y2, M5.Lcd.color565(0, 180, 0));
    M5.Lcd.drawLine(x1, y1 + 1, x2, y2 + 1, M5.Lcd.color565(0, 180, 0));
    M5.Lcd.drawLine(x1, y1 - 1, x2, y2 - 1, M5.Lcd.color565(0, 180, 0));
  }
  
  // Draw inner spirograph
  float prevX = 0, prevY = 0;
  for (float t = 0; t < TWO_PI; t += 0.2) {
    float r = 40 + sin(t * 3 + angle) * 10;
    float x = centerX + cos(t) * r * scale;
    float y = centerY + sin(t) * r * scale;
    
    if (t > 0) {
      M5.Lcd.drawLine(prevX, prevY, x, y, M5.Lcd.color565(0, 200, 50));
    }
    prevX = x;
    prevY = y;
  }
}

// ============ LASER SHOW ============
void drawLaserShow() {
  static float phase1 = 0, phase2 = 0;
  phase1 += 0.07;
  phase2 += 0.05;
  
  // Dark background with fade
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 5));
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Draw laser lissajous
  float prevX = 0, prevY = 0;
  for (float t = 0; t < TWO_PI; t += 0.08) {
    float x = centerX + sin(3 * t + phase1) * 90;
    float y = centerY + sin(2 * t + phase2) * 70;
    
    if (t > 0) {
      byte colorVal = (byte)(t * 40 + phase1 * 20);
      uint16_t beamColor = rainbow(colorVal);
      
      // Laser beam with bloom
      M5.Lcd.drawLine(prevX, prevY, x, y, beamColor);
      M5.Lcd.drawLine(prevX + 1, prevY, x + 1, y, beamColor);
      M5.Lcd.drawLine(prevX, prevY + 1, x, y + 1, beamColor);
    }
    prevX = x;
    prevY = y;
  }
  
  // Add laser dots at key points
  for (int i = 0; i < 6; i++) {
    float a = phase1 + i * TWO_PI / 6;
    int x = centerX + cos(a) * 80;
    int y = centerY + sin(a) * 60;
    M5.Lcd.fillCircle(x, y, 3, WHITE);
    M5.Lcd.drawCircle(x, y, 5, rainbow((byte)(i * 40)));
  }
}

// ============ SMOKE TRAILS ============
#define SMOKE_PARTICLES 40
struct SmokeParticle {
  float x, y;
  float vx, vy;
  byte life;
  bool active;
};

SmokeParticle smokeParticles[SMOKE_PARTICLES];

void initSmokeTrails() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < SMOKE_PARTICLES; i++) {
    smokeParticles[i].active = false;
  }
}

void drawSmokeTrails() {
  // Fade background
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(5, 5, 10));
  
  // Spawn new particles
  for (int i = 0; i < SMOKE_PARTICLES; i++) {
    if (!smokeParticles[i].active && random(100) < 10) {
      smokeParticles[i].x = SCREEN_WIDTH / 2 + random(-20, 21);
      smokeParticles[i].y = SCREEN_HEIGHT - 10;
      smokeParticles[i].vx = random(-10, 11) / 10.0;
      smokeParticles[i].vy = -random(5, 15) / 10.0;
      smokeParticles[i].life = 255;
      smokeParticles[i].active = true;
    }
  }
  
  // Update and draw particles
  for (int i = 0; i < SMOKE_PARTICLES; i++) {
    if (smokeParticles[i].active) {
      // Drift and rise
      smokeParticles[i].x += smokeParticles[i].vx + sin(smokeParticles[i].y * 0.1) * 0.5;
      smokeParticles[i].y += smokeParticles[i].vy;
      smokeParticles[i].vx *= 0.98; // Damping
      smokeParticles[i].vy *= 0.99;
      smokeParticles[i].life -= 3;
      
      if (smokeParticles[i].life > 0 && smokeParticles[i].y > 0) {
        byte alpha = smokeParticles[i].life;
        uint16_t smokeColor = M5.Lcd.color565(alpha, alpha, alpha + 20);
        
        // Draw wispy smoke
        M5.Lcd.drawPixel(smokeParticles[i].x, smokeParticles[i].y, smokeColor);
        M5.Lcd.drawPixel(smokeParticles[i].x + 1, smokeParticles[i].y, smokeColor);
        M5.Lcd.drawPixel(smokeParticles[i].x, smokeParticles[i].y + 1, smokeColor);
      } else {
        smokeParticles[i].active = false;
      }
    }
  }
}

// ============ GLITCH ART ============
void drawGlitchArt() {
  static int glitchTimer = 0;
  static byte glitchBuffer[SCREEN_HEIGHT];
  
  glitchTimer++;
  
  if (glitchTimer % 3 == 0) {
    // Base pattern
    for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
      for (int x = 0; x < SCREEN_WIDTH; x += 4) {
        byte val = (x + y + glitchTimer) % 256;
        M5.Lcd.fillRect(x, y, 4, 4, rainbow(val));
      }
    }
  }
  
  // Random glitches
  if (random(100) < 30) {
    int glitchType = random(4);
    
    switch (glitchType) {
      case 0: // Scanline shift
        {
          int line = random(SCREEN_HEIGHT);
          int shift = random(-20, 21);
          // Simulate by drawing offset rectangles
          for (int x = 0; x < SCREEN_WIDTH; x += 8) {
            byte val = random(256);
            M5.Lcd.fillRect(x + shift, line, 8, 2, rainbow(val));
          }
        }
        break;
        
      case 1: // RGB channel separation
        {
          int x = random(SCREEN_WIDTH - 40);
          int y = random(SCREEN_HEIGHT - 40);
          M5.Lcd.fillRect(x, y, 40, 40, M5.Lcd.color565(255, 0, 0));
          M5.Lcd.fillRect(x + 3, y, 40, 40, M5.Lcd.color565(0, 255, 0));
          M5.Lcd.fillRect(x + 6, y, 40, 40, M5.Lcd.color565(0, 0, 255));
        }
        break;
        
      case 2: // Random blocks
        {
          for (int i = 0; i < 5; i++) {
            int bx = random(SCREEN_WIDTH - 20);
            int by = random(SCREEN_HEIGHT - 20);
            int bw = random(10, 30);
            int bh = random(5, 20);
            M5.Lcd.fillRect(bx, by, bw, bh, rainbow(random(256)));
          }
        }
        break;
        
      case 3: // Pixel shear
        {
          for (int i = 0; i < 20; i++) {
            int px = random(SCREEN_WIDTH);
            int py = random(SCREEN_HEIGHT);
            M5.Lcd.drawPixel(px, py, WHITE);
          }
        }
        break;
    }
  }
}

// ============ WATERCOLOR BLOOM ============
void drawWatercolor() {
  static float time = 0;
  static byte canvas[60][80];
  time += 0.02;
  
  // Initialize canvas on first run
  static bool initialized = false;
  if (!initialized) {
    memset(canvas, 0, sizeof(canvas));
    initialized = true;
  }
  
  // Add new "paint drops"
  if (random(100) < 5) {
    int cx = random(10, 70);
    int cy = random(10, 50);
    byte color = random(256);
    
    for (int r = 0; r < 8; r++) {
      for (int a = 0; a < 12; a++) {
        float angle = a * TWO_PI / 12;
        int x = cx + cos(angle) * r;
        int y = cy + sin(angle) * r;
        
        if (x >= 0 && x < 80 && y >= 0 && y < 60) {
          canvas[y][x] = color;
        }
      }
    }
  }
  
  // Diffuse (watercolor spread)
  byte newCanvas[60][80];
  for (int y = 1; y < 59; y++) {
    for (int x = 1; x < 79; x++) {
      int sum = canvas[y][x] * 4 + 
                canvas[y-1][x] + canvas[y+1][x] + 
                canvas[y][x-1] + canvas[y][x+1];
      newCanvas[y][x] = sum / 8;
    }
  }
  memcpy(canvas, newCanvas, sizeof(canvas));
  
  // Draw canvas
  M5.Lcd.fillScreen(M5.Lcd.color565(240, 240, 230)); // Paper color
  for (int y = 0; y < 60; y++) {
    for (int x = 0; x < 80; x++) {
      if (canvas[y][x] > 10) {
        uint16_t color = rainbow(canvas[y][x]);
        M5.Lcd.fillRect(x * 4, y * 4, 4, 4, color);
      }
    }
  }
}

// ============ QUASICRYSTAL ============
void drawQuasicrystal() {
  static float phase = 0;
  phase += 0.02;
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // 7-fold symmetry quasicrystal
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      int dx = x - centerX;
      int dy = y - centerY;
      
      float sum = 0;
      // Interference of 7 waves
      for (int k = 0; k < 7; k++) {
        float angle = k * TWO_PI / 7 + phase;
        float wave = cos(dx * cos(angle) * 0.05 + dy * sin(angle) * 0.05 + phase);
        sum += wave;
      }
      
      byte colorVal = (byte)((sum + 7) * 18);
      M5.Lcd.fillRect(x, y, 2, 2, rainbow(colorVal));
    }
  }
}

// ============ HYPERBOLIC GRID ============
void drawHyperbolicGrid() {
  static float rotation = 0;
  rotation += 0.01;
  
  M5.Lcd.fillScreen(BLACK);
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  int radius = 110;
  
  // Poincaré disk model - draw hyperbolic lines
  for (int i = 0; i < 12; i++) {
    float angle = rotation + i * TWO_PI / 12;
    
    // Draw geodesics (circles orthogonal to boundary)
    for (float t = -0.9; t < 0.9; t += 0.1) {
      float x1 = centerX + cos(angle) * t * radius;
      float y1 = centerY + sin(angle) * t * radius;
      float x2 = centerX + cos(angle) * (t + 0.1) * radius;
      float y2 = centerY + sin(angle) * (t + 0.1) * radius;
      
      M5.Lcd.drawLine(x1, y1, x2, y2, rainbow((byte)(i * 20)));
    }
  }
  
  // Draw radial circles
  for (int r = 20; r < radius; r += 20) {
    M5.Lcd.drawCircle(centerX, centerY, r, rainbow((byte)(r * 2 + rotation * 50)));
  }
}

// ============ STRANGE ATTRACTOR (Lorenz) ============
void drawStrangeAttractor() {
  static float x = 0.1, y = 0, z = 0;
  static float time = 0;
  time += 0.01;
  
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 2));
  
  // Lorenz attractor parameters
  float sigma = 10.0;
  float rho = 28.0;
  float beta = 8.0 / 3.0;
  float dt = 0.01;
  
  // Draw multiple steps per frame
  for (int step = 0; step < 50; step++) {
    float dx = sigma * (y - x);
    float dy = x * (rho - z) - y;
    float dz = x * y - beta * z;
    
    x += dx * dt;
    y += dy * dt;
    z += dz * dt;
    
    // Project to 2D
    int px = SCREEN_WIDTH / 2 + x * 4;
    int py = SCREEN_HEIGHT / 2 - y * 4;
    
    if (px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) {
      byte colorVal = (byte)(z * 3 + time * 20);
      M5.Lcd.drawPixel(px, py, rainbow(colorVal));
      M5.Lcd.drawPixel(px + 1, py, rainbow(colorVal));
    }
  }
}

// ============ CELLULAR AUTOMATA (Brian's Brain) ============
#define CA_WIDTH 80
#define CA_HEIGHT 60
byte caGrid[CA_HEIGHT][CA_WIDTH];
byte caState[CA_HEIGHT][CA_WIDTH]; // 0=dead, 1=alive, 2=dying

void initCellularAutomata() {
  M5.Lcd.fillScreen(BLACK);
  // Random initial state
  for (int y = 0; y < CA_HEIGHT; y++) {
    for (int x = 0; x < CA_WIDTH; x++) {
      caState[y][x] = random(100) < 5 ? 1 : 0;
    }
  }
}

void drawCellularAutomata() {
  // Brian's Brain rules
  byte newState[CA_HEIGHT][CA_WIDTH];
  
  for (int y = 0; y < CA_HEIGHT; y++) {
    for (int x = 0; x < CA_WIDTH; x++) {
      int neighbors = 0;
      
      // Count alive neighbors
      for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
          if (dx == 0 && dy == 0) continue;
          int nx = (x + dx + CA_WIDTH) % CA_WIDTH;
          int ny = (y + dy + CA_HEIGHT) % CA_HEIGHT;
          if (caState[ny][nx] == 1) neighbors++;
        }
      }
      
      // Brian's Brain rules
      if (caState[y][x] == 0 && neighbors == 2) {
        newState[y][x] = 1; // Birth
      } else if (caState[y][x] == 1) {
        newState[y][x] = 2; // Dying
      } else if (caState[y][x] == 2) {
        newState[y][x] = 0; // Dead
      } else {
        newState[y][x] = 0;
      }
    }
  }
  
  memcpy(caState, newState, sizeof(caState));
  
  // Draw
  for (int y = 0; y < CA_HEIGHT; y++) {
    for (int x = 0; x < CA_WIDTH; x++) {
      uint16_t color = BLACK;
      if (caState[y][x] == 1) {
        color = M5.Lcd.color565(0, 255, 255); // Alive - cyan
      } else if (caState[y][x] == 2) {
        color = M5.Lcd.color565(255, 0, 0); // Dying - red
      }
      M5.Lcd.fillRect(x * 4, y * 4, 4, 4, color);
    }
  }
}

// ============ CRYSTAL GROWTH (DLA) ============
#define CRYSTAL_PARTICLES 30
struct CrystalParticle {
  int x, y;
  bool stuck;
};

CrystalParticle crystalParticles[CRYSTAL_PARTICLES];
byte crystalGrid[120][160]; // Reduced size - 2px per cell

void initCrystalGrowth() {
  M5.Lcd.fillScreen(BLACK);
  memset(crystalGrid, 0, sizeof(crystalGrid));
  
  // Seed crystal in center
  crystalGrid[60][80] = 1;
  M5.Lcd.fillRect(160, 120, 2, 2, WHITE);
  
  // Initialize particles
  for (int i = 0; i < CRYSTAL_PARTICLES; i++) {
    crystalParticles[i].stuck = false;
  }
}

void drawCrystalGrowth() {
  // Spawn new particles
  for (int i = 0; i < CRYSTAL_PARTICLES; i++) {
    if (!crystalParticles[i].stuck) {
      // Random walk
      if (random(100) < 5) {
        crystalParticles[i].x = random(160);
        crystalParticles[i].y = random(120);
      }
      
      // Move particle
      int dx = random(-1, 2);
      int dy = random(-1, 2);
      crystalParticles[i].x += dx;
      crystalParticles[i].y += dy;
      
      // Wrap around
      crystalParticles[i].x = (crystalParticles[i].x + 160) % 160;
      crystalParticles[i].y = (crystalParticles[i].y + 120) % 120;
      
      // Check if adjacent to stuck particle
      for (int cy = -1; cy <= 1; cy++) {
        for (int cx = -1; cx <= 1; cx++) {
          int checkX = crystalParticles[i].x + cx;
          int checkY = crystalParticles[i].y + cy;
          
          if (checkX >= 0 && checkX < 160 && 
              checkY >= 0 && checkY < 120) {
            if (crystalGrid[checkY][checkX]) {
              crystalParticles[i].stuck = true;
              crystalGrid[crystalParticles[i].y][crystalParticles[i].x] = 1;
              
              // Draw with color based on distance from center
              int dx = crystalParticles[i].x - 80;
              int dy = crystalParticles[i].y - 60;
              float dist = sqrt(dx*dx + dy*dy);
              byte colorVal = (byte)(dist * 3);
              M5.Lcd.fillRect(crystalParticles[i].x * 2, crystalParticles[i].y * 2, 2, 2, rainbow(colorVal));
              goto nextParticle;
            }
          }
        }
      }
      nextParticle:;
    }
  }
}

// ============ QUANTUM TUNNELS (Feedback Loop) ============
byte tunnelBuffer[60][80];

void drawQuantumTunnels() {
  static float rotation = 0;
  static float zoom = 1.0;
  rotation += 0.03;
  zoom = 1.0 + sin(rotation * 0.5) * 0.1;
  
  // Read current screen into buffer (downsampled)
  for (int y = 0; y < 60; y++) {
    for (int x = 0; x < 80; x++) {
      // Sample and store hue
      tunnelBuffer[y][x] = (x + y + (int)(rotation * 10)) % 256;
    }
  }
  
  // Draw transformed buffer back with rotation and zoom
  int centerX = 40;
  int centerY = 30;
  
  for (int y = 0; y < 60; y++) {
    for (int x = 0; x < 80; x++) {
      int dx = x - centerX;
      int dy = y - centerY;
      
      // Rotate and zoom
      float angle = atan2(dy, dx) + rotation;
      float radius = sqrt(dx * dx + dy * dy) * zoom;
      
      int srcX = centerX + cos(angle) * radius;
      int srcY = centerY + sin(angle) * radius;
      
      if (srcX >= 0 && srcX < 80 && srcY >= 0 && srcY < 60) {
        byte colorVal = tunnelBuffer[srcY][srcX] + (byte)(rotation * 10);
        M5.Lcd.fillRect(x * 4, y * 4, 4, 4, rainbow(colorVal));
      }
    }
  }
}

// ============ FRACTAL SPARKS ============
#define SPARK_PARTICLES 50
struct SparkParticle {
  float x, y, z;
  byte brightness;
  byte trail;
};

SparkParticle sparkParticles[SPARK_PARTICLES];

void initFractalSparks() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < SPARK_PARTICLES; i++) {
    sparkParticles[i].x = random(100) / 10.0;
    sparkParticles[i].y = random(100) / 10.0;
    sparkParticles[i].z = random(100) / 10.0;
    sparkParticles[i].brightness = random(200, 255);
    sparkParticles[i].trail = 0;
  }
}

void drawFractalSparks() {
  // Fade trails
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 2));
  
  // Simple attractor (Aizawa-like)
  for (int i = 0; i < SPARK_PARTICLES; i++) {
    float a = 0.95, b = 0.7, c = 0.6, d = 3.5, e = 0.25, f = 0.1;
    
    float dx = (sparkParticles[i].z - b) * sparkParticles[i].x - d * sparkParticles[i].y;
    float dy = d * sparkParticles[i].x + (sparkParticles[i].z - b) * sparkParticles[i].y;
    float dz = c + a * sparkParticles[i].z - (sparkParticles[i].z * sparkParticles[i].z * sparkParticles[i].z) / 3.0 - 
               sparkParticles[i].x * sparkParticles[i].x - sparkParticles[i].y * sparkParticles[i].y + f * sparkParticles[i].z * sparkParticles[i].x * sparkParticles[i].x * sparkParticles[i].x;
    
    sparkParticles[i].x += dx * 0.01;
    sparkParticles[i].y += dy * 0.01;
    sparkParticles[i].z += dz * 0.01;
    
    // Sparkle effect
    sparkParticles[i].brightness = 128 + sin(sparkParticles[i].trail * 0.1) * 127;
    sparkParticles[i].trail++;
    
    // Draw
    int px = SCREEN_WIDTH / 2 + sparkParticles[i].x * 15;
    int py = SCREEN_HEIGHT / 2 + sparkParticles[i].y * 15;
    
    if (px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) {
      byte colorVal = sparkParticles[i].brightness;
      M5.Lcd.fillCircle(px, py, 2, rainbow(colorVal));
    }
  }
}

// ============ VORONOI BLOOM ============
#define BLOOM_SEEDS 15
struct BloomSeed {
  float x, y;
  float vx, vy;
  byte hue;
};

BloomSeed bloomSeeds[BLOOM_SEEDS];

void initVoronoiBloom() {
  for (int i = 0; i < BLOOM_SEEDS; i++) {
    bloomSeeds[i].x = random(SCREEN_WIDTH);
    bloomSeeds[i].y = random(SCREEN_HEIGHT);
    bloomSeeds[i].vx = random(-20, 21) / 10.0;
    bloomSeeds[i].vy = random(-20, 21) / 10.0;
    bloomSeeds[i].hue = random(256);
  }
}

void drawVoronoiBloom() {
  // Update seeds
  for (int i = 0; i < BLOOM_SEEDS; i++) {
    bloomSeeds[i].x += bloomSeeds[i].vx;
    bloomSeeds[i].y += bloomSeeds[i].vy;
    bloomSeeds[i].hue = (bloomSeeds[i].hue + 1) % 256;
    
    if (bloomSeeds[i].x < 0 || bloomSeeds[i].x >= SCREEN_WIDTH) bloomSeeds[i].vx *= -1;
    if (bloomSeeds[i].y < 0 || bloomSeeds[i].y >= SCREEN_HEIGHT) bloomSeeds[i].vy *= -1;
  }
  
  // Approximate Voronoi with Manhattan distance
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    for (int x = 0; x < SCREEN_WIDTH; x += 3) {
      int minDist = 10000;
      int closest = 0;
      
      for (int i = 0; i < BLOOM_SEEDS; i++) {
        int dx = abs(x - (int)bloomSeeds[i].x);
        int dy = abs(y - (int)bloomSeeds[i].y);
        int dist = dx + dy; // Manhattan distance (cheap!)
        
        if (dist < minDist) {
          minDist = dist;
          closest = i;
        }
      }
      
      M5.Lcd.fillRect(x, y, 3, 3, rainbow(bloomSeeds[closest].hue));
    }
  }
}

// ============ PERLIN NEBULA ============
byte perlinStrip[320];

void drawPerlinNebula() {
  static float time = 0;
  time += 0.05;
  
  // Generate 1D noise strip
  for (int x = 0; x < 320; x++) {
    float noise = sin(x * 0.03 + time) * 0.5 + 
                  sin(x * 0.07 - time * 1.3) * 0.3 +
                  sin(x * 0.13 + time * 0.7) * 0.2;
    perlinStrip[x] = (byte)((noise + 1.0) * 127);
  }
  
  // Draw with vertical warping
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    float warp = sin(y * 0.1 + time) * 20;
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      int lookupX = (int)(x + warp) % 320;
      if (lookupX < 0) lookupX += 320;
      
      byte colorVal = perlinStrip[lookupX] + (y / 2);
      M5.Lcd.drawPixel(x, y, rainbow(colorVal));
    }
  }
}

// ============ FRACTAL MOSAIC ============
void drawFractalMosaic() {
  static float time = 0;
  static byte microJulia[64][64];
  time += 0.02;
  
  // Generate micro Julia set
  float cReal = 0.355 + cos(time) * 0.2;
  float cImag = 0.355 + sin(time) * 0.2;
  
  for (int py = 0; py < 64; py++) {
    for (int px = 0; px < 64; px++) {
      float zReal = (px - 32) / 16.0;
      float zImag = (py - 32) / 16.0;
      
      int iter = 0;
      while (zReal * zReal + zImag * zImag < 4 && iter < 32) {
        float temp = zReal * zReal - zImag * zImag + cReal;
        zImag = 2 * zReal * zImag + cImag;
        zReal = temp;
        iter++;
      }
      
      microJulia[py][px] = iter * 8;
    }
  }
  
  // Tile across screen with rotation
  for (int ty = 0; ty < 4; ty++) {
    for (int tx = 0; tx < 5; tx++) {
      byte hueShift = (tx + ty) * 40 + time * 10;
      
      for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++) {
          int screenX = tx * 64 + x;
          int screenY = ty * 60 + y;
          
          if (screenX < SCREEN_WIDTH && screenY < SCREEN_HEIGHT) {
            M5.Lcd.drawPixel(screenX, screenY, rainbow(microJulia[y][x] + hueShift));
          }
        }
      }
    }
  }
}

// ============ SNOWFALL ============
#define NUM_SNOWFLAKES 60
struct Snowflake {
  float x, y;
  float speed;
  float drift;
  byte size;
};

Snowflake snowflakes[NUM_SNOWFLAKES];

void initSnowfall() {
  M5.Lcd.fillScreen(M5.Lcd.color565(10, 10, 30));
  for (int i = 0; i < NUM_SNOWFLAKES; i++) {
    snowflakes[i].x = random(SCREEN_WIDTH);
    snowflakes[i].y = random(SCREEN_HEIGHT);
    snowflakes[i].speed = random(5, 15) / 10.0;
    snowflakes[i].drift = random(-10, 11) / 10.0;
    snowflakes[i].size = random(1, 4);
  }
}

void drawSnowfall() {
  // Dark winter sky with fade
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(10, 10, 30));
  
  for (int i = 0; i < NUM_SNOWFLAKES; i++) {
    // Update position
    snowflakes[i].y += snowflakes[i].speed;
    snowflakes[i].x += snowflakes[i].drift;
    
    // Wrap around
    if (snowflakes[i].y > SCREEN_HEIGHT) {
      snowflakes[i].y = 0;
      snowflakes[i].x = random(SCREEN_WIDTH);
    }
    if (snowflakes[i].x < 0) snowflakes[i].x = SCREEN_WIDTH;
    if (snowflakes[i].x >= SCREEN_WIDTH) snowflakes[i].x = 0;
    
    // Draw snowflake
    M5.Lcd.fillCircle(snowflakes[i].x, snowflakes[i].y, snowflakes[i].size, WHITE);
  }
}

// ============ METEOR SHOWER ============
#define NUM_METEORS 8
struct Meteor {
  float x, y;
  float vx, vy;
  byte trail;
  bool active;
};

Meteor meteors[NUM_METEORS];

void initMeteorShower() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < NUM_METEORS; i++) {
    meteors[i].active = false;
  }
}

void drawMeteorShower() {
  // Fade background
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 5));
  
  // Draw stars
  for (int i = 0; i < 30; i++) {
    int sx = (i * 37) % SCREEN_WIDTH;
    int sy = (i * 53) % SCREEN_HEIGHT;
    M5.Lcd.drawPixel(sx, sy, M5.Lcd.color565(200, 200, 200));
  }
  
  // Spawn meteors
  for (int i = 0; i < NUM_METEORS; i++) {
    if (!meteors[i].active && random(100) < 3) {
      meteors[i].x = random(SCREEN_WIDTH);
      meteors[i].y = 0;
      meteors[i].vx = random(-30, 31) / 10.0;
      meteors[i].vy = random(40, 80) / 10.0;
      meteors[i].trail = 20;
      meteors[i].active = true;
    }
    
    if (meteors[i].active) {
      // Draw meteor trail
      for (int t = 0; t < meteors[i].trail; t++) {
        int tx = meteors[i].x - meteors[i].vx * t * 0.5;
        int ty = meteors[i].y - meteors[i].vy * t * 0.5;
        
        if (tx >= 0 && tx < SCREEN_WIDTH && ty >= 0 && ty < SCREEN_HEIGHT) {
          byte brightness = 255 - (t * 255 / meteors[i].trail);
          uint16_t color = M5.Lcd.color565(brightness, brightness / 2, 0);
          M5.Lcd.drawPixel(tx, ty, color);
        }
      }
      
      // Draw meteor head
      M5.Lcd.fillCircle(meteors[i].x, meteors[i].y, 2, M5.Lcd.color565(255, 200, 100));
      
      // Update position
      meteors[i].x += meteors[i].vx;
      meteors[i].y += meteors[i].vy;
      
      if (meteors[i].y >= SCREEN_HEIGHT || meteors[i].x < 0 || meteors[i].x >= SCREEN_WIDTH) {
        meteors[i].active = false;
      }
    }
  }
}

// ============ HEXAGON GRID ============
void drawHexagonGrid() {
  static float phase = 0;
  phase += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  int hexSize = 20;
  float hexHeight = hexSize * sqrt(3);
  
  for (int row = -1; row < 8; row++) {
    for (int col = -1; col < 12; col++) {
      float x = col * hexSize * 1.5 + 10;
      float y = row * hexHeight + (col % 2) * hexHeight / 2 + 10;
      
      // Animated color based on position and time
      float dist = sqrt(pow(x - SCREEN_WIDTH/2, 2) + pow(y - SCREEN_HEIGHT/2, 2));
      byte colorVal = (byte)(dist + phase * 50);
      uint16_t color = rainbow(colorVal);
      
      // Draw hexagon
      for (int i = 0; i < 6; i++) {
        float angle1 = i * PI / 3;
        float angle2 = (i + 1) * PI / 3;
        
        int x1 = x + cos(angle1) * hexSize;
        int y1 = y + sin(angle1) * hexSize;
        int x2 = x + cos(angle2) * hexSize;
        int y2 = y + sin(angle2) * hexSize;
        
        M5.Lcd.drawLine(x1, y1, x2, y2, color);
      }
    }
  }
}

// ============ SINE WAVES GRID ============
void drawSineWavesGrid() {
  static float phase1 = 0, phase2 = 0, phase3 = 0;
  phase1 += 0.05;
  phase2 += 0.07;
  phase3 += 0.03;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Horizontal waves
  for (int i = 0; i < 8; i++) {
    float prevX = 0, prevY = 0;
    byte colorVal = i * 30 + phase1 * 10;
    
    for (int x = 0; x < SCREEN_WIDTH; x += 3) {
      float y = SCREEN_HEIGHT / 2 + sin(x * 0.05 + phase1 + i * 0.5) * 30 + i * 20 - 80;
      
      if (x > 0) {
        M5.Lcd.drawLine(prevX, prevY, x, y, rainbow(colorVal));
      }
      prevX = x;
      prevY = y;
    }
  }
  
  // Vertical waves
  for (int i = 0; i < 6; i++) {
    float prevX = 0, prevY = 0;
    byte colorVal = i * 40 + phase2 * 15;
    
    for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
      float x = SCREEN_WIDTH / 2 + sin(y * 0.05 + phase2 + i * 0.5) * 40 + i * 30 - 90;
      
      if (y > 0) {
        M5.Lcd.drawLine(prevX, prevY, x, y, rainbow(colorVal));
      }
      prevX = x;
      prevY = y;
    }
  }
  
  // Diagonal waves
  for (int i = 0; i < 6; i++) {
    float prevX = 0, prevY = 0;
    byte colorVal = i * 50 + phase3 * 20;
    
    for (int t = 0; t < 100; t++) {
      float x = t * 3.2;
      float y = t * 2.4 + sin(t * 0.1 + phase3 + i * 0.4) * 20;
      
      if (t > 0 && x < SCREEN_WIDTH && y < SCREEN_HEIGHT) {
        M5.Lcd.drawLine(prevX, prevY, x, y, rainbow(colorVal));
      }
      prevX = x;
      prevY = y;
    }
  }
}

// ============ RGB SHIFT (Chromatic Aberration) ============
void drawRGBShift() {
  static float time = 0;
  static float shiftAmount = 0;
  time += 0.05;
  shiftAmount = sin(time) * 5 + 5;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Draw geometric shapes with RGB separation
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  
  // Rotating square with chromatic aberration
  for (int i = 0; i < 4; i++) {
    float angle = time + i * PI / 2;
    int size = 60 + sin(time * 0.5) * 20;
    
    int x1 = centerX + cos(angle) * size;
    int y1 = centerY + sin(angle) * size;
    int x2 = centerX + cos(angle + PI / 2) * size;
    int y2 = centerY + sin(angle + PI / 2) * size;
    
    // Red channel (shifted)
    M5.Lcd.drawLine(x1 - shiftAmount, y1, x2 - shiftAmount, y2, M5.Lcd.color565(255, 0, 0));
    
    // Green channel (centered)
    M5.Lcd.drawLine(x1, y1, x2, y2, M5.Lcd.color565(0, 255, 0));
    
    // Blue channel (shifted opposite)
    M5.Lcd.drawLine(x1 + shiftAmount, y1, x2 + shiftAmount, y2, M5.Lcd.color565(0, 0, 255));
  }
  
  // Concentric circles with aberration
  for (int r = 20; r < 100; r += 20) {
    M5.Lcd.drawCircle(centerX - shiftAmount, centerY, r, M5.Lcd.color565(255, 0, 0));
    M5.Lcd.drawCircle(centerX, centerY, r, M5.Lcd.color565(0, 255, 0));
    M5.Lcd.drawCircle(centerX + shiftAmount, centerY, r, M5.Lcd.color565(0, 0, 255));
  }
}

// ============ TV STATIC ============
void drawTVStatic() {
  static int frameCount = 0;
  frameCount++;
  
  // Full screen static
  for (int y = 0; y < SCREEN_HEIGHT; y += 2) {
    for (int x = 0; x < SCREEN_WIDTH; x += 2) {
      byte noise = random(256);
      uint16_t color = M5.Lcd.color565(noise, noise, noise);
      M5.Lcd.fillRect(x, y, 2, 2, color);
    }
  }
  
  // Add scan lines every few frames
  if (frameCount % 10 < 5) {
    for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
      M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, M5.Lcd.color565(50, 50, 50));
    }
  }
  
  // Occasional glitches
  if (random(100) < 10) {
    int glitchY = random(SCREEN_HEIGHT);
    int glitchHeight = random(5, 20);
    for (int y = glitchY; y < glitchY + glitchHeight && y < SCREEN_HEIGHT; y++) {
      M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, random(65536));
    }
  }
}

// ============ PARTICLE FOUNTAIN ============
#define FOUNTAIN_PARTICLES 80
struct FountainParticle {
  float x, y;
  float vx, vy;
  byte life;
  byte hue;
};

FountainParticle fountainParticles[FOUNTAIN_PARTICLES];

void initParticleFountain() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < FOUNTAIN_PARTICLES; i++) {
    fountainParticles[i].life = 0;
  }
}

void drawParticleFountain() {
  // Fade background
  M5.Lcd.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, M5.Lcd.color565(0, 0, 5));
  
  // Spawn particles at bottom center
  for (int i = 0; i < FOUNTAIN_PARTICLES; i++) {
    if (fountainParticles[i].life == 0 && random(100) < 15) {
      fountainParticles[i].x = SCREEN_WIDTH / 2 + random(-10, 11);
      fountainParticles[i].y = SCREEN_HEIGHT - 5;
      fountainParticles[i].vx = random(-20, 21) / 10.0;
      fountainParticles[i].vy = -random(30, 60) / 10.0;
      fountainParticles[i].life = 255;
      fountainParticles[i].hue = random(256);
    }
    
    if (fountainParticles[i].life > 0) {
      // Physics
      fountainParticles[i].vy += 0.2; // Gravity
      fountainParticles[i].x += fountainParticles[i].vx;
      fountainParticles[i].y += fountainParticles[i].vy;
      fountainParticles[i].life -= 3;
      
      // Draw
      if (fountainParticles[i].y >= 0 && fountainParticles[i].y < SCREEN_HEIGHT &&
          fountainParticles[i].x >= 0 && fountainParticles[i].x < SCREEN_WIDTH) {
        M5.Lcd.fillCircle(fountainParticles[i].x, fountainParticles[i].y, 2, 
                         rainbow(fountainParticles[i].hue));
      }
      
      // Reset if out of bounds
      if (fountainParticles[i].y > SCREEN_HEIGHT || fountainParticles[i].life == 0) {
        fountainParticles[i].life = 0;
      }
    }
  }
}

// ============ COLOR CYCLE BARS ============
void drawColorCycleBars() {
  static float rotation = 0;
  rotation += 0.02;
  
  int centerX = SCREEN_WIDTH / 2;
  int centerY = SCREEN_HEIGHT / 2;
  int numBars = 12;
  
  for (int i = 0; i < numBars; i++) {
    float angle = rotation + i * TWO_PI / numBars;
    byte colorVal = (byte)(i * 256 / numBars + rotation * 50);
    uint16_t color = rainbow(colorVal);
    
    // Draw rotating bars from center
    int x1 = centerX;
    int y1 = centerY;
    int x2 = centerX + cos(angle) * 120;
    int y2 = centerY + sin(angle) * 120;
    
    // Draw thick line
    for (int t = -3; t <= 3; t++) {
      int offsetX = -sin(angle) * t;
      int offsetY = cos(angle) * t;
      M5.Lcd.drawLine(x1 + offsetX, y1 + offsetY, x2 + offsetX, y2 + offsetY, color);
    }
  }
  
  // Draw center circle
  M5.Lcd.fillCircle(centerX, centerY, 15, rainbow((byte)(rotation * 50)));
  M5.Lcd.drawCircle(centerX, centerY, 16, WHITE);
}

// ============ HYBRID 1: AURORA FIRE ============
void drawAuroraFire() {
  static float time = 0;
  static byte heat[SCREEN_WIDTH];
  time += 0.03;
  
  // Cool down heat map
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    heat[x] = heat[x] > 15 ? heat[x] - 15 : 0;
  }
  
  // Add heat at bottom with aurora-like waves
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    float wave = sin(x * 0.05 + time) * 0.5 + sin(x * 0.08 - time * 1.2) * 0.3 + 0.5;
    if (random(100) < 60) {
      heat[x] = min(255, heat[x] + random(100, 200) * wave);
    }
  }
  
  // Draw fire with aurora colors
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      // Calculate heat propagation upward
      int heatIndex = heat[x] * (SCREEN_HEIGHT - y) / SCREEN_HEIGHT;
      
      // Aurora color palette (cyan, magenta, green, blue)
      uint16_t color = BLACK;
      if (heatIndex > 200) {
        color = M5.Lcd.color565(100 + sin(time + x * 0.1) * 155, 255, 200); // Cyan-white
      } else if (heatIndex > 150) {
        color = M5.Lcd.color565(150, 100 + sin(time + x * 0.1) * 155, 255); // Blue-magenta
      } else if (heatIndex > 100) {
        color = M5.Lcd.color565(50, 200, 150 + sin(time + x * 0.1) * 105); // Green-cyan
      } else if (heatIndex > 50) {
        color = M5.Lcd.color565(30, 100, 200); // Deep blue
      }
      
      // Add sway motion
      int swayX = x + sin(y * 0.1 + time) * 3;
      if (swayX >= 0 && swayX < SCREEN_WIDTH) {
        M5.Lcd.drawPixel(swayX, y, color);
      }
    }
  }
}

// ============ HYBRID 2: METEOR PLASMA ============
#define PLASMA_METEORS 6
struct PlasmaMeteor {
  float x, y;
  float vx, vy;
  byte trail;
  bool active;
  byte plasmaDistortion;
};

PlasmaMeteor plasmaMeteors[PLASMA_METEORS];

void initMeteorPlasma() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < PLASMA_METEORS; i++) {
    plasmaMeteors[i].active = false;
  }
}

void drawMeteorPlasma() {
  static float time = 0;
  time += 0.05;
  
  // Draw plasma background
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    for (int x = 0; x < SCREEN_WIDTH; x += 3) {
      float distortion = 0;
      
      // Add distortion from active meteors
      for (int i = 0; i < PLASMA_METEORS; i++) {
        if (plasmaMeteors[i].active) {
          float dx = x - plasmaMeteors[i].x;
          float dy = y - plasmaMeteors[i].y;
          float dist = sqrt(dx * dx + dy * dy);
          if (dist < 50) {
            distortion += (50 - dist) * 0.1;
          }
        }
      }
      
      float value = sin(x * 0.05 + time + distortion) + 
                    sin(y * 0.05 + time * 1.3 + distortion) +
                    sin((x + y) * 0.03 + time * 0.7);
      
      byte colorVal = (byte)((value + 3) * 42);
      M5.Lcd.fillRect(x, y, 3, 3, rainbow(colorVal));
    }
  }
  
  // Spawn meteors
  for (int i = 0; i < PLASMA_METEORS; i++) {
    if (!plasmaMeteors[i].active && random(100) < 2) {
      plasmaMeteors[i].x = random(SCREEN_WIDTH);
      plasmaMeteors[i].y = 0;
      plasmaMeteors[i].vx = random(-20, 21) / 10.0;
      plasmaMeteors[i].vy = random(30, 60) / 10.0;
      plasmaMeteors[i].trail = 15;
      plasmaMeteors[i].active = true;
    }
    
    if (plasmaMeteors[i].active) {
      // Draw meteor trail with plasma colors
      for (int t = 0; t < plasmaMeteors[i].trail; t++) {
        int tx = plasmaMeteors[i].x - plasmaMeteors[i].vx * t * 0.5;
        int ty = plasmaMeteors[i].y - plasmaMeteors[i].vy * t * 0.5;
        
        if (tx >= 0 && tx < SCREEN_WIDTH && ty >= 0 && ty < SCREEN_HEIGHT) {
          byte brightness = 255 - (t * 255 / plasmaMeteors[i].trail);
          uint16_t color = rainbow(brightness + (byte)(time * 50));
          M5.Lcd.drawPixel(tx, ty, color);
        }
      }
      
      // Draw meteor head
      M5.Lcd.fillCircle(plasmaMeteors[i].x, plasmaMeteors[i].y, 3, WHITE);
      
      // Update position
      plasmaMeteors[i].x += plasmaMeteors[i].vx;
      plasmaMeteors[i].y += plasmaMeteors[i].vy;
      
      if (plasmaMeteors[i].y >= SCREEN_HEIGHT || plasmaMeteors[i].x < 0 || plasmaMeteors[i].x >= SCREEN_WIDTH) {
        plasmaMeteors[i].active = false;
      }
    }
  }
}

// ============ HYBRID 3: SNOW MATRIX ============
#define MATRIX_SNOW_COLS 40
struct SnowMatrixColumn {
  int y;
  int speed;
  byte brightness;
  char snowflake; // Different snowflake characters
};

SnowMatrixColumn snowMatrix[MATRIX_SNOW_COLS];
byte snowAccumulation[SCREEN_WIDTH];

void initSnowMatrix() {
  M5.Lcd.fillScreen(M5.Lcd.color565(5, 0, 15)); // Dark purple aurora sky
  for (int i = 0; i < MATRIX_SNOW_COLS; i++) {
    snowMatrix[i].y = random(-SCREEN_HEIGHT, 0);
    snowMatrix[i].speed = random(1, 4);
    snowMatrix[i].brightness = random(150, 255);
    snowMatrix[i].snowflake = random(3); // 3 types of snowflakes
  }
  memset(snowAccumulation, 0, sizeof(snowAccumulation));
}

void drawSnowMatrix() {
  static float auroraPhase = 0;
  auroraPhase += 0.02;
  
  // Aurora background with fade
  for (int y = 0; y < SCREEN_HEIGHT - 20; y += 4) {
    float wave = sin(y * 0.02 + auroraPhase) * 0.5 + 0.5;
    byte r = wave * 50;
    byte g = (1 - wave) * 30 + 5;
    byte b = 40 + wave * 20;
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, M5.Lcd.color565(r, g, b));
  }
  
  // Draw accumulated snow at bottom
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    if (snowAccumulation[x] > 0) {
      M5.Lcd.fillRect(x, SCREEN_HEIGHT - snowAccumulation[x], 1, snowAccumulation[x], 
                      M5.Lcd.color565(200, 220, 255)); // Icy white
    }
  }
  
  // Update and draw matrix snowflakes
  M5.Lcd.setTextSize(1);
  for (int i = 0; i < MATRIX_SNOW_COLS; i++) {
    int x = i * (SCREEN_WIDTH / MATRIX_SNOW_COLS);
    
    // Draw trail of snowflakes
    for (int trail = 0; trail < 8; trail++) {
      int ty = snowMatrix[i].y - trail * 10;
      if (ty >= 0 && ty < SCREEN_HEIGHT - snowAccumulation[x]) {
        byte brightness = snowMatrix[i].brightness * (8 - trail) / 8;
        
        // Aurora-tinted snowflakes
        byte auroraHue = (byte)(auroraPhase * 50 + x * 2);
        uint16_t color = rainbow(auroraHue);
        
        // Blend with white for snowflake look
        M5.Lcd.setTextColor(color);
        M5.Lcd.setCursor(x, ty);
        
        // Different snowflake symbols
        if (snowMatrix[i].snowflake == 0) M5.Lcd.print("*");
        else if (snowMatrix[i].snowflake == 1) M5.Lcd.print("+");
        else M5.Lcd.print("o");
      }
    }
    
    // Update position
    snowMatrix[i].y += snowMatrix[i].speed;
    
    // Accumulate at bottom
    if (snowMatrix[i].y >= SCREEN_HEIGHT - snowAccumulation[x] - 5) {
      if (snowAccumulation[x] < 20) {
        snowAccumulation[x]++;
      }
      snowMatrix[i].y = -10;
      snowMatrix[i].speed = random(1, 4);
      snowMatrix[i].brightness = random(150, 255);
      snowMatrix[i].snowflake = random(3);
    }
  }
}

// ============ HYBRID 4: JULIA FIRE ============
void drawJuliaFire() {
  static float time = 0;
  static byte heat[80][60]; // Reduced resolution for performance
  time += 0.02;
  
  // Julia set parameters that animate
  float cReal = -0.7 + cos(time * 0.3) * 0.3;
  float cImag = 0.27015 + sin(time * 0.2) * 0.1;
  
  // Generate Julia set with fire intensity
  for (int py = 0; py < 60; py++) {
    for (int px = 0; px < 80; px++) {
      float zReal = (px - 40) / 20.0;
      float zImag = (py - 30) / 20.0;
      
      int iter = 0;
      while (zReal * zReal + zImag * zImag < 4 && iter < 32) {
        float temp = zReal * zReal - zImag * zImag + cReal;
        zImag = 2 * zReal * zImag + cImag;
        zReal = temp;
        iter++;
      }
      
      // Heat intensity based on iteration count
      if (iter < 32) {
        heat[px][py] = (iter * 8) % 256; // Fractal boundary = hot
      } else {
        heat[px][py] = heat[px][py] > 5 ? heat[px][py] - 5 : 0; // Cool inside
      }
    }
  }
  
  // Render fire-colored Julia set
  for (int py = 0; py < 60; py++) {
    for (int px = 0; px < 80; px++) {
      byte h = heat[px][py];
      uint16_t color = BLACK;
      
      // Fire color palette
      if (h > 200) {
        color = M5.Lcd.color565(255, 255, 200 + sin(time + px * 0.1) * 55); // White-yellow flame
      } else if (h > 150) {
        color = M5.Lcd.color565(255, 150 + sin(time + px * 0.1) * 105, 0); // Yellow-orange
      } else if (h > 100) {
        color = M5.Lcd.color565(255, 50 + h / 2, 0); // Orange-red
      } else if (h > 50) {
        color = M5.Lcd.color565(h * 2, 0, 0); // Red-black
      }
      
      M5.Lcd.fillRect(px * 4, py * 4, 4, 4, color);
    }
  }
}

// ============ HYBRID 5: MANDELBROT LIGHTNING ============
void drawMandelbrotLightning() {
  static float time = 0;
  static byte lightningBolt[100][2]; // Lightning path
  static byte boltLength = 0;
  static byte boltLife = 0;
  time += 0.02;
  
  M5.Lcd.fillScreen(M5.Lcd.color565(5, 0, 20)); // Dark stormy sky
  
  // Draw Mandelbrot set boundaries with electric glow
  float zoom = 1.5 + sin(time * 0.5) * 0.5;
  float offsetX = -0.5;
  float offsetY = 0;
  
  for (int py = 0; py < SCREEN_HEIGHT; py += 2) {
    for (int px = 0; px < SCREEN_WIDTH; px += 2) {
      float x0 = (px - SCREEN_WIDTH / 2) / (SCREEN_WIDTH / 4.0) / zoom + offsetX;
      float y0 = (py - SCREEN_HEIGHT / 2) / (SCREEN_HEIGHT / 4.0) / zoom + offsetY;
      
      float x = 0, y = 0;
      int iter = 0;
      
      while (x*x + y*y <= 4 && iter < 50) {
        float xtemp = x*x - y*y + x0;
        y = 2*x*y + y0;
        x = xtemp;
        iter++;
      }
      
      if (iter < 50 && iter > 2) {
        // Draw boundary with electric glow
        byte brightness = (iter * 5) % 256;
        uint16_t color = M5.Lcd.color565(brightness / 2, brightness / 4, brightness);
        M5.Lcd.fillRect(px, py, 2, 2, color);
      }
    }
  }
  
  // Generate lightning bolt along fractal edge
  if (boltLife == 0 && random(100) < 5) {
    // Start lightning at random point on edge
    boltLength = 0;
    int startX = random(SCREEN_WIDTH);
    int startY = random(SCREEN_HEIGHT);
    
    lightningBolt[boltLength][0] = startX;
    lightningBolt[boltLength][1] = startY;
    boltLength++;
    
    // Trace along fractal boundary
    for (int i = 0; i < 50; i++) {
      int nextX = lightningBolt[boltLength-1][0] + random(-10, 11);
      int nextY = lightningBolt[boltLength-1][1] + random(-5, 6);
      
      nextX = constrain(nextX, 0, SCREEN_WIDTH - 1);
      nextY = constrain(nextY, 0, SCREEN_HEIGHT - 1);
      
      lightningBolt[boltLength][0] = nextX;
      lightningBolt[boltLength][1] = nextY;
      boltLength++;
      
      if (boltLength >= 99) break;
    }
    
    boltLife = 10;
  }
  
  // Draw lightning bolt
  if (boltLife > 0) {
    for (int i = 0; i < boltLength - 1; i++) {
      // Main bolt
      M5.Lcd.drawLine(lightningBolt[i][0], lightningBolt[i][1],
                     lightningBolt[i+1][0], lightningBolt[i+1][1],
                     M5.Lcd.color565(200 + random(55), 200 + random(55), 255));
      
      // Glow
      M5.Lcd.drawLine(lightningBolt[i][0] + 1, lightningBolt[i][1],
                     lightningBolt[i+1][0] + 1, lightningBolt[i+1][1],
                     M5.Lcd.color565(100, 100, 200));
    }
    
    boltLife--;
  }
}

// ============ HYBRID 6: DRAGON DNA ============
void drawDragonDNA() {
  static float time = 0;
  static int dragonX[500];
  static int dragonY[500];
  static int dragonLen = 0;
  time += 0.03;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Generate dragon curve (L-system) that morphs into helix
  if (dragonLen == 0) {
    // Simple dragon curve generation
    dragonX[0] = SCREEN_WIDTH / 2;
    dragonY[0] = SCREEN_HEIGHT / 2;
    dragonLen = 1;
    
    int angle = 0;
    int step = 3;
    
    for (int order = 0; order < 10 && dragonLen < 499; order++) {
      int prevLen = dragonLen;
      for (int i = 0; i < prevLen && dragonLen < 499; i++) {
        int dx = cos(angle * PI / 2) * step;
        int dy = sin(angle * PI / 2) * step;
        
        dragonX[dragonLen] = dragonX[dragonLen - 1] + dx;
        dragonY[dragonLen] = dragonY[dragonLen - 1] + dy;
        dragonLen++;
        
        angle = (angle + (i % 2 == 0 ? 1 : -1)) % 4;
      }
    }
  }
  
  // Draw dragon curve morphing into DNA helix
  float morphAmount = (sin(time) + 1) / 2; // 0 to 1
  
  for (int i = 0; i < dragonLen - 1; i++) {
    // Morph between dragon curve and helix
    float progress = (float)i / dragonLen;
    
    // Dragon position
    int dragonPosX = dragonX[i];
    int dragonPosY = dragonY[i];
    
    // DNA helix position
    float helixAngle = progress * 12 + time;
    int helixPosX = SCREEN_WIDTH / 2 + cos(helixAngle) * 60;
    int helixPosY = progress * SCREEN_HEIGHT;
    
    // Interpolate
    int finalX = dragonPosX * (1 - morphAmount) + helixPosX * morphAmount;
    int finalY = dragonPosY * (1 - morphAmount) + helixPosY * morphAmount;
    
    // Color based on position
    byte colorVal = (byte)(progress * 255 + time * 50);
    uint16_t color = rainbow(colorVal);
    
    if (finalX >= 0 && finalX < SCREEN_WIDTH && finalY >= 0 && finalY < SCREEN_HEIGHT) {
      M5.Lcd.fillCircle(finalX, finalY, 2, color);
      
      // Draw opposite strand for DNA
      if (morphAmount > 0.3) {
        int helixPosX2 = SCREEN_WIDTH / 2 - cos(helixAngle) * 60;
        int finalX2 = dragonPosX * (1 - morphAmount) + helixPosX2 * morphAmount;
        
        if (finalX2 >= 0 && finalX2 < SCREEN_WIDTH) {
          M5.Lcd.fillCircle(finalX2, finalY, 2, rainbow(colorVal + 128));
          
          // Draw connecting rungs
          if (i % 5 == 0) {
            M5.Lcd.drawLine(finalX, finalY, finalX2, finalY, M5.Lcd.color565(100, 100, 100));
          }
        }
      }
    }
  }
}

// ============ HYBRID 7: VORONOI STARFIELD ============
#define VORONOI_STARS 200
struct VoronoiStar {
  float x, y;
  float vx, vy;
  byte brightness;
  byte cellId;
};

VoronoiStar voronoiStars[VORONOI_STARS];
int voronoiSeeds[12][2];

void initVoronoiStarfield() {
  M5.Lcd.fillScreen(BLACK);
  
  // Initialize voronoi seed points
  for (int i = 0; i < 12; i++) {
    voronoiSeeds[i][0] = random(SCREEN_WIDTH);
    voronoiSeeds[i][1] = random(SCREEN_HEIGHT);
  }
  
  // Initialize stars
  for (int i = 0; i < VORONOI_STARS; i++) {
    voronoiStars[i].x = random(SCREEN_WIDTH);
    voronoiStars[i].y = random(SCREEN_HEIGHT);
    voronoiStars[i].vx = random(-10, 11) / 20.0;
    voronoiStars[i].vy = random(-10, 11) / 20.0;
    voronoiStars[i].brightness = random(100, 255);
  }
}

void drawVoronoiStarfield() {
  static float time = 0;
  time += 0.02;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Move voronoi seeds
  for (int i = 0; i < 12; i++) {
    voronoiSeeds[i][0] += cos(time + i) * 2;
    voronoiSeeds[i][1] += sin(time * 0.7 + i) * 2;
    
    // Wrap around
    if (voronoiSeeds[i][0] < 0) voronoiSeeds[i][0] = SCREEN_WIDTH;
    if (voronoiSeeds[i][0] >= SCREEN_WIDTH) voronoiSeeds[i][0] = 0;
    if (voronoiSeeds[i][1] < 0) voronoiSeeds[i][1] = SCREEN_HEIGHT;
    if (voronoiSeeds[i][1] >= SCREEN_HEIGHT) voronoiSeeds[i][1] = 0;
  }
  
  // Draw voronoi cell boundaries
  for (int y = 0; y < SCREEN_HEIGHT; y += 4) {
    for (int x = 0; x < SCREEN_WIDTH; x += 4) {
      int nearestDist = 10000;
      int nearest = 0;
      
      for (int i = 0; i < 12; i++) {
        int dx = x - voronoiSeeds[i][0];
        int dy = y - voronoiSeeds[i][1];
        int dist = dx*dx + dy*dy;
        if (dist < nearestDist) {
          nearestDist = dist;
          nearest = i;
        }
      }
      
      // Draw subtle cell colors
      byte colorVal = nearest * 20 + time * 10;
      M5.Lcd.fillRect(x, y, 4, 4, rainbow(colorVal));
    }
  }
  
  // Update and draw stars
  for (int i = 0; i < VORONOI_STARS; i++) {
    voronoiStars[i].x += voronoiStars[i].vx;
    voronoiStars[i].y += voronoiStars[i].vy;
    
    // Wrap around
    if (voronoiStars[i].x < 0) voronoiStars[i].x = SCREEN_WIDTH;
    if (voronoiStars[i].x >= SCREEN_WIDTH) voronoiStars[i].x = 0;
    if (voronoiStars[i].y < 0) voronoiStars[i].y = SCREEN_HEIGHT;
    if (voronoiStars[i].y >= SCREEN_HEIGHT) voronoiStars[i].y = 0;
    
    // Draw star
    M5.Lcd.fillCircle(voronoiStars[i].x, voronoiStars[i].y, 1, 
                     M5.Lcd.color565(voronoiStars[i].brightness, 
                                    voronoiStars[i].brightness, 
                                    voronoiStars[i].brightness));
  }
}

// ============ HYBRID 8: FIREWORK TUNNEL ============
#define TUNNEL_FIREWORKS 6
struct TunnelFirework {
  float x, y, z; // 3D position
  float vx, vy, vz;
  byte life;
  byte hue;
  bool active;
};

TunnelFirework tunnelFireworks[TUNNEL_FIREWORKS];

void initFireworkTunnel() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < TUNNEL_FIREWORKS; i++) {
    tunnelFireworks[i].active = false;
  }
}

void drawFireworkTunnel() {
  static float tunnelAngle = 0;
  tunnelAngle += 0.05;
  
  M5.Lcd.fillScreen(BLACK);
  
  // Draw tunnel with rings
  for (int z = 1; z < 20; z++) {
    float ringZ = z * 15 + tunnelAngle * 10;
    float ringSize = 300.0 / z;
    
    if (ringSize < 5) continue;
    
    byte colorVal = (z * 10 + tunnelAngle * 20);
    uint16_t color = rainbow(colorVal);
    
    M5.Lcd.drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, ringSize, color);
  }
  
  // Spawn fireworks
  for (int i = 0; i < TUNNEL_FIREWORKS; i++) {
    if (!tunnelFireworks[i].active && random(100) < 3) {
      tunnelFireworks[i].x = random(-50, 51);
      tunnelFireworks[i].y = random(-50, 51);
      tunnelFireworks[i].z = 20;
      tunnelFireworks[i].vx = 0;
      tunnelFireworks[i].vy = 0;
      tunnelFireworks[i].vz = -2;
      tunnelFireworks[i].life = 100;
      tunnelFireworks[i].hue = random(256);
      tunnelFireworks[i].active = true;
    }
    
    if (tunnelFireworks[i].active) {
      // Move through tunnel
      tunnelFireworks[i].z += tunnelFireworks[i].vz;
      tunnelFireworks[i].life -= 2;
      
      // Project to 2D
      if (tunnelFireworks[i].z > 0.5) {
        float scale = 300.0 / tunnelFireworks[i].z;
        int screenX = SCREEN_WIDTH / 2 + tunnelFireworks[i].x * scale;
        int screenY = SCREEN_HEIGHT / 2 + tunnelFireworks[i].y * scale;
        
        // Draw firework explosion
        if (screenX >= 0 && screenX < SCREEN_WIDTH && screenY >= 0 && screenY < SCREEN_HEIGHT) {
          int size = 2 + (100 - tunnelFireworks[i].life) / 20;
          for (int ray = 0; ray < 8; ray++) {
            float angle = ray * PI / 4;
            int x2 = screenX + cos(angle) * size;
            int y2 = screenY + sin(angle) * size;
            M5.Lcd.drawLine(screenX, screenY, x2, y2, rainbow(tunnelFireworks[i].hue));
          }
          M5.Lcd.fillCircle(screenX, screenY, 2, WHITE);
        }
      }
      
      if (tunnelFireworks[i].life <= 0 || tunnelFireworks[i].z < 0.5) {
        tunnelFireworks[i].active = false;
      }
    }
  }
}

// ============ HYBRID 9: SMOKE LAVA ============
#define LAVA_SEEDS 10
struct LavaCell {
  int x, y;
  byte heat;
  float vx, vy;
};

LavaCell lavaCells[LAVA_SEEDS];

void initSmokeLava() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < LAVA_SEEDS; i++) {
    lavaCells[i].x = random(SCREEN_WIDTH);
    lavaCells[i].y = random(SCREEN_HEIGHT);
    lavaCells[i].heat = random(100, 255);
    lavaCells[i].vx = random(-10, 11) / 20.0;
    lavaCells[i].vy = random(-10, 11) / 20.0;
  }
}

void drawSmokeLava() {
  static float time = 0;
  time += 0.03;
  
  M5.Lcd.fillScreen(M5.Lcd.color565(10, 0, 0));
  
  // Update lava cells
  for (int i = 0; i < LAVA_SEEDS; i++) {
    lavaCells[i].x += lavaCells[i].vx;
    lavaCells[i].y += lavaCells[i].vy;
    lavaCells[i].heat = 100 + sin(time + i) * 155;
    
    // Bounce
    if (lavaCells[i].x < 0 || lavaCells[i].x >= SCREEN_WIDTH) lavaCells[i].vx *= -1;
    if (lavaCells[i].y < 0 || lavaCells[i].y >= SCREEN_HEIGHT) lavaCells[i].vy *= -1;
  }
  
  // Draw voronoi lava
  for (int y = 0; y < SCREEN_HEIGHT; y += 3) {
    for (int x = 0; x < SCREEN_WIDTH; x += 3) {
      int nearestDist = 10000;
      int nearest = 0;
      
      for (int i = 0; i < LAVA_SEEDS; i++) {
        int dx = x - lavaCells[i].x;
        int dy = y - lavaCells[i].y;
        int dist = dx*dx + dy*dy;
        if (dist < nearestDist) {
          nearestDist = dist;
          nearest = i;
        }
      }
      
      // Lava color
      byte heat = lavaCells[nearest].heat;
      uint16_t color;
      if (heat > 200) color = M5.Lcd.color565(255, 200, 0);
      else if (heat > 150) color = M5.Lcd.color565(255, heat, 0);
      else color = M5.Lcd.color565(heat, 0, 0);
      
      M5.Lcd.fillRect(x, y, 3, 3, color);
    }
  }
  
  // Draw smoke trails rising from hot cells
  for (int i = 0; i < LAVA_SEEDS; i++) {
    if (lavaCells[i].heat > 180) {
      for (int s = 0; s < 5; s++) {
        int smokeY = lavaCells[i].y - s * 20;
        int smokeX = lavaCells[i].x + sin(time + s) * 10;
        
        if (smokeY >= 0 && smokeX >= 0 && smokeX < SCREEN_WIDTH) {
          byte opacity = 255 - s * 50;
          M5.Lcd.fillCircle(smokeX, smokeY, 3 + s, M5.Lcd.color565(opacity/2, opacity/2, opacity/2));
        }
      }
    }
  }
}

// ============ FINALE: TETRIS RAIN ============
#define TETRIS_PIECES 8
struct TetrisPiece {
  int x, y;
  int type; // 0-6 for 7 tetrominos
  int rotation;
  byte speed;
  byte hue;
};

TetrisPiece tetrisPieces[TETRIS_PIECES];

// Tetromino shapes (simplified 2x2 or 3x3)
const byte tetrominos[7][4][2] = {
  {{0,0}, {1,0}, {0,1}, {1,1}}, // O
  {{0,0}, {1,0}, {2,0}, {3,0}}, // I
  {{0,0}, {1,0}, {2,0}, {1,1}}, // T
  {{0,0}, {1,0}, {1,1}, {2,1}}, // Z
  {{1,0}, {2,0}, {0,1}, {1,1}}, // S
  {{0,0}, {1,0}, {2,0}, {0,1}}, // L
  {{0,0}, {1,0}, {2,0}, {2,1}}  // J
};

void initTetrisRain() {
  M5.Lcd.fillScreen(BLACK);
  for (int i = 0; i < TETRIS_PIECES; i++) {
    tetrisPieces[i].x = random(0, SCREEN_WIDTH / 10) * 10;
    tetrisPieces[i].y = random(-100, 0);
    tetrisPieces[i].type = random(7);
    tetrisPieces[i].rotation = 0;
    tetrisPieces[i].speed = random(2, 5);
    tetrisPieces[i].hue = random(256);
  }
}

void drawTetrisRain() {
  static float time = 0;
  time += 0.02;
  
  // Dark background with grid
  M5.Lcd.fillScreen(M5.Lcd.color565(5, 5, 20));
  
  // Draw subtle grid
  for (int x = 0; x < SCREEN_WIDTH; x += 10) {
    M5.Lcd.drawFastVLine(x, 0, SCREEN_HEIGHT, M5.Lcd.color565(10, 10, 30));
  }
  for (int y = 0; y < SCREEN_HEIGHT; y += 10) {
    M5.Lcd.drawFastHLine(0, y, SCREEN_WIDTH, M5.Lcd.color565(10, 10, 30));
  }
  
  // Update and draw pieces
  for (int i = 0; i < TETRIS_PIECES; i++) {
    // Update position
    tetrisPieces[i].y += tetrisPieces[i].speed;
    
    // Reset at bottom
    if (tetrisPieces[i].y > SCREEN_HEIGHT) {
      tetrisPieces[i].y = -20;
      tetrisPieces[i].x = random(0, SCREEN_WIDTH / 10) * 10;
      tetrisPieces[i].type = random(7);
      tetrisPieces[i].hue = random(256);
    }
    
    // Draw tetromino
    uint16_t color = rainbow(tetrisPieces[i].hue + (byte)(time * 20));
    
    for (int block = 0; block < 4; block++) {
      int bx = tetrisPieces[i].x + tetrominos[tetrisPieces[i].type][block][0] * 10;
      int by = tetrisPieces[i].y + tetrominos[tetrisPieces[i].type][block][1] * 10;
      
      if (bx >= 0 && bx < SCREEN_WIDTH - 10 && by >= 0 && by < SCREEN_HEIGHT - 10) {
        M5.Lcd.fillRect(bx, by, 9, 9, color);
        M5.Lcd.drawRect(bx, by, 9, 9, WHITE);
      }
    }
  }
}

// ============ MODE MANAGEMENT ============
void changeMode(VisualMode newMode) {
  currentMode = newMode;
  lastModeChange = millis();
  
  // Clear screen and initialize mode
  M5.Lcd.fillScreen(BLACK);
  
  switch (currentMode) {
    case MATRIX_RAIN:
      initMatrixRain();
      break;
    case FIRE:
      initFire();
      break;
    case BOUNCING_BALLS:
      initBouncingBalls();
      break;
    case STARFIELD:
      initStarfield();
      break;
    case NEON_RAIN:
      initNeonRain();
      break;
    case HEAVY_RAIN:
      initHeavyRain();
      break;
    case RAINDROPS:
      initRaindrops();
      break;
    case FIREWORKS:
      initFireworks();
      break;
    case VORONOI_LAVA:
      initVoronoiLava();
      break;
    case INTERFERENCE_RINGS:
      initInterferenceRings();
      break;
    case SMOKE_TRAILS:
      initSmokeTrails();
      break;
    case CELLULAR_AUTOMATA:
      initCellularAutomata();
      break;
    case CRYSTAL_GROWTH:
      initCrystalGrowth();
      break;
    case FRACTAL_SPARKS:
      initFractalSparks();
      break;
    case VORONOI_BLOOM:
      initVoronoiBloom();
      break;
    case SNOWFALL:
      initSnowfall();
      break;
    case METEOR_SHOWER:
      initMeteorShower();
      break;
    case PARTICLE_FOUNTAIN:
      initParticleFountain();
      break;
    case METEOR_PLASMA:
      initMeteorPlasma();
      break;
    case SNOW_MATRIX:
      initSnowMatrix();
      break;
    case VORONOI_STARFIELD:
      initVoronoiStarfield();
      break;
    case FIREWORK_TUNNEL:
      initFireworkTunnel();
      break;
    case SMOKE_LAVA:
      initSmokeLava();
      break;
    case TETRIS_RAIN:
      initTetrisRain();
      break;
    default:
      break;
  }
  
  // Show mode name briefly
  M5.Lcd.setTextSize(2);
  M5.Lcd.setTextColor(WHITE, BLACK);
  M5.Lcd.setCursor(10, 10);
  
  switch (currentMode) {
    case PLASMA:
      M5.Lcd.print("PLASMA");
      break;
    case MATRIX_RAIN:
      M5.Lcd.print("MATRIX RAIN");
      break;
    case FIRE:
      M5.Lcd.print("FIRE");
      break;
    case KALEIDOSCOPE:
      M5.Lcd.print("KALEIDOSCOPE");
      break;
    case BOUNCING_BALLS:
      M5.Lcd.print("BOUNCING BALLS");
      break;
    case SPIRALS:
      M5.Lcd.print("SPIRALS");
      break;
    case WAVES:
      M5.Lcd.print("WAVES");
      break;
    case SIERPINSKI:
      M5.Lcd.print("SIERPINSKI");
      break;
    case MANDELBROT:
      M5.Lcd.print("MANDELBROT");
      break;
    case JULIA:
      M5.Lcd.print("JULIA SET");
      break;
    case RETRO_GEOMETRY:
      M5.Lcd.print("RETRO GEOMETRY");
      break;
    case STARFIELD:
      M5.Lcd.print("STARFIELD");
      break;
    case DNA_HELIX:
      M5.Lcd.print("DNA HELIX");
      break;
    case NEON_RAIN:
      M5.Lcd.print("NEON RAIN");
      break;
    case HEAVY_RAIN:
      M5.Lcd.print("HEAVY RAIN");
      break;
    case MICRO_DOTS:
      M5.Lcd.print("MICRO DOTS");
      break;
    case RAINDROPS:
      M5.Lcd.print("RAINDROPS");
      break;
    case DRAGON_CURVE:
      M5.Lcd.print("DRAGON CURVE");
      break;
    case TUNNEL:
      M5.Lcd.print("TUNNEL");
      break;
    case LISSAJOUS:
      M5.Lcd.print("LISSAJOUS");
      break;
    case FIREWORKS:
      M5.Lcd.print("FIREWORKS");
      break;
    case LIGHTNING:
      M5.Lcd.print("LIGHTNING");
      break;
    case HYPNO_VORTEX:
      M5.Lcd.print("HYPNO VORTEX");
      break;
    case VORONOI_LAVA:
      M5.Lcd.print("VORONOI LAVA");
      break;
    case AURORA:
      M5.Lcd.print("AURORA");
      break;
    case MOIRE_MANDALA:
      M5.Lcd.print("MOIRE MANDALA");
      break;
    case INTERFERENCE_RINGS:
      M5.Lcd.print("INTERFERENCE");
      break;
    case CRT_VECTOR:
      M5.Lcd.print("CRT VECTOR");
      break;
    case LASER_SHOW:
      M5.Lcd.print("LASER SHOW");
      break;
    case SMOKE_TRAILS:
      M5.Lcd.print("SMOKE TRAILS");
      break;
    case GLITCH_ART:
      M5.Lcd.print("GLITCH ART");
      break;
    case WATERCOLOR:
      M5.Lcd.print("WATERCOLOR");
      break;
    case QUASICRYSTAL:
      M5.Lcd.print("QUASICRYSTAL");
      break;
    case HYPERBOLIC_GRID:
      M5.Lcd.print("HYPERBOLIC");
      break;
    case STRANGE_ATTRACTOR:
      M5.Lcd.print("ATTRACTOR");
      break;
    case CELLULAR_AUTOMATA:
      M5.Lcd.print("CELLULAR AUTO");
      break;
    case CRYSTAL_GROWTH:
      M5.Lcd.print("CRYSTAL");
      break;
    case QUANTUM_TUNNELS:
      M5.Lcd.print("QUANTUM");
      break;
    case FRACTAL_SPARKS:
      M5.Lcd.print("SPARKS");
      break;
    case VORONOI_BLOOM:
      M5.Lcd.print("VORONOI BLOOM");
      break;
    case PERLIN_NEBULA:
      M5.Lcd.print("NEBULA");
      break;
    case FRACTAL_MOSAIC:
      M5.Lcd.print("MOSAIC");
      break;
    case SNOWFALL:
      M5.Lcd.print("SNOWFALL");
      break;
    case METEOR_SHOWER:
      M5.Lcd.print("METEOR SHOWER");
      break;
    case HEXAGON_GRID:
      M5.Lcd.print("HEXAGONS");
      break;
    case SINE_WAVES_GRID:
      M5.Lcd.print("SINE WAVES");
      break;
    case RGB_SHIFT:
      M5.Lcd.print("RGB SHIFT");
      break;
    case TV_STATIC:
      M5.Lcd.print("TV STATIC");
      break;
    case PARTICLE_FOUNTAIN:
      M5.Lcd.print("FOUNTAIN");
      break;
    case COLOR_CYCLE_BARS:
      M5.Lcd.print("COLOR BARS");
      break;
    case AURORA_FIRE:
      M5.Lcd.print("AURORA FIRE");
      break;
    case METEOR_PLASMA:
      M5.Lcd.print("METEOR PLASMA");
      break;
    case SNOW_MATRIX:
      M5.Lcd.print("SNOW MATRIX");
      break;
    case JULIA_FIRE:
      M5.Lcd.print("JULIA FIRE");
      break;
    case MANDELBROT_LIGHTNING:
      M5.Lcd.print("MANDEL BOLT");
      break;
    case DRAGON_DNA:
      M5.Lcd.print("DRAGON DNA");
      break;
    case VORONOI_STARFIELD:
      M5.Lcd.print("VORONOI STARS");
      break;
    case FIREWORK_TUNNEL:
      M5.Lcd.print("FIREWORK TUNNEL");
      break;
    case SMOKE_LAVA:
      M5.Lcd.print("SMOKE LAVA");
      break;
    case TETRIS_RAIN:
      M5.Lcd.print("TETRIS RAIN");
      break;
  }
  
  delay(1000);
  M5.Lcd.fillScreen(BLACK);
}

void setup() {
  M5.begin();
  M5.Power.begin();
  M5.Lcd.setBrightness(200);
  M5.Lcd.fillScreen(BLACK);
  
  Serial.begin(115200);
  Serial.println("M5Core Psychedelic Screensavers Starting...");
  
  changeMode(PLASMA);
}

void loop() {
  M5.update();
  
  // Button A: Previous mode
  if (M5.BtnA.wasPressed()) {
    int newMode = (currentMode - 1 + NUM_MODES) % NUM_MODES;
    changeMode((VisualMode)newMode);
    autoChange = false;
  }
  
  // Button B: Toggle auto-change
  if (M5.BtnB.wasPressed()) {
    autoChange = !autoChange;
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setCursor(10, 110);
    M5.Lcd.print("Auto: ");
    M5.Lcd.print(autoChange ? "ON" : "OFF");
    delay(500);
  }
  
  // Button C: Next mode
  if (M5.BtnC.wasPressed()) {
    int newMode = (currentMode + 1) % NUM_MODES;
    changeMode((VisualMode)newMode);
    autoChange = false;
  }
  
  // Auto mode change
  if (autoChange && (millis() - lastModeChange > AUTO_CHANGE_INTERVAL)) {
    int newMode = (currentMode + 1) % NUM_MODES;
    changeMode((VisualMode)newMode);
  }
  
  // Draw current visual
  switch (currentMode) {
    case PLASMA:
      drawPlasma();
      break;
    case MATRIX_RAIN:
      drawMatrixRain();
      break;
    case FIRE:
      drawFire();
      break;
    case KALEIDOSCOPE:
      drawKaleidoscope();
      break;
    case BOUNCING_BALLS:
      drawBouncingBalls();
      break;
    case SPIRALS:
      drawSpirals();
      break;
    case WAVES:
      drawWaves();
      break;
    case SIERPINSKI:
      drawSierpinski();
      break;
    case MANDELBROT:
      drawMandelbrot();
      break;
    case JULIA:
      drawJulia();
      break;
    case RETRO_GEOMETRY:
      drawRetroGeometry();
      break;
    case STARFIELD:
      drawStarfield();
      break;
    case DNA_HELIX:
      drawDNAHelix();
      break;
    case NEON_RAIN:
      drawNeonRain();
      break;
    case HEAVY_RAIN:
      drawHeavyRain();
      break;
    case MICRO_DOTS:
      drawMicroDots();
      break;
    case RAINDROPS:
      drawRaindrops();
      break;
    case DRAGON_CURVE:
      drawDragonCurve();
      break;
    case TUNNEL:
      drawTunnel();
      break;
    case LISSAJOUS:
      drawLissajous();
      break;
    case FIREWORKS:
      drawFireworks();
      break;
    case LIGHTNING:
      drawLightning();
      break;
    case HYPNO_VORTEX:
      drawHypnoVortex();
      break;
    case VORONOI_LAVA:
      drawVoronoiLava();
      break;
    case AURORA:
      drawAurora();
      break;
    case MOIRE_MANDALA:
      drawMoireMandala();
      break;
    case INTERFERENCE_RINGS:
      drawInterferenceRings();
      break;
    case CRT_VECTOR:
      drawCRTVector();
      break;
    case LASER_SHOW:
      drawLaserShow();
      break;
    case SMOKE_TRAILS:
      drawSmokeTrails();
      break;
    case GLITCH_ART:
      drawGlitchArt();
      break;
    case WATERCOLOR:
      drawWatercolor();
      break;
    case QUASICRYSTAL:
      drawQuasicrystal();
      break;
    case HYPERBOLIC_GRID:
      drawHyperbolicGrid();
      break;
    case STRANGE_ATTRACTOR:
      drawStrangeAttractor();
      break;
    case CELLULAR_AUTOMATA:
      drawCellularAutomata();
      break;
    case CRYSTAL_GROWTH:
      drawCrystalGrowth();
      break;
    case QUANTUM_TUNNELS:
      drawQuantumTunnels();
      break;
    case FRACTAL_SPARKS:
      drawFractalSparks();
      break;
    case VORONOI_BLOOM:
      drawVoronoiBloom();
      break;
    case PERLIN_NEBULA:
      drawPerlinNebula();
      break;
    case FRACTAL_MOSAIC:
      drawFractalMosaic();
      break;
    case SNOWFALL:
      drawSnowfall();
      break;
    case METEOR_SHOWER:
      drawMeteorShower();
      break;
    case HEXAGON_GRID:
      drawHexagonGrid();
      break;
    case SINE_WAVES_GRID:
      drawSineWavesGrid();
      break;
    case RGB_SHIFT:
      drawRGBShift();
      break;
    case TV_STATIC:
      drawTVStatic();
      break;
    case PARTICLE_FOUNTAIN:
      drawParticleFountain();
      break;
    case COLOR_CYCLE_BARS:
      drawColorCycleBars();
      break;
    case AURORA_FIRE:
      drawAuroraFire();
      break;
    case METEOR_PLASMA:
      drawMeteorPlasma();
      break;
    case SNOW_MATRIX:
      drawSnowMatrix();
      break;
    case JULIA_FIRE:
      drawJuliaFire();
      break;
    case MANDELBROT_LIGHTNING:
      drawMandelbrotLightning();
      break;
    case DRAGON_DNA:
      drawDragonDNA();
      break;
    case VORONOI_STARFIELD:
      drawVoronoiStarfield();
      break;
    case FIREWORK_TUNNEL:
      drawFireworkTunnel();
      break;
    case SMOKE_LAVA:
      drawSmokeLava();
      break;
    case TETRIS_RAIN:
      drawTetrisRain();
      break;
  }
  
  delay(20);
}

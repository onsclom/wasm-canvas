#include <stdbool.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

extern f64 canvas_width();
extern f64 canvas_height();

extern void ctx_fill_rect(f64 x, f64 y, f64 w, f64 h);
extern void ctx_set_fill_rgba(u32 r, u32 g, u32 b, f64 a);
extern void ctx_set_stroke_rgba(u32 r, u32 g, u32 b, f64 a);
extern void ctx_stroke_rect(f64 x, f64 y, f64 w, f64 h);
extern void ctx_set_line_width(f64 w);

// ---- rng ----

static u32 seed = 42;
static u32 xorshift() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}

// ---- game of life ----

#define COLS 120
#define ROWS 80
#define TICK_INTERVAL 0.08

static u8 grid[ROWS][COLS];
static u8 next[ROWS][COLS];
static u8 age[ROWS][COLS]; // how many generations a cell has been alive
static bool initialized = false;
static f64 timer = 0;

static void init() {
  for (i32 y = 0; y < ROWS; y++) {
    for (i32 x = 0; x < COLS; x++) {
      grid[y][x] = (xorshift() % 4) == 0 ? 1 : 0; // ~25% density
      age[y][x] = 0;
    }
  }
  initialized = true;
}

static i32 count_neighbors(i32 cy, i32 cx) {
  i32 count = 0;
  for (i32 dy = -1; dy <= 1; dy++) {
    for (i32 dx = -1; dx <= 1; dx++) {
      if (dy == 0 && dx == 0)
        continue;
      i32 ny = (cy + dy + ROWS) % ROWS;
      i32 nx = (cx + dx + COLS) % COLS;
      count += grid[ny][nx];
    }
  }
  return count;
}

static void step() {
  for (i32 y = 0; y < ROWS; y++) {
    for (i32 x = 0; x < COLS; x++) {
      i32 n = count_neighbors(y, x);
      if (grid[y][x]) {
        next[y][x] = (n == 2 || n == 3) ? 1 : 0;
      } else {
        next[y][x] = (n == 3) ? 1 : 0;
      }
    }
  }
  for (i32 y = 0; y < ROWS; y++) {
    for (i32 x = 0; x < COLS; x++) {
      if (next[y][x] && grid[y][x]) {
        if (age[y][x] < 255)
          age[y][x]++;
      } else if (next[y][x]) {
        age[y][x] = 0;
      }
      grid[y][x] = next[y][x];
    }
  }
}

void tick(f64 dt) {
  f64 w = canvas_width();
  f64 h = canvas_height();

  if (!initialized)
    init();

  timer += dt;
  while (timer >= TICK_INTERVAL) {
    step();
    timer -= TICK_INTERVAL;
  }

  // Clear background
  ctx_set_fill_rgba(15, 15, 20, 1.0);
  ctx_fill_rect(0, 0, w, h);

  // Compute cell size to fit grid on screen
  f64 cell_w = w / (f64)COLS;
  f64 cell_h = h / (f64)ROWS;
  f64 cell = cell_w < cell_h ? cell_w : cell_h;

  // Center the grid
  f64 ox = (w - cell * COLS) * 0.5;
  f64 oy = (h - cell * ROWS) * 0.5;

  // Draw live cells
  for (i32 y = 0; y < ROWS; y++) {
    for (i32 x = 0; x < COLS; x++) {
      if (!grid[y][x])
        continue;

      // Color shifts from bright cyan to warm white as cells age
      u32 a = age[y][x];
      u32 r, g, b;
      if (a < 10) {
        // Young: bright green
        r = 50 + a * 5;
        g = 220 + (a < 7 ? a * 5 : 35);
        b = 100 + a * 8;
      } else if (a < 40) {
        // Mature: golden
        r = 200 + (a < 55 ? (a - 10) : 45);
        g = 200;
        b = 80;
      } else {
        // Old: warm white
        r = 245;
        g = 235;
        b = 200;
      }

      ctx_set_fill_rgba(r, g, b, 0.9);
      f64 gap = cell > 4 ? 0.5 : 0;
      ctx_fill_rect(ox + x * cell + gap, oy + y * cell + gap, cell - gap * 2,
                    cell - gap * 2);
    }
  }
}

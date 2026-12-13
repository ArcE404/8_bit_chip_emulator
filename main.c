#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <stdio.h>
#ifdef _WIN32
  #include <windows.h>
  void sleep_ms(double ms) { Sleep(ms); }
#else
#include <time.h>
void sleep_ms(unsigned ms) {
      struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
      nanosleep(&ts, NULL);
  }
#endif
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/*⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⢀⣴⣾⠛⢻⣷⣆⠀⠀⣠⣶⠟⠛⢻⣶⣄⠀⠐⠿⣿⣿⣇⡴⢿⣿⣷⡄⠀⠀⣠⣶⡟⠛⠻⣾⡇⠰⢾⣿⣿⠷⠶⠆⢀⣴⣾⠛⠻⣿⣦⡀⠀⠐⢿⣿⣿⣠⠾⣿⣿⣦⠀⠀⠶⣿⣿⣿⠶⠶⠀⣠⣾⠟⠛⠳⣾⠀⠀
⠀⢀⣿⣿⡇⠀⠸⣿⡿⠀⣼⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣿⣿⡏⠀⠀⢻⣿⣿⠀⠀⣿⣿⣧⣀⡀⠘⠇⠀⢸⣿⣿⠀⠀⠀⠘⠿⠿⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠁⠀⠈⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⠀⣿⣿⣦⣀⡀⠘⠀⠀
⠀⢸⣿⣿⡇⠀⠀⠀⠀⠀⣿⣿⡇⠀⠀⠀⣿⣿⣿⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠙⢿⣿⣿⣿⣷⡄⠀⢸⣿⣿⠀⠀⠀⠀⣠⣴⡾⠛⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⠀⠻⣿⣿⣿⣿⣷⡄⠀
⠀⠘⣿⣿⣧⠀⠀⠀⣠⠀⢻⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⣆⠀⠈⠉⢻⣿⡿⠀⢸⣿⣿⡄⠀⠀⣼⣿⣿⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⢰⣆⠀⠈⠙⢿⣿⡇⠀
⠀⠀⠘⠿⣿⣿⣶⡾⠋⠀⠀⠻⢿⣦⣀⣼⠿⠋⠀⠀⠴⠿⠿⠷⠄⠠⠾⠿⠿⠤⠀⡿⢷⣄⣀⣼⠿⠃⠀⠀⢿⣿⣷⡶⠆⠹⣿⣿⣷⠞⢻⣿⣷⡤⠠⠼⠿⠿⠦⠀⠴⠿⠿⠷⠄⠀⠸⢿⣿⣷⠶⢸⡿⣦⣄⣠⣾⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

#define FONTSET_START 0x50 // this is a weird standard, you can put the fonts kinda wherever you like
#define PROGRAM_START 0x200 // this is where the chip 8 is expecting to have a program loaded
#define STACK_MAX 16 // More than this and: "Nice stackoverflow. Nerd."
#define RAM_MAX 4096 // 4kbs of memory, pretty much nothing
#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32
#define PIXEL_SIZE 16 // since the pixel is a square the w and h is the same.
#define FONTSET_SIZE 80
#define CLOCK_TICKS_PER_SECOND 500
#define ROM_PATH "C:\\Users\\augus\\Desktop\\Patio\\Codigos\\8-bit-chip-emulator\\roms\\test_opcode.ch8"

//debug
//#define DEBUG

#define FREE_ARRAY(type, pointer, oldCount) \
reallocate(pointer, sizeof(type) * (oldCount), 0)

static const uint8_t chip8_fontset[FONTSET_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};
/* ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⢀⣀⣀⣀⡀⠀⣀⠀⠀⠀⣸⣿⣿⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⡀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⢀⣀⣀⣀⡀⢀⡀⠀⠀
⠀⠀⢠⣾⣿⡟⠉⠉⠻⣿⣿⠀⠸⠿⣿⣿⣿⣿⠿⠿⠇⠘⠿⣿⣿⣿⣿⣴⢿⣿⣿⣿⡜⠻⣿⣿⣿⣿⠀⠀⠛⢿⣿⣿⣿⡇⠀⠀⠀⢀⣴⣿⡿⠋⠉⣿⣿⣷⡀⠿⠿⣿⣿⣿⡿⠿⠿⠇⠀⣠⣾⣿⠟⠉⠉⠻⣿⡇⠀⠀
⠀⠀⣿⣿⣿⣆⠀⠀⠀⠈⢿⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⢻⣿⣿⣿⠁⠸⣿⣿⣿⠃⠀⢸⣿⣿⣿⠀⠀⠀⠈⣿⣿⣿⡇⠀⠀⢀⣿⣿⣿⠇⠀⠀⣿⣿⣿⡇⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣄⠀⠀⠀⠘⣷⠀⠀
⠀⠀⢿⣿⣿⣿⣿⣷⣦⣄⡀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠈⠉⠁⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⣼⣿⣿⣿⠀⠀⠀⠙⠛⠛⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⢿⣿⣿⣿⣿⣶⣦⣄⠀⠀⠀
⠀⠀⠀⠻⢿⣿⣿⣿⣿⣿⣿⡄⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠈⠻⢿⣿⣿⣿⣿⣿⣷⡀⠀
⠀⠐⣧⠀⠀⠀⠉⠛⣿⣿⣿⡇⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⣆⠀⠀⠀⠀⠀⣄⠀⠀⣿⣿⣿⡇⠀⠀⠀⢸⣆⠀⠀⠀⠉⠻⣿⣿⣿⡇⠀
⠀⠀⣿⣷⡀⠀⠀⠀⣸⣿⡿⠃⠀⠀⢹⣿⣿⣿⣄⣀⣀⠀⢀⣼⣿⣿⣿⡀⠀⠀⠀⠀⠀⠀⠸⣿⣿⣿⣦⣀⣤⡾⣿⣿⣿⣧⣀⠀⠀⠻⣿⣿⣿⣦⣀⣀⣠⣾⠃⠀⠀⢿⣿⣿⣷⣀⣀⡀⢸⣿⣦⡀⠀⠀⠀⣿⣿⡿⠀⠀
⠀⠀⠛⠉⠛⠷⠶⠾⠟⠋⠀⠀⠀⠀⠀⠙⠿⠿⠿⠟⠋⠘⠛⠛⠛⠛⠛⠛⠛⠀⠀⠀⠀⠀⠀⠘⠻⠿⠿⠟⠉⠀⠛⠛⠛⠛⠋⠀⠀⠀⠈⠛⠿⠿⠿⠟⠋⠀⠀⠀⠀⠈⠛⠿⠿⠿⠛⠁⠘⠋⠙⠛⠷⠶⠿⠛⠋⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

typedef struct {
    // i and pc cannot be counter, since some instructions treat them as numbers, like jump, that
    // will set pc to 0xNNN making the program to just jump to that memory location.
    uint16_t i; // index register
    uint16_t pc; // program counter
    uint16_t stack[STACK_MAX]; // stack for subroutines and functions
    uint16_t* stackTop; // we point at the position past the top, that way we can say: point -> index 0 = empty
    uint8_t memory[RAM_MAX]; // this is the ram memory
    // this will not dealy a thing... false advertising... is just that some programs use this as information
    // for custom program logic...
    uint8_t delayTimer;
    uint8_t soundTimer;
    uint8_t V[16];
} Chip_8;

typedef struct {
    SDL_FRect rect;
    bool isOn;
} Pixel;

typedef struct {
    Pixel pixels[DISPLAY_HEIGHT * DISPLAY_WIDTH]; // this is the resolution of the display
} Display;

typedef enum {
    CLEAR_DISPLAY = 0x00E0,
    RETURN = 0x00EE,
    JUMP = 0x1,
    CALL = 0x2,
    SET = 0x6,
    ADD = 0x7,
    SET_INDEX = 0xA,
    DRAW_DISPLAY = 0xD,
    SKIP_IF_EQUALS = 0x3,
    SKIP_IF_NOT_EQUALS = 0x4,
    SKIP_IF_XY_EQUALS = 0x5,
    SKIP_IF_XY_NOT_EQUALS = 0x9,
} Instructions;

/* ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⠿⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠻⢿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⠿⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⢀⣤⣴⡶⣶⣤⣤⣤⣤⣤⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⢀⣠⣤⣶⠶⣦⣤⣀⠀⠀⠀⠀⠀⣿⣿⣿⠀⣠⣴⣶⣦⣄⠀⠀⠀⠀⠀⣀⣤⣴⠶⣶⣦⣤⡀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣀⣤⣶⠶⣦⣤⣰⡄⠀⠀
⠀⠀⣼⣿⣿⡏⠀⠀⢿⣿⣿⡍⠉⠀⠀⣿⣿⣿⡇⠀⠀⠀⣰⣿⣿⡟⠀⠀⠈⣿⣿⣷⡄⠀⠀⠀⣿⣿⣿⠟⠛⠛⢿⣿⣿⣷⡄⠀⠀⣼⣿⣿⡇⠀⠈⣿⣿⣿⡄⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⣾⣿⣿⠀⠀⠀⠙⣿⡇⠀⠀
⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⡇⠀⠀⠀⣿⣿⣿⡇⠀⠀⢰⣿⣿⣿⠁⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⣷⠀⠀⠙⠿⠿⠃⠀⢀⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⣿⣿⣿⣦⣄⣀⠀⠘⠃⠀⠀
⠀⠀⠹⢿⣿⣧⡀⣀⣿⣿⡿⠃⠀⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⣀⣤⣶⡾⠛⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠻⣿⣿⣿⣿⣿⣿⣶⡀⠀⠀
⠀⠀⠀⣠⣽⠛⠛⠛⠉⠁⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⠁⠀⠀⣿⣿⣿⠀⠀⠀⠀⣸⣿⣿⣿⠀⢀⣾⣿⣿⠇⠀⠀⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⢠⡄⠈⠙⠛⠿⣿⣿⣿⣿⠀⠀
⠀⠀⢸⣿⣿⣶⣶⣦⣤⣤⣤⣀⠀⠀⠀⣿⣿⣿⣇⠀⠀⠀⢿⣿⣿⡇⠀⠀⠀⣾⣿⣿⠏⠀⠀⢠⣿⣿⣿⡀⠀⠀⢀⣿⣿⣿⠃⠀⢸⣿⣿⣿⣄⠀⢀⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⢸⣿⡄⠀⠀⠀⠈⣿⣿⡿⠀⠀
⠀⠀⠀⢛⣿⣿⣿⣿⣿⣿⣿⣿⣷⠰⠶⠿⠿⠿⠿⠷⠀⠀⠀⠙⠿⣿⣦⣤⣾⡿⠟⠁⠀⠀⠀⢸⣿⠟⠻⢷⣤⣤⣾⡿⠟⠁⠀⠀⠀⠻⣿⣿⣿⡿⠋⠹⣿⣿⣿⡶⠀⠶⠿⠿⠿⠿⠷⠆⠸⠟⠿⢶⣤⣤⣾⠿⠟⠁⠀⠀
⠀⢰⣿⣿⡟⠀⠀⠀⠀⠈⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠸⣿⣿⣧⡀⠀⠀⠀⣠⣿⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠈⠙⠛⠿⠿⠿⠟⠛⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
Display _display;
Chip_8 chip8;

/*⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠘⠿⣿⣿⣿⣿⠀⠀⠀⢀⣾⣿⣿⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⠿⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠘⢿⣿⣿⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⣀⣤⣶⣶⣤⣼⣿⣿⣿⠀⠀⢠⣤⣤⣤⣶⡆⠀⠀⠀⠀⣠⣤⣶⠶⣤⣄⣴⠀⢠⣤⣤⣤⣶⣦⢀⣠⣴⣶⣤⣀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣀⣤⣴⠶⣶⣦⣤⡀⠀⠀⣤⣤⣤⣤⣤⣤⡄⠀⢠⣤⣤⣤⡄
⠀⠀⢀⣾⣿⣿⠋⠀⠀⢹⣿⣿⣿⠀⠀⠀⠈⢿⣿⣿⡇⠀⠀⢀⣾⣿⣟⠀⠀⠀⠹⣿⠀⠀⠈⢻⣿⣿⣿⠟⠛⠛⣿⣿⣿⣧⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⣼⣿⣿⡇⠀⠈⣿⣿⣿⡄⠀⠀⠹⣿⣿⣿⡇⠀⠀⠀⠈⣿⠏⠀
⠀⠀⣾⣿⣿⡏⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⡇⠀⠀⢸⣿⣿⣿⣦⣄⣀⠀⠘⠃⠀⠀⢸⣿⣿⣿⠀⠀⠀⠘⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⠀⠀⠀⠙⠿⠿⠃⠀⢀⣿⣿⣿⡇⠀⠀⠀⢹⣿⣿⣿⡀⠀⠀⣸⡏⠀⠀
⠀⠀⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⡇⠀⠀⠀⠻⣿⣿⣿⣿⣿⣿⣦⡀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣀⣤⣶⡾⠛⣿⣿⣿⡇⠀⠀⠀⠀⢻⣿⣿⣷⡀⢠⡟⠀⠀⠀
⠀⠀⣿⣿⣿⡇⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⡇⠀⠀⢠⡀⠈⠙⠛⠿⣿⣿⣿⣧⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⠀⠀⢀⣾⣿⣿⠇⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⢿⣿⣿⣧⣿⠁⠀⠀⠀
⠀⠀⠹⣿⣿⣿⡄⠀⠀⣸⣿⣿⣿⡀⠀⠀⠀⣸⣿⣿⣇⠀⠀⢸⣷⡀⠀⠀⠀⢸⣿⣿⡏⠀⠀⢸⣿⣿⣿⠀⠀⠀⣰⣿⣿⡿⠁⠀⠀⢸⣿⣿⣿⠀⠀⢸⣿⣿⣿⣄⠀⢀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠈⣿⣿⣿⠇⠀⠀⠀⠀
⠀⠀⠀⠙⠿⣿⣿⣿⠿⠛⠿⠿⠿⠿⠿⠰⠶⠿⠿⠿⠿⠷⠀⠸⠟⠿⣦⣤⣤⣾⠿⠋⠀⠀⠀⢸⣿⣿⣿⠷⣦⣶⣿⡿⠛⠀⠀⠀⠶⠿⠿⠿⠿⠷⠆⠀⠻⣿⣿⣿⡿⠋⠹⣿⣿⣿⡶⠀⠀⠀⠀⠀⠘⣿⡏⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣤⡀⠀⢠⡟⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣿⣿⣿⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⣶⡟⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠐⠿⠿⠿⠿⠿⠿⠿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠿⠟⠋⠀⠀⠀⠀⠀⠀⠀⠀
*/

void initDisplay() {
    int y = -1;
    for (int i = 0; i < DISPLAY_HEIGHT * DISPLAY_WIDTH; i++) {
        _display.pixels[i].rect.w = PIXEL_SIZE;
        _display.pixels[i].rect.h = PIXEL_SIZE;
        if (i % DISPLAY_WIDTH == 0) {
            y++;
        }
        _display.pixels[i].rect.x = i % DISPLAY_WIDTH * PIXEL_SIZE;
        _display.pixels[i].rect.y = y * PIXEL_SIZE;

        // we start with all the filters turned off
        _display.pixels[i].isOn = false;
    }
}

void render() {
    SDL_RenderClear(renderer);

    // We iterate through all the pixels in the screens,
    // and we turn on only those that are flagged from the draw instruction
    for (int i = 0; i < DISPLAY_HEIGHT * DISPLAY_WIDTH; i++)
    {
        if (_display.pixels[i].isOn) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillRect(renderer, &_display.pixels[i].rect);
            continue;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(renderer, &_display.pixels[i].rect);
    }

    SDL_RenderPresent(renderer);
}

/* ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠰⢶⣶⣶⣾⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⣿⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣀⡀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣾⣿⠟⠛⠛⢿⣿⣷⣄⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠛⠿⠟⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⣿⣿⡏⠀⠀⠀⠈⣿⣿⣿⣧⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⣧⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀
⠀⠀⠀⠀⣠⣶⣿⠟⠛⢻⣿⣶⡄⠀⠀⠀⣿⣿⣿⡇⣠⣾⣿⣿⣿⣿⣦⠀⠀⠀⠶⣿⣿⣿⣿⣿⠀⠀⠰⢿⣿⣿⣿⣿⣠⣶⣿⣿⣿⣿⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣿⣿⣿⣿⣷⣄⡀⠀⣿⣿⡿⠃⠀⠀⠀
⠀⠀⢀⣾⣿⣿⡏⠀⠀⣾⣿⣿⣿⠀⠀⠀⣿⣿⣿⡿⠋⠀⠀⢹⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢻⣿⣿⣿⠋⠀⠀⠙⣿⣿⣿⣿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠿⣿⣿⣿⣿⣿⣿⣿⣉⠀⠀⠀⠀⠀
⠀⠀⣾⣿⣿⣿⠀⠀⠀⠹⠿⠿⠟⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⣧⠀⠀⣤⣤⣤⣤⣤⣤⣤⠀⠀⠀⢀⣠⣼⡿⠿⣿⣿⣿⣿⣿⣷⣄⠀⠀⠀
⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠈⣿⣿⣿⣿⠀⠀⣿⣿⣿⣿⣿⣿⣿⠀⠀⣰⣿⣿⣿⠁⠀⠀⠙⠻⣿⣿⣿⣿⡆⠀⠀
⠀⠀⣿⣿⣿⣿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⢠⣿⣿⣿⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀
⠀⠀⠹⣿⣿⣿⣷⡀⠀⠀⠀⢀⣼⠆⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⡇⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡀⠀⠀⠀⣸⣿⣿⣿⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⣿⣿⣿⡀⠀⠀⠀⠀⢸⣿⣿⣿⠃⠀⠀
⠀⠀⠀⠙⢿⣿⣿⣿⣶⣶⣶⡿⠋⠀⣠⣼⣿⣿⣿⣷⣤⠀⢠⣴⣿⣿⣿⣿⣤⡀⢀⣤⣿⣿⣿⣿⣦⡄⠀⠀⢸⣿⣿⣿⣷⣄⣀⣴⣿⣿⡿⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠻⢿⣿⣷⣄⣀⣀⣤⣿⣿⠟⠁⠀⠀⠀
⠀⠀⠀⠀⠀⠈⠉⠛⠛⠋⠁⠀⠀⠀⠉⠉⠉⠉⠉⠉⠉⠀⠈⠉⠉⠉⠉⠉⠉⠀⠈⠉⠉⠉⠉⠉⠉⠁⠀⠀⢸⣿⣿⣿⠀⠉⠛⠛⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠛⠛⠛⠉⠉⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣾⣿⣿⣿⣦⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠉⠉⠉⠉⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
*/

void printInstErr(uint16_t inst) {
    printf("Invalid instruction or not implemented: 0x%04X\n", inst);
}

void push(const uint16_t address) {
    // this is saving the value at the top of the stack
    // REMEMBER: we are pointing to the next available space in the stack-array with the stackTop pinter always
    *chip8.stackTop = address;

    // now we increment the pointer to the next empty slot of the stack-array
    // the next time this function will be executed we will be saving somthing here
    // with the above instruction
    chip8.stackTop++;
}

uint16_t pop() {
    // we return the pointer to the most recent used slot in the stack-array
    chip8.stackTop--;

    // we return the 16 byte value. We don't need to delete the value, moving the stack top pointer down is enough
    // to say that the value is no longer in use
    return *chip8.stackTop;
}

// We point the top of the stack to the beginning of our stack memory
// point to an item inside a array using a pointer is faster than consulting the array
void resetStack() {
    chip8.stackTop = chip8.stack;
}

void initChip8() {
    // zero everything: registers, stack, memory, timers
    memset(&chip8, 0, sizeof(chip8));

    chip8.i = 0;
    chip8.pc = PROGRAM_START;      // ROMs are loaded at 0x200
    resetStack();
    chip8.delayTimer = 0;
    chip8.soundTimer = 0;
    mempcpy(&chip8.memory[400], chip8_fontset, sizeof(chip8_fontset));
}

static void loadROM(const char* path) {
    // we open the file, the pointer is at the beginning
    // we are reading just bytes with the rb mode
    FILE* file = fopen(path, "rb");

    fseek(file, 0L, SEEK_END); // we move the pointer to the end

    if (file == NULL) {
        fprintf(stderr, "Could not open file \"%s\".\n", path);
        exit(74);
    }

    size_t rom = ftell(file); // then we ask how many bytes exist from the end to the beginning

    // we need to see if the RAM fits in our RAM
    if (rom > (RAM_MAX - PROGRAM_START)) {
        fprintf(stderr, "Not enough memory in RAM for this ROM \"%s\".\n", path);
        exit(74);
    }

    rewind(file); // we move the pointer again to the beginning

    // and we read the file in one go and store it in the emulated memory
    size_t bytesRead = fread(&chip8.memory[PROGRAM_START], sizeof(uint8_t), rom, file);

    if (bytesRead < rom) {
        fprintf(stderr, "Could not read file \"%s\".\n", path);
        exit(74);
    }

    fclose(file);
}

// a little bit of forward declaration over here and over there... Do I need to start creating headers
// at this point? nah...
#ifdef DEBUG
void debug_record_fetch(uint16_t pc, uint16_t opcode);
#endif

// fetch stage, we take 2 bytes from the memory and we return the 16 bits instruction, then we increase the PC by
// 2 (this should be the only place where the increment should happen)
uint16_t fetchInstruction() {
    // Option 2: treat it as an error
    if (chip8.pc + 1 >= RAM_MAX) {
        fprintf(stderr, "Program Counter out of bounds, nerd: 0x%04X\n", chip8.pc);
        exit(1);
    }

    /*
    0x00A2  →  0000 0000 1010 0010
    << 8
    0xA200  →  1010 0010 0000 0000

      1010 0010 0000 0000     (0xA200)
    | 0000 0000 1111 0000     (0x00F0)
    = 1010 0010 1111 0000     (0xA2F0)
     */
    const uint16_t instruction = (chip8.memory[chip8.pc] << 8) | chip8.memory[chip8.pc + 1];
#ifdef DEBUG
    debug_record_fetch(chip8.pc, instruction);
#endif
    chip8.pc += 2;
    return instruction;
}

bool test =  false;

void decode_executeInstruction(const uint16_t inst) {
    // 16 bytes instructions
    // here instead of doing a break; we do a return; since we don't need to continue with the function execution
    // after executing the instruction
    switch (inst) {
        case CLEAR_DISPLAY: {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            return;
        }
        case RETURN: {
            chip8.pc = pop();
            return;
        }
        default :
            {// do nothing here, just continue, we handle the error in the next switch
            }
    }

    uint8_t firstNibble = (inst & 0xF000) >> 12;
    switch (firstNibble) {
        case SKIP_IF_EQUALS: {
            if (chip8.V[(inst & 0x0F00) >> 8] == (inst & 0x00FF)) {
                // we don't save the instruction anywhere, we just call this so we skip the instruction
                fetchInstruction();
            }
            break;
        }
        case SKIP_IF_NOT_EQUALS: {
            if (chip8.V[(inst & 0x0F00) >> 8] != (inst & 0x00FF)) {
                // we don't save the instruction anywhere, we just call this so we skip the instruction
                fetchInstruction();
            }
            break;
        }
        case SKIP_IF_XY_EQUALS: {
            if (chip8.V[(inst & 0x0F00) >> 8] == (chip8.V[(inst & 0x00F0) >> 4])) {
                // we don't save the instruction anywhere, we just call this so we skip the instruction
                fetchInstruction();
            }
            break;
        }
        case SKIP_IF_XY_NOT_EQUALS: {
            if (chip8.V[(inst & 0x0F00) >> 8] != (chip8.V[(inst & 0x00F0) >> 4])) {
                // we don't save the instruction anywhere, we just call this so we skip the instruction
                fetchInstruction();
            }
            break;
        }
        case JUMP: {
            chip8.pc = inst & 0x0FFF;
            break;
        }
        case CALL: {
            push(chip8.pc);
            chip8.pc = inst & 0x0FFF;
            break;
        }
        case SET: {
            // We are taking the second nibble here to get the V[N] register
            // then we mask the last byte to set the value to the register
            chip8.V[(inst & 0x0F00) >> 8] = inst & 0x00FF;
            break;
        }
        case ADD: {
            // we are taking the second nibble here to get the V[N] register
            // then we mask the last byte and we add it to the value that was on the register.
            chip8.V[(inst & 0x0F00) >> 8] += inst & 0x00FF;
            break;
        }
        case SET_INDEX: {
            chip8.i = inst & 0x0FFF;
            break;
        }
        case DRAW_DISPLAY: {
            // the screen coordinates are in the VX and VY registers, that are set before the draw call;
            uint8_t x = chip8.V[(inst & 0x0F00) >> 8] & 63;
            uint8_t y = chip8.V[(inst & 0x00F0) >> 4] & 31;

            chip8.V[0xF] = 0;
            const uint8_t N = (inst & 0x000F);

            for (int i = 0; i < N; i++)
            {
                // if we hit the bottom edge we stop the drawing completely
                if (y > DISPLAY_HEIGHT) {
                    break;
                }

                // we get the N byte from the i register
                uint8_t nByte = chip8.memory[chip8.i + i];
                for (int j = 0; j < 8; j++) {
                    // if we hit the rigth edge we stop drawing this row.
                    if (x > DISPLAY_WIDTH) {
                        break;
                    }
                    if (((nByte >> (7 - j)) & 1) == 1 && _display.pixels[y * DISPLAY_WIDTH + x].isOn)
                    {
                        _display.pixels[y * DISPLAY_WIDTH + x].isOn = false;
                        chip8.V[0xF] = 1;
                    }else if (((nByte >> (7 - j)) & 1) == 1 && !(_display.pixels[y * DISPLAY_WIDTH + x].isOn)) {
                        _display.pixels[y * DISPLAY_WIDTH + x].isOn = true;
                    }
                    x++;
                }
                x = chip8.V[(inst & 0x0F00) >> 8] & 63;
                y++;
            }

            break;
        }
        default: printInstErr(inst);
    }
}


/*⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⢠⣤⣤⣴⣶⣶⣶⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣤⣤⣶⣶⣶⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⣿⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢹⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⢀⣤⣶⣶⣶⣶⣤⣼⣿⣿⣿⡇⠀⠀⠀⠀⠀⣀⣤⣶⠶⢶⣶⣦⣄⡀⠀⠀⠀⠀⣿⣿⣿⣿⢀⣤⣶⣶⣶⣦⣄⠀⠀⠀⣠⣤⣤⣤⣴⣶⠀⠀⢠⣤⣤⣤⣤⣶⡆⠀⠀⠀⠀⢀⣠⣴⣶⠶⢶⣶⣦⣤⣤⣤⣤⡄
⠀⠀⠀⣴⣿⣿⣿⠋⠀⠀⠙⣿⣿⣿⣿⡇⠀⠀⠀⢀⣾⣿⣿⠇⠀⠀⢹⣿⣿⣿⡄⠀⠀⠀⣿⣿⣿⣿⠟⠛⠛⢿⣿⣿⣿⣷⡀⠀⠈⠙⣿⣿⣿⣿⠀⠀⠈⠉⢻⣿⣿⣿⡇⠀⠀⠀⣰⣿⣿⣿⠃⠀⠀⢻⣿⣿⣿⡉⠉⠁
⠀⠀⣸⣿⣿⣿⡏⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⢀⣾⣿⣿⣿⠀⠀⠀⢸⣿⣿⣿⣿⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢻⣿⣿⣿⣧⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀
⠀⠀⣿⣿⣿⣿⡇⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⣿⠶⠶⠶⠾⠿⠿⠿⠿⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⣿⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠀⢻⣿⣿⣿⡀⠀⠀⣸⣿⣿⣿⠇⠀⠀
⠀⠀⣿⣿⣿⣿⡄⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⢸⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢀⣿⣿⣿⣿⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠀⠀⠙⠿⣿⣷⣤⣴⣿⡿⠟⠁⠀⠀⠀
⠀⠀⢿⣿⣿⣿⡇⠀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠘⣿⣿⣿⣿⡄⠀⠀⠀⠀⠀⠀⣀⠀⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⢸⣿⣿⣿⡿⠀⠀⠀⣿⣿⣿⣿⡀⠀⠀⠀⢸⣿⣿⣿⡇⠀⠀⠀⠀⣴⣾⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠈⢿⣿⣿⣿⣄⠀⠀⣀⣾⣿⣿⣿⣇⠀⠀⠀⠹⣿⣿⣿⣷⣄⡀⠀⠀⣀⣴⡿⠁⠀⠀⣿⣿⣿⣿⠀⠀⠀⠀⣼⣿⣿⡿⠁⠀⠀⠀⢸⣿⣿⣿⣧⣀⢀⣠⣾⣿⣿⣿⣧⡀⠀⠀⠸⣿⣿⣿⣶⣶⣶⣶⣶⣶⣤⣀⠀⠀
⠀⠀⠀⠈⠻⢿⣿⣿⣿⡿⠛⠹⠿⠿⠿⠿⠿⠇⠀⠀⠈⠻⢿⣿⣿⣿⣿⣿⠿⠋⠀⠀⠀⢠⣿⠟⠙⠿⣷⣤⣤⣾⣿⠿⠋⠀⠀⠀⠀⠀⠀⠻⣿⣿⣿⣿⡿⠋⠸⠿⠿⠿⠿⠿⠇⠀⠀⠙⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣧⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣶⣿⣿⡟⠀⠀⠀⠈⠉⢻⣿⣿⣿⠇
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣿⡄⠀⠀⠀⠀⠀⢸⣿⣿⡿⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⢿⣿⣿⣦⣤⣤⣤⣴⣿⠿⠋⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

#ifdef DEBUG
static uint16_t last_pc = 0;
static uint16_t last_opcode = 0;
void debug_record_fetch(uint16_t pc, uint16_t opcode)
{
    last_pc = pc;
    last_opcode = opcode;
}

// Call once at startup: clear the whole screen and hide the cursor
void debug_init(void)
{
    printf("\033[2J\033[?25l");
    fflush(stdout);
}

void debug_print_state(void)
{
    // Move the cursor to the top-left corner. Don't clear the screen
    // first: the output is always the same width, so it overwrites itself
    printf("\033[H");

    printf("=== CHIP-8 STATE ===\n\n");
    printf("PC: 0x%04X    I: 0x%04X\n", chip8.pc, chip8.i);
    printf("Last: [0x%04X] 0x%04X\n\n", last_pc, last_opcode);

    for (int i = 0; i < 16; i++) {
        printf("V%X: 0x%02X (%3u)", i, chip8.V[i], chip8.V[i]);
        printf((i % 4 == 3) ? "\n" : "    ");
    }

    // Clear anything left below (in case something else printed)
    printf("\033[J");
    fflush(stdout);
}
#endif

/*⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣶⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⣀⣤⣤⣀⡀⠀⠀⣀⣀⣀⡀⠀⣀⣤⣄⡀⠀⢀⣠⣤⣀⠀⠀⢀⣀⣀⣀⡀⠀⣀⣀⣀⣀⠀⠀⠀⣿⣿⡇⠀⠀⠀⣀⣠⣤⣤⣀⡀⠀⠀⣀⣸⣿⣿⣀⣀⠀⠀⠀⣀⣠⣤⣤⣀⠀⠀⠀⢀⣀⣀⣀⠀⣀⣤⣄⠀
⠀⠀⣰⣿⡟⠀⠈⣿⣿⡆⠀⠙⣿⣿⣷⠞⠛⢿⣿⣿⡼⠛⠻⣿⣿⡇⠀⠈⢻⣿⣿⡇⠀⠉⣿⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣾⣿⣧⠀⢸⣿⣿⡀⠀⠉⢹⣿⣿⠉⠉⠀⢀⣾⣿⠏⠀⠈⣿⣿⣆⠀⠈⢻⣿⣿⡾⢻⣿⣿⡇
⠀⢰⣿⣿⣧⣤⣤⣿⣿⣿⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⠈⠛⢁⣀⣼⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣾⣿⣿⠀⠀⠀⢸⣿⣿⡄⠀⢸⣿⣿⠀⠈⠛⠛⠀
⠀⢸⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⢸⣿⣿⡇⠀⠀⣿⣿⣿⠀⠀⠀⣿⣿⡇⠀⠀⣴⣾⡿⠉⢸⣿⣿⡇⠀⠀⢸⣿⣿⠀⠀⠀⣿⣿⣿⠀⠀⠀⢸⣿⣿⠇⠀⢸⣿⣿⠀⠀⠀⠀⠀
⠀⠀⢿⣿⣿⣄⠀⠀⣀⡶⠀⠀⣿⣿⣇⠀⠀⢸⣿⣿⡀⠀⠀⣿⣿⣇⠀⠀⠸⣿⣿⣇⠀⢀⣿⣿⣿⠀⠀⠀⣿⣿⡇⠀⢸⣿⣿⣇⠀⣸⣿⣿⡇⠀⠀⢸⣿⣿⡀⠀⠀⠸⣿⣿⡀⠀⠀⣾⣿⡟⠀⠀⢸⣿⣿⡀⠀⠀⠀⠀
⠀⠀⠀⠙⠿⠿⠿⠿⠋⠀⠀⠾⠿⠿⠿⠆⠐⠾⠿⠿⠷⠀⠲⠿⠿⠿⠶⠀⠀⠙⠿⠿⠿⠋⠻⠟⠛⠛⠐⠾⠿⠿⠿⠆⠀⠻⠿⠿⠟⠉⠻⠿⠷⠆⠀⠈⠻⠿⠿⠟⠃⠀⠈⠻⠷⠦⠾⠟⠋⠀⠀⠰⠿⠿⠿⠿⠆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
#ifdef DEBUG
    debug_init();
#endif

    initChip8();
    initDisplay();

    // this is funny, the chip-8 will modify this memory, because it will be loaded in the emulated memory that is
    // actually writable. So, the name "read-only memory" (ROM) does not apply here... but we use it because
    // is kind of a standard name for this kind of memory on emulators I guess
    loadROM(ROM_PATH);

    /* Create the window */
    if (!SDL_CreateWindowAndRenderer("8-bit chip emulator", DISPLAY_WIDTH * PIXEL_SIZE, DISPLAY_HEIGHT * PIXEL_SIZE, SDL_WINDOW_EXTERNAL, &window, &renderer)) {
        SDL_Log("Couldn't create window and renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    const bool *key_states = SDL_GetKeyboardState(NULL);
    if (key_states[SDL_SCANCODE_ESCAPE] ||
        event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;
}

// Variables to get the right chip-8 timing
double execTime = 0.0;
double execDealy = 1000.0 / CLOCK_TICKS_PER_SECOND;

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    double currentTime = (double)SDL_GetTicks();

    const uint16_t inst = fetchInstruction();

    decode_executeInstruction(inst);

#ifdef DEBUG
    debug_print_state();
#endif

    render();

    execTime = (double)SDL_GetTicks() - currentTime;
    if (execDealy > execTime) {
        sleep_ms(execDealy - execTime);
    }
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{

}

/* ------------------------------ DIRECTIVES -------------------------------- */
/* Disable some warnings that the generated code can trigger. */
#if defined(__clang__) && __clang_major__ >= 3
  #pragma clang diagnostic ignored "-Wtype-limits"
  #pragma clang diagnostic ignored "-Wwrite-strings"
  #pragma clang diagnostic ignored "-Wunused"
  #pragma clang diagnostic ignored "-Wunused-parameter"
  #pragma clang diagnostic ignored "-Wmissing-field-initializers"
  #pragma clang diagnostic ignored "-Wparentheses-equality"
  #pragma clang diagnostic ignored "-Wtautological-compare"
  #pragma clang diagnostic ignored "-Wmissing-braces"
  #ifndef __cplusplus
    #pragma clang diagnostic ignored "-Wincompatible-pointer-types"
    #pragma clang diagnostic error   "-Wimplicit-function-declaration"
    #pragma clang diagnostic error   "-Wimplicit-int"
  #else
    #pragma clang diagnostic ignored "-Wnarrowing"
    #pragma clang diagnostic ignored "-Wc99-designator"
  #endif
#elif defined(__GNUC__) && __GNUC__ >= 5
  #pragma GCC diagnostic ignored "-Wtype-limits"
  #pragma GCC diagnostic ignored "-Wwrite-strings"
  #pragma GCC diagnostic ignored "-Wunused-parameter"
  #pragma GCC diagnostic ignored "-Wunused-value"
  #pragma GCC diagnostic ignored "-Wunused-variable"
  #pragma GCC diagnostic ignored "-Wunused-function"
  #pragma GCC diagnostic ignored "-Wunused-but-set-variable"
  #pragma GCC diagnostic ignored "-Wmissing-field-initializers"
  #ifndef __cplusplus
    #pragma GCC diagnostic ignored "-Wmissing-braces"
    #pragma GCC diagnostic ignored "-Wincompatible-pointer-types"
    #pragma GCC diagnostic ignored "-Wdiscarded-qualifiers"
    #pragma GCC diagnostic error   "-Wimplicit-function-declaration"
    #pragma GCC diagnostic error   "-Wimplicit-int"
  #else
    #pragma GCC diagnostic ignored "-Wnarrowing"
  #endif
#endif
#if defined(_WIN32) && !defined(_CRT_SECURE_NO_WARNINGS)
  #define _CRT_SECURE_NO_WARNINGS
#endif
/* Macro used to perform compile-time checks. */
#if __STDC_VERSION__ >= 201112L
  #define NELUA_STATIC_ASSERT _Static_assert
#elif __cplusplus >= 201103L
  #define NELUA_STATIC_ASSERT static_assert
#else
  #define NELUA_STATIC_ASSERT(x, y)
#endif
/* Macro used to get alignment of a type. */
#if __STDC_VERSION__ >= 201112L
  #define NELUA_ALIGNOF _Alignof
#elif __cplusplus >= 201103L
  #define NELUA_ALIGNOF alignof
#elif defined(__GNUC__)
  #define NELUA_ALIGNOF __alignof__
#elif defined(_MSC_VER)
  #define NELUA_ALIGNOF __alignof
#else
  #define NELUA_ALIGNOF(x)
#endif
/* Checks if Nelua and C agrees on pointer size. */
NELUA_STATIC_ASSERT(sizeof(void*) == 4 && NELUA_ALIGNOF(void*) == 4, "Nelua and C disagree on pointer size or alignment");
/* Enable 64 bit offsets for stdio APIs. */
#if !defined(_FILE_OFFSET_BITS) && __SIZEOF_LONG__ >= 8
  #define _FILE_OFFSET_BITS 64
#endif
/* Enable POSIX APIs in included headers. */
#if !defined(_POSIX_C_SOURCE) && !defined(_XOPEN_SOURCE) && !defined(_GNU_SOURCE) && !defined(_DEFAULT_SOURCE)
  #if defined(__gnu_linux__)
    #define _GNU_SOURCE
  #else
    #define _XOPEN_SOURCE 600
  #endif
#endif
#define arm11_startup() __asm__ volatile( \
  "cpsid aif, #0x13\n" \
  "clrex\n" \
  "ldr r0, =0x00054078\n" \
  "mcr p15, 0, r0, c1, c0, 0\n" \
  "mov r0, #0xF\n" \
  "mcr p15, 0, r0, c1, c0, 1\n" \
  "mov r0, #0\n" \
  "mcr p15, 0, r0, c7, c5, 4\n" \
  "mcr p15, 0, r0, c7, c7, 0\n" \
  "mcr p15, 0, r0, c7, c10, 4\n" \
  "mrc p15, 0, r12, c0, c0, 5\n" \
  "ands r12, r12, #3\n" \
  "cmp r12, #0\n" \
  "bne 2f\n" \
  "ldr sp, =0x1FFFE000\n" \
  "ldr r2, =__bss_start\n" \
  "ldr r3, =__bss_end\n" \
  "mov r4, #0\n" \
  "1:\n" \
  "cmp r2, r3\n" \
  "strlo r4, [r2], #4\n" \
  "blo 1b\n" \
  "bl arm11_main\n" \
  "2:\n" \
  "wfi\n" \
  "b 2b\n" \
)
/* Macro used to export C functions. */
#ifdef _WIN32
  #define NELUA_CEXPORT __declspec(dllexport)
#elif defined(__GNUC__)
  #define NELUA_CEXPORT __attribute__((visibility("default")))
#else
  #define NELUA_CEXPORT
#endif
/* Macro used to specify a function that never returns. */
#if __STDC_VERSION__ >= 201112L
  #define NELUA_NORETURN _Noreturn
#elif defined(__GNUC__)
  #define NELUA_NORETURN __attribute__((noreturn))
#elif defined(_MSC_VER)
  #define NELUA_NORETURN __declspec(noreturn)
#else
  #define NELUA_NORETURN
#endif
#define arm11_store_pixel(address, red, green, blue) do { \
  volatile uint8_t *pixel = (volatile uint8_t *)(uintptr_t)(address); \
  pixel[0] = (red); \
  pixel[1] = (green); \
  pixel[2] = (blue); \
} while (0)
#include <stdint.h>
#include <stdbool.h>
/* ------------------------------ DECLARATIONS ------------------------------ */
NELUA_CEXPORT NELUA_NORETURN void __attribute__((naked,section(".text.start"))) _start(void);
static void main_fill_screen(uintptr_t framebuffer, uint8_t red, uint8_t green, uint8_t blue);
static uint32_t main_next_random(uint32_t value);
static void main_wait_frame(void);
NELUA_CEXPORT NELUA_NORETURN void arm11_main(void);
/* ------------------------------ DEFINITIONS ------------------------------- */
void _start(void) {
  arm11_startup();
}
void main_fill_screen(uintptr_t framebuffer, uint8_t red, uint8_t green, uint8_t blue) {
  for(uint32_t x = 0U; x < 400U; x += 1) {
    for(uint32_t y = 0U; y < 240U; y += 1) {
      uint32_t offset = ((x * 720U) + ((239U - y) * 3U));
      arm11_store_pixel((framebuffer + (uintptr_t)offset), red, green, blue);
    }
  }
}
uint32_t main_next_random(uint32_t value) {
  value = (value ^ (value << 13));
  value = (value ^ (value >> 17));
  value = (value ^ (value << 5));
  return value;
}
void main_wait_frame(void) {
  volatile uint32_t cycles = 0U;
  while((cycles < 100000)) {
    cycles = (cycles + 1);
  }
}
void arm11_main(void) {
  uint32_t state = 0x6d2b79f5U;
  while(true) {
    state = main_next_random(state);
    uint32_t color = state;
    uint8_t red = (uint8_t)(color >> 16);
    uint8_t green = (uint8_t)(color >> 8);
    uint8_t blue = (uint8_t)color;
    main_fill_screen(0x18300000U, red, green, blue);
    main_fill_screen(0x18400000U, red, green, blue);
    for(int64_t frame = 0; frame < 120; frame += 1) {
      main_wait_frame();
    }
  }
}
int main(int argc, char** argv) {
  return 0;
}


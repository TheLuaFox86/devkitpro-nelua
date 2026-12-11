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
#include <stdio.h>
#include <3ds.h>
#include <stdint.h>
#define NELUA_NIL (nlniltype){}
#include <citro3d.h>
#include <citro2d.h>
#include <stddef.h>
/* ------------------------------ DECLARATIONS ------------------------------ */
static int gfx_GFX_LEFT = 0;
static uint32_t hid_KEY_A = 1U;
static uint32_t hid_KEY_DRIGHT = 16U;
static uint32_t hid_KEY_DLEFT = 32U;
static uint32_t hid_KEY_DUP = 64U;
static uint32_t hid_KEY_DDOWN = 128U;
static uint32_t hid_KEY_CPAD_RIGHT = 268435456U;
static uint32_t hid_KEY_CPAD_LEFT = 536870912U;
static uint32_t hid_KEY_CPAD_UP = 1073741824U;
static uint32_t hid_KEY_CPAD_DOWN = 2147483648ULL;
typedef struct nlniltype {} nlniltype;
static void nelua_require_hid(nlniltype modname);
typedef C3D_RenderTarget* C3D_RenderTarget_ptr;
static C3D_RenderTarget_ptr nelua_src_main_top;
static int nelua_main(int argc, char** argv);
/* ------------------------------ DEFINITIONS ------------------------------- */
void nelua_require_hid(nlniltype modname) {
  (hid_KEY_DUP | hid_KEY_CPAD_UP);
  (hid_KEY_DDOWN | hid_KEY_CPAD_DOWN);
  (hid_KEY_DLEFT | hid_KEY_CPAD_LEFT);
  (hid_KEY_DRIGHT | hid_KEY_CPAD_RIGHT);
}
int nelua_main(int argc, char** argv) {
  nelua_require_hid(NELUA_NIL);
  gfxInitDefault();
  C3D_Init((size_t)C3D_DEFAULT_CMDBUF_SIZE);
  C2D_Init((size_t)C2D_DEFAULT_MAX_OBJECTS);
  nelua_src_main_top = C2D_CreateScreenTarget((int)GFX_TOP, gfx_GFX_LEFT);
  while(aptMainLoop()) {
    hidScanInput();
    uint32_t kDown = hidKeysDown();
    if(((kDown & hid_KEY_A) != 0)) {
      break;
    }
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    C2D_Prepare();
    C2D_TargetClear(nelua_src_main_top, C2D_Color32(0x0U, 0x0U, 0x0U, 0xffU));
    C2D_SceneBegin(nelua_src_main_top);
    C2D_DrawRectSolid(1.0f, 1.0f, 1.0f, 80.0f, 120.0f, C2D_Color32(0xffU, 0xffU, 0xffU, 0xffU));
    C3D_FrameEnd(0U);
  }
  C3D_RenderTargetDelete(nelua_src_main_top);
  C2D_Fini();
  C3D_Fini();
  gfxExit();
  return 0;
}
int main(int argc, char** argv) {
  return nelua_main(argc, argv);
}


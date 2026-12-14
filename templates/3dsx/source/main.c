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
#include <stdbool.h>
#include <citro2d.h>
/* Macro used sign that a type punning cast may alias (related to strict aliasing). */
#ifdef __GNUC__
  #define NELUA_MAYALIAS __attribute__((may_alias))
#else
  #define NELUA_MAYALIAS
#endif
/* Macro used to force inlining a function. */
#ifdef __GNUC__
  #define NELUA_INLINE __attribute__((always_inline)) inline
#elif defined(_MSC_VER)
  #define NELUA_INLINE __forceinline
#elif __STDC_VERSION__ >= 199901L
  #define NELUA_INLINE inline
#else
  #define NELUA_INLINE
#endif
/* Macro used for branch prediction. */
#if defined(__GNUC__) || defined(__clang__)
  #define NELUA_UNLIKELY(x) __builtin_expect(x, 0)
#else
  #define NELUA_UNLIKELY(x) (x)
#endif
#include <stdlib.h>
/* Macro used to import/export extern C functions. */
#ifdef __cplusplus
  #define NELUA_EXTERN extern "C"
#else
  #define NELUA_EXTERN extern
#endif
/* Macro used to generate traceback on aborts when sanitizing. */
#if defined(__clang__) && defined(__has_feature)
  #if __has_feature(undefined_behavior_sanitizer)
    #define NELUA_UBSAN_UNREACHABLE __builtin_unreachable
  #endif
#elif defined(__gnu_linux__) && defined(__GNUC__) && __GNUC__ >= 5
  NELUA_EXTERN void __ubsan_handle_builtin_unreachable(void*) __attribute__((weak));
  #define NELUA_UBSAN_UNREACHABLE() {if(&__ubsan_handle_builtin_unreachable) __builtin_unreachable();}
#endif
#ifndef NELUA_UBSAN_UNREACHABLE
  #define NELUA_UBSAN_UNREACHABLE()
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
#include <malloc.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
/* ------------------------------ DECLARATIONS ------------------------------ */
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
static uint8_t citro3d_C3D_FRAME_SYNCDRAW = 1U;
static int citro3d_C3D_CLEAR_COLOR = 1;
static int citro3d_C3D_CLEAR_DEPTH = 2;
static void nelua_require_citro3d(nlniltype modname);
static void nelua_require_citro3d_cached(nlniltype modname);
static void nelua_require_citro2d(nlniltype modname);
typedef struct nelua_Xoshiro256_1 nelua_Xoshiro256_1;
typedef nelua_Xoshiro256_1* nelua_Xoshiro256_1_ptr;
struct nelua_Xoshiro256_1 {
  uint64_t state[4];
};
NELUA_STATIC_ASSERT(sizeof(nelua_Xoshiro256_1) == 32 && NELUA_ALIGNOF(nelua_Xoshiro256_1) == 8, "Nelua and C disagree on type size or align");
static uint64_t nelua_Xoshiro256_1_nextrand(nelua_Xoshiro256_1_ptr self);
typedef struct NELUA_MAYALIAS nluint64_arr4 {uint64_t v[4];} nluint64_arr4;
typedef union NELUA_MAYALIAS nluint64_arr4_cast {nluint64_arr4 a; uint64_t p[4];} nluint64_arr4_cast;
NELUA_STATIC_ASSERT(sizeof(nluint64_arr4) == 32 && NELUA_ALIGNOF(nluint64_arr4) == 8, "Nelua and C disagree on type size or align");
static NELUA_INLINE uint64_t nelua_Xoshiro256_1_randomuint(nelua_Xoshiro256_1_ptr self, uint64_t n);
typedef struct nlniltype nltype;
static nelua_Xoshiro256_1 nelua_default_random = {.state = {0x65ce039baebe74b4ULL, 0x4911ada153b51eefULL, 0xfb71fbb497c00950ULL, 0xf83ccf6ac1b74755ULL}};
static int64_t nelua_math_random_1(int64_t m, int64_t n);
static NELUA_INLINE void nelua_write_stderr(const char* msg, uintptr_t len, bool flush);
static NELUA_NORETURN void nelua_abort(void);
typedef struct nlstring nlstring;
typedef uint8_t* nluint8_arr0_ptr;
struct nlstring {
  nluint8_arr0_ptr data;
  uintptr_t size;
};
NELUA_STATIC_ASSERT(sizeof(nlstring) == 8 && NELUA_ALIGNOF(nlstring) == 4, "Nelua and C disagree on type size or align");
static void nelua_assert_line_1(bool cond, nlstring msg);
static void nelua_assert_line_2(bool cond, nlstring msg);
typedef struct NELUA_MAYALIAS nlcchar_arr520 {char v[520];} nlcchar_arr520;
typedef union NELUA_MAYALIAS nlcchar_arr520_cast {nlcchar_arr520 a; char p[520];} nlcchar_arr520_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr520) == 520 && NELUA_ALIGNOF(nlcchar_arr520) == 1, "Nelua and C disagree on type size or align");
typedef nlcchar_arr520* nlcchar_arr520_ptr;
static bool nelua_src_main_fetchHttpGetSummary(char* initialUrl, nlcchar_arr520_ptr outSummary);
typedef struct NELUA_MAYALIAS nlcchar_arr512 {char v[512];} nlcchar_arr512;
typedef union NELUA_MAYALIAS nlcchar_arr512_cast {nlcchar_arr512 a; char p[512];} nlcchar_arr512_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr512) == 512 && NELUA_ALIGNOF(nlcchar_arr512) == 1, "Nelua and C disagree on type size or align");
typedef struct NELUA_MAYALIAS nlcchar_arr64 {char v[64];} nlcchar_arr64;
typedef union NELUA_MAYALIAS nlcchar_arr64_cast {nlcchar_arr64 a; char p[64];} nlcchar_arr64_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr64) == 64 && NELUA_ALIGNOF(nlcchar_arr64) == 1, "Nelua and C disagree on type size or align");
typedef uint32_t* nluint32_ptr;
typedef struct NELUA_MAYALIAS nlcchar_arr1024 {char v[1024];} nlcchar_arr1024;
typedef union NELUA_MAYALIAS nlcchar_arr1024_cast {nlcchar_arr1024 a; char p[1024];} nlcchar_arr1024_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr1024) == 1024 && NELUA_ALIGNOF(nlcchar_arr1024) == 1, "Nelua and C disagree on type size or align");
typedef uint8_t* nluint8_ptr;
static NELUA_NORETURN void nelua_panic_cstring(const char* s);
static NELUA_INLINE uint32_t nelua_assert_bounds_nluint32(uint32_t index, uintptr_t len);
static NELUA_INLINE int64_t nelua_assert_bounds_nlint64(int64_t index, uintptr_t len);
static NELUA_INLINE int32_t nelua_assert_bounds_nlint32(int32_t index, uintptr_t len);
static uint32_t nelua_src_main_SOC_ALIGN = 0x1000U;
static uint32_t nelua_src_main_SOC_BUFFERSIZE = 0x100000U;
static nluint32_ptr nelua_src_main_socBuf;
static int32_t nelua_src_main_socRes = -1;
static uint32_t nelua_src_main_hostIp = 0U;
static uint32_t nelua_src_main_wifiStatus = 0U;
static bool nelua_src_main_sdWriteOk = false;
static bool nelua_src_main_sdReadOk = false;
typedef FILE* FILE_ptr;
static FILE_ptr nelua_src_main_testFile;
typedef struct NELUA_MAYALIAS nlcchar_arr32 {char v[32];} nlcchar_arr32;
typedef union NELUA_MAYALIAS nlcchar_arr32_cast {nlcchar_arr32 a; char p[32];} nlcchar_arr32_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr32) == 32 && NELUA_ALIGNOF(nlcchar_arr32) == 1, "Nelua and C disagree on type size or align");
static nlcchar_arr32 nelua_src_main_readBuf;
static FILE_ptr nelua_src_main_readFile;
static NELUA_INLINE size_t nelua_assert_bounds_nlcsize(size_t index, uintptr_t len);
static int32_t nelua_src_main_romfsRes;
static bool nelua_src_main_romfsMounted;
typedef C3D_RenderTarget* C3D_RenderTarget_ptr;
static C3D_RenderTarget_ptr nelua_src_main_top;
static C3D_RenderTarget_ptr nelua_src_main_bottom;
static nlcchar_arr520 nelua_src_main_httpBody;
static void* nelua_src_main_bodyBuf;
static C2D_Text nelua_src_main_bodyText;
static uint32_t nelua_src_main_color;
static uint32_t nelua_src_main_frames = 0U;
static void* nelua_src_main_staticBuf;
static void* nelua_src_main_dynamicBuf;
static C2D_Text nelua_src_main_staticText;
static C2D_Text nelua_src_main_dynamicText;
typedef struct NELUA_MAYALIAS nlcchar_arr192 {char v[192];} nlcchar_arr192;
typedef union NELUA_MAYALIAS nlcchar_arr192_cast {nlcchar_arr192 a; char p[192];} nlcchar_arr192_cast;
NELUA_STATIC_ASSERT(sizeof(nlcchar_arr192) == 192 && NELUA_ALIGNOF(nlcchar_arr192) == 1, "Nelua and C disagree on type size or align");
static nlcchar_arr192 nelua_src_main_dynStr;
static int64_t nelua_src_main_r = 0;
static int64_t nelua_src_main_g = 0;
static int64_t nelua_src_main_b = 0;
static float nelua_src_main_lerp32(float a, float b_1, float t);
typedef struct nlmulret_nluint8_nluint8_nluint8 {
  uint8_t r1;
  uint8_t r2;
  uint8_t r3;
} nlmulret_nluint8_nluint8_nluint8;
static nlmulret_nluint8_nluint8_nluint8 nelua_src_main_fadeRgb32(float r1, float g1, float b1, float r2, float g2, float b2, float t);
static float nelua_src_main_cycleSeconds = 8.0f;
static nlmulret_nluint8_nluint8_nluint8 nelua_src_main_stepFade(void);
static NELUA_INLINE float nelua_fmodf(float a, float b);
static NELUA_INLINE char* nelua_assert_string2cstring(nlstring s);
static int nelua_main(int argc, char** argv);
/* ------------------------------ DEFINITIONS ------------------------------- */
void nelua_require_hid(nlniltype modname) {
  (hid_KEY_DUP | hid_KEY_CPAD_UP);
  (hid_KEY_DDOWN | hid_KEY_CPAD_DOWN);
  (hid_KEY_DLEFT | hid_KEY_CPAD_LEFT);
  (hid_KEY_DRIGHT | hid_KEY_CPAD_RIGHT);
}
void nelua_require_citro3d(nlniltype modname) {
  (citro3d_C3D_CLEAR_COLOR | citro3d_C3D_CLEAR_DEPTH);
}
void nelua_require_citro3d_cached(nlniltype modname) {
  static bool loaded = false;
  if(!loaded) {
    nelua_require_citro3d(NELUA_NIL);
    loaded = true;
  }
}
void nelua_require_citro2d(nlniltype modname) {
  nelua_require_citro3d_cached(NELUA_NIL);
}
uint64_t nelua_Xoshiro256_1_nextrand(nelua_Xoshiro256_1_ptr self) {
  nluint64_arr4 state = (nluint64_arr4){{self->state[0], self->state[1], (self->state[2] ^ self->state[0]), (self->state[3] ^ self->state[1])}};
  uint64_t res = ((((state.v[1] * 5) << 7) | ((state.v[1] * 5) >> 57)) * 9);
  self->state[0] = (state.v[0] ^ state.v[3]);
  self->state[1] = (state.v[1] ^ state.v[2]);
  self->state[2] = (state.v[2] ^ (state.v[1] << 17));
  self->state[3] = ((state.v[3] << 45) | (state.v[3] >> 19));
  return res;
}
uint64_t nelua_Xoshiro256_1_randomuint(nelua_Xoshiro256_1_ptr self, uint64_t n) {
  uint64_t x = nelua_Xoshiro256_1_nextrand(self);
  if(((n & (n + 1)) == 0)) {
    x = (x & n);
  } else {
    uint64_t lim = n;
    lim = (lim | (lim >> 1));
    lim = (lim | (lim >> 2));
    lim = (lim | (lim >> 4));
    lim = (lim | (lim >> 8));
    lim = (lim | (lim >> 16));
    lim = (lim | (lim >> 32));
    x = (x & lim);
    while((x > n)) {
      x = (nelua_Xoshiro256_1_nextrand(self) & lim);
    }
  }
  return x;
}
void nelua_write_stderr(const char* msg, uintptr_t len, bool flush) {
  if(len > 0 && msg) {
    fwrite(msg, 1, len, stderr);
  }
  if(flush) {
    fwrite("\n", 1, 1, stderr);
    fflush(stderr);
  }
}
void nelua_abort(void) {
  NELUA_UBSAN_UNREACHABLE();
  abort();
}
void nelua_assert_line_1(bool cond, nlstring msg) {
  if(NELUA_UNLIKELY(!cond)) {
    nelua_write_stderr("math.nelua:583:20: runtime error: ", 34, false);
    nelua_write_stderr((const char*)msg.data, msg.size, false);
    nelua_write_stderr("\n    check(low == m and high == n, \"number has no integer representation\")\n                   ^~~~~~~~~~~~~\n", 108, true);
    nelua_abort();
  }
}
void nelua_assert_line_2(bool cond, nlstring msg) {
  if(NELUA_UNLIKELY(!cond)) {
    nelua_write_stderr("math.nelua:592:15: runtime error: ", 34, false);
    nelua_write_stderr((const char*)msg.data, msg.size, false);
    nelua_write_stderr("\n    check(low <= high, \"interval is empty\")\n              ^~~~~~~\n", 67, true);
    nelua_abort();
  }
}
int64_t nelua_math_random_1(int64_t m, int64_t n) {
  int64_t low = m;
  int64_t high = n;
  nelua_assert_line_1(((low == m) && (high == n)), ((nlstring){(uint8_t*)"number has no integer representation", 36}));
  nelua_assert_line_2((low <= high), ((nlstring){(uint8_t*)"interval is empty", 17}));
  return (int64_t)(nelua_Xoshiro256_1_randomuint((&nelua_default_random), ((uint64_t)high - (uint64_t)low)) + (uint64_t)low);
}
void nelua_panic_cstring(const char* s) {
  if(s) {
    nelua_write_stderr(s, strlen(s), true);
  }
  nelua_abort();
}
uint32_t nelua_assert_bounds_nluint32(uint32_t index, uintptr_t len) {
  if(NELUA_UNLIKELY((uintptr_t)index >= len)) {
    nelua_panic_cstring("array index: position out of bounds");
  }
  return index;
}
int64_t nelua_assert_bounds_nlint64(int64_t index, uintptr_t len) {
  if(NELUA_UNLIKELY((uintptr_t)index >= len || index < 0)) {
    nelua_panic_cstring("array index: position out of bounds");
  }
  return index;
}
int32_t nelua_assert_bounds_nlint32(int32_t index, uintptr_t len) {
  if(NELUA_UNLIKELY((uintptr_t)index >= len || index < 0)) {
    nelua_panic_cstring("array index: position out of bounds");
  }
  return index;
}
bool nelua_src_main_fetchHttpGetSummary(char* initialUrl, nlcchar_arr520_ptr outSummary) {
  outSummary->v[0] = 0;
  if((httpcInit(0U) < 0)) {
    snprintf((&outSummary->v[0]), 520U, (char*)"HTTP: httpcInit failed");
    return false;
  }
  nlcchar_arr512 urlBuf = (nlcchar_arr512){0};
  snprintf((&urlBuf.v[0]), 512U, (char*)"%s", initialUrl);
  uint32_t statusCode = 0U;
  uint32_t bytesRead = 0U;
  nlcchar_arr64 preview = (nlcchar_arr64){0};
  preview.v[0] = 0;
  bool ok = false;
  for(int64_t redirect = 1; redirect <= 5; redirect += 1) {
    httpcContext ctx = (httpcContext){0};
    int32_t res = httpcOpenContext((&ctx), HTTPC_METHOD_GET, (&urlBuf.v[0]), 1U);
    if((res < 0)) {
      snprintf((&outSummary->v[0]), 520U, (char*)"HTTP: open err %ld", (long)res);
      break;
    }
    httpcSetSSLOpt((&ctx), 256U);
    httpcAddRequestHeaderField((&ctx), (char*)"User-Agent", (char*)"3DS-Nelua-Test/1.0");
    res = httpcBeginRequest((&ctx));
    if((res < 0)) {
      httpcCloseContext((&ctx));
      snprintf((&outSummary->v[0]), 520U, (char*)"HTTP: req err %ld", (long)res);
      break;
    }
    res = httpcGetResponseStatusCode((&ctx), (&statusCode));
    if(((res >= 0) && (((((statusCode == 301) || (statusCode == 302)) || (statusCode == 303)) || (statusCode == 307)) || (statusCode == 308)))) {
      nlcchar_arr512 nextUrl = (nlcchar_arr512){0};
      nextUrl.v[0] = 0;
      if(((httpcGetResponseHeader((&ctx), (char*)"Location", (&nextUrl.v[0]), 512U) >= 0) && (nextUrl.v[0] != 0))) {
        snprintf((&urlBuf.v[0]), 512U, (char*)"%s", (&nextUrl.v[0]));
        httpcCloseContext((&ctx));
        continue;
      }
    }
    if(((res >= 0) && (statusCode == 200))) {
      uint32_t totalSize = 0U;
      httpcGetDownloadSizeState((&ctx), (nluint32_ptr)NULL, (&totalSize));
      uint32_t toRead = 60U;
      nlcchar_arr1024 rawBody = (nlcchar_arr1024){0};
      rawBody.v[0] = 0;
      uint32_t totalBytes = 0U;
      uint32_t maxRead = 900U;
      while((totalBytes < maxRead)) {
        int32_t chunkRes = httpcReceiveData((&ctx), (nluint8_ptr)(&rawBody.v[nelua_assert_bounds_nluint32(totalBytes, 1024)]), (maxRead - totalBytes));
        if((chunkRes <= 0)) {
          break;
        }
        totalBytes = (totalBytes + (uint32_t)chunkRes);
      }
      rawBody.v[nelua_assert_bounds_nluint32(totalBytes, 1024)] = 0;
      int32_t rres = httpcReceiveData((&ctx), (nluint8_ptr)(&rawBody.v[0]), toRead);
      if((rres >= 0)) {
        bytesRead = toRead;
        rawBody.v[nelua_assert_bounds_nluint32(bytesRead, 1024)] = 0;
        int32_t outIdx = 0;
        int32_t col = 0;
        int32_t maxOut = 518;
        for(int64_t i = 0, _end = (int64_t)((int32_t)bytesRead - 1); i <= _end; i += 1) {
          if((outIdx >= maxOut)) {
            break;
          }
          char ch = rawBody.v[nelua_assert_bounds_nlint64(i, 1024)];
          if((ch == 13)) {
            ch = 32;
          }
          if((ch == 10)) {
            outSummary->v[nelua_assert_bounds_nlint32(outIdx, 520)] = 10;
            outIdx = (outIdx + 1);
            col = 0;
          } else {
            outSummary->v[nelua_assert_bounds_nlint32(outIdx, 520)] = ch;
            outIdx = (outIdx + 1);
            col = (col + 1);
            if((col >= 46)) {
              outSummary->v[nelua_assert_bounds_nlint32(outIdx, 520)] = 10;
              outIdx = (outIdx + 1);
              col = 0;
            }
          }
        }
        outSummary->v[nelua_assert_bounds_nlint32(outIdx, 520)] = 0;
        ok = true;
      }
    }
    httpcCloseContext((&ctx));
    break;
  }
  httpcExit();
  if(ok) {
    snprintf((&outSummary->v[0]), 520U, (char*)"HTTP %u (%uB): %s", (unsigned int)statusCode, (unsigned int)bytesRead, (&preview.v[0]));
  } else if((outSummary->v[0] == 0)) {
    snprintf((&outSummary->v[0]), 520U, (char*)"HTTP status: %u", (unsigned int)statusCode);
  }
  return ok;
}
size_t nelua_assert_bounds_nlcsize(size_t index, uintptr_t len) {
  if(NELUA_UNLIKELY((uintptr_t)index >= len)) {
    nelua_panic_cstring("array index: position out of bounds");
  }
  return index;
}
float nelua_src_main_lerp32(float a, float b_1, float t) {
  return (a + ((b_1 - a) * t));
}
nlmulret_nluint8_nluint8_nluint8 nelua_src_main_fadeRgb32(float r1, float g1, float b1, float r2, float g2, float b2, float t) {
  if((t < 0.0f)) {
    t = 0.0f;
  }
  if((t > 1.0f)) {
    t = 1.0f;
  }
  uint8_t r_1 = (uint8_t)nelua_src_main_lerp32(r1, r2, t);
  uint8_t g_1 = (uint8_t)nelua_src_main_lerp32(g1, g2, t);
  uint8_t b_2 = (uint8_t)nelua_src_main_lerp32(b1, b2, t);
  return (nlmulret_nluint8_nluint8_nluint8){r_1, g_1, b_2};
}
float nelua_fmodf(float a, float b) {
  float r = fmodf(a, b);
  if(NELUA_UNLIKELY((r > 0 && b < 0) || (r < 0 && b > 0))) {
    r += b;
  }
  return r;
}
nlmulret_nluint8_nluint8_nluint8 nelua_src_main_stepFade(void) {
  float seconds = ((float)nelua_src_main_frames / 59.83f);
  float phase = (nelua_fmodf(seconds, (nelua_src_main_cycleSeconds * 2.0f)) / nelua_src_main_cycleSeconds);
  float t = ((phase <= 1.0f) ? phase : (2.0f - phase));
  nlmulret_nluint8_nluint8_nluint8 _ret_1 = nelua_src_main_fadeRgb32(0.0f, 0.0f, 255.0f, 255.0f, 128.0f, 0.0f, t);
  return (nlmulret_nluint8_nluint8_nluint8){_ret_1.r1, _ret_1.r2, _ret_1.r3};
}
char* nelua_assert_string2cstring(nlstring s) {
  if(s.size == 0) {
    return (char*)"";
  }
  if(NELUA_UNLIKELY(s.data[s.size]) != 0) {
    nelua_panic_cstring("attempt to convert a non null terminated string to cstring");
  }
  return (char*)s.data;
}
int nelua_main(int argc, char** argv) {
  nelua_require_hid(NELUA_NIL);
  nelua_require_citro3d_cached(NELUA_NIL);
  nelua_require_citro2d(NELUA_NIL);
  gfxInitDefault();
  C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
  C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
  nelua_src_main_socBuf = (nluint32_ptr)memalign((size_t)nelua_src_main_SOC_ALIGN, (size_t)nelua_src_main_SOC_BUFFERSIZE);
  if((nelua_src_main_socBuf != (nluint32_ptr)NULL)) {
    nelua_src_main_socRes = socInit(nelua_src_main_socBuf, nelua_src_main_SOC_BUFFERSIZE);
    if((nelua_src_main_socRes >= 0)) {
      nelua_src_main_hostIp = gethostid();
    }
  }
  ACU_GetWifiStatus((&nelua_src_main_wifiStatus));
  nelua_src_main_testFile = fopen((char*)"sdmc:/nelua_fs_test.txt", (char*)"wb");
  if((nelua_src_main_testFile != ((FILE_ptr)NULL))) {
    char* msg = (char*)"Nelua 3DS FS test OK";
    size_t written = fwrite((void*)msg, 1U, 20U, nelua_src_main_testFile);
    fclose(nelua_src_main_testFile);
    nelua_src_main_sdWriteOk = (written == 20);
  }
  nelua_src_main_readBuf.v[0] = 0;
  nelua_src_main_readFile = fopen((char*)"sdmc:/nelua_fs_test.txt", (char*)"rb");
  if((nelua_src_main_readFile != ((FILE_ptr)NULL))) {
    size_t nread = fread((void*)(&nelua_src_main_readBuf.v[0]), 1U, 20U, nelua_src_main_readFile);
    nelua_src_main_readBuf.v[nelua_assert_bounds_nlcsize(nread, 32)] = 0;
    fclose(nelua_src_main_readFile);
    nelua_src_main_sdReadOk = (nread == 20);
  }
  nelua_src_main_romfsRes = romfsInit();
  nelua_src_main_romfsMounted = (nelua_src_main_romfsRes >= 0);
  nelua_src_main_top = C2D_CreateScreenTarget(0, 0);
  nelua_src_main_bottom = C2D_CreateScreenTarget(1, 0);
  nelua_src_main_httpBody.v[0] = 0;
  if(((nelua_src_main_socRes >= 0) && (nelua_src_main_hostIp != 0))) {
    nelua_src_main_fetchHttpGetSummary((char*)"https://theluafox86.github.io/index.html", (&nelua_src_main_httpBody));
  } else {
    snprintf((&nelua_src_main_httpBody.v[0]), 520U, (char*)"HTTP skipped: Wi-Fi not ready");
  }
  nelua_src_main_bodyBuf = C2D_TextBufNew(1024U);
  C2D_TextParse((&nelua_src_main_bodyText), nelua_src_main_bodyBuf, (&nelua_src_main_httpBody.v[0]));
  C2D_TextOptimize((&nelua_src_main_bodyText));
  nelua_src_main_color = ({
    uint8_t _tmp1 = (uint8_t)nelua_math_random_1(0, 255);
    uint8_t _tmp2 = (uint8_t)nelua_math_random_1(0, 255);
    uint8_t _tmp3 = (uint8_t)nelua_math_random_1(0, 255);
    C2D_Color32(_tmp1, _tmp2, _tmp3, 0xffU);
  });
  nelua_src_main_staticBuf = C2D_TextBufNew(256U);
  nelua_src_main_dynamicBuf = C2D_TextBufNew(512U);
  C2D_TextParse((&nelua_src_main_staticText), nelua_src_main_staticBuf, (char*)"Hello from Nelua!\nPress A to exit.");
  C2D_TextOptimize((&nelua_src_main_staticText));
  while(aptMainLoop()) {
    hidScanInput();
    uint32_t kDown = hidKeysDown();
    if(((kDown & hid_KEY_A) != 0)) {
      break;
    }
    nelua_src_main_frames = (nelua_src_main_frames + 1);
    if(((nelua_src_main_frames % 1) == 0)) {
      nlmulret_nluint8_nluint8_nluint8 _asgnret_1 = nelua_src_main_stepFade();
      nelua_src_main_r = (int64_t)_asgnret_1.r1;
      nelua_src_main_g = (int64_t)_asgnret_1.r2;
      nelua_src_main_b = (int64_t)_asgnret_1.r3;
      nelua_src_main_color = C2D_Color32((uint8_t)nelua_src_main_r, (uint8_t)nelua_src_main_g, (uint8_t)nelua_src_main_b, 0xffU);
    }
    uint32_t ip0 = (nelua_src_main_hostIp & 0xff);
    uint32_t ip1 = ((nelua_src_main_hostIp >> 8) & 0xff);
    uint32_t ip2 = ((nelua_src_main_hostIp >> 16) & 0xff);
    uint32_t ip3 = ((nelua_src_main_hostIp >> 24) & 0xff);
    C2D_TextBufClear(nelua_src_main_dynamicBuf);
    snprintf((&nelua_src_main_dynStr.v[0]), 192U, (char*)"Frame: %u\nWiFi: %s (%u.%u.%u.%u)\nSD W/R: %s/%s | RomFS: %s", (unsigned int)nelua_src_main_frames, nelua_assert_string2cstring(((nelua_src_main_hostIp != 0) ? ((nlstring){(uint8_t*)"ON", 2}) : ((nlstring){(uint8_t*)"OFF/0", 5}))), ip0, ip1, ip2, ip3, nelua_assert_string2cstring((nelua_src_main_sdWriteOk ? ((nlstring){(uint8_t*)"OK", 2}) : ((nlstring){(uint8_t*)"FAIL", 4}))), nelua_assert_string2cstring((nelua_src_main_sdReadOk ? ((nlstring){(uint8_t*)"OK", 2}) : ((nlstring){(uint8_t*)"FAIL", 4}))), nelua_assert_string2cstring((nelua_src_main_romfsMounted ? ((nlstring){(uint8_t*)"OK", 2}) : ((nlstring){(uint8_t*)"NO", 2}))));
    C2D_TextParse((&nelua_src_main_dynamicText), nelua_src_main_dynamicBuf, (&nelua_src_main_dynStr.v[0]));
    C3D_FrameBegin(citro3d_C3D_FRAME_SYNCDRAW);
    C2D_Prepare();
    C2D_TargetClear(nelua_src_main_top, C2D_Color32(0x0U, 0x0U, 0x0U, 0xffU));
    C2D_SceneBegin(nelua_src_main_top);
    C2D_DrawRectSolid(1.0f, 1.0f, 0.0f, 400.0f, 240.0f, nelua_src_main_color);
    C2D_DrawText((&nelua_src_main_staticText), (C2D_WithColor | C2D_AlignCenter), 200.0f, 40.0f, 0.0f, 0.75f, 0.75f, C2D_Color32(0xffU, 0xffU, 0xffU, 0xffU));
    C2D_DrawText((&nelua_src_main_dynamicText), (C2D_WithColor | C2D_AlignCenter), 200.0f, 125.0f, 1.0f, 0.65f, 0.65f, C2D_Color32(0xffU, 0xffU, 0xffU, 0xffU));
    C2D_TargetClear(nelua_src_main_bottom, C2D_Color32(0x10U, 0x14U, 0x1cU, 0xffU));
    C2D_SceneBegin(nelua_src_main_bottom);
    C2D_DrawText((&nelua_src_main_bodyText), C2D_WithColor, 10.0f, 10.0f, 0.0f, 0.45f, 0.45f, C2D_Color32(0xffU, 0xffU, 0xffU, 0xffU));
    C3D_FrameEnd(0U);
  }
  if(nelua_src_main_romfsMounted) {
    romfsExit();
  }
  if((nelua_src_main_socRes >= 0)) {
    socExit();
  }
  if((nelua_src_main_socBuf != (nluint32_ptr)NULL)) {
    free((void*)nelua_src_main_socBuf);
  }
  C3D_RenderTargetDelete(nelua_src_main_top);
  C3D_RenderTargetDelete(nelua_src_main_bottom);
  C2D_TextBufDelete(nelua_src_main_bodyBuf);
  C2D_Fini();
  C3D_Fini();
  gfxExit();
  return 0;
}
int main(int argc, char** argv) {
  return nelua_main(argc, argv);
}


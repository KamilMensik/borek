/*
** mruby amalgamated header
** Generated from mruby source files
**
** This file is auto-generated. Do not edit directly.
*/

#ifndef MRUBY_AMALGAM_H
#define MRUBY_AMALGAM_H

/* Gem compiler defines */
#ifndef HAVE_MRUBY_PACK_GEM
#define HAVE_MRUBY_PACK_GEM
#endif
#ifndef MRC_DEBUG
#define MRC_DEBUG
#endif
#ifndef MRC_DUMP_PRETTY
#define MRC_DUMP_PRETTY
#endif
#ifndef MRC_TARGET_MRUBY
#define MRC_TARGET_MRUBY
#endif
#ifndef PRISM_DEPTH_MAXIMUM
#define PRISM_DEPTH_MAXIMUM 256
#endif
#ifndef PRISM_XALLOCATOR
#define PRISM_XALLOCATOR
#endif

#ifdef __cplusplus
#define __STDC_LIMIT_MACROS
#define __STDC_CONSTANT_MACROS
#define __STDC_FORMAT_MACROS
#endif

#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include <string.h>

/* The source revision this amalgam was generated from */
#ifndef MRUBY_REVISION
#define MRUBY_REVISION "8b37a7f037"
#endif
#ifndef MRUBY_FULL_REVISION
#define MRUBY_FULL_REVISION "8b37a7f03718d2d83b210f5db80dc8a1f653790c"
#endif


/* ======== mruby.h ======== */
/*
** mruby - An embeddable Ruby implementation
**
** Copyright (c) mruby developers 2010-
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject to
** the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
** MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
** CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
** TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
** SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** [ MIT license: https://www.opensource.org/licenses/mit-license.php ]
*/

/**
 * @file mruby.h
 */

#define MRUBY_H

#ifdef __cplusplus
/* Guard against redefinition: the C++ ABI build also defines these on the
   command line (see mruby-compiler/mrbgem.rake), and some toolchains predefine
   them, so a bare redefine here trips -Wmacro-redefined. */
#ifndef __STDC_LIMIT_MACROS
#define __STDC_LIMIT_MACROS
#endif
#ifndef __STDC_CONSTANT_MACROS
#define __STDC_CONSTANT_MACROS
#endif
#ifndef __STDC_FORMAT_MACROS
#define __STDC_FORMAT_MACROS
#endif
#endif

#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>

#ifdef __cplusplus
#ifndef UINTPTR_MAX
#error Must be placed `#include <mruby.h>` before `#include <stdint.h>`
#endif
#ifndef SIZE_MAX
#ifdef __SIZE_MAX__
#define SIZE_MAX __SIZE_MAX__
#else
#define SIZE_MAX std::numeric_limits<size_t>::max()
#endif
#endif
#endif

#ifdef _MSC_VER
# define __func__ __FUNCTION__
#endif

#ifdef MRB_DEBUG
#include <assert.h>
#define mrb_assert(p) assert(p)
#define mrb_assert_int_fit(t1,n,t2,max) assert((n)>=0 && ((sizeof(n)<=sizeof(t2))||(n<=(t1)(max))))
#else
#define mrb_assert(p) ((void)0)
#define mrb_assert_int_fit(t1,n,t2,max) ((void)0)
#endif

#if (defined __cplusplus && __cplusplus >= 201703L)
# define mrb_static_assert(...) static_assert(__VA_ARGS__)
# define mrb_static_assert1(exp) static_assert(exp)
# define mrb_static_assert2(exp, str) static_assert(exp, str)
#elif (defined __cplusplus && __cplusplus >= 201103L) || \
    (defined _MSC_VER) || \
    (defined __GXX_EXPERIMENTAL_CXX0X__)  /* for old G++/Clang++ */
# define mrb_static_assert2(exp, str) static_assert(exp, str)
#elif defined __STDC_VERSION__ && \
        ((__STDC_VERSION__ >= 201112L) || \
         (defined __GNUC__ && __GNUC__ * 100 + __GNUC_MINOR__ >= 406))
# define mrb_static_assert2(exp, str) _Static_assert(exp, str)
#else
# /* alternative implementation of static_assert() */
# define _mrb_static_assert_cat0(a, b) a##b
# define _mrb_static_assert_cat(a, b) _mrb_static_assert_cat0(a, b)
# ifdef __COUNTER__
#  define _mrb_static_assert_id(prefix) _mrb_static_assert_cat(prefix, __COUNTER__)
# else
#  define _mrb_static_assert_id(prefix) _mrb_static_assert_cat(prefix, __LINE__)
# endif
# define mrb_static_assert2(exp, str) \
   struct _mrb_static_assert_id(_mrb_static_assert_) { char x[(exp) ? 1 : -1]; }
#endif

#ifndef mrb_static_assert
# define mrb_static_assert1(exp) mrb_static_assert2(exp, #exp)
# define mrb_static_assert_expand(...) __VA_ARGS__ /* for MSVC behaviour - https://stackoverflow.com/q/5530505 */
# define mrb_static_assert_selector(a, b, name, ...) name
/**
 * The `mrb_static_assert()` macro function takes one or two arguments.
 *
 *      !!!c
 *      mrb_static_assert(expect_condition);
 *      mrb_static_assert(expect_condition, error_message);
 */
# define mrb_static_assert(...) \
    mrb_static_assert_expand(mrb_static_assert_selector(__VA_ARGS__, mrb_static_assert2, mrb_static_assert1, _)(__VA_ARGS__))
#endif

#define mrb_static_assert_powerof2(num) mrb_static_assert((num) > 0 && (num) == ((num) & -(num)), "need power of 2 for " #num)


/* ======== mrbconf.h (inlined) ======== */
/*
** mrbconf.h - mruby core configuration
**
** See Copyright Notice in mruby.h
*/

#define MRUBYCONF_H

/* architecture selection: */
/* specify -DMRB_32BIT or -DMRB_64BIT to override */
#if !defined(MRB_32BIT) && !defined(MRB_64BIT)
#if UINT64_MAX == SIZE_MAX
#define MRB_64BIT
#else
#define MRB_32BIT
#endif
#endif

#if defined(MRB_32BIT) && defined(MRB_64BIT)
#error Cannot build for 32 and 64-bit architecture at the same time
#endif

/* configuration options: */
/* add -DMRB_USE_FLOAT32 to use float instead of double for floating-point numbers */
//#define MRB_USE_FLOAT32

/* exclude floating-point numbers */
//#define MRB_NO_FLOAT

/* obsolete configuration */
#if defined(MRB_USE_FLOAT)
# define MRB_USE_FLOAT32
#endif

/* obsolete configuration */
#if defined(MRB_WITHOUT_FLOAT)
# define MRB_NO_FLOAT
#endif

#if defined(MRB_USE_FLOAT32) && defined(MRB_NO_FLOAT)
#error Cannot define MRB_USE_FLOAT32 and MRB_NO_FLOAT at the same time
#endif

/* define on big endian machines; used by MRB_NAN_BOXING, etc. */
#ifndef MRB_ENDIAN_BIG
# if (defined(BYTE_ORDER) && defined(BIG_ENDIAN) && BYTE_ORDER == BIG_ENDIAN) || \
     (defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#  define MRB_ENDIAN_BIG
# endif
#endif

/* represent mrb_value in boxed double; conflict with MRB_USE_FLOAT32 and MRB_NO_FLOAT */
//#define MRB_NAN_BOXING

/* represent mrb_value as a word (natural unit of data for the processor) */
//#define MRB_WORD_BOXING

/* represent mrb_value as a struct; occupies 2 words */
//#define MRB_NO_BOXING

/* if no specific boxing type is chosen */
#if !defined(MRB_NAN_BOXING) && !defined(MRB_WORD_BOXING) && !defined(MRB_NO_BOXING)
# define MRB_WORD_BOXING
#endif

/* if defined mruby does not inline float values in word boxing;
   all floats are heap-allocated as RFloat objects */
//#define MRB_WORDBOX_NO_INLINE_FLOAT

/* obsolete configuration */
#if defined(MRB_WORDBOX_NO_FLOAT_TRUNCATE)
# define MRB_WORDBOX_NO_INLINE_FLOAT
#endif

/* add -DMRB_INT32 to use 32-bit integer for mrb_int; conflict with MRB_INT64;
   Default for 32-bit CPU mode. */
//#define MRB_INT32

/* add -DMRB_INT64 to use 64-bit integer for mrb_int; conflict with MRB_INT32;
   Default for 64-bit CPU mode (unless using MRB_NAN_BOXING). */
//#define MRB_INT64

/* if no specific integer type is chosen */
#if !defined(MRB_INT32) && !defined(MRB_INT64)
# if defined(MRB_64BIT) && !defined(MRB_NAN_BOXING)
/* Use 64-bit integers on 64-bit architecture (without MRB_NAN_BOXING) */
#  define MRB_INT64
# else
/* Otherwise use 32-bit integers */
#  define MRB_INT32
# endif
#endif

/* MRB_INT64 on 32-bit with word/NaN boxing causes alignment issues
   for heap-allocated RInteger (int64_t needs 8-byte alignment but
   GC heap slots may not guarantee it); use MRB_NO_BOXING instead */
#if defined(MRB_INT64) && defined(MRB_32BIT) && !defined(MRB_NO_BOXING)
#error "MRB_INT64 on 32-bit requires MRB_NO_BOXING"
#endif

/* call malloc_trim(0) from mrb_full_gc() */
//#define MRB_USE_MALLOC_TRIM

/* string class to handle UTF-8 encoding */
//#define MRB_UTF8_STRING

/* maximum length of strings */
/* the default value is 1MB */
/* set this value to zero to skip the check */
//#define MRB_STR_LENGTH_MAX 1048576

/* maximum length of arrays */
/* the default value is 2**17 entries */
/* set this value to zero to skip the check */
//#define MRB_ARY_LENGTH_MAX 131072

/* argv max size in mrb_funcall */
//#define MRB_FUNCALL_ARGC_MAX 16

/* number of object per heap page */
//#define MRB_HEAP_PAGE_SIZE 1024

/* define if your platform does not support etext, edata */
//#define MRB_NO_DEFAULT_RO_DATA_P

/* define if your platform supports etext, edata */
//#define MRB_USE_RO_DATA_P_ETEXT
/* use MRB_USE_ETEXT_RO_DATA_P by default on Linux */
#if (defined(__linux__) && !defined(__KERNEL__))
#define MRB_USE_ETEXT_RO_DATA_P
#endif

/* you can provide and use mrb_ro_data_p() for your platform.
   prototype is `mrb_bool mrb_ro_data_p(const char *ptr)` */
//#define MRB_USE_CUSTOM_RO_DATA_P

/* turn off generational GC by default */
//#define MRB_GC_TURN_OFF_GENERATIONAL

/* initial size of khash table bucket */
//#define KHASH_INITIAL_SIZE 32

/* allocated memory address alignment */
//#define POOL_ALIGNMENT 4

/* page size of memory pool */
//#define POOL_PAGE_SIZE 16000

/* arena size */
//#define MRB_GC_ARENA_SIZE 100

/* fixed size GC arena */
//#define MRB_GC_FIXED_ARENA

/* state atexit stack size */
//#define MRB_FIXED_STATE_ATEXIT_STACK_SIZE 5

/* fixed size state atexit stack */
//#define MRB_FIXED_STATE_ATEXIT_STACK

/* -DMRB_NO_XXXX to drop following features */
//#define MRB_NO_STDIO /* use of stdio */

/* -DMRB_USE_XXXX to enable following features */
//#define MRB_USE_DEBUG_HOOK /* hooks for debugger */
//#define MRB_USE_ALL_SYMBOLS /* Symbol.all_symbols */

/* Symbol table configuration */
/* count reductions in the VM: one per method call and per taken jump */
//#define MRB_USE_REDUCTION

/* number of reductions in a slice; must fit in 16 bits */
#ifndef MRB_REDUCTION_BUDGET
#define MRB_REDUCTION_BUDGET 4000
#endif

/* with MRB_USE_REDUCTION, the GC debt an allocation lets pass before it runs
   a GC step itself; below it the step waits for the next send or jump */
#ifndef MRB_GC_REDUCTION_SLACK
#define MRB_GC_REDUCTION_SLACK 64
#endif

/* Threshold for switching from linear search to hash table */
#ifndef MRB_SYMBOL_LINEAR_THRESHOLD
#define MRB_SYMBOL_LINEAR_THRESHOLD 256
#endif

/* Maximum number of dynamic symbols (created at runtime via to_sym etc.)
   Presyms, inline symbols, and mrb_intern_static symbols are excluded.
   Set to 0 to disable the limit. */
#ifndef MRB_SYMBOL_MAX
#define MRB_SYMBOL_MAX 4096
#endif

/* obsolete configurations */
#if defined(DISABLE_STDIO) || defined(MRB_DISABLE_STDIO)
# define MRB_NO_STDIO
#endif
#if defined(MRB_DISABLE_DIRECT_THREADING) || defined(MRB_NO_DIRECT_THREADING)
# define MRB_USE_VM_SWITCH_DISPATCH
#endif
#if defined(ENABLE_DEBUG) || defined(MRB_ENABLE_DEBUG_HOOK)
# define MRB_USE_DEBUG_HOOK
#endif
#ifdef MRB_ENABLE_ALL_SYMBOLS
# define MRB_USE_ALL_SYMBOLS
#endif
#ifdef MRB_ENABLE_CXX_ABI
# define MRB_USE_CXX_ABI
#endif
#ifdef MRB_ENABLE_CXX_EXCEPTION
# define MRB_USE_CXX_EXCEPTION
#endif

/* end of configuration */

#ifndef MRB_NO_STDIO
# include <stdio.h>
#endif

/*
** mruby tuning profiles
**/

/* A profile for micro controllers */
#if defined(MRB_CONSTRAINED_BASELINE_PROFILE)
# ifndef MRB_NO_METHOD_CACHE
#  define MRB_NO_METHOD_CACHE
# endif

# ifndef KHASH_INITIAL_SIZE
#  define KHASH_INITIAL_SIZE 16
# endif

# ifndef MRB_HEAP_PAGE_SIZE
#  define MRB_HEAP_PAGE_SIZE 256
# endif

/* A profile for default mruby */
#elif defined(MRB_BASELINE_PROFILE)

/* A profile for desktop computers or workstations; rich memory! */
#elif defined(MRB_MAIN_PROFILE)
# ifndef MRB_METHOD_CACHE_SIZE
#  define MRB_METHOD_CACHE_SIZE (1<<10)
# endif

# ifndef MRB_HEAP_PAGE_SIZE
#  define MRB_HEAP_PAGE_SIZE 4096
# endif

/* A profile for server; mruby vm is long life */
#elif defined(MRB_HIGH_PROFILE)
# ifndef MRB_METHOD_CACHE_SIZE
#  define MRB_METHOD_CACHE_SIZE (1<<12)
# endif

# ifndef MRB_HEAP_PAGE_SIZE
#  define MRB_HEAP_PAGE_SIZE 4096
# endif
#endif



typedef struct mrb_state mrb_state;


/* ======== mruby/common.h (inlined) ======== */
/**
** @file common.h - mruby common platform definition"
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_COMMON_H

#ifdef __APPLE__
  #ifndef __TARGETCONDITIONALS__
  #include "TargetConditionals.h"
  #endif
#endif

#ifdef __cplusplus
#ifdef MRB_USE_CXX_ABI
#define MRB_BEGIN_DECL
#define MRB_END_DECL
#else
# define MRB_BEGIN_DECL extern "C" {
# define MRB_END_DECL }
#endif
#else
/** Start declarations in C mode */
# define MRB_BEGIN_DECL
/** End declarations in C mode */
# define MRB_END_DECL
#endif

#include <sys/types.h>
#if defined _MSC_VER
#include <BaseTsd.h>
typedef SSIZE_T ssize_t;
#endif

/**
 * Shared compiler macros
 */
MRB_BEGIN_DECL

/** Declare a function that never returns. */
#if defined __STDC_VERSION__ && __STDC_VERSION__ >= 201112L
# define mrb_noreturn _Noreturn
#elif defined __GNUC__ && !defined __STRICT_ANSI__
# define mrb_noreturn __attribute__((noreturn))
#elif defined _MSC_VER
# define mrb_noreturn __declspec(noreturn)
#else
# define mrb_noreturn
#endif

/** Mark a function as deprecated. */
#if defined __GNUC__ && !defined __STRICT_ANSI__
# define mrb_deprecated __attribute__((deprecated))
#elif defined _MSC_VER
# define mrb_deprecated __declspec(deprecated)
#else
# define mrb_deprecated
#endif

/** Branch prediction hints for optimization. */
#if defined(__GNUC__) || defined(__clang__)
# define mrb_likely(x)   __builtin_expect(!!(x), 1)
# define mrb_unlikely(x) __builtin_expect(!!(x), 0)
#else
# define mrb_likely(x)   (x)
# define mrb_unlikely(x) (x)
#endif

/** Declare a type or object as an alignment requirement. */
#ifndef mrb_alignas
# if defined(__cplusplus) && __cplusplus >= 201103L
#  // https://en.cppreference.com/w/cpp/language/alignas
#  define mrb_alignas(n) alignas(n)
# elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#  // https://en.cppreference.com/w/c/language/_Alignas
#  define mrb_alignas(n) _Alignas(n)
# elif defined(_MSC_VER) || defined(__INTEL_COMPILER)
#  // https://learn.microsoft.com/en-us/cpp/cpp/align-cpp?view=msvc-170
#  define mrb_alignas(n) __declspec(align(n))
# elif defined(__GNUC__) || defined(__clang__)
#  // https://gcc.gnu.org/onlinedocs/gcc/Common-Type-Attributes.html#index-aligned-type-attribute
#  define mrb_alignas(n) __attribute__((aligned(n)))
# else
#  // `mrb_alignas` defined as dummy. If necessary, send issues to https://github.com/mruby/mruby .
#  define mrb_alignas(n)
# endif
#endif

/** Declare a function as always inlined. */
#if defined _MSC_VER && _MSC_VER < 1900
# ifndef __cplusplus
#  define inline __inline
# endif
#endif
#define MRB_INLINE static inline

/** Declare a public mruby API function. */
#ifndef MRB_API
#if defined(MRB_BUILD_AS_DLL)
#if defined(MRB_CORE) || defined(MRB_LIB)
# define MRB_API __declspec(dllexport)
#else
# define MRB_API __declspec(dllimport)
#endif
#else
# define MRB_API extern
#endif
#endif

/** Declare mingw versions */
#if defined(__MINGW32__) || defined(__MINGW64__)
# include <_mingw.h>
# if defined(__MINGW64_VERSION_MAJOR)
#  define MRB_MINGW64_VERSION  (__MINGW64_VERSION_MAJOR * 1000 + __MINGW64_VERSION_MINOR)
# elif defined(__MINGW32_MAJOR_VERSION)
#  define MRB_MINGW32_VERSION  (__MINGW32_MAJOR_VERSION * 1000 + __MINGW32_MINOR_VERSION)
# endif
# if defined(__MINGW32__) && !defined(__MINGW64__)
#   define MRB_MINGW32_LEGACY
# endif
#endif

/*
 * Storage class of the variables mruby-compiler keeps for the whole
 * process: `global_mrb`, the state the Prism allocator allocates through,
 * the Prism arena current for a parse, and the symbol ids that parse gives
 * the compiler's preset symbols.
 *
 * By default it is empty, and a process compiles on one thread at a time:
 * two threads compiling at once, even on mrb_states of their own, share
 * these variables, allocate through each other's state and arena, and read
 * each other's symbol ids.  A host that compiles on several threads defines
 * MRC_USE_THREAD_LOCAL, and they all become per-thread.  It is a choice rather than the default because a target whose
 * runtime has no thread-local storage (a bare-metal toolchain may accept the
 * keyword and then fail to link) has to build as before.
 *
 * It is defined here, among macros only, because prism_xallocator.h reads it
 * from inside the extern "C" block mrc_common.h puts around prism.h, where a
 * header carrying declarations would change their linkage under
 * MRB_USE_CXX_ABI.  GCC and Clang get `__thread` in C and in C++ alike: the
 * compiler glue is C++ in that build while Prism stays C, and C++
 * `thread_local` would reach the variable through a wrapper function the C
 * side does not call.  A compiler not listed can be served by defining
 * MRC_THREAD_LOCAL itself.
 */
#ifndef MRC_THREAD_LOCAL
# if !defined(MRC_USE_THREAD_LOCAL)
#  define MRC_THREAD_LOCAL
# elif defined(_MSC_VER)
#  define MRC_THREAD_LOCAL __declspec(thread)
# elif defined(__GNUC__) || defined(__clang__)
#  define MRC_THREAD_LOCAL __thread
# elif defined(__cplusplus) && __cplusplus >= 201103L
#  define MRC_THREAD_LOCAL thread_local
# elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#  define MRC_THREAD_LOCAL _Thread_local
# else
#  error "MRC_USE_THREAD_LOCAL: no thread-local storage qualifier is known for this compiler; define MRC_THREAD_LOCAL"
# endif
#endif

MRB_END_DECL



/* ======== mruby/value.h (inlined) ======== */
/**
** @file mruby/value.h - mruby value definitions
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_VALUE_H

// #include "common.h" - in amalgam

/*
 * mruby Value definition functions and macros.
 */
MRB_BEGIN_DECL

/**
 * mruby Symbol.
 * @class mrb_sym
 *
 * You can create an mrb_sym by simply using mrb_str_intern() or mrb_intern_cstr()
 */
typedef uint32_t mrb_sym;

/**
 * mruby Boolean.
 * @class mrb_bool
 *
 *
 * Used internally to represent boolean. Can be TRUE or FALSE.
 * Not to be confused with Ruby's boolean classes, which can be
 * obtained using mrb_false_value() and mrb_true_value()
 */
#if defined(__cplusplus) || (defined(__bool_true_false_are_defined) && __bool_true_false_are_defined)
typedef bool mrb_bool;

# ifndef FALSE
#  define FALSE false
# endif
# ifndef TRUE
#  define TRUE true
# endif
#else
# if __STDC_VERSION__ >= 199901L
typedef _Bool mrb_bool;
# else
typedef uint8_t mrb_bool;
# endif

# ifndef FALSE
#  define FALSE 0
# endif
# ifndef TRUE
#  define TRUE 1
# endif
#endif

#if defined _MSC_VER && _MSC_VER < 1800
# define PRIo64 "llo"
# define PRId64 "lld"
# define PRIu64 "llu"
# define PRIx64 "llx"
# define PRIo16 "ho"
# define PRId16 "hd"
# define PRIu16 "hu"
# define PRIx16 "hx"
# define PRIo32 "o"
# define PRId32 "d"
# define PRIu32 "u"
# define PRIx32 "x"
#else
# include <inttypes.h>
#endif

#if defined(MRB_INT64)
  typedef int64_t mrb_int;
  typedef uint64_t mrb_uint;
# define MRB_INT_BIT 64
# define MRB_INT_MIN INT64_MIN
# define MRB_INT_MAX INT64_MAX
# define MRB_PRIo PRIo64
# define MRB_PRId PRId64
# define MRB_PRIx PRIx64
#else
  typedef int32_t mrb_int;
  typedef uint32_t mrb_uint;
# define MRB_INT_BIT 32
# define MRB_INT_MIN INT32_MIN
# define MRB_INT_MAX INT32_MAX
# define MRB_PRIo PRIo32
# define MRB_PRId PRId32
# define MRB_PRIx PRIx32
#endif

#define MRB_FLAGS_MASK(shift, width)    (~(~0U << (width)) << (shift))
#define MRB_FLAGS_GET(b, s, w)          (((b) >> (s)) & MRB_FLAGS_MASK(0, w))
#define MRB_FLAGS_SET(b, s, w, n)       ((b) = MRB_FLAGS_ZERO(b, s, w) | MRB_FLAGS_MAKE(s, w, n))
#define MRB_FLAGS_ZERO(b, s, w)         ((b) & ~MRB_FLAGS_MASK(s, w))
#define MRB_FLAGS_MAKE(s, w, n)         (((n) & MRB_FLAGS_MASK(0, w)) << (s))
#define MRB_FLAG_ON(b, s)               ((b) |= MRB_FLAGS_MASK(s, 1))
#define MRB_FLAG_OFF(b, s)              ((b) &= ~MRB_FLAGS_MASK(s, 1))
#define MRB_FLAG_CHECK(b, s)            (!!((b) & MRB_FLAGS_MASK(s, 1)))

MRB_API mrb_bool mrb_read_int(const char *p, const char *e, char **endp, mrb_int *np);
/* obsolete; do not use mrb_int_read() */
MRB_API mrb_int mrb_int_read(const char*, const char*, char**);
#ifndef MRB_NO_FLOAT
MRB_API mrb_bool mrb_read_float(const char *p, char **endp, double *fp);
/* obsolete; do not use mrb_float_read() */
MRB_API double mrb_float_read(const char *p, char **endp);
#ifdef MRB_USE_FLOAT32
  typedef float mrb_float;
#else
  typedef double mrb_float;
#endif

#ifndef MRB_WORD_BOXING
/* A NaN is equal to nothing at all, its own operand included, so `==` can
   never find one and a container searching for the NaN it holds has only the
   object to go by. Where a Float is a value and not an object, which is every
   boxing but `boxing_word.h`, there is no object to be had: what tells one NaN
   from another has to be carried by the NaN itself, and the only room for it
   is the payload, which no arithmetic reads. Each NaN made takes a count
   there.

   The count is given every bit the payload can spare, which is what puts a
   wrap out of reach: 51 bits where the boxing leaves that many, 48 where the
   nan-boxing tag begins. Two NaNs made that far apart do hold the same bits.
   `MRB_USE_FLOAT32` is the one build where the bound is a near one, its
   payload being 22 bits and nothing more. `boxing_word.h` needs no count at
   all: a NaN is an object there, and two objects are never one. */
#ifdef MRB_NAN_BOXING
/* bit 48 is where the tag saying which nan-boxed value this is begins */
# define MRB_NAN_SERIAL_MAX UINT64_C(0xffffffffffff)
#elif defined(MRB_USE_FLOAT32)
  typedef uint32_t mrb_float_bits;
# define MRB_NAN_SERIAL_MAX 0x3fffff  /* the whole payload under the quiet bit */
# define MRB_NAN_QUIET_BIT  0x400000
#else
  typedef uint64_t mrb_float_bits;
# define MRB_NAN_SERIAL_MAX UINT64_C(0x7ffffffffffff)
# define MRB_NAN_QUIET_BIT  UINT64_C(0x8000000000000)
#endif

/* The count lives in `mrb_state`, whose layout is not known here: this header
   is where `mrb_float_value()` expands the boxing's own float macro, and that
   is above the definition of the struct. */
MRB_API uint64_t mrb_nan_serial_next(mrb_state *mrb);

#ifndef MRB_NAN_BOXING
/* `boxing_nan.h` writes the count into a pattern it builds itself, so what
   follows is for the boxing that has a whole Float to put it in. */
static inline mrb_float
mrb_nan_serialize(mrb_float f, uint64_t n)
{
  union { mrb_float f; mrb_float_bits u; } x;

  x.f = f;
  /* The quiet bit is set as well because that is what keeps the pattern a
     NaN. A signaling NaN can carry every bit it has inside the field the
     count takes, and clearing those for a count of zero would leave the
     exponent alone, which is an infinity. Quieting is what arithmetic reading
     such a NaN does with it anyway. */
  x.u = (x.u & ~(mrb_float_bits)MRB_NAN_SERIAL_MAX) |
        (mrb_float_bits)MRB_NAN_QUIET_BIT |
        (mrb_float_bits)(n & MRB_NAN_SERIAL_MAX);
  return x.f;
}
#endif  /* MRB_NAN_BOXING */
#endif  /* MRB_WORD_BOXING */
#endif  /* MRB_NO_FLOAT */

#if defined _MSC_VER && _MSC_VER < 1900
MRB_API int mrb_msvc_vsnprintf(char *s, size_t n, const char *format, va_list arg);
MRB_API int mrb_msvc_snprintf(char *s, size_t n, const char *format, ...);
# define vsnprintf(s, n, format, arg) mrb_msvc_vsnprintf(s, n, format, arg)
# define snprintf(s, n, format, ...) mrb_msvc_snprintf(s, n, format, __VA_ARGS__)
# if _MSC_VER < 1800 && !defined MRB_NO_FLOAT
#  define isfinite(n) _finite(n)
#  define isnan _isnan
#  define isinf(n) (!_finite(n) && !_isnan(n))
#  define signbit(n) (_copysign(1.0, (n)) < 0.0)
static const unsigned int IEEE754_INFINITY_BITS_SINGLE = 0x7F800000;
#  define INFINITY (*(float*)&IEEE754_INFINITY_BITS_SINGLE)
#  define NAN ((float)(INFINITY - INFINITY))
# endif
#endif

#define MRB_VTYPE_FOREACH(f) \
    /* mrb_vtype */     /* C type */        /* Ruby class */ \
  f(MRB_TT_FALSE,       void,               "false") \
  f(MRB_TT_TRUE,        void,               "true") \
  f(MRB_TT_SYMBOL,      void,               "Symbol") \
  f(MRB_TT_UNDEF,       void,               "undefined") \
  f(MRB_TT_FREE,        void,               "free") \
  f(MRB_TT_FLOAT,       struct RFloat,      "Float") \
  f(MRB_TT_INTEGER,     struct RInteger,    "Integer") \
  f(MRB_TT_CPTR,        struct RCptr,       "cptr") \
  f(MRB_TT_OBJECT,      struct RObject,     "Object") \
  f(MRB_TT_CLASS,       struct RClass,      "Class") \
  f(MRB_TT_MODULE,      struct RClass,      "Module") \
  f(MRB_TT_SCLASS,      struct RClass,      "SClass") \
  f(MRB_TT_HASH,        struct RHash,       "Hash") \
  f(MRB_TT_CDATA,       struct RData,       "C data") \
  f(MRB_TT_EXCEPTION,   struct RException,  "Exception") \
  f(MRB_TT_ICLASS,      struct RClass,      "iClass") \
  f(MRB_TT_PROC,        struct RProc,       "Proc") \
  f(MRB_TT_ARRAY,       struct RArray,      "Array") \
  f(MRB_TT_STRING,      struct RString,     "String") \
  f(MRB_TT_RANGE,       struct RRange,      "Range") \
  f(MRB_TT_ENV,         struct REnv,        "env") \
  f(MRB_TT_FIBER,       struct RFiber,      "Fiber") \
  f(MRB_TT_STRUCT,      struct RArray,      "Struct") \
  f(MRB_TT_ISTRUCT,     struct RIStruct,    "istruct") \
  f(MRB_TT_BREAK,       struct RBreak,      "break") \
  f(MRB_TT_COMPLEX,     struct RComplex,    "Complex") \
  f(MRB_TT_RATIONAL,    struct RRational,   "Rational") \
  f(MRB_TT_BIGINT,      struct RBigint,     "Integer") \
  f(MRB_TT_BACKTRACE,   struct RBacktrace,  "backtrace") \
  f(MRB_TT_SET,         struct RSet,        "Set") \
  f(MRB_TT_SVAR,        struct RSvar,       "svar")

enum mrb_vtype {
#define MRB_VTYPE_DEFINE(tt, type, name) tt,
  MRB_VTYPE_FOREACH(MRB_VTYPE_DEFINE)
#undef MRB_VTYPE_DEFINE
  MRB_TT_MAXDEFINE
};

/* obsolete name for MRB_TT_CDATA */
#define MRB_TT_DATA MRB_TT_CDATA

#define MRB_VTYPE_TYPEOF(tt) MRB_TYPEOF_##tt

#define MRB_VTYPE_TYPEDEF(tt, type, name) typedef type MRB_VTYPE_TYPEOF(tt);
MRB_VTYPE_FOREACH(MRB_VTYPE_TYPEDEF)
#undef MRB_VTYPE_TYPEDEF

/* for compatibility */
#define MRB_TT_FIXNUM MRB_TT_INTEGER


/* ======== mruby/object.h (inlined) ======== */
/**
** @file mruby/object.h - mruby object definition
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_OBJECT_H

#define MRB_OBJECT_HEADER \
  struct RClass *c;       \
  enum mrb_vtype tt:8;    \
  unsigned int gc_color:3; \
  unsigned int frozen:1;  \
  uint32_t flags:20

#define MRB_FLAG_TEST(obj, flag) ((obj)->flags & (flag))

struct RBasic {
  MRB_OBJECT_HEADER;
};
#define mrb_basic_ptr(v) ((struct RBasic*)(mrb_ptr(v)))

#define MRB_OBJ_IS_FROZEN 1
#define mrb_frozen_p(o) ((o)->frozen)

/* Object shape flag -- when set, obj->iv is shaped, not iv_tbl* */
/* Bit 5: avoids conflict with MRB_INSTANCE_TT_MASK (bits 0-4);
   but conflicts with MRB_HASH_AR_EA_N_USED on 32-bit, so the
   predicate must also check tt to avoid false positives */
#define MRB_FL_OBJ_SHAPED (1 << 5)
#define MRB_OBJ_SHAPED_P(o) ((o)->tt == MRB_TT_OBJECT && ((o)->flags & MRB_FL_OBJ_SHAPED))

struct RObject {
  MRB_OBJECT_HEADER;
  struct iv_tbl *iv;
};
#define mrb_obj_ptr(v)   ((struct RObject*)(mrb_ptr(v)))

#define mrb_special_const_p(x) mrb_immediate_p(x)

struct RFiber {
  MRB_OBJECT_HEADER;
  struct mrb_context *cxt;
};

/* Fiber.current made this object for a context it does not own, the root's or
   a task's: the context goes with its owner, not with this object. */
#define MRB_FL_FIBER_BORROWED (1 << 0)

#define mrb_static_assert_object_size(st) \
  mrb_static_assert(sizeof(st) <= sizeof(void*) * 5, \
                    #st " size must be within 5 words")



#ifdef MRB_DOCUMENTATION_BLOCK

/**
 * @abstract
 * mruby value boxing.
 *
 * Actual implementation depends on configured boxing type.
 *
 * @see mruby/boxing_word.h Word boxing representation (Default)
 * @see mruby/boxing_no.h No boxing representation
 * @see mruby/boxing_nan.h Boxed double representation
 */
typedef void mrb_value;

#endif

#if defined(MRB_WORD_BOXING) || (defined(MRB_NAN_BOXING) && defined(MRB_64BIT))
struct RCptr {
  MRB_OBJECT_HEADER;
  void *p;
};
#endif

#if defined(MRB_NAN_BOXING)

/* ======== mruby/boxing_nan.h (inlined) ======== */
/**
** @file mruby/boxing_nan.h - nan boxing mrb_value definition
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_BOXING_NAN_H

#ifdef MRB_USE_FLOAT32
# error ---->> MRB_NAN_BOXING and MRB_USE_FLOAT32 conflict <<----
#endif

#ifdef MRB_NO_FLOAT
# error ---->> MRB_NAN_BOXING and MRB_NO_FLOAT conflict <<----
#endif

#define MRB_FIXNUM_MIN INT32_MIN
#define MRB_FIXNUM_MAX INT32_MAX

enum mrb_nanbox_tt_inline {
  MRB_NANBOX_TT_OBJECT = 0,
  MRB_NANBOX_TT_INTEGER = 1,
  MRB_NANBOX_TT_MISC = 2,
  MRB_NANBOX_TT_CPTR = 3,
};

/* value representation by nan-boxing:
 *   float : SEEEEEEE EEEEFFFF FFFFFFFF FFFFFFFF FFFFFFFF FFFFFFFF FFFFFFFF FFFFFFFF
 *   +/-inf: S1111111 11110000 00000000 00000000 00000000 00000000 00000000 00000000
 *   nan   : 01111111 11111000 00000000 00000000 00000000 00000000 00000000 00000000
 *   int   : 01111111 11111001 00000000 00000000 IIIIIIII IIIIIIII IIIIIIII IIIIIIII
 *   sym   : 01111111 11111110 00000000 00TTTTTT SSSSSSSS SSSSSSSS SSSSSSSS SSSSSSSS
 *   misc  : 01111111 11111110 00000000 00TTTTTT 00000000 00000000 00000000 0000MMMM
 *   object: 01111111 11111100 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP PPPPPP00
 *   cptr  : 01111111 11111111 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 * Stored as O = R + 0x8004000000000000, retrieved as R = O - 0x8004000000000000.
 * This makes pointers have all zeros in the top 32 bits.
 */
typedef struct mrb_value {
  uint64_t u;
} mrb_value;

static inline mrb_float
mrb_nan_boxing_value_float(mrb_value v)
{
  union {
    mrb_float f;
    uint64_t u;
  } x;
  x.u = v.u - 0x8004000000000000;
  return x.f;
}

/* The union's members are named apart from the parameters: the preprocessor
   substitutes a parameter wherever its name appears as a token, a member
   position included, so a member named after a parameter turns an argument
   such as `p->u.f` into a declaration of `mrb_float p->u.f`. */
#define SET_FLOAT_VALUE(mrb,r,v) do { \
  union { \
    mrb_float fval; \
    uint64_t uval; \
  } float_uint_union; \
  if ((v) != (v)) { /* NaN */ \
    /* A NaN is equal to nothing at all, its own operand included, so `==`
       can never find one and a container searching for the NaN it holds has
       only the object to go by. Each NaN takes a count of its own in the
       payload, which the tag space leaves free: the tag saying which value
       this is begins at bit 48, and everything below is the NaN's to spend.
       `mrb_float()` reads any of these back as a NaN. */ \
    float_uint_union.uval = 0x7ff8000000000000UL | \
      (uint64_t)(mrb_nan_serial_next(mrb) & MRB_NAN_SERIAL_MAX); \
  } \
  else { \
    float_uint_union.fval = (v); \
  } \
  (r).u = float_uint_union.uval + 0x8004000000000000; \
} while(0)

#define mrb_float_p(o) (((uint64_t)((o).u)&0xfffc000000000000) != 0)

struct RInteger {
  MRB_OBJECT_HEADER;
  mrb_int i;
};

#define mrb_nb_tt(o) ((enum mrb_nanbox_tt_inline)((uint32_t)((o).u>>48)&3))

MRB_INLINE enum mrb_vtype
mrb_type(mrb_value o)
{
  if (mrb_float_p(o)) return MRB_TT_FLOAT;

  int64_t u = o.u;
  switch (mrb_nb_tt(o)) {
  case MRB_NANBOX_TT_OBJECT: {
    if (u == 0) return MRB_TT_FALSE;
    return ((struct RBasic*)(uintptr_t)u)->tt;
  }
  case MRB_NANBOX_TT_INTEGER:
    return MRB_TT_INTEGER;
  case MRB_NANBOX_TT_MISC:
    return (enum mrb_vtype)((uint32_t)(o.u >> 32) & 0x1f);
  case MRB_NANBOX_TT_CPTR:
    return MRB_TT_CPTR;
  default:
    /* never happen */
    return MRB_TT_FLOAT;
  }
}

MRB_INLINE enum mrb_vtype
mrb_unboxed_type(mrb_value o)
{
  if (!mrb_float_p(o) && mrb_nb_tt(o) == MRB_NANBOX_TT_OBJECT && o.u != 0) {
    return ((struct RBasic*)(uintptr_t)o.u)->tt;
  }
  else {
    return MRB_TT_FALSE;
  }
}

#define NANBOX_SET_MISC_VALUE(r,t,i) NANBOX_SET_VALUE(r, MRB_NANBOX_TT_MISC, ((uint64_t)(t)<<32) | (i))

#define mrb_float(o) mrb_nan_boxing_value_float(o)
#ifdef MRB_INT64
/*
#ifdef MRB_32BIT
#define mrb_fixnum(o)  ((mrb_int)((intptr_t)0xffffffffffff&((o).u))|(((o).u & 0x800000000000)?0xffff000000000000:0))
#else
#define mrb_fixnum(o)  ((mrb_int)(int32_t)((o).u))
#endif
*/

#define mrb_fixnum(o)  ((mrb_int)(int32_t)((o).u))

static inline mrb_int
mrb_nan_boxing_value_int(mrb_value v)
{
  uint64_t u = v.u;
  if (mrb_nb_tt(v)==MRB_NANBOX_TT_OBJECT) {
    struct RInteger *p = (struct RInteger*)(uintptr_t)u;
    return p->i;
  }
  return mrb_fixnum(v);
}
#define mrb_integer(o) mrb_nan_boxing_value_int(o)
#else
#define mrb_fixnum(o)  ((mrb_int)(((uintptr_t)0xffffffff)&((o).u)))
#define mrb_integer(o) mrb_fixnum(o)
#endif
#define mrb_symbol(o)  ((mrb_sym)((uintptr_t)0xffffffff)&((o).u))
#define mrb_ptr(o)     ((void*)(uintptr_t)(o).u)
#define mrb_cptr(o)    ((void*)(uintptr_t)(0xffffffffffffULL&(o).u))

#define NANBOX_SET_VALUE(o, tt, v) do { \
  (o).u = ((uint64_t)(tt)<<48) | ((uint64_t)(v)); \
} while (0)

#define SET_NIL_VALUE(r) ((r).u = 0)
#define SET_FALSE_VALUE(r) NANBOX_SET_MISC_VALUE(r, MRB_TT_FALSE, 1)
#define SET_TRUE_VALUE(r) NANBOX_SET_MISC_VALUE(r, MRB_TT_TRUE, 1)
#define SET_BOOL_VALUE(r,b) NANBOX_SET_MISC_VALUE(r, (b) ? MRB_TT_TRUE : MRB_TT_FALSE, 1)
#ifdef MRB_INT64
MRB_API mrb_value mrb_boxing_int_value(mrb_state*, mrb_int);
#define SET_INT_VALUE(mrb, r, n) ((r) = mrb_boxing_int_value(mrb, n))
#else
#define SET_INT_VALUE(mrb, r, n) SET_FIXNUM_VALUE(r, n)
#endif
#define SET_FIXNUM_VALUE(r,n) NANBOX_SET_VALUE(r, MRB_NANBOX_TT_INTEGER, (uint32_t)(n))
#define SET_SYM_VALUE(r,v) NANBOX_SET_MISC_VALUE(r, MRB_TT_SYMBOL, (uint32_t)(v))
#define SET_OBJ_VALUE(r,v) do {(r).u = (uint64_t)(uintptr_t)(v);} while (0)
#define SET_CPTR_VALUE(mrb,r,v) NANBOX_SET_VALUE(r, MRB_NANBOX_TT_CPTR, (uint64_t)(uintptr_t)(v) & 0x0000ffffffffffffULL)
#define SET_UNDEF_VALUE(r) NANBOX_SET_MISC_VALUE(r, MRB_TT_UNDEF, 4)

#define mrb_immediate_p(o) ((mrb_float_p(o) || mrb_nb_tt(o) != MRB_NANBOX_TT_OBJECT) || (o).u == 0)
#define mrb_nil_p(o)  ((o).u == 0)
/* `mrb_type` reports `MRB_TT_FALSE` for `nil` too, so the `nil` case has to be
 * excluded here; the other boxings keep `nil` out of `mrb_false_p` as well. */
#define mrb_false_p(o) (!mrb_nil_p(o) && mrb_type(o) == MRB_TT_FALSE)
#define mrb_fixnum_p(o) (!mrb_float_p(o) && mrb_nb_tt(o)==MRB_NANBOX_TT_INTEGER)


#elif defined(MRB_WORD_BOXING)

/* ======== mruby/boxing_word.h (inlined) ======== */
/**
** @file mruby/boxing_word.h - word boxing mrb_value definition
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_BOXING_WORD_H

/* Floats are not inlined where a double does not fit beside the tag, nor where
   there are no floats to inline. The tag layout below and mrb_type() both ask
   that one question, so it is answered once, here. */
#if !defined(MRB_WORDBOX_NO_INLINE_FLOAT) && \
    (defined(MRB_NO_FLOAT) || (defined(MRB_32BIT) && !defined(MRB_USE_FLOAT32)))
# define MRB_WORDBOX_NO_INLINE_FLOAT
#endif

#ifndef MRB_NO_FLOAT
struct RFloat {
  MRB_OBJECT_HEADER;
#ifdef MRB_WORDBOX_NO_INLINE_FLOAT
  /* avoid 8-byte alignment on 32-bit; use memcpy-based accessors */
  char f[sizeof(mrb_float)];
#else
  mrb_float f;
#endif
};

#include <string.h>

static inline mrb_float
mrb_rfloat_value(const struct RFloat *p)
{
#ifdef MRB_WORDBOX_NO_INLINE_FLOAT
  mrb_float f;
  memcpy(&f, p->f, sizeof(mrb_float));
  return f;
#else
  return p->f;
#endif
}

static inline void
mrb_rfloat_set(struct RFloat *p, mrb_float f)
{
#ifdef MRB_WORDBOX_NO_INLINE_FLOAT
  memcpy(p->f, &f, sizeof(mrb_float));
#else
  p->f = f;
#endif
}
#endif

struct RInteger {
  MRB_OBJECT_HEADER;
  mrb_int i;
};

enum mrb_special_consts {
  MRB_Qnil    =  0,
  MRB_Qfalse  =  4,
  MRB_Qtrue   = 12,
  MRB_Qundef  = 20,
};

#if defined(MRB_64BIT) && defined(MRB_INT32)
#define MRB_FIXNUM_SHIFT        0
#else
#define MRB_FIXNUM_SHIFT        WORDBOX_FIXNUM_SHIFT
#endif
#define MRB_SYMBOL_SHIFT        WORDBOX_SYMBOL_SHIFT

#if defined(MRB_64BIT) && defined(MRB_INT64)
# define MRB_FIXNUM_MIN (INT64_MIN>>MRB_FIXNUM_SHIFT)
# define MRB_FIXNUM_MAX (INT64_MAX>>MRB_FIXNUM_SHIFT)
#else
# define MRB_FIXNUM_MIN (INT32_MIN>>MRB_FIXNUM_SHIFT)
# define MRB_FIXNUM_MAX (INT32_MAX>>MRB_FIXNUM_SHIFT)
#endif

#define WORDBOX_FIXNUM_BIT_POS  1
#define WORDBOX_FIXNUM_SHIFT    WORDBOX_FIXNUM_BIT_POS
#define WORDBOX_FIXNUM_FLAG     (1 << (WORDBOX_FIXNUM_BIT_POS - 1))
#define WORDBOX_FIXNUM_MASK     ((1 << WORDBOX_FIXNUM_BIT_POS) - 1)

#ifdef MRB_WORDBOX_NO_INLINE_FLOAT
/* floats are allocated in heaps */
#define WORDBOX_IMMEDIATE_MASK  0x03
#define WORDBOX_SYMBOL_BIT_POS  2
#define WORDBOX_SYMBOL_SHIFT    WORDBOX_SYMBOL_BIT_POS
#define WORDBOX_SYMBOL_FLAG     (1 << (WORDBOX_SYMBOL_BIT_POS - 1))
#define WORDBOX_SYMBOL_MASK     ((1 << WORDBOX_SYMBOL_BIT_POS) - 1)
#else
#define WORDBOX_FLOAT_FLAG      2
#define WORDBOX_FLOAT_MASK      3
#if defined(MRB_64BIT)
#define WORDBOX_SYMBOL_SHIFT    32
#else  /* MRB_32BIT */
#define WORDBOX_SYMBOL_SHIFT    5
#endif
#define WORDBOX_SYMBOL_FLAG     0x1c
#define WORDBOX_SYMBOL_MASK     0x1f
#endif

#ifndef WORDBOX_IMMEDIATE_MASK
#define WORDBOX_IMMEDIATE_MASK  0x07
#endif

#define WORDBOX_SET_SHIFT_VALUE(o,n,v) \
  ((o).w = (((uintptr_t)(v)) << WORDBOX_##n##_SHIFT) | WORDBOX_##n##_FLAG)
#define WORDBOX_SHIFT_VALUE_P(o,n) \
  (((o).w & WORDBOX_##n##_MASK) == WORDBOX_##n##_FLAG)
#define WORDBOX_OBJ_TYPE_P(o,n) \
  (!mrb_immediate_p(o) && mrb_val_union(o).bp->tt == MRB_TT_##n)

/*
 * mrb_value representation:
 *
 * 64-bit word with inline float (rotation encoding, lossless):
 *   nil   : ...0000 0000 (all bits are 0)
 *   false : ...0000 0100 (mrb_fixnum(v) != 0)
 *   true  : ...0000 1100
 *   undef : ...0001 0100
 *   symbol: ...0001 1100 (use only upper 32-bit as symbol value with MRB_64BIT)
 *   fixnum: ...IIII III1
 *   float : ...FFFF FF10 (rotl64(float64-ADDEND, 3); exponent [-255,+256])
 *   object: ...PPPP P000
 *   (floats outside inline range are heap-allocated as RFloat)
 *
 * 64-bit word with inline float32 (MRB_USE_FLOAT32):
 *   float : ...FFFF FF10 (float32 shifted left by 2)
 *   (other values same as above; a NaN is heap-allocated as RFloat)
 *
 * word boxing without inline float (MRB_WORDBOX_NO_INLINE_FLOAT):
 *   nil   : ...0000 0000 (all bits are 0)
 *   false : ...0000 0100 (mrb_fixnum(v) != 0)
 *   true  : ...0000 1100
 *   undef : ...0001 0100
 *   fixnum: ...IIII III1
 *   symbol: ...SSSS SS10
 *   object: ...PPPP PP00 (any bits are 1)
 */
typedef struct mrb_value {
  uintptr_t w;
} mrb_value;

union mrb_value_ {
  void *p;
  struct RBasic *bp;
#ifndef MRB_NO_FLOAT
  struct RFloat *fp;
#if !defined(MRB_WORDBOX_NO_INLINE_FLOAT) && defined(MRB_USE_FLOAT32)
  mrb_float f;
#endif
#endif
  struct RInteger *ip;
  struct RCptr *vp;
  uintptr_t w;
  mrb_value value;
};

mrb_static_assert(sizeof(mrb_value) == sizeof(union mrb_value_));

static inline union mrb_value_
mrb_val_union(mrb_value v)
{
  union mrb_value_ x;
  x.value = v;
  return x;
}

MRB_API mrb_value mrb_word_boxing_cptr_value(mrb_state*, void*);
#ifndef MRB_NO_FLOAT
MRB_API mrb_value mrb_word_boxing_float_value(mrb_state*, mrb_float);
#endif
MRB_API mrb_value mrb_boxing_int_value(mrb_state*, mrb_int);

#if WORDBOX_IMMEDIATE_MASK == 0x3
#define mrb_immediate_p(o) ((o).w & WORDBOX_IMMEDIATE_MASK || (o).w <= MRB_Qundef)
#else
#define mrb_immediate_p(o) ((o).w & WORDBOX_IMMEDIATE_MASK || (o).w == MRB_Qnil)
#endif

#define mrb_ptr(o)     mrb_val_union(o).p
#define mrb_cptr(o)    mrb_val_union(o).vp->p
#ifndef MRB_NO_FLOAT
#ifndef MRB_WORDBOX_NO_INLINE_FLOAT
MRB_API mrb_float mrb_word_boxing_value_float(mrb_value v);
#define mrb_float(o) mrb_word_boxing_value_float(o)
#else
#define mrb_float(o) mrb_rfloat_value(mrb_val_union(o).fp)
#endif
#endif
#define mrb_fixnum(o)  (mrb_int)(((intptr_t)(o).w) >> WORDBOX_FIXNUM_SHIFT)
MRB_INLINE mrb_int
mrb_integer_func(mrb_value o) {
  if (mrb_immediate_p(o)) return mrb_fixnum(o);
  return mrb_val_union(o).ip->i;
}
#define mrb_integer(o) mrb_integer_func(o)
#define mrb_symbol(o)  (mrb_sym)(((o).w) >> WORDBOX_SYMBOL_SHIFT)
#define mrb_bool(o)    (((o).w & ~(uintptr_t)MRB_Qfalse) != 0)

#define mrb_fixnum_p(o) WORDBOX_SHIFT_VALUE_P(o, FIXNUM)
#define mrb_integer_p(o) (WORDBOX_SHIFT_VALUE_P(o, FIXNUM)||WORDBOX_OBJ_TYPE_P(o, INTEGER))
#define mrb_symbol_p(o) WORDBOX_SHIFT_VALUE_P(o, SYMBOL)
#define mrb_undef_p(o) ((o).w == MRB_Qundef)
#define mrb_nil_p(o)  ((o).w == MRB_Qnil)
#define mrb_false_p(o) ((o).w == MRB_Qfalse)
#define mrb_true_p(o)  ((o).w == MRB_Qtrue)
#ifndef MRB_NO_FLOAT
#ifdef MRB_WORDBOX_NO_INLINE_FLOAT
#define mrb_float_p(o) WORDBOX_OBJ_TYPE_P(o, FLOAT)
#else
/* most floats inline; a NaN is always on the heap, and the rotation encoding
   sends its edge cases there too */
#define mrb_float_p(o) (WORDBOX_SHIFT_VALUE_P(o, FLOAT) || WORDBOX_OBJ_TYPE_P(o, FLOAT))
#endif
#else
#define mrb_float_p(o) FALSE
#endif
#define mrb_array_p(o) WORDBOX_OBJ_TYPE_P(o, ARRAY)
#define mrb_string_p(o) WORDBOX_OBJ_TYPE_P(o, STRING)
#define mrb_hash_p(o) WORDBOX_OBJ_TYPE_P(o, HASH)
#define mrb_cptr_p(o) WORDBOX_OBJ_TYPE_P(o, CPTR)
#define mrb_exception_p(o) WORDBOX_OBJ_TYPE_P(o, EXCEPTION)
#define mrb_free_p(o) WORDBOX_OBJ_TYPE_P(o, FREE)
#define mrb_object_p(o) WORDBOX_OBJ_TYPE_P(o, OBJECT)
#define mrb_class_p(o) WORDBOX_OBJ_TYPE_P(o, CLASS)
#define mrb_module_p(o) WORDBOX_OBJ_TYPE_P(o, MODULE)
#define mrb_iclass_p(o) WORDBOX_OBJ_TYPE_P(o, ICLASS)
#define mrb_sclass_p(o) WORDBOX_OBJ_TYPE_P(o, SCLASS)
#define mrb_proc_p(o) WORDBOX_OBJ_TYPE_P(o, PROC)
#define mrb_range_p(o) WORDBOX_OBJ_TYPE_P(o, RANGE)
#define mrb_env_p(o) WORDBOX_OBJ_TYPE_P(o, ENV)
#define mrb_data_p(o) WORDBOX_OBJ_TYPE_P(o, DATA)
#define mrb_fiber_p(o) WORDBOX_OBJ_TYPE_P(o, FIBER)
#define mrb_istruct_p(o) WORDBOX_OBJ_TYPE_P(o, ISTRUCT)
#define mrb_break_p(o) WORDBOX_OBJ_TYPE_P(o, BREAK)

#ifndef MRB_NO_FLOAT
#define SET_FLOAT_VALUE(mrb,r,v) ((r) = mrb_word_boxing_float_value(mrb, v))
#endif
#define SET_CPTR_VALUE(mrb,r,v) ((r) = mrb_word_boxing_cptr_value(mrb, v))
#define SET_UNDEF_VALUE(r) ((r).w = MRB_Qundef)
#define SET_NIL_VALUE(r) ((r).w = MRB_Qnil)
#define SET_FALSE_VALUE(r) ((r).w = MRB_Qfalse)
#define SET_TRUE_VALUE(r) ((r).w = MRB_Qtrue)
#define SET_BOOL_VALUE(r,b) ((b) ? SET_TRUE_VALUE(r) : SET_FALSE_VALUE(r))
#define SET_INT_VALUE(mrb,r,n) ((r) = mrb_boxing_int_value(mrb, n))
#define SET_FIXNUM_VALUE(r,n) WORDBOX_SET_SHIFT_VALUE(r, FIXNUM, n)
#define SET_SYM_VALUE(r,n) WORDBOX_SET_SHIFT_VALUE(r, SYMBOL, n)
#define SET_OBJ_VALUE(r,v) ((r).w = (uintptr_t)(v))

#ifndef MRB_WORDBOX_NO_INLINE_FLOAT
MRB_INLINE enum mrb_vtype mrb_type(mrb_value o) {
  static const enum mrb_vtype lut1[4] = {MRB_TT_MAXDEFINE, MRB_TT_INTEGER,
                                         MRB_TT_FLOAT, MRB_TT_INTEGER};
  static const enum mrb_vtype lut3[4] = {MRB_TT_FALSE, MRB_TT_TRUE,
                                         MRB_TT_UNDEF, MRB_TT_SYMBOL};
  if (o.w == MRB_Qnil)
    return MRB_TT_FALSE;
  enum mrb_vtype tt = lut1[o.w & 0x3];
  if (tt != MRB_TT_MAXDEFINE)
    return tt;
  if (o.w & 0x4)
    return lut3[(o.w >> 3) & 0x3];

  return mrb_val_union(o).bp->tt;
}
#else
MRB_INLINE enum mrb_vtype mrb_type(mrb_value o) {
  static const enum mrb_vtype lut1[4] = {MRB_TT_MAXDEFINE, MRB_TT_INTEGER,
                                         MRB_TT_SYMBOL, MRB_TT_INTEGER};
  static const enum mrb_vtype lut2[8] = {
    MRB_TT_FALSE,
    MRB_TT_FALSE,
    MRB_TT_UNDEF, /* should never happen */
    MRB_TT_TRUE,
    MRB_TT_UNDEF, /* should never happen */
    MRB_TT_UNDEF,
    MRB_TT_UNDEF, /* should never happen */
    MRB_TT_UNDEF, /* should never happen */
  };
  enum mrb_vtype tt = lut1[o.w & 0x3];
  if (tt != MRB_TT_MAXDEFINE)
    return tt;

  if (o.w <= MRB_Qundef)
    return lut2[o.w >> 2];

  return mrb_val_union(o).bp->tt;
}
#endif

MRB_INLINE enum mrb_vtype
mrb_unboxed_type(mrb_value o)
{
  if (mrb_nil_p(o)) {
    return MRB_TT_FALSE;
  }
  else if ((o.w & WORDBOX_IMMEDIATE_MASK) == 0) {
    return mrb_val_union(o).bp->tt;
  }
  else {
    return MRB_TT_FALSE;
  }
}



#else

/* ======== mruby/boxing_no.h (inlined) ======== */
/**
** @file mruby/boxing_no.h - unboxed mrb_value definition
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_BOXING_NO_H

#define MRB_FIXNUM_SHIFT 0
#define MRB_SYMBOL_SHIFT 0
#define MRB_FIXNUM_MIN MRB_INT_MIN
#define MRB_FIXNUM_MAX MRB_INT_MAX

union mrb_value_union {
#ifndef MRB_NO_FLOAT
  mrb_float f;
#endif
  void *p;
  mrb_int i;
  mrb_sym sym;
};

typedef struct mrb_value {
  union mrb_value_union value;
  enum mrb_vtype tt;
} mrb_value;

#define mrb_ptr(o)          (o).value.p
#define mrb_cptr(o)         mrb_ptr(o)
#ifndef MRB_NO_FLOAT
#define mrb_float(o)        (o).value.f
#endif
#define mrb_fixnum(o)       (o).value.i
#define mrb_integer(o)      mrb_fixnum(o)
#define mrb_symbol(o)       (o).value.sym
#define mrb_type(o)         (o).tt
#define mrb_unboxed_type(o) (o).tt

#define BOXNO_SET_VALUE(o, ttt, attr, v) do {\
  (o).tt = ttt;\
  (o).attr = v;\
} while (0)

#define SET_NIL_VALUE(r) BOXNO_SET_VALUE(r, MRB_TT_FALSE, value.i, 0)
#define SET_FALSE_VALUE(r) BOXNO_SET_VALUE(r, MRB_TT_FALSE, value.i, 1)
#define SET_TRUE_VALUE(r) BOXNO_SET_VALUE(r, MRB_TT_TRUE, value.i, 1)
#define SET_BOOL_VALUE(r,b) BOXNO_SET_VALUE(r, b ? MRB_TT_TRUE : MRB_TT_FALSE, value.i, 1)
#define SET_INT_VALUE(mrb,r,n) BOXNO_SET_VALUE(r, MRB_TT_INTEGER, value.i, (n))
#define SET_FIXNUM_VALUE(r,n) BOXNO_SET_VALUE(r, MRB_TT_INTEGER, value.i, (n))
#ifndef MRB_NO_FLOAT
/* A NaN is equal to nothing at all, its own operand included, so `==` can
   never find one and a container searching for the NaN it holds has only the
   object to go by. There is no object here, a Float being a value, so each NaN
   takes a count of its own in the payload, which no arithmetic reads;
   `mrb_obj_eq()` compares what a Float holds bit for bit so that a NaN is the
   same object as itself and no other. */
#define SET_FLOAT_VALUE(mrb,r,v) do { \
  mrb_float boxno_f = (v); \
  if (boxno_f != boxno_f) boxno_f = mrb_nan_serialize(boxno_f, mrb_nan_serial_next(mrb)); \
  BOXNO_SET_VALUE(r, MRB_TT_FLOAT, value.f, boxno_f); \
} while (0)
#endif
#define SET_SYM_VALUE(r,v) BOXNO_SET_VALUE(r, MRB_TT_SYMBOL, value.sym, (v))
#define SET_OBJ_VALUE(r,v) BOXNO_SET_VALUE(r, (((struct RObject*)(v))->tt), value.p, (v))
#define SET_CPTR_VALUE(mrb,r,v) BOXNO_SET_VALUE(r, MRB_TT_CPTR, value.p, v)
#define SET_UNDEF_VALUE(r) BOXNO_SET_VALUE(r, MRB_TT_UNDEF, value.i, 0)


#endif

#if INTPTR_MAX < MRB_INT_MAX
  typedef intptr_t mrb_ssize;
# define MRB_SSIZE_MAX INTPTR_MAX
#else
  typedef mrb_int mrb_ssize;
# define MRB_SSIZE_MAX MRB_INT_MAX
#endif

#ifndef mrb_immediate_p
#define mrb_immediate_p(o) (mrb_type(o) <= MRB_TT_CPTR)
#endif
#ifndef mrb_integer_p
#define mrb_integer_p(o) (mrb_type(o) == MRB_TT_INTEGER)
#endif
#ifndef mrb_fixnum_p
#define mrb_fixnum_p(o) mrb_integer_p(o)
#endif
#ifndef mrb_symbol_p
#define mrb_symbol_p(o) (mrb_type(o) == MRB_TT_SYMBOL)
#endif
#ifndef mrb_undef_p
#define mrb_undef_p(o) (mrb_type(o) == MRB_TT_UNDEF)
#endif
#ifndef mrb_nil_p
#define mrb_nil_p(o)  (mrb_type(o) == MRB_TT_FALSE && !mrb_fixnum(o))
#endif
#ifndef mrb_false_p
#define mrb_false_p(o) (mrb_type(o) == MRB_TT_FALSE && !!mrb_fixnum(o))
#endif
#ifndef mrb_true_p
#define mrb_true_p(o)  (mrb_type(o) == MRB_TT_TRUE)
#endif
#ifndef mrb_float_p
#ifndef MRB_NO_FLOAT
#define mrb_float_p(o) (mrb_type(o) == MRB_TT_FLOAT)
#else
#define mrb_float_p(o) FALSE
#endif
#endif
#ifndef mrb_array_p
#define mrb_array_p(o) (mrb_type(o) == MRB_TT_ARRAY)
#endif
#ifndef mrb_string_p
#define mrb_string_p(o) (mrb_type(o) == MRB_TT_STRING)
#endif
#ifndef mrb_hash_p
#define mrb_hash_p(o) (mrb_type(o) == MRB_TT_HASH)
#endif
#ifndef mrb_cptr_p
#define mrb_cptr_p(o) (mrb_type(o) == MRB_TT_CPTR)
#endif
#ifndef mrb_exception_p
#define mrb_exception_p(o) (mrb_type(o) == MRB_TT_EXCEPTION)
#endif
#ifndef mrb_free_p
#define mrb_free_p(o) (mrb_type(o) == MRB_TT_FREE)
#endif
#ifndef mrb_object_p
#define mrb_object_p(o) (mrb_type(o) == MRB_TT_OBJECT)
#endif
#ifndef mrb_class_p
#define mrb_class_p(o) (mrb_type(o) == MRB_TT_CLASS)
#endif
#ifndef mrb_module_p
#define mrb_module_p(o) (mrb_type(o) == MRB_TT_MODULE)
#endif
#ifndef mrb_iclass_p
#define mrb_iclass_p(o) (mrb_type(o) == MRB_TT_ICLASS)
#endif
#ifndef mrb_sclass_p
#define mrb_sclass_p(o) (mrb_type(o) == MRB_TT_SCLASS)
#endif
#ifndef mrb_proc_p
#define mrb_proc_p(o) (mrb_type(o) == MRB_TT_PROC)
#endif
#ifndef mrb_range_p
#define mrb_range_p(o) (mrb_type(o) == MRB_TT_RANGE)
#endif
#ifndef mrb_env_p
#define mrb_env_p(o) (mrb_type(o) == MRB_TT_ENV)
#endif
#ifndef mrb_data_p
#define mrb_data_p(o) (mrb_type(o) == MRB_TT_CDATA)
#endif
#ifndef mrb_fiber_p
#define mrb_fiber_p(o) (mrb_type(o) == MRB_TT_FIBER)
#endif
#ifndef mrb_istruct_p
#define mrb_istruct_p(o) (mrb_type(o) == MRB_TT_ISTRUCT)
#endif
#ifndef mrb_break_p
#define mrb_break_p(o) (mrb_type(o) == MRB_TT_BREAK)
#endif
#ifndef mrb_bool
#define mrb_bool(o)   (mrb_type(o) != MRB_TT_FALSE)
#endif
#define mrb_test(o)   mrb_bool(o)
#ifndef mrb_bigint_p
#ifdef MRB_USE_BIGINT
#define mrb_bigint_p(o) (mrb_type(o) == MRB_TT_BIGINT)
#else
#define mrb_bigint_p(o) FALSE
#endif
#endif

/**
 * Returns a float in Ruby.
 *
 * Takes a float and boxes it into an mrb_value
 */
#ifndef MRB_NO_FLOAT
MRB_INLINE mrb_value
mrb_float_value(mrb_state *mrb, mrb_float f)
{
  mrb_value v;
  (void) mrb;
  SET_FLOAT_VALUE(mrb, v, f);
  return v;
}
#endif

MRB_INLINE mrb_value
mrb_cptr_value(mrb_state *mrb, void *p)
{
  mrb_value v;
  (void) mrb;
  SET_CPTR_VALUE(mrb,v,p);
  return v;
}

/**
 * Returns an integer in Ruby.
 */
MRB_INLINE mrb_value
mrb_int_value(mrb_state *mrb, mrb_int i)
{
  mrb_value v;
  SET_INT_VALUE(mrb, v, i);
  return v;
}

MRB_INLINE mrb_value
mrb_fixnum_value(mrb_int i)
{
  mrb_value v;
  SET_FIXNUM_VALUE(v, i);
  return v;
}

MRB_INLINE mrb_value
mrb_symbol_value(mrb_sym i)
{
  mrb_value v;
  SET_SYM_VALUE(v, i);
  return v;
}

MRB_INLINE mrb_value
mrb_obj_value(void *p)
{
  mrb_value v;
  SET_OBJ_VALUE(v, (struct RBasic*)p);
  return v;
}

/**
 * Get a nil mrb_value object.
 *
 * @return
 *      nil mrb_value object reference.
 */
MRB_INLINE mrb_value
mrb_nil_value(void)
{
  mrb_value v;
  SET_NIL_VALUE(v);
  return v;
}

/**
 * Returns false in Ruby.
 */
MRB_INLINE mrb_value
mrb_false_value(void)
{
  mrb_value v;
  SET_FALSE_VALUE(v);
  return v;
}

/**
 * Returns true in Ruby.
 */
MRB_INLINE mrb_value
mrb_true_value(void)
{
  mrb_value v;
  SET_TRUE_VALUE(v);
  return v;
}

MRB_INLINE mrb_value
mrb_bool_value(mrb_bool boolean)
{
  mrb_value v;
  SET_BOOL_VALUE(v, boolean);
  return v;
}

MRB_INLINE mrb_value
mrb_undef_value(void)
{
  mrb_value v;
  SET_UNDEF_VALUE(v);
  return v;
}

#if defined(MRB_USE_CUSTOM_RO_DATA_P)
/* If you define `MRB_USE_CUSTOM_RO_DATA_P`, you must implement `mrb_ro_data_p()`. */
mrb_bool mrb_ro_data_p(const char *p);
#elif !defined(MRB_NO_DEFAULT_RO_DATA_P)
#if defined(MRB_USE_ETEXT_RO_DATA_P)
#define MRB_LINK_TIME_RO_DATA_P
extern char etext, edata;
static inline mrb_bool
mrb_ro_data_p(const char *p)
{
  return &etext < p && p < &edata;
}
#elif defined(__APPLE__)
#define MRB_LINK_TIME_RO_DATA_P
#include <mach-o/getsect.h>
#include <crt_externs.h> // for _NSGetMachExecuteHeader
static inline mrb_bool
mrb_ro_data_p(const char *p)
{
#ifdef __LP64__
  struct mach_header_64 *mhp;
#else
  struct mach_header *mhp;
#endif
  mhp = _NSGetMachExecuteHeader();
  unsigned long textsize;
  char *text = (char*)getsegmentdata(mhp, SEG_TEXT, &textsize);
  return text <= p && p < text + textsize;
}
#endif  /* Linux or macOS */
#endif  /* MRB_NO_DEFAULT_RO_DATA_P */
#ifndef MRB_LINK_TIME_RO_DATA_P
# define mrb_ro_data_p(p) FALSE
#endif

MRB_END_DECL



/* ======== mruby/gc.h (inlined) ======== */
/**
** @file mruby/gc.h - garbage collector for mruby
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_GC_H

// #include "common.h" - in amalgam

/**
 * Uncommon memory management stuffs.
 */
MRB_BEGIN_DECL

#define MRB_EACH_OBJ_OK 0
#define MRB_EACH_OBJ_BREAK 1
typedef int (mrb_each_object_callback)(mrb_state *mrb, struct RBasic *obj, void *data);
void mrb_objspace_each_objects(mrb_state *mrb, mrb_each_object_callback *callback, void *data);
size_t mrb_objspace_page_slot_size(void);
MRB_API void mrb_free_context(mrb_state *mrb, struct mrb_context *c);

#ifndef MRB_GC_ARENA_SIZE
#define MRB_GC_ARENA_SIZE 100
#endif

#ifndef MRB_GRAY_STACK_SIZE
#define MRB_GRAY_STACK_SIZE 1024
#endif

typedef enum {
  MRB_GC_STATE_ROOT = 0,
  MRB_GC_STATE_MARK,
  MRB_GC_STATE_SWEEP
} mrb_gc_state;

#ifdef MRB_GC_PROFILE
/* Number of log2 duration buckets for the pause histogram: bucket i counts
   pauses whose microsecond duration has its highest set bit at position i,
   i.e. [2^(i-1), 2^i). Bucket 0 counts 0us pauses. 20 buckets reaches ~0.5s. */
#define MRB_GC_PROFILE_NBUCKETS 20
typedef struct mrb_gc_prof_hist {
  uint64_t count;
  uint64_t total_us;
  uint64_t max_us;
  uint32_t buckets[MRB_GC_PROFILE_NBUCKETS];
} mrb_gc_prof_hist;
#endif

typedef struct mrb_gc {
  struct kh_gcroot *root;          /* mrb_gc_register()ed objects -> pin count */
#ifdef MRB_USE_GC_WEAK
  struct mrb_gc_weak *weaks;       /* mrb_gc_weak_add()ed tables */
#endif
  struct mrb_heap_page *heaps;     /* all heaps pages */
  struct mrb_heap_page *free_heaps;/* heaps for allocation */
  struct mrb_heap_page *sweeps;    /* page where sweep starts */
  struct mrb_heap_region *regions;  /* contiguous heap regions */
  struct RBasic *gray_stack[MRB_GRAY_STACK_SIZE]; /* stack of gray objects */
  size_t gray_stack_top;           /* top index of gray stack */
  mrb_bool gray_overflow:1;        /* gray stack overflowed; needs heap rescan */
  size_t live;                     /* count of live objects */
  size_t live_after_mark;          /* old generation objects */
  size_t reclaim_hold;             /* heap capacity at the last reclaim that
                                      found too little garbage; 0=none */
  mrb_int gc_debt;                 /* <0:credit, >0:needs GC */
  size_t oldgen_threshold;         /* threshold to kick major GC */
  mrb_gc_state state;              /* current state of gc */
  int interval_ratio;
  int step_ratio;
  int current_white_part :2;       /* make white object by white_part */
  mrb_bool giv_proc      :1;       /* a Proc has an ivar in the side table */
  mrb_bool iterating     :1;       /* currently iterating over objects */
  mrb_bool disabled      :1;       /* GC disabled */
  mrb_bool generational  :1;       /* generational GC mode */
  mrb_bool full          :1;       /* major GC mode */
  mrb_bool collecting    :1;       /* mark/sweep engine is on the stack;
                                      suppresses reentrant emergency GC */
  mrb_bool auto_step     :1;       /* run GC steps on allocation (default on) */
  mrb_bool sched_driven  :1;       /* task scheduler drives GC when idle (see
                                      mrb_gc_scheduler_driven); implies auto_step off */
  size_t step_limit;               /* 0=unlimited, >0=absolute step cap */
  size_t malloc_increase;          /* malloc bytes since last GC cycle */
  size_t malloc_threshold;         /* 0=disabled, >0=bytes to trigger GC */
  mrb_int debt_limit;              /* 0=disabled; when auto_step off, force a
                                      sync step once gc_debt exceeds this */

#ifdef MRB_GC_FIXED_ARENA
  struct RBasic *arena[MRB_GC_ARENA_SIZE]; /* GC protection array */
#else
  struct RBasic **arena;                   /* GC protection array */
  int arena_capa;                          /* size of protection array */
#endif
  int arena_idx;

#ifdef MRB_GC_STATS
  uint32_t gc_total_count;                 /* total GC invocations */
  uint32_t minor_gc_count;                 /* minor GC count */
  uint32_t major_gc_count;                 /* major GC count */
#endif

#ifdef MRB_GC_PROFILE
  mrb_gc_prof_hist prof_sync;   /* synchronous mutator pauses (mrb_incremental_gc/mrb_full_gc) */
  mrb_gc_prof_hist prof_step;   /* scheduler-driven step pauses (work moved off the allocation path) */
  mrb_gc_prof_hist prof_step_jitter; /* jitter GC steps actually injected: the
                                        wall time of each step after which a task
                                        was already READY (the step delayed it).
                                        Upper-bounds the delay that task suffered.
                                        Fed by the scheduler via mrb_gc_scheduler_jitter. */
  uint64_t prof_last_step_us;   /* wall time of the most recent mrb_gc_step, so
                                   the scheduler can attribute it as jitter */
  mrb_gc_prof_hist *prof_target;/* histogram the outermost GC entry records into */
  int prof_depth;               /* reentrancy guard so nested GC calls record once */
  uint64_t prof_final_mark_max_us;   /* longest final_marking_phase (irreducible pause) */
  size_t   prof_final_mark_max_live; /* live count at that longest final marking */
  uint64_t prof_mark_work_total;     /* machine-independent: objects mark-scanned */
  uint64_t prof_sweep_work_total;    /* machine-independent: slots swept */
  uint32_t prof_emergency_count;     /* full GCs triggered by allocator OOM */
#endif
} mrb_gc;

MRB_API mrb_bool mrb_object_dead_p(mrb_state *mrb, struct RBasic *object);
MRB_API int mrb_gc_add_region(mrb_state *mrb, void *start, size_t size);

/* Task-scheduled GC control.
 *
 * mrb_gc_scheduler_driven(mrb, TRUE) hands GC scheduling to the task
 * scheduler: it turns auto_step off (so the allocation path stops driving
 * collection) and disables generational mode (a minor cycle otherwise runs to
 * completion inside one atomic step, defeating the point). The scheduler then
 * advances the collector from its idle points -- see mrb_task_run /
 * mrb_task_run_once. Enabling raises E_RUNTIME_ERROR while GC is disabled or
 * an ObjectSpace iteration is running, leaving the flags unchanged; while
 * scheduler-driven mode is on, re-enabling generational mode raises for the
 * same reason (a minor cycle is one atomic step). Passing FALSE restores
 * auto_step (standard mruby allocation-synchronous GC); it does not restore
 * generational mode.
 *
 * mrb_gc_scheduler_pending() reports whether, in scheduler-driven mode, there is
 * GC work worth doing right now (a cycle is in progress, collection is overdue
 * by object debt, or anything at all has been allocated through mrb_realloc()
 * since the collector last returned to its root state). It is FALSE whenever
 * scheduler-driven mode is off, so a caller can gate on it without checking the
 * mode itself.
 *
 * The byte arm is any growth, not the malloc_threshold test the allocation path
 * applies. A step taken in the scheduler's idle time costs the mutator nothing,
 * so what is asked here is whether work is available, not whether pressure has
 * built up far enough to be worth a pause. One consequence is that
 * malloc_threshold = 0 stops byte growth from driving collection on the
 * allocation path but does not stop the scheduler from stepping on it.
 *
 * mrb_gc_step() advances the incremental collector by one unit of work and
 * returns the amount done (objects mark-scanned plus slots swept), or 0 while
 * GC is disabled or an ObjectSpace iteration is in progress. It runs
 * regardless of auto_step, so the task scheduler can drive collection while
 * automatic (allocation-time) stepping is off. Note for embedders driving
 * this directly: with generational mode still on, one call runs a whole
 * minor cycle atomically -- go through mrb_gc_scheduler_driven (or disable
 * generational mode first) to get finely divisible steps. */
MRB_API void mrb_gc_scheduler_driven(mrb_state *mrb, mrb_bool enable);
MRB_API mrb_bool mrb_gc_scheduler_pending(mrb_state *mrb);
MRB_API mrb_int mrb_gc_step(mrb_state *mrb);

/* Attribute the just-finished mrb_gc_step as jitter, if it delayed a task.
 * The scheduler calls this right after an idle-point mrb_gc_step, passing
 * whether a task became READY during that step. When it did, the step held the
 * CPU while a task was due to run, so the step's wall time upper-bounds the
 * jitter that task suffered; it is recorded into the prof_step_jitter
 * histogram. A no-op unless built with MRB_GC_PROFILE. */
MRB_API void mrb_gc_scheduler_jitter(mrb_state *mrb, mrb_bool delayed_task);

#define MRB_GC_RED 7

MRB_END_DECL



/* ======== mruby/version.h (inlined) ======== */
/**
** @file mruby/version.h - mruby version definition
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_VERSION_H

// #include "common.h" - in amalgam

/* ======== mruby/platform.h (inlined) ======== */
/**
** @file mruby/platform.h - target platform identification
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_PLATFORM_H

// #include "common.h" - in amalgam

/**
 * Target platform definition macros
 *
 * `MRUBY_PLATFORM` names the machine the built binary runs on, in the
 * `cpu-os` form CRuby's `RUBY_PLATFORM` uses: `"x86_64-linux"`,
 * `"arm64-darwin"`, `"x64-mingw-ucrt"`.  It is what the `MRUBY_PLATFORM`
 * global constant carries.
 *
 * The name is spelled the way the platform itself spells it rather than the
 * way any one canonical-triple scheme would: the same 64-bit ARM core is
 * `arm64` on darwin and under MSVC but `aarch64` elsewhere, and the same
 * x86_64 is `x64` on Windows.  Code that reads this constant matches it
 * against a pattern (`/mingw|mswin/`, `/darwin/`), so agreeing with the
 * spelling in use beats being internally consistent.
 *
 * Everything here is decided by the compiler's own predefined macros, since
 * mruby is cross compiled far more often than not and the machine running
 * the build says nothing about the machine the result runs on.  A target the
 * detection below does not know reports `"unknown"` for that half; a target
 * with no operating system under it (bare metal, or an RTOS the compiler
 * does not announce) reports `"none"`, as a triple would.
 *
 * Three overrides, in the order they are consulted: define `MRUBY_PLATFORM`
 * to name the platform outright, or define `MRUBY_PLATFORM_CPU` and/or
 * `MRUBY_PLATFORM_OS` to correct one half and let the other be detected.
 * A build that wants a name of its own (`"esp32-freertos"`) takes the first.
 */
MRB_BEGIN_DECL

/*
 * The operating system half of `MRUBY_PLATFORM`.
 *
 * The WebAssembly hosts and Android come before the systems whose macros
 * they also define: `__EMSCRIPTEN__` and `__wasi__` sit on a Unix-ish
 * environment, and Android is a Linux.  The more specific name is the one
 * worth reporting, so it is tested first.
 */
#ifndef MRUBY_PLATFORM_OS
# if defined(__EMSCRIPTEN__)
#  define MRUBY_PLATFORM_OS "emscripten"
# elif defined(__wasi__)
#  define MRUBY_PLATFORM_OS "wasi"
# elif defined(__ANDROID__)
#  define MRUBY_PLATFORM_OS "linux-android"
# elif defined(__linux__)
#  define MRUBY_PLATFORM_OS "linux"
# elif defined(__APPLE__)
#  define MRUBY_PLATFORM_OS "darwin"
# elif defined(__FreeBSD__)
#  define MRUBY_PLATFORM_OS "freebsd"
# elif defined(__NetBSD__)
#  define MRUBY_PLATFORM_OS "netbsd"
# elif defined(__OpenBSD__)
#  define MRUBY_PLATFORM_OS "openbsd"
# elif defined(__DragonFly__)
#  define MRUBY_PLATFORM_OS "dragonfly"
# elif defined(__sun)
#  define MRUBY_PLATFORM_OS "solaris"
# elif defined(__HAIKU__)
#  define MRUBY_PLATFORM_OS "haiku"
# elif defined(__CYGWIN__)
#  define MRUBY_PLATFORM_OS "cygwin"
# elif defined(__MINGW32__)
   /* mingw-w64 defines `__MINGW32__` on both widths; `_UCRT` is what tells
      the UCRT toolchain from the msvcrt one, the way CRuby's `mingw-ucrt`
      and `mingw32` names do. */
#  if defined(_UCRT)
#   define MRUBY_PLATFORM_OS "mingw-ucrt"
#  else
#   define MRUBY_PLATFORM_OS "mingw32"
#  endif
# elif defined(_WIN32)
   /* CRuby spells the MSVC runtime version into the name (`mswin64_140`).
      That version is a property of the runtime the binary links against,
      not of the compiler, so it is left out rather than guessed from
      `_MSC_VER`. */
#  if defined(_WIN64)
#   define MRUBY_PLATFORM_OS "mswin64"
#  else
#   define MRUBY_PLATFORM_OS "mswin32"
#  endif
# elif defined(__unix__) || defined(__unix)
#  define MRUBY_PLATFORM_OS "unix"
# else
#  define MRUBY_PLATFORM_OS "none"
# endif
#endif

/*
 * The CPU half of `MRUBY_PLATFORM`.
 *
 * Windows and darwin spell the two widest architectures their own way, so
 * the spelling is chosen per system rather than per architecture.
 */
#ifndef MRUBY_PLATFORM_CPU
# if defined(__wasm64__)
#  define MRUBY_PLATFORM_CPU "wasm64"
# elif defined(__wasm32__) || defined(__wasm__)
#  define MRUBY_PLATFORM_CPU "wasm32"
# elif defined(__x86_64__) || defined(__amd64__) || defined(_M_X64) || defined(_M_AMD64)
#  if defined(_WIN32)
#   define MRUBY_PLATFORM_CPU "x64"
#  else
#   define MRUBY_PLATFORM_CPU "x86_64"
#  endif
# elif defined(__i386__) || defined(_M_IX86)
#  define MRUBY_PLATFORM_CPU "i386"
# elif defined(__aarch64__) || defined(_M_ARM64)
   /* Windows spells 64-bit ARM `arm64` only in the MSVC toolchain, which is
      where CRuby's name for it comes from; the mingw one keeps `aarch64`
      (`aarch64-mingw-ucrt`) even though the same width of x86 is `x64` on
      both.  `_MSC_VER` is what tells the two apart. */
#  if defined(__APPLE__) || defined(_MSC_VER)
#   define MRUBY_PLATFORM_CPU "arm64"
#  else
#   define MRUBY_PLATFORM_CPU "aarch64"
#  endif
# elif defined(__arm__) || defined(_M_ARM)
#  define MRUBY_PLATFORM_CPU "arm"
# elif defined(__riscv)
#  if __riscv_xlen == 64
#   define MRUBY_PLATFORM_CPU "riscv64"
#  else
#   define MRUBY_PLATFORM_CPU "riscv32"
#  endif
# elif defined(__powerpc64__) || defined(__ppc64__)
#  if defined(__LITTLE_ENDIAN__) || (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#   define MRUBY_PLATFORM_CPU "powerpc64le"
#  else
#   define MRUBY_PLATFORM_CPU "powerpc64"
#  endif
# elif defined(__powerpc__) || defined(__ppc__)
#  define MRUBY_PLATFORM_CPU "powerpc"
# elif defined(__mips64) || defined(__mips64__)
#  define MRUBY_PLATFORM_CPU "mips64"
# elif defined(__mips__) || defined(__mips)
#  define MRUBY_PLATFORM_CPU "mips"
# elif defined(__s390x__)
#  define MRUBY_PLATFORM_CPU "s390x"
# elif defined(__sparc64__) || defined(__sparcv9) || defined(__sparc_v9__)
#  define MRUBY_PLATFORM_CPU "sparc64"
# elif defined(__sparc__) || defined(__sparc)
#  define MRUBY_PLATFORM_CPU "sparc"
# elif defined(__XTENSA__)
#  define MRUBY_PLATFORM_CPU "xtensa"
# elif defined(__AVR__)
#  define MRUBY_PLATFORM_CPU "avr"
# else
#  define MRUBY_PLATFORM_CPU "unknown"
# endif
#endif

/*
 * The platform mruby was built for.
 */
#ifndef MRUBY_PLATFORM
#define MRUBY_PLATFORM MRUBY_PLATFORM_CPU "-" MRUBY_PLATFORM_OS
#endif

MRB_END_DECL



/**
 * mruby version definition macros
 */
MRB_BEGIN_DECL

/*
 * A passed in expression.
 */
#define MRB_STRINGIZE0(expr) #expr

/*
 * Passes in an expression to MRB_STRINGIZE0.
 */
#define MRB_STRINGIZE(expr) MRB_STRINGIZE0(expr)

/*
 * The version of Ruby used by mruby.
 */
#define MRUBY_RUBY_VERSION "4.0"

/*
 * Ruby engine.
 */
#define MRUBY_RUBY_ENGINE  "mruby"

/*
 * Major release version number.
 */
#define MRUBY_RELEASE_MAJOR 4

/*
 * Minor release version number.
 */
#define MRUBY_RELEASE_MINOR 0

/*
 * Tiny release version number.
 */
#define MRUBY_RELEASE_TEENY 0

/*
 * Patch level.
 */
#define MRUBY_PATCHLEVEL -1

/*
 * Patch level string. (optional)
 */
#define MRUBY_PATCHLEVEL_STR ""

#ifndef MRUBY_PATCHLEVEL_STR
# if MRUBY_PATCHLEVEL < 0
#   define MRUBY_PATCHLEVEL_STR "dev"
# else
#   define MRUBY_PATCHLEVEL_STR "p"MRB_STRINGIZE(MRUBY_PATCHLEVEL)
# endif
#endif

/*
 * The mruby version.
 */
#define MRUBY_VERSION MRB_STRINGIZE(MRUBY_RELEASE_MAJOR) "." MRB_STRINGIZE(MRUBY_RELEASE_MINOR) "." MRB_STRINGIZE(MRUBY_RELEASE_TEENY)

/*
 * Release number.
 */
#define MRUBY_RELEASE_NO (MRUBY_RELEASE_MAJOR * 100 * 100 + MRUBY_RELEASE_MINOR * 100 + MRUBY_RELEASE_TEENY)

/*
 * Release year.
 */
#define MRUBY_RELEASE_YEAR 2026

/*
 * Release month.
 */
#define MRUBY_RELEASE_MONTH 4

/*
 * Release day.
 */
#define MRUBY_RELEASE_DAY 20

/*
 * Release date as a string.
 */
#define MRUBY_RELEASE_DATE    \
  MRUBY_RELEASE_YEAR_STR "-"  \
  MRUBY_RELEASE_MONTH_STR "-" \
  MRUBY_RELEASE_DAY_STR
#define MRUBY_RELEASE_YEAR_STR MRB_STRINGIZE(MRUBY_RELEASE_YEAR)
#if MRUBY_RELEASE_MONTH < 10
#define MRUBY_RELEASE_MONTH_STR "0" MRB_STRINGIZE(MRUBY_RELEASE_MONTH)
#else
#define MRUBY_RELEASE_MONTH_STR MRB_STRINGIZE(MRUBY_RELEASE_MONTH)
#endif
#if MRUBY_RELEASE_DAY < 10
#define MRUBY_RELEASE_DAY_STR "0" MRB_STRINGIZE(MRUBY_RELEASE_DAY)
#else
#define MRUBY_RELEASE_DAY_STR MRB_STRINGIZE(MRUBY_RELEASE_DAY)
#endif

/*
 * The revision of the source mruby was built from: `MRUBY_REVISION` as the
 * abbreviated commit hash the source came from, `MRUBY_FULL_REVISION` as the
 * whole one.
 *
 * The build writes what it read to a generated `mruby/revision.h`, which
 * `src/version.c` includes ahead of this header. Only that one source is
 * compiled with the revision, so a commit recompiles a single object rather
 * than every one of them.
 *
 * A build with no revision to read leaves the `"HEAD"` below: a tree that is
 * neither a checkout nor an archive cut from one has nothing to say, and a
 * build driven by rules other than the ones under `tasks/` writes no header
 * at all.
 */
#ifndef MRUBY_REVISION
#define MRUBY_REVISION "HEAD"
#endif
#ifndef MRUBY_FULL_REVISION
#define MRUBY_FULL_REVISION MRUBY_REVISION
#endif

/*
 * The year mruby was first created.
 */
#define MRUBY_BIRTH_YEAR 2010

/*
 * mruby's authors.
 */
#define MRUBY_AUTHOR "mruby developers"

/*
 * mruby's version, and release date.
 */
#define MRUBY_DESCRIPTION     \
  "mruby " MRUBY_VERSION      \
  MRUBY_PATCHLEVEL_STR        \
  " (" MRUBY_RELEASE_DATE ")" \

/*
 * mruby's copyright information.
 */
#define MRUBY_COPYRIGHT                \
  "mruby - Copyright (c) "             \
  MRB_STRINGIZE(MRUBY_BIRTH_YEAR)"-"   \
  MRB_STRINGIZE(MRUBY_RELEASE_YEAR)" " \
  MRUBY_AUTHOR                         \

MRB_END_DECL



#ifndef MRB_NO_FLOAT
#include <math.h>
#include <float.h>
#ifndef FLT_EPSILON
#define FLT_EPSILON (1.19209290e-07f)
#endif
#ifndef DBL_EPSILON
#define DBL_EPSILON ((double)2.22044604925031308085e-16L)
#endif
#ifndef LDBL_EPSILON
#define LDBL_EPSILON (1.08420217248550443401e-19L)
#endif

#ifdef MRB_USE_FLOAT32
#define MRB_FLOAT_EPSILON FLT_EPSILON
#else
#define MRB_FLOAT_EPSILON DBL_EPSILON
#endif
#endif

/**
 * mruby C API entry point
 */
MRB_BEGIN_DECL

typedef uint8_t mrb_code;

/**
 * \class mrb_aspec
 *
 * Specifies the number of arguments a function takes
 *
 * Example: `MRB_ARGS_REQ(2) | MRB_ARGS_OPT(1)` for a method that expects 2..3 arguments
 */
typedef uint32_t mrb_aspec;

typedef struct mrb_irep mrb_irep;

#ifndef MRB_FIXED_STATE_ATEXIT_STACK_SIZE
#define MRB_FIXED_STATE_ATEXIT_STACK_SIZE 5
#endif

typedef struct {
  uint8_t n:4;                  /* number of positional arguments; 15 means packed arguments */
  uint8_t kw:1;                 /* has keyword arguments (TRUE or FALSE) */
  uint8_t cci;                  /* called from C function */
  uint8_t vis;                  /* 3(ZERO):1(given class):1(module_function):1(separate module):2(method visibility) */
                                /* under 3-bit flags are copied to env, and after that, env takes precedence */
  uint8_t given;                /* 1 + positional arguments passed, kept when OP_ENTER rewrites `n` (saturates at 255); 0 until then */
  mrb_sym mid;
  const struct RProc *proc;
  struct RProc *blk;
  mrb_value *stack;
  const mrb_code *pc;           /* current address on iseq of this proc */
  union {
    struct REnv *env;
    struct RClass *target_class;
    const void *keep_context;   /* NULL, read where a C function returns, means it switched the context; for internal use */
  } u;
} mrb_callinfo;

enum mrb_fiber_state {
  MRB_FIBER_CREATED = 0,
  MRB_FIBER_RUNNING,
  MRB_FIBER_RESUMED,
  MRB_FIBER_SUSPENDED,
  MRB_FIBER_TRANSFERRED,
  MRB_FIBER_TERMINATED,
};

/* Task context status aliases */
#define MRB_TASK_CREATED MRB_FIBER_CREATED
#define MRB_TASK_STOPPED MRB_FIBER_TERMINATED

struct mrb_context {
  struct mrb_context *prev;

  mrb_value *stbase, *stend;              /* stack of virtual machine */

  mrb_callinfo *ci;
  mrb_callinfo *cibase, *ciend;

  /* One entry per call frame, indexed the way the frame is: `svars[ci -
     cibase]`.  It holds what that frame's scope carries as special variables
     (CRuby's svar): a keyed container (struct RSvar), or, for a frame with no
     scope of its own, the env of the scope it resolves to -- the forward the
     same slot of an escaped env carries (see mrb_svar_frame_container() in
     vm.c), which is why the entries are typed by what both are rather than by
     one.  The core stores and marks them; each key's meaning belongs to
     whoever registers the matching virtual global (see mrb_vm_svar_get()).

     Kept beside the frames rather than in them: a mrb_callinfo is 48 bytes
     with nothing spare, and a frame that carries no special variable is the
     overwhelming case.  NULL until a first write needs one, so a program that
     never touches `$~` pays this pointer and nothing else, where a field
     would have cost every frame of every call stack eight bytes.  Grown with
     cibase and freed with it. */
  struct RBasic **svars;

  enum mrb_fiber_state status : 4;
  mrb_bool vmexec : 1;
  /* Call depth of the contexts this one was resumed from, so that the call
     level limit counts every fiber nested on the one C stack, not only the
     frames of this context.  Sits in the padding before `fib`. */
  uint16_t base_level;
  struct RFiber *fib;
};

#ifdef MRB_METHOD_CACHE_SIZE
# undef MRB_NO_METHOD_CACHE
mrb_static_assert_powerof2(MRB_METHOD_CACHE_SIZE);
#else
/* default method cache size: 256 */
/* cache size needs to be power of 2 */
# define MRB_METHOD_CACHE_SIZE (1<<8)
#endif

#ifdef MRB_IV_CACHE_SIZE
# undef MRB_NO_IV_CACHE
mrb_static_assert_powerof2(MRB_IV_CACHE_SIZE);
#else
/* default instance-variable (object shape) index cache size: 256 */
# define MRB_IV_CACHE_SIZE (1<<8)
#endif

/**
 * Function pointer type for a function callable by mruby.
 *
 * The arguments to the function are stored on the mrb_state. To get them see mrb_get_args
 *
 * @param mrb The mruby state
 * @param self The self object
 * @return [mrb_value] The function's return value
 */
typedef mrb_value (*mrb_func_t)(mrb_state *mrb, mrb_value self);

typedef struct {
  uint32_t flags;                       /* method flags (no symbol packed) */

  union {
    const struct RProc *proc;
    mrb_func_t func;
  } as;
} mrb_method_t;

#ifndef MRB_NO_METHOD_CACHE
struct mrb_cache_entry {
  struct RClass *c, *c0;
  mrb_sym mid;
  mrb_method_t m;
};
#endif

#ifndef MRB_NO_IV_CACHE
/* Caches the (object shape, IV symbol) -> value-slot index lookup so a shaped
   instance-variable access is O(1). Shapes live for the whole mrb_state, so a
   shape pointer is a stable key; the cache is per-state, hence multi-state safe. */
struct mrb_iv_cache_entry {
  struct mrb_iv_shape *shape;
  mrb_sym sym;
  int idx;
};
#endif

#ifdef MRB_CONST_CACHE_SIZE
# undef MRB_NO_CONST_CACHE
mrb_static_assert_powerof2(MRB_CONST_CACHE_SIZE);
#else
/* default constant cache size: 64 */
/* cache size needs to be power of 2 */
# define MRB_CONST_CACHE_SIZE (1<<6)
#endif

#ifndef MRB_NO_CONST_CACHE
struct mrb_const_cache_entry {
  const struct mrb_irep *irep;
  mrb_sym sym;
  mrb_value value;
};
#endif

struct mrb_jmpbuf;

typedef void (*mrb_atexit_func)(mrb_state*);

/**
 * Slots of `mrb_state.idx_class`, one per builtin the inline index opcodes
 * (`OP_GETIDX`, `OP_GETIDX0`, `OP_SETIDX`) reimplement in C, plus one for
 * `String#+`, which `OP_ADD` guards the same way, and one for `String#==`,
 * which `OP_EQ` and `mrb_equal()` guard the same way.
 */
enum mrb_idx_op_slot {
  MRB_IDX_OP_ARY_AREF,          /* Array#[]  */
  MRB_IDX_OP_HASH_AREF,         /* Hash#[]   */
  MRB_IDX_OP_STR_AREF,          /* String#[] */
  MRB_IDX_OP_ARY_ASET,          /* Array#[]= */
  MRB_IDX_OP_HASH_ASET,         /* Hash#[]=  */
  MRB_IDX_OP_STR_ASET,          /* String#[]= */
  MRB_IDX_OP_STR_ADD,           /* String#+  */
  MRB_IDX_OP_STR_EQ,            /* String#== */
  MRB_IDX_OP_SLOT_COUNT
};

/**
 * Operators the arithmetic and comparison opcodes (`OP_ADD`, `OP_LT`, `OP_EQ`
 * and their kin) answer in C for an Integer, Float or Symbol receiver.  Each
 * (receiver class, operator) pair owns a bit of `mrb_state.bop_redefined`,
 * numbered by the macros below.
 */
enum mrb_bop {
  MRB_BOP_ADD,                  /* +  */
  MRB_BOP_SUB,                  /* -  */
  MRB_BOP_MUL,                  /* *  */
  MRB_BOP_DIV,                  /* /  */
  MRB_BOP_EQ,                   /* == */
  MRB_BOP_LT,                   /* <  */
  MRB_BOP_LE,                   /* <= */
  MRB_BOP_GT,                   /* >  */
  MRB_BOP_GE,                   /* >= */
  MRB_BOP_COUNT
};

#define MRB_BOP_INTEGER(op) (1u << (op))                  /* Integer#op */
#define MRB_BOP_FLOAT(op)   (1u << (MRB_BOP_COUNT + (op))) /* Float#op   */
#define MRB_BOP_NUMERIC(op) (MRB_BOP_INTEGER(op) | MRB_BOP_FLOAT(op))
#define MRB_BOP_SYMBOL_EQ_SLOT (2 * MRB_BOP_COUNT)         /* Symbol#==  */
#define MRB_BOP_SYMBOL_EQ   (1u << MRB_BOP_SYMBOL_EQ_SLOT)
#define MRB_BOP_SLOT_COUNT  (MRB_BOP_SYMBOL_EQ_SLOT + 1)
/* `nil`, `true` and `false` are immediate as well, so `OP_EQ` reads no class
   of theirs, but their classes are ordinary heap ones whose own `==` is
   recorded by `MRB_FL_CLASS_EQ_DEFINED`.  This bit carries that flag of the
   three into the mask the opcode already tests.  It is not a slot: nothing
   records a builtin for it and nothing rechecks it, since nothing clears the
   flag it mirrors. */
#define MRB_BOP_NIL_TRUE_FALSE_EQ (1u << MRB_BOP_SLOT_COUNT)

#ifdef MRB_USE_TASK_SCHEDULER
struct mrb_task;

typedef struct mrb_task_state {
  struct mrb_task *queues[4];      /* Task queues (dormant, ready, waiting, suspended) */
  volatile uint32_t tick;           /* Current tick count */
  volatile uint32_t wakeup_tick;    /* Next wakeup tick */
  volatile mrb_bool switching;      /* Context switch pending flag */
  struct mrb_task *main_task;       /* Main task wrapper for root context */
  uint8_t scheduler_lock;           /* Lock counter for synchronous execution */
  uint8_t irq_nesting;              /* Depth counter for scheduler-IRQ exclusion */
  mrb_bool loop_running;            /* Active mrb_task_run loop flag */
  mrb_bool exception_as_result;     /* Return unhandled task exceptions as values */
  void (*scheduler_hook)(struct mrb_state *mrb, void *ud); /* Pre-scheduling servicing hook */
  void *scheduler_hook_ud;            /* Opaque argument for scheduler_hook */
#ifdef MRB_USE_TASK_TRACE
  void (*trace_hook)(struct mrb_state *mrb, const struct mrb_task *t, int event, void *ud); /* Task trace hook */
  void *trace_hook_ud;                /* Opaque argument for trace_hook */
#endif
} mrb_task_state;
#endif

struct mrb_state {
  struct mrb_jmpbuf *jmp;

  struct mrb_context *c;
  struct mrb_context *root_c;
  struct iv_tbl *globals;                 /* global variable table */
  struct kh_giv *giv;                     /* instance variables of objects without an iv slot (variable.c) */

  struct RObject *exc;                    /* exception */

  struct RObject *top_self;
  struct RClass *object_class;            /* Object class */
  struct RClass *class_class;
  struct RClass *module_class;
  struct RClass *proc_class;
  struct RClass *string_class;
  struct RClass *array_class;
  struct RClass *hash_class;
  struct RClass *range_class;

#ifndef MRB_NO_FLOAT
  struct RClass *float_class;
#endif
  struct RClass *integer_class;
  struct RClass *true_class;
  struct RClass *false_class;
  struct RClass *nil_class;
  struct RClass *symbol_class;
  struct RClass *kernel_module;

  /* Whether any special variable has been written in this state.  While it
     is false no frame can be carrying one, so the per-context arrays behind
     mrb_ci_svar() are not made: a build with a gem that registers a virtual
     global still pays nothing until a program actually writes through it. */
  mrb_bool svar_used;

  /* Whether Module#autoload has been called in this state.  Until it has,
     no constant can be a pending autoload, so a constant lookup takes what
     it finds without asking. */
  mrb_bool autoload_used;

#ifdef MRB_USE_REFINEMENTS
  struct RClass *refinement_class;
  /* Weak table of the refinement scopes procs carry by index (see
     MRB_PROC_REFSCOPE in mruby/proc.h).  An entry is an Array of Refinement
     modules; the GC clears an entry no proc marks any more. */
  struct RArray **refscopes;
  uint32_t refscopes_len;
  uint32_t refscopes_capa;
  /* Operator slots a refinement has redefined: the opcode may not answer
     for them, whatever the core class resolves to. */
  uint32_t bop_refined;
  uint32_t idx_refined;
  /* Bloom filter of the method names ever defined into a refinement; a send
     whose name is not in it is dispatched without any refinement lookup. */
  uint64_t refined_mids[4];
#endif

  mrb_gc gc;

#if !defined(MRB_NO_FLOAT) && !defined(MRB_WORD_BOXING)
  /* Counts the NaNs made so far. A NaN is equal to nothing at all, its own
     operand included, so a container searching for one has only the object to
     go by; where a Float is a value and not an object, the count is what tells
     two of them apart. See the comment above `MRB_NAN_SERIAL_MAX` in
     `mruby/value.h`. */
  uint64_t nan_serial;
#endif

  mrb_bool bootstrapping;

  /* Set from outside a running mrb_vm_exec() to ask it to stop: from a signal
     handler, or from another thread.  The VM reads it where a program can
     spend time without returning, which is a send and the four conditional
     and unconditional jumps, so a loop or a recursion is interrupted while
     straight-line code costs nothing.  mrb_vm_exec() raises the interrupt as
     an exception in the running code and clears the flag; a caller sets it
     with mrb_vm_interrupt() and reads what happened as an ordinary raise. */
  volatile mrb_bool vm_interrupt;

#ifdef MRB_USE_REDUCTION
  /* Reductions left in the current slice.  The VM takes one at a send and at
     a taken jump, the places a loop or a recursion has to pass, and the slice
     ends when none is left.  Signed, and as wide as an int, so that it counts
     down on a 16-bit target as cheaply as anywhere and may run below zero. */
  int reduction;
  /* What was left of the slice when an allocation zeroed `reduction` to have
     the VM stop at its next send or jump and pay the GC debt there; zero
     when nothing asked.  The slice goes on with it afterwards. */
  int reduction_rest;
#endif

#ifndef MRB_NO_METHOD_CACHE
  struct mrb_cache_entry cache[MRB_METHOD_CACHE_SIZE];
#endif

#ifndef MRB_NO_IV_CACHE
  struct mrb_iv_cache_entry iv_cache[MRB_IV_CACHE_SIZE];
#endif

#ifndef MRB_NO_CONST_CACHE
  struct mrb_const_cache_entry const_cache[MRB_CONST_CACHE_SIZE];
#endif

  mrb_sym symidx;
  const char **symtbl;
  uint8_t *sym_flags;                     /* per-symbol flags (SYM_FL_*) */
  size_t symcapa;
  struct mrb_sym_hash_table *symhash;
  void *sym_pool;
  mrb_sym dynamic_sym_count;              /* count of dynamic (GC-candidate) symbols */
#ifndef MRB_USE_ALL_SYMBOLS
  char symbuf[8];                         /* buffer for small symbol names */
#endif

#ifdef MRB_USE_DEBUG_HOOK
  void (*code_fetch_hook)(mrb_state* mrb, const struct mrb_irep *irep, const mrb_code *pc, mrb_value *regs);
  void (*debug_op_hook)(mrb_state* mrb, const struct mrb_irep *irep, const mrb_code *pc, mrb_value *regs);
#endif

#ifdef MRB_BYTECODE_DECODE_OPTION
  mrb_code (*bytecode_decoder)(mrb_state* mrb, mrb_code code);
#endif

  struct RClass *eException_class;
  struct RClass *eStandardError_class;
  struct RObject *nomem_err;              /* pre-allocated NoMemoryError */
  struct RObject *stack_err;              /* pre-allocated SystemStackError */
#ifdef MRB_GC_FIXED_ARENA
  struct RObject *arena_err;              /* pre-allocated arena overflow error */
#endif

  struct mrb_mt_rom_list *rom_mt;  /* heap-allocated ROM wrappers (freed at close) */

  struct mrb_iv_shape *root_shape; /* root of IV shape tree */

  void *ud; /* auxiliary data */

#ifdef MRB_FIXED_STATE_ATEXIT_STACK
  mrb_atexit_func atexit_stack[MRB_FIXED_STATE_ATEXIT_STACK_SIZE];
#else
  mrb_atexit_func *atexit_stack;
#endif
  uint16_t atexit_stack_len;

  /* The inline index opcodes answer `[]` and `[]=` from C for a receiver whose
     class is exactly Array, Hash or String, and `OP_ADD` answers `+` for one
     whose class is exactly String, which would bypass a redefinition
     installed on those classes themselves.  Each slot holds the core class
     while the name still resolves to the builtin recorded in `idx_builtin`,
     and NULL once it does not, so the class-pointer test the opcodes already
     perform rejects a redefined operator at no extra cost.  NULL is safe as
     the disabled value because no live object has a NULL class pointer.
     Armed by mrb_builtin_op_init(), rechecked by mrb_builtin_op_update().  Placed at
     the end of the struct so that adding them moves no existing field. */
  struct RClass *idx_class[MRB_IDX_OP_SLOT_COUNT];
  mrb_method_t idx_builtin[MRB_IDX_OP_SLOT_COUNT];

  /* The arithmetic and comparison opcodes answer `+`, `<`, `==` and their kin
     from C for an Integer, Float or Symbol receiver.  Those are immediate
     values whose type tag names the class, so there is no class pointer for a
     slot to disarm; each (class, operator) pair owns a bit here instead, clear
     while the operator still resolves to the builtin recorded in
     `bop_builtin` and set once it does not.  Bit numbers are the `MRB_BOP_*`
     macros, which also index `bop_builtin`; the one bit above them,
     `MRB_BOP_NIL_TRUE_FALSE_EQ`, mirrors a class flag instead of a builtin
     and indexes nothing. */
  uint32_t bop_redefined;
  mrb_method_t bop_builtin[MRB_BOP_SLOT_COUNT];

#ifdef MRB_USE_TASK_SCHEDULER
  mrb_task_state task;                    /* Task scheduler state */
#endif

#ifdef MRB_USE_C_STACK_CHECK
  /* The address the machine stack may not pass while the VM runs, or
     NULL for no check. See mrb_c_stack_limit_set(). */
  void *c_stack_limit;
#endif
};

/**
 * Defines a new class.
 *
 * If you're creating a gem it may look something like this:
 *
 *      !!!c
 *      void mrb_example_gem_init(mrb_state* mrb) {
 *          struct RClass *example_class;
 *          example_class = mrb_define_class(mrb, "Example_Class", mrb->object_class);
 *      }
 *
 *      void mrb_example_gem_final(mrb_state* mrb) {
 *          //free(TheAnimals);
 *      }
 *
 * @param mrb The current mruby state.
 * @param name The name of the defined class.
 * @param super The new class parent.
 * @return [struct RClass *] Reference to the newly defined class.
 * @see mrb_define_class_under
 */
MRB_API struct RClass *mrb_define_class(mrb_state *mrb, const char *name, struct RClass *super);
MRB_API struct RClass *mrb_define_class_id(mrb_state *mrb, mrb_sym name, struct RClass *super);

/**
 * Defines a new module.
 *
 * @param mrb The current mruby state.
 * @param name The name of the module.
 * @return [struct RClass *] Reference to the newly defined module.
 */
MRB_API struct RClass *mrb_define_module(mrb_state *mrb, const char *name);
MRB_API struct RClass *mrb_define_module_id(mrb_state *mrb, mrb_sym name);

/**
 * Returns the singleton class of an object.
 *
 * Raises a `TypeError` exception for immediate values.
 */
MRB_API mrb_value mrb_singleton_class(mrb_state *mrb, mrb_value val);

/**
 * Returns the singleton class of an object.
 *
 * Returns `NULL` for immediate values,
 */
MRB_API struct RClass *mrb_singleton_class_ptr(mrb_state *mrb, mrb_value val);

/**
 * Include a module in another class or module.
 * Equivalent to:
 *
 *   module B
 *     include A
 *   end
 * @param mrb The current mruby state.
 * @param cla A reference to module or a class.
 * @param included A reference to the module to be included.
 */
MRB_API void mrb_include_module(mrb_state *mrb, struct RClass *cla, struct RClass *included);

/**
 * Prepends a module in another class or module.
 *
 * Equivalent to:
 *  module B
 *    prepend A
 *  end
 * @param mrb The current mruby state.
 * @param cla A reference to module or a class.
 * @param prepended A reference to the module to be prepended.
 */
MRB_API void mrb_prepend_module(mrb_state *mrb, struct RClass *cla, struct RClass *prepended);

/**
 * Defines a global function in Ruby.
 *
 * If you're creating a gem it may look something like this
 *
 * Example:
 *
 *     mrb_value example_method(mrb_state* mrb, mrb_value self)
 *     {
 *          puts("Executing example command!");
 *          return self;
 *     }
 *
 *     void mrb_example_gem_init(mrb_state* mrb)
 *     {
 *           mrb_define_method(mrb, mrb->kernel_module, "example_method", example_method, MRB_ARGS_NONE());
 *     }
 *
 * @param mrb The mruby state reference.
 * @param cla The class pointer where the method will be defined.
 * @param name The name of the method being defined.
 * @param func The function pointer to the method definition.
 * @param aspec The method parameters declaration.
 */

MRB_API void mrb_define_method(mrb_state *mrb, struct RClass *cla, const char *name, mrb_func_t func, mrb_aspec aspec);
MRB_API void mrb_define_method_id(mrb_state *mrb, struct RClass *c, mrb_sym mid, mrb_func_t func, mrb_aspec aspec);
MRB_API void mrb_define_private_method(mrb_state *mrb, struct RClass *cla, const char *name, mrb_func_t func, mrb_aspec aspec);
MRB_API void mrb_define_private_method_id(mrb_state *mrb, struct RClass *c, mrb_sym mid, mrb_func_t func, mrb_aspec aspec);

/**
 * Defines a class method.
 *
 * Example:
 *
 *     # Ruby style
 *     class Foo
 *       def Foo.bar
 *       end
 *     end
 *     // C style
 *     mrb_value bar_method(mrb_state* mrb, mrb_value self){
 *       return mrb_nil_value();
 *     }
 *     void mrb_example_gem_init(mrb_state* mrb){
 *       struct RClass *foo;
 *       foo = mrb_define_class(mrb, "Foo", mrb->object_class);
 *       mrb_define_class_method(mrb, foo, "bar", bar_method, MRB_ARGS_NONE());
 *     }
 * @param mrb The mruby state reference.
 * @param cla The class where the class method will be defined.
 * @param name The name of the class method being defined.
 * @param fun The function pointer to the class method definition.
 * @param aspec The method parameters declaration.
 */
MRB_API void mrb_define_class_method(mrb_state *mrb, struct RClass *cla, const char *name, mrb_func_t fun, mrb_aspec aspec);
MRB_API void mrb_define_class_method_id(mrb_state *mrb, struct RClass *cla, mrb_sym name, mrb_func_t fun, mrb_aspec aspec);

/**
 * Defines a singleton method
 *
 * @see mrb_define_class_method
 */
MRB_API void mrb_define_singleton_method(mrb_state *mrb, struct RObject *cla, const char *name, mrb_func_t fun, mrb_aspec aspec);
MRB_API void mrb_define_singleton_method_id(mrb_state *mrb, struct RObject *cla, mrb_sym name, mrb_func_t fun, mrb_aspec aspec);

/**
 *  Defines a module function.
 *
 * Example:
 *
 *        # Ruby style
 *        module Foo
 *          def Foo.bar
 *          end
 *        end
 *        // C style
 *        mrb_value bar_method(mrb_state* mrb, mrb_value self){
 *          return mrb_nil_value();
 *        }
 *        void mrb_example_gem_init(mrb_state* mrb){
 *          struct RClass *foo;
 *          foo = mrb_define_module(mrb, "Foo");
 *          mrb_define_module_function(mrb, foo, "bar", bar_method, MRB_ARGS_NONE());
 *        }
 *  @param mrb The mruby state reference.
 *  @param cla The module where the module function will be defined.
 *  @param name The name of the module function being defined.
 *  @param fun The function pointer to the module function definition.
 *  @param aspec The method parameters declaration.
 */
MRB_API void mrb_define_module_function(mrb_state *mrb, struct RClass *cla, const char *name, mrb_func_t fun, mrb_aspec aspec);
MRB_API void mrb_define_module_function_id(mrb_state *mrb, struct RClass *cla, mrb_sym name, mrb_func_t fun, mrb_aspec aspec);

/**
 *  Defines a constant.
 *
 * Example:
 *
 *          # Ruby style
 *          class ExampleClass
 *            AGE = 22
 *          end
 *          // C style
 *          #include <stdio.h>
 *          #include <mruby.h>
 *
 *          void
 *          mrb_example_gem_init(mrb_state* mrb){
 *            mrb_define_const(mrb, mrb->kernel_module, "AGE", mrb_fixnum_value(22));
 *          }
 *
 *          mrb_value
 *          mrb_example_gem_final(mrb_state* mrb){
 *          }
 *  @param mrb The mruby state reference.
 *  @param cla A class or module the constant is defined in.
 *  @param name The name of the constant being defined.
 *  @param val The value for the constant.
 */
MRB_API void mrb_define_const(mrb_state* mrb, struct RClass* cla, const char *name, mrb_value val);
MRB_API void mrb_define_const_id(mrb_state* mrb, struct RClass* cla, mrb_sym name, mrb_value val);

/**
 * Undefines a method.
 *
 * Example:
 *
 *     # Ruby style
 *
 *     class ExampleClassA
 *       def example_method
 *         "example"
 *       end
 *     end
 *     ExampleClassA.new.example_method # => example
 *
 *     class ExampleClassB < ExampleClassA
 *       undef_method :example_method
 *     end
 *
 *     ExampleClassB.new.example_method # => undefined method 'example_method' for ExampleClassB (NoMethodError)
 *
 *     // C style
 *     #include <stdio.h>
 *     #include <mruby.h>
 *
 *     mrb_value
 *     mrb_example_method(mrb_state *mrb){
 *       return mrb_str_new_lit(mrb, "example");
 *     }
 *
 *     void
 *     mrb_example_gem_init(mrb_state* mrb){
 *       struct RClass *example_class_a;
 *       struct RClass *example_class_b;
 *       struct RClass *example_class_c;
 *
 *       example_class_a = mrb_define_class(mrb, "ExampleClassA", mrb->object_class);
 *       mrb_define_method(mrb, example_class_a, "example_method", mrb_example_method, MRB_ARGS_NONE());
 *       example_class_b = mrb_define_class(mrb, "ExampleClassB", example_class_a);
 *       example_class_c = mrb_define_class(mrb, "ExampleClassC", example_class_b);
 *       mrb_undef_method(mrb, example_class_c, "example_method");
 *     }
 *
 *     mrb_example_gem_final(mrb_state* mrb){
 *     }
 * @param mrb The mruby state reference.
 * @param cla The class the method will be undefined from.
 * @param name The name of the method to be undefined.
 */
MRB_API void mrb_undef_method(mrb_state *mrb, struct RClass *cla, const char *name);
MRB_API void mrb_undef_method_id(mrb_state*, struct RClass*, mrb_sym);

/**
 * Undefine a class method.
 * Example:
 *
 *      # Ruby style
 *      class ExampleClass
 *        def self.example_method
 *          "example"
 *        end
 *      end
 *
 *     ExampleClass.example_method
 *
 *     // C style
 *     #include <stdio.h>
 *     #include <mruby.h>
 *
 *     mrb_value
 *     mrb_example_method(mrb_state *mrb){
 *       return mrb_str_new_lit(mrb, "example");
 *     }
 *
 *     void
 *     mrb_example_gem_init(mrb_state* mrb){
 *       struct RClass *example_class;
 *       example_class = mrb_define_class(mrb, "ExampleClass", mrb->object_class);
 *       mrb_define_class_method(mrb, example_class, "example_method", mrb_example_method, MRB_ARGS_NONE());
 *       mrb_undef_class_method(mrb, example_class, "example_method");
 *      }
 *
 *      void
 *      mrb_example_gem_final(mrb_state* mrb){
 *      }
 * @param mrb The mruby state reference.
 * @param cls A class the class method will be undefined from.
 * @param name The name of the class method to be undefined.
 */
MRB_API void mrb_undef_class_method(mrb_state *mrb, struct RClass *cls, const char *name);
MRB_API void mrb_undef_class_method_id(mrb_state *mrb, struct RClass *cls, mrb_sym name);

/**
 * Initialize a new object instance of c class.
 *
 * Example:
 *
 *     # Ruby style
 *     class ExampleClass
 *     end
 *
 *     p ExampleClass # => #<ExampleClass:0x9958588>
 *     // C style
 *     #include <stdio.h>
 *     #include <mruby.h>
 *
 *     void
 *     mrb_example_gem_init(mrb_state* mrb) {
 *       struct RClass *example_class;
 *       mrb_value obj;
 *       example_class = mrb_define_class(mrb, "ExampleClass", mrb->object_class); # => class ExampleClass; end
 *       obj = mrb_obj_new(mrb, example_class, 0, NULL); # => ExampleClass.new
 *       mrb_p(mrb, obj); // => Kernel#p
 *      }
 * @param mrb The current mruby state.
 * @param c Reference to the class of the new object.
 * @param argc Number of arguments in argv
 * @param argv Array of mrb_value to initialize the object
 * @return [mrb_value] The newly initialized object
 */
MRB_API mrb_value mrb_obj_new(mrb_state *mrb, struct RClass *c, mrb_int argc, const mrb_value *argv);

/** @see mrb_obj_new */
MRB_INLINE mrb_value mrb_class_new_instance(mrb_state *mrb, mrb_int argc, const mrb_value *argv, struct RClass *c)
{
  return mrb_obj_new(mrb,c,argc,argv);
}

/**
 * Creates a new instance of Class, Class.
 *
 * Example:
 *
 *      void
 *      mrb_example_gem_init(mrb_state* mrb) {
 *        struct RClass *example_class;
 *
 *        mrb_value obj;
 *        example_class = mrb_class_new(mrb, mrb->object_class);
 *        obj = mrb_obj_new(mrb, example_class, 0, NULL); // => #<#<Class:0x9a945b8>:0x9a94588>
 *        mrb_p(mrb, obj); // => Kernel#p
 *       }
 *
 * @param mrb The current mruby state.
 * @param super The super class or parent.
 * @return [struct RClass *] Reference to the new class.
 */
MRB_API struct RClass * mrb_class_new(mrb_state *mrb, struct RClass *super);

/**
 * Creates a new module, Module.
 *
 * Example:
 *      void
 *      mrb_example_gem_init(mrb_state* mrb) {
 *        struct RClass *example_module;
 *
 *        example_module = mrb_module_new(mrb);
 *      }
 *
 * @param mrb The current mruby state.
 * @return [struct RClass *] Reference to the new module.
 */
MRB_API struct RClass * mrb_module_new(mrb_state *mrb);

/**
 * Returns an mrb_bool. True if class was defined, and false if the class was not defined.
 *
 * Example:
 *     void
 *     mrb_example_gem_init(mrb_state* mrb) {
 *       struct RClass *example_class;
 *       mrb_bool cd;
 *
 *       example_class = mrb_define_class(mrb, "ExampleClass", mrb->object_class);
 *       cd = mrb_class_defined(mrb, "ExampleClass");
 *
 *       // If mrb_class_defined returns TRUE then puts "True"
 *       // If mrb_class_defined returns FALSE then puts "False"
 *       if (cd) {
 *         puts("True");
 *       }
 *       else {
 *         puts("False");
 *       }
 *      }
 *
 * @param mrb The current mruby state.
 * @param name A string representing the name of the class.
 * @return [mrb_bool] A boolean value.
 */
MRB_API mrb_bool mrb_class_defined(mrb_state *mrb, const char *name);
MRB_API mrb_bool mrb_class_defined_id(mrb_state *mrb, mrb_sym name);

/**
 * Gets a class.
 * @param mrb The current mruby state.
 * @param name The name of the class.
 * @return [struct RClass *] A reference to the class.
*/
MRB_API struct RClass* mrb_class_get(mrb_state *mrb, const char *name);
MRB_API struct RClass* mrb_class_get_id(mrb_state *mrb, mrb_sym name);

/**
 * Gets a exception class.
 * @param mrb The current mruby state.
 * @param name The name of the class.
 * @return [struct RClass *] A reference to the class.
*/
MRB_API struct RClass* mrb_exc_get_id(mrb_state *mrb, mrb_sym name);
#define mrb_exc_get(mrb, name) mrb_exc_get_id(mrb, mrb_intern_cstr(mrb, name))

/**
 * Returns an mrb_bool. True if inner class was defined, and false if the inner class was not defined.
 *
 * Example:
 *     void
 *     mrb_example_gem_init(mrb_state* mrb) {
 *       struct RClass *example_outer, *example_inner;
 *       mrb_bool cd;
 *
 *       example_outer = mrb_define_module(mrb, "ExampleOuter");
 *
 *       example_inner = mrb_define_class_under(mrb, example_outer, "ExampleInner", mrb->object_class);
 *       cd = mrb_class_defined_under(mrb, example_outer, "ExampleInner");
 *
 *       // If mrb_class_defined_under returns TRUE then puts "True"
 *       // If mrb_class_defined_under returns FALSE then puts "False"
 *       if (cd) {
 *         puts("True");
 *       }
 *       else {
 *         puts("False");
 *       }
 *      }
 *
 * @param mrb The current mruby state.
 * @param outer The name of the outer class.
 * @param name A string representing the name of the inner class.
 * @return [mrb_bool] A boolean value.
 */
MRB_API mrb_bool mrb_class_defined_under(mrb_state *mrb, struct RClass *outer, const char *name);
MRB_API mrb_bool mrb_class_defined_under_id(mrb_state *mrb, struct RClass *outer, mrb_sym name);

/**
 * Gets a child class.
 * @param mrb The current mruby state.
 * @param outer The name of the parent class.
 * @param name The name of the class.
 * @return [struct RClass *] A reference to the class.
*/
MRB_API struct RClass * mrb_class_get_under(mrb_state *mrb, struct RClass *outer, const char *name);
MRB_API struct RClass * mrb_class_get_under_id(mrb_state *mrb, struct RClass *outer, mrb_sym name);

/**
 * Gets a module.
 * @param mrb The current mruby state.
 * @param name The name of the module.
 * @return [struct RClass *] A reference to the module.
*/
MRB_API struct RClass * mrb_module_get(mrb_state *mrb, const char *name);
MRB_API struct RClass * mrb_module_get_id(mrb_state *mrb, mrb_sym name);

/**
 * Gets a module defined under another module.
 * @param mrb The current mruby state.
 * @param outer The name of the outer module.
 * @param name The name of the module.
 * @return [struct RClass *] A reference to the module.
*/
MRB_API struct RClass * mrb_module_get_under(mrb_state *mrb, struct RClass *outer, const char *name);
MRB_API struct RClass * mrb_module_get_under_id(mrb_state *mrb, struct RClass *outer, mrb_sym name);

/* a function to raise NotImplementedError with current method name */
MRB_API mrb_noreturn void mrb_notimplement(mrb_state*);
/* a function to be replacement of unimplemented method */
MRB_API mrb_value mrb_notimplement_m(mrb_state*, mrb_value);
/* just return it self */
MRB_API mrb_value mrb_obj_itself(mrb_state*, mrb_value);

/**
 * Duplicate an object.
 *
 * Equivalent to:
 *   Object#dup
 * @param mrb The current mruby state.
 * @param obj Object to be duplicate.
 * @return [mrb_value] The newly duplicated object.
 */
MRB_API mrb_value mrb_obj_dup(mrb_state *mrb, mrb_value obj);

/**
 * Returns true if obj responds to the given method. If the method was defined for that
 * class, and this build implements it, it returns true; it returns false otherwise.
 *
 * Visibility is not weighed: a private or protected method answers true here,
 * where `Kernel#respond_to?` asked without `include_private` answers false. A
 * method that stands for a feature this build does not have answers false, as
 * it does there.
 *
 *      Example:
 *      # Ruby style
 *      class ExampleClass
 *        def example_method
 *        end
 *      end
 *
 *      ExampleClass.new.respond_to?(:example_method) # => true
 *
 *      // C style
 *      void
 *      mrb_example_gem_init(mrb_state* mrb) {
 *        struct RClass *example_class;
 *        mrb_sym mid;
 *        mrb_bool obj_resp;
 *
 *        example_class = mrb_define_class(mrb, "ExampleClass", mrb->object_class);
 *        mrb_define_method(mrb, example_class, "example_method", exampleMethod, MRB_ARGS_NONE());
 *        mid = mrb_intern_str(mrb, mrb_str_new_lit(mrb, "example_method" ));
 *        obj_resp = mrb_obj_respond_to(mrb, example_class, mid); // => TRUE (true in Ruby world)
 *
 *        // If mrb_obj_respond_to returns TRUE then puts "True"
 *        // If mrb_obj_respond_to returns FALSE then puts "False"
 *        if (obj_resp) {
 *          puts("True");
 *        }
 *        else {
 *          puts("False");
 *        }
 *      }
 *
 * @param mrb The current mruby state.
 * @param c A reference to a class.
 * @param mid A symbol referencing a method id.
 * @return [mrb_bool] A boolean value.
 */
MRB_API mrb_bool mrb_obj_respond_to(mrb_state *mrb, struct RClass* c, mrb_sym mid);

/**
 * Defines a new class under a given module
 *
 * @param mrb The current mruby state.
 * @param outer Reference to the module under which the new class will be defined
 * @param name The name of the defined class
 * @param super The new class parent
 * @return [struct RClass *] Reference to the newly defined class
 * @see mrb_define_class
 */
MRB_API struct RClass* mrb_define_class_under(mrb_state *mrb, struct RClass *outer, const char *name, struct RClass *super);
MRB_API struct RClass* mrb_define_class_under_id(mrb_state *mrb, struct RClass *outer, mrb_sym name, struct RClass *super);

MRB_API struct RClass* mrb_define_module_under(mrb_state *mrb, struct RClass *outer, const char *name);
MRB_API struct RClass* mrb_define_module_under_id(mrb_state *mrb, struct RClass *outer, mrb_sym name);

/**
 * Function requires n arguments.
 *
 * @param n
 *      The number of required arguments.
 */
#define MRB_ARGS_REQ(n)     ((mrb_aspec)((n)&0x1f) << 18)

/**
 * Function takes n optional arguments
 *
 * @param n
 *      The number of optional arguments.
 */
#define MRB_ARGS_OPT(n)     ((mrb_aspec)((n)&0x1f) << 13)

/**
 * Function takes n1 mandatory arguments and n2 optional arguments
 *
 * @param n1
 *      The number of required arguments.
 * @param n2
 *      The number of optional arguments.
 */
#define MRB_ARGS_ARG(n1,n2)   (MRB_ARGS_REQ(n1)|MRB_ARGS_OPT(n2))

/** rest argument */
#define MRB_ARGS_REST()     ((mrb_aspec)(1 << 12))

/** required arguments after rest */
#define MRB_ARGS_POST(n)    ((mrb_aspec)((n)&0x1f) << 7)

/** keyword arguments (n of keys, kdict) */
#define MRB_ARGS_KEY(n1,n2) ((mrb_aspec)((((n1)&0x1f) << 2) | ((n2)?(1<<1):0)))

/**
 * Function takes a block argument
 */
#define MRB_ARGS_BLOCK()    ((mrb_aspec)1)

/**
 * Function does not accept a block (&nil)
 */
#define MRB_ARGS_NOBLOCK()  ((mrb_aspec)(1 << 23))

/**
 * Function accepts any number of arguments
 */
#define MRB_ARGS_ANY()      MRB_ARGS_REST()

/**
 * Function accepts no arguments
 */
#define MRB_ARGS_NONE()     ((mrb_aspec)0)

/**
 * Format specifiers for {mrb_get_args} function
 *
 * Must be a C string composed of the following format specifiers:
 *
 * | char | Ruby type      | C types           | Notes                                              |
 * |:----:|----------------|-------------------|----------------------------------------------------|
 * | `o`  | {Object}       | {mrb_value}       | Could be used to retrieve any type of argument     |
 * | `C`  | {Class}/{Module} | {mrb_value}     | when `!` follows, the value may be `nil`           |
 * | `S`  | {String}       | {mrb_value}       | when `!` follows, the value may be `nil`           |
 * | `A`  | {Array}        | {mrb_value}       | when `!` follows, the value may be `nil`           |
 * | `H`  | {Hash}         | {mrb_value}       | when `!` follows, the value may be `nil`           |
 * | `s`  | {String}       | const char *, {mrb_int} | Receive two arguments; `s!` gives (`NULL`,`0`) for `nil` |
 * | `z`  | {String}       | const char *      | `NULL` terminated string; `z!` gives `NULL` for `nil` |
 * | `a`  | {Array}        | const {mrb_value} *, {mrb_int} | Receive two arguments; `a!` gives (`NULL`,`0`) for `nil` |
 * | `c`  | {Class}/{Module} | strcut RClass * | `c!` gives `NULL` for `nil`                        |
 * | `f`  | {Integer}/{Float} | {mrb_float}    |                                                    |
 * | `i`  | {Integer}/{Float} | {mrb_int}      |                                                    |
 * | `b`  | boolean        | {mrb_bool}        |                                                    |
 * | `n`  | {String}/{Symbol} | {mrb_sym}         |                                                    |
 * | `d`  | data           | void *, {mrb_data_type} const | 2nd argument will be used to check data type so it won't be modified; when `!` follows, the value may be `nil` |
 * | `I`  | inline struct  | void *, struct RClass | `I!` gives `NULL` for `nil`                    |
 * | `&`  | block          | {mrb_value}       | &! raises exception if no block given.             |
 * | `*`  | rest arguments | const {mrb_value} *, {mrb_int} | Receive the rest of arguments as an array; `*!` avoid copy of the stack.  |
 * | `\|` | optional     |                   | After this spec following specs would be optional. |
 * | `?`  | optional given | {mrb_bool}        | `TRUE` if preceding argument is given. Used to check optional argument is given. |
 * | `:`  | keyword args   | {mrb_kwargs} const | Get keyword arguments. @see mrb_kwargs |
 *
 * @see mrb_get_args
 *
 * Immediately after format specifiers it can add format modifiers:
 *
 * | char | Notes                                                                                   |
 * |:----:|-----------------------------------------------------------------------------------------|
 * | `!`  | Switch to the alternate mode; The behaviour changes depending on the format specifier   |
 * | `+`  | Request a not frozen object; However, except nil value                                  |
 */
typedef const char *mrb_args_format;

/**
 * Get keyword arguments by `mrb_get_args()` with `:` specifier.
 *
 * `mrb_kwargs::num` indicates that the total number of keyword values.
 *
 * `mrb_kwargs::required` indicates that the specified number of keywords starting from the beginning of the `mrb_sym` array are required.
 *
 * `mrb_kwargs::table` accepts a `mrb_sym` array of C.
 *
 * `mrb_kwargs::values` is an object array of C, and the keyword argument corresponding to the `mrb_sym` array is assigned.
 * Note that `undef` is assigned if there is no keyword argument corresponding over `mrb_kwargs::required` to `mrb_kwargs::num`.
 *
 * `mrb_kwargs::rest` is the remaining keyword argument that can be accepted as `**rest` in Ruby.
 * If `NULL` is specified, `ArgumentError` is raised when there is an undefined keyword.
 *
 * Examples:
 *
 *      // def method(a: 1, b: 2)
 *
 *      mrb_int kw_num = 2;
 *      mrb_int kw_required = 0;
 *      mrb_sym kw_names[] = { mrb_intern_lit(mrb, "a"), mrb_intern_lit(mrb, "b") };
 *      mrb_value kw_values[kw_num];
 *      mrb_kwargs kwargs = { kw_num, kw_required, kw_names, kw_values, NULL };
 *
 *      mrb_get_args(mrb, ":", &kwargs);
 *      if (mrb_undef_p(kw_values[0])) { kw_values[0] = mrb_fixnum_value(1); }
 *      if (mrb_undef_p(kw_values[1])) { kw_values[1] = mrb_fixnum_value(2); }
 *
 *
 *      // def method(str, x:, y: 2, z: "default string", **opts)
 *
 *      mrb_value str, kw_rest;
 *      uint32_t kw_num = 3;
 *      uint32_t kw_required = 1;
 *      // `MRB_SYM()` is available via `mruby.h` (which includes `mruby/presym.h`).
 *      // If the usage of `MRB_SYM()` is not desired, replace it with `mrb_intern_lit()`.
 *      mrb_sym kw_names[] = { MRB_SYM(x), MRB_SYM(y), MRB_SYM(z) };
 *      mrb_value kw_values[kw_num];
 *      mrb_kwargs kwargs = { kw_num, kw_required, kw_names, kw_values, &kw_rest };
 *
 *      mrb_get_args(mrb, "S:", &str, &kwargs);
 *      // or: mrb_get_args(mrb, ":S", &kwargs, &str);
 *      if (mrb_undef_p(kw_values[1])) { kw_values[1] = mrb_fixnum_value(2); }
 *      if (mrb_undef_p(kw_values[2])) { kw_values[2] = mrb_str_new_cstr(mrb, "default string"); }
 */
typedef struct mrb_kwargs mrb_kwargs;

struct mrb_kwargs
{
  mrb_int num;                  /* number of keyword arguments */
  mrb_int required;             /* number of required keyword arguments */
  const mrb_sym *table;         /* C array of symbols for keyword names */
  mrb_value *values;            /* keyword argument values */
  mrb_value *rest;              /* keyword rest (dict) */
};

/**
 * Retrieve arguments from mrb_state.
 *
 * @param mrb The current mruby state.
 * @param format is a list of format specifiers
 * @param ... The passing variadic arguments must be a pointer of retrieving type.
 * @return the number of arguments retrieved.
 * @see mrb_args_format
 * @see mrb_kwargs
 */
MRB_API mrb_int mrb_get_args(mrb_state *mrb, mrb_args_format format, ...);

/**
 * Array version of mrb_get_args()
 *
 * @param ptr Array of void*, in the same order as the varargs version.
 */
MRB_API mrb_int mrb_get_args_a(mrb_state *mrb, mrb_args_format format, void** ptr);

MRB_INLINE mrb_sym
mrb_get_mid(mrb_state *mrb) /* get method symbol */
{
  return mrb->c->ci->mid;
}

/**
 * Retrieve number of arguments from mrb_state.
 *
 * Correctly handles *splat arguments.
 */
MRB_API mrb_int mrb_get_argc(mrb_state *mrb);

/**
 * The number of positional arguments the frame `ci` was called with.
 *
 * `OP_ENTER` rewrites the count the frame was called with to the shape of
 * its parameters, so that a block `|a, b|` yielded `x` and one yielded
 * `x, nil` look the same afterwards; this answers the count before that,
 * with packed arguments counted one by one and keyword arguments a block
 * takes as a Hash counted as one.  It saturates at 254.  A C function finds
 * the frame that called it at `mrb->c->ci - 1`.
 */
MRB_API mrb_int mrb_ci_given_argc(mrb_state *mrb, const mrb_callinfo *ci);

/**
 * Retrieve an array of arguments from mrb_state.
 *
 * Correctly handles *splat arguments.
 */
MRB_API const mrb_value *mrb_get_argv(mrb_state *mrb);

/**
 * Retrieve the first and only argument from mrb_state.
 * Raises ArgumentError unless the number of arguments is exactly one.
 *
 * Correctly handles *splat arguments.
 */
MRB_API mrb_value mrb_get_arg1(mrb_state *mrb);

/**
 * Check if a block argument is given from mrb_state.
 */
MRB_API mrb_bool mrb_block_given_p(mrb_state *mrb);

/* `strlen` for character string literals (use with caution or `strlen` instead)
    Adjacent string literals are concatenated in C/C++ in translation phase 6.
    If `lit` is not one, the compiler will report a syntax error:
     MSVC: "error C2143: syntax error : missing ')' before 'string'"
     GCC:  "error: expected ')' before string constant"
*/
#define mrb_strlen_lit(lit) (sizeof(lit "") - 1)

/**
 * Call existing Ruby functions.
 *
 * Example:
 *
 *      #include <stdio.h>
 *      #include <mruby.h>
 *      #include <mruby/compile.h>
 *
 *      int
 *      main()
 *      {
 *        mrb_int i = 99;
 *        mrb_state *mrb = mrb_open();
 *
 *        if (!mrb) { }
 *        FILE *fp = fopen("test.rb","r");
 *        mrb_value obj = mrb_load_file(mrb,fp);
 *        mrb_funcall(mrb, obj, "method_name", 1, mrb_fixnum_value(i));
 *        mrb_funcall_id(mrb, obj, MRB_SYM(method_name), 1, mrb_fixnum_value(i));
 *        fclose(fp);
 *        mrb_close(mrb);
 *      }
 *
 * @param mrb The current mruby state.
 * @param val A reference to an mruby value.
 * @param name The name of the method.
 * @param argc The number of arguments the method has.
 * @param ... Variadic values(not type safe!).
 * @return [mrb_value] mruby function value.
 */
MRB_API mrb_value mrb_funcall(mrb_state *mrb, mrb_value val, const char *name, mrb_int argc, ...);
MRB_API mrb_value mrb_funcall_id(mrb_state *mrb, mrb_value val, mrb_sym mid, mrb_int argc, ...);
/**
 * Call existing Ruby functions. This is basically the type safe version of mrb_funcall.
 *
 *      #include <stdio.h>
 *      #include <mruby.h>
 *      #include <mruby/compile.h>
 *      int
 *      main()
 *      {
 *        mrb_state *mrb = mrb_open();
 *        mrb_value obj = mrb_fixnum_value(1);
 *
 *        if (!mrb) { }
 *
 *        FILE *fp = fopen("test.rb","r");
 *        mrb_value obj = mrb_load_file(mrb,fp);
 *        mrb_funcall_argv(mrb, obj, MRB_SYM(method_name), 1, &obj); // Calling Ruby function from test.rb.
 *        fclose(fp);
 *        mrb_close(mrb);
 *       }
 * @param mrb The current mruby state.
 * @param val A reference to an mruby value.
 * @param name_sym The symbol representing the method.
 * @param argc The number of arguments the method has.
 * @param obj Pointer to the object.
 * @return [mrb_value] mrb_value mruby function value.
 * @see mrb_funcall
 */
MRB_API mrb_value mrb_funcall_argv(mrb_state *mrb, mrb_value val, mrb_sym name, mrb_int argc, const mrb_value *argv);
/*
 * Convenience wrappers for `mrb_funcall_argv` with a fixed argument count.
 * Avoids the 16-slot fixed argv buffer used by the variadic `mrb_funcall_id`.
 */
MRB_INLINE mrb_value
mrb_funcall_argv1(mrb_state *mrb, mrb_value val, mrb_sym name, mrb_value a1)
{
  return mrb_funcall_argv(mrb, val, name, 1, &a1);
}
MRB_INLINE mrb_value
mrb_funcall_argv2(mrb_state *mrb, mrb_value val, mrb_sym name, mrb_value a1, mrb_value a2)
{
  const mrb_value argv[] = { a1, a2 };
  return mrb_funcall_argv(mrb, val, name, 2, argv);
}
/**
 * Call existing Ruby functions with a block.
 */
MRB_API mrb_value mrb_funcall_with_block(mrb_state *mrb, mrb_value val, mrb_sym name, mrb_int argc, const mrb_value *argv, mrb_value block);
/**
 * Create a symbol from C string. But usually it's better to
 * use MRB_SYM, MRB_OPSYM, MRB_CVSYM, MRB_IVSYM, MRB_GVSYM,
 * MRB_SYM_B, MRB_SYM_Q, MRB_SYM_E macros.
 *
 * Example:
 *
 *     # Ruby style:
 *     :pizza # => :pizza
 *
 *     // C style:
 *     mrb_sym sym1 = mrb_intern_lit(mrb, "pizza"); //  => :pizza
 *     mrb_sym sym2 = MRB_SYM(pizza);               //  => :pizza
 *     mrb_sym sym3 = MRB_SYM_Q(pizza);             //  => :pizza?
 *
 * @param mrb The current mruby state.
 * @param str The string to be symbolized
 * @return [mrb_sym] mrb_sym A symbol.
 */
MRB_API mrb_sym mrb_intern_cstr(mrb_state *mrb, const char* str);
MRB_API mrb_sym mrb_intern(mrb_state*,const char*,size_t);
MRB_API mrb_sym mrb_intern_static(mrb_state*,const char*,size_t);
#define mrb_intern_lit(mrb, lit) mrb_intern_static(mrb, (lit ""), mrb_strlen_lit(lit))
MRB_API mrb_sym mrb_intern_str(mrb_state*,mrb_value);
/* mrb_intern_check series functions returns 0 if the symbol is not defined */
MRB_API mrb_sym mrb_intern_check_cstr(mrb_state*,const char*);
MRB_API mrb_sym mrb_intern_check(mrb_state*,const char*,size_t);
MRB_API mrb_sym mrb_intern_check_str(mrb_state*,mrb_value);
/* mrb_check_intern series functions returns nil if the symbol is not defined */
/* otherwise returns mrb_value */
MRB_API mrb_value mrb_check_intern_cstr(mrb_state*,const char*);
MRB_API mrb_value mrb_check_intern(mrb_state*,const char*,size_t);
MRB_API mrb_value mrb_check_intern_str(mrb_state*,mrb_value);
MRB_API const char *mrb_sym_name(mrb_state*,mrb_sym);
MRB_API const char *mrb_sym_name_len(mrb_state*,mrb_sym,mrb_int*);
MRB_API const char *mrb_sym_dump(mrb_state*,mrb_sym);
MRB_API mrb_value mrb_sym_str(mrb_state*,mrb_sym);
#define mrb_sym2name(mrb,sym) mrb_sym_name(mrb,sym)
#define mrb_sym2name_len(mrb,sym,len) mrb_sym_name_len(mrb,sym,len)
#define mrb_sym2str(mrb,sym) mrb_sym_str(mrb,sym)

MRB_API void *mrb_malloc(mrb_state*, size_t);         /* raise RuntimeError if no mem */
MRB_API void *mrb_calloc(mrb_state*, size_t, size_t); /* ditto */
MRB_API void *mrb_realloc(mrb_state*, void*, size_t); /* ditto */
MRB_API void *mrb_realloc_simple(mrb_state*, void*, size_t); /* return NULL if no memory available */
MRB_API void *mrb_malloc_simple(mrb_state*, size_t);  /* return NULL if no memory available */
MRB_API struct RBasic *mrb_obj_alloc(mrb_state*, enum mrb_vtype, struct RClass*);
MRB_API void mrb_free(mrb_state*, void*);

/**
 * Allocates a Ruby object that matches the constant literal defined in
 * `enum mrb_vtype` and returns a pointer to the corresponding C type.
 *
 * @param mrb   The current mruby state
 * @param tt    The constant literal of `enum mrb_vtype`
 * @param klass A Class object
 * @return      Reference to the newly created object
 */
#define MRB_OBJ_ALLOC(mrb, tt, klass) ((MRB_VTYPE_TYPEOF(tt)*)mrb_obj_alloc(mrb, tt, klass))

MRB_API mrb_value mrb_str_new(mrb_state *mrb, const char *p, mrb_int len);

/**
 * Turns a C string into a Ruby string value.
 */
MRB_API mrb_value mrb_str_new_cstr(mrb_state*, const char*);
MRB_API mrb_value mrb_str_new_static(mrb_state *mrb, const char *p, mrb_int len);
#define mrb_str_new_lit(mrb, lit) mrb_str_new_static(mrb, (lit), mrb_strlen_lit(lit))

MRB_API mrb_value mrb_obj_freeze(mrb_state*, mrb_value);
#define mrb_str_new_frozen(mrb,p,len) mrb_obj_freeze(mrb,mrb_str_new(mrb,p,len))
#define mrb_str_new_cstr_frozen(mrb,p) mrb_obj_freeze(mrb,mrb_str_new_cstr(mrb,p))
#define mrb_str_new_static_frozen(mrb,p,len) mrb_obj_freeze(mrb,mrb_str_new_static(mrb,p,len))
#define mrb_str_new_lit_frozen(mrb,lit) mrb_obj_freeze(mrb,mrb_str_new_lit(mrb,lit))

#ifdef _WIN32
/* Convert between a multibyte string and a wide-character one, allocating the
   answer with malloc() and always terminating it. `len` is a length or -1 for
   a NUL-terminated input; `flags` is the dwFlags of the Win32 call, where 0
   replaces a byte the code page cannot read and MB_ERR_INVALID_CHARS /
   WC_ERR_INVALID_CHARS refuse it instead. The return is the converted length
   without the terminator, or -1 on failure. If out is non-NULL, *out is set to
   NULL, and is left NULL unless the conversion succeeds. */
MRB_API int mrb_mbs_to_wcs(const char *mbsp, int len, wchar_t **out, uint32_t from_cp, uint32_t flags);
MRB_API int mrb_wcs_to_mbs(const wchar_t *wcsp, int len, char **out, uint32_t to_cp, uint32_t flags);
MRB_API char* mrb_utf8_from_locale(const char *p, int len);
MRB_API char* mrb_locale_from_utf8(const char *p, int len);
#define mrb_locale_free(p) free(p)
#define mrb_utf8_free(p) free(p)
#else
#define mrb_utf8_from_locale(p, l) ((char*)(p))
#define mrb_locale_from_utf8(p, l) ((char*)(p))
#define mrb_locale_free(p)
#define mrb_utf8_free(p)
#endif

/**
 * Creates new mrb_state.
 *
 * @return
 *      Pointer to the newly created mrb_state.
 */
MRB_API mrb_state* mrb_open(void);

/**
 * Create new mrb_state with just the mruby core
 *
 * @param f
 *      Reference to the allocation function.
 *      Use mrb_basic_alloc_func for the default
 * @param ud
 *      User data will be passed to custom allocator f.
 *      If user data isn't required just pass NULL.
 * @return
 *      Pointer to the newly created mrb_state.
 */
MRB_API mrb_state* mrb_open_core(void);

/**
 * Closes and frees a mrb_state.
 *
 * @param mrb
 *      Pointer to the mrb_state to be closed.
 */
MRB_API void mrb_close(mrb_state *mrb);
#ifndef MRB_NO_METHOD_CACHE
MRB_API void mrb_method_cache_clear(mrb_state *mrb);
#else
#define mrb_method_cache_clear(mrb) ((void)0)
#endif
#ifndef MRB_NO_CONST_CACHE
MRB_API void mrb_const_cache_clear(mrb_state *mrb);
#else
#define mrb_const_cache_clear(mrb) ((void)0)
#endif

/**
 * Check if mrb_open() failed
 *
 * @param mrb
 *      Pointer returned from mrb_open() or mrb_open_core().
 * @return
 *      Non-zero if initialization failed, 0 if succeeded.
 * @note
 *      mrb_open() may return non-NULL even on failure (with mrb->exc set).
 *      Use this macro to check for failure:
 *      @code
 *      mrb_state *mrb = mrb_open();
 *      if (MRB_OPEN_FAILURE(mrb)) {
 *        if (mrb) {
 *          // Inspect mrb->exc for error details
 *          mrb_close(mrb);
 *        }
 *        return EXIT_FAILURE;
 *      }
 *      @endcode
 */
#define MRB_OPEN_FAILURE(mrb) (!(mrb) || (mrb)->exc)

/**
 * Check if mrb_open() succeeded
 *
 * @param mrb
 *      Pointer returned from mrb_open() or mrb_open_core().
 * @return
 *      Non-zero if initialization succeeded, 0 if failed.
 */
#define MRB_OPEN_SUCCESS(mrb) (!MRB_OPEN_FAILURE(mrb))

/**
 * The memory allocation function. You can redefine this function for your own allocator.
 *
 */
MRB_API void* mrb_basic_alloc_func(void*, size_t);

MRB_API mrb_value mrb_top_self(mrb_state *mrb);

/**
 * Enter the mruby VM and execute the proc.
 *
 * @param mrb
 *      The current mruby state.
 * @param proc
 *      An object containing `irep`.
 *      If supplied an object containing anything other than `irep`, it will probably crash.
 * @param self
 *      `self` on the execution context of `proc`.
 * @param stack_keep
 *      Specifies the number of values to hold from the stack top.
 *      Values on the stack outside this range will be initialized to `nil`.
 *
 * @note
 *      When called from a C function defined as a method, the current stack is destroyed.
 *      If you want to use arguments obtained by `mrb_get_args()` or other methods after `mrb_top_run()`,
 *      you must protect them by `mrb_gc_protect()` or other ways before this function.
 *      Or consider using `mrb_yield()` family functions.
 */
MRB_API mrb_value mrb_top_run(mrb_state *mrb, const struct RProc *proc, mrb_value self, mrb_int stack_keep);

MRB_API mrb_value mrb_vm_run(mrb_state *mrb, const struct RProc *proc, mrb_value self, mrb_int stack_keep);
MRB_API mrb_value mrb_vm_exec(mrb_state *mrb, const struct RProc *proc, const mrb_code *iseq);

/**
 * Ask a running mrb_vm_exec() to stop.
 *
 * Safe to call from a signal handler or from another thread: it writes one
 * flag and reads nothing.  The VM notices at its next send or jump, raises
 * RuntimeError in the code that was running, and clears the flag, so a caller
 * handles it as it would any other exception.  A VM that is not running when
 * this is called stops at the start of the next one.
 *
 * Nothing is interrupted between the flag being set and the VM reaching a
 * send or a jump, so a C function that does not return is not stopped by this.
 */
MRB_API void mrb_vm_interrupt(mrb_state *mrb);
/* compatibility macros */
#define mrb_toplevel_run_keep(m,p,k) mrb_top_run((m),(p),mrb_top_self(m),(k))
#define mrb_toplevel_run(m,p) mrb_toplevel_run_keep((m),(p),0)
#define mrb_context_run(m,p,s,k) mrb_vm_run((m),(p),(s),(k))

MRB_API void mrb_p(mrb_state*, mrb_value);
MRB_API mrb_int mrb_obj_id(mrb_value obj);
MRB_API mrb_sym mrb_obj_to_sym(mrb_state *mrb, mrb_value name);

MRB_API mrb_bool mrb_obj_eq(mrb_state *mrb, mrb_value a, mrb_value b);
MRB_API mrb_bool mrb_obj_equal(mrb_state *mrb, mrb_value a, mrb_value b);
MRB_API mrb_bool mrb_equal(mrb_state *mrb, mrb_value obj1, mrb_value obj2);
#ifndef MRB_NO_FLOAT
MRB_API mrb_value mrb_ensure_float_type(mrb_state *mrb, mrb_value val);
#define mrb_as_float(mrb, x) mrb_float(mrb_ensure_float_type(mrb, x))
/* obsolete: use mrb_ensure_float_type() instead */
#define mrb_to_float(mrb, val) mrb_ensure_float_type(mrb, val)
#endif
MRB_API mrb_value mrb_inspect(mrb_state *mrb, mrb_value obj);
MRB_API mrb_bool mrb_eql(mrb_state *mrb, mrb_value obj1, mrb_value obj2);
/* mrb_cmp(mrb, obj1, obj2): 1:0:-1; -2 for error */
MRB_API mrb_int mrb_cmp(mrb_state *mrb, mrb_value obj1, mrb_value obj2);

/* recursion detection */
MRB_API mrb_bool mrb_recursive_method_p(mrb_state *mrb, mrb_sym mid, mrb_value obj1, mrb_value obj2);
MRB_API mrb_bool mrb_recursive_func_p(mrb_state *mrb, mrb_sym mid, mrb_value obj1, mrb_value obj2);

#define MRB_RECURSIVE_P(mrb, mid, obj1, obj2) \
  mrb_recursive_method_p(mrb, mid, obj1, obj2)

#define MRB_RECURSIVE_UNARY_P(mrb, mid, obj) \
  mrb_recursive_method_p(mrb, mid, obj, mrb_nil_value())

#define MRB_RECURSIVE_BINARY_P(mrb, mid, obj1, obj2) \
  mrb_recursive_method_p(mrb, mid, obj1, obj2)

#define MRB_RECURSIVE_FUNC_P(mrb, mid, obj) \
  mrb_recursive_func_p(mrb, mid, obj, mrb_nil_value())

#define MRB_RECURSIVE_BINARY_FUNC_P(mrb, mid, obj1, obj2) \
  mrb_recursive_func_p(mrb, mid, obj1, obj2)

#define mrb_gc_arena_save(mrb) ((mrb)->gc.arena_idx)
#define mrb_gc_arena_restore(mrb, idx) ((mrb)->gc.arena_idx = (idx))

MRB_API void mrb_garbage_collect(mrb_state*);
MRB_API void mrb_full_gc(mrb_state*);
/* no-op while auto_step is disabled (task-scheduled GC); see src/gc.c */
MRB_API void mrb_incremental_gc(mrb_state*);
MRB_API void mrb_gc_mark(mrb_state*,struct RBasic*);
#define mrb_gc_mark_value(mrb,val) do {\
  if (!mrb_immediate_p(val)) mrb_gc_mark((mrb), mrb_basic_ptr(val)); \
} while (0)
MRB_API void mrb_field_write_barrier(mrb_state*, struct RBasic*, struct RBasic*);
#define mrb_field_write_barrier_value(mrb, obj, val) do{\
  if (!mrb_immediate_p(val)) mrb_field_write_barrier((mrb), (obj), mrb_basic_ptr(val)); \
} while (0)
MRB_API void mrb_write_barrier(mrb_state *, struct RBasic*);

MRB_API mrb_value mrb_type_convert(mrb_state *mrb, mrb_value val, enum mrb_vtype type, mrb_sym method);
#define mrb_convert_type(mrb, val, type, tname, method) mrb_type_convert(mrb, val, type, mrb_intern_lit(mrb, method))
MRB_API mrb_value mrb_type_convert_check(mrb_state *mrb, mrb_value val, enum mrb_vtype type, mrb_sym method);
#define mrb_check_convert_type(mrb, val, type, tname, method) mrb_type_convert_check(mrb, val, type, mrb_intern_lit(mrb, method))

MRB_API mrb_value mrb_any_to_s(mrb_state *mrb, mrb_value obj);
MRB_API const char * mrb_obj_classname(mrb_state *mrb, mrb_value obj);
MRB_API struct RClass* mrb_obj_class(mrb_state *mrb, mrb_value obj);
MRB_API mrb_value mrb_class_path(mrb_state *mrb, struct RClass *c);
MRB_API mrb_bool mrb_obj_is_kind_of(mrb_state *mrb, mrb_value obj, struct RClass *c);
MRB_API mrb_value mrb_obj_inspect(mrb_state *mrb, mrb_value self);
MRB_API mrb_value mrb_obj_clone(mrb_state *mrb, mrb_value self);

#ifndef ISPRINT
#define ISASCII(c) ((unsigned)(c) <= 0x7f)
#define ISPRINT(c) (((unsigned)(c) - 0x20) < 0x5f)
#define ISSPACE(c) ((c) == ' ' || (unsigned)(c) - '\t' < 5)
#define ISUPPER(c) (((unsigned)(c) - 'A') < 26)
#define ISLOWER(c) (((unsigned)(c) - 'a') < 26)
#define ISALPHA(c) ((((unsigned)(c) | 0x20) - 'a') < 26)
#define ISDIGIT(c) (((unsigned)(c) - '0') < 10)
#define ISXDIGIT(c) (ISDIGIT(c) || ((unsigned)(c) | 0x20) - 'a' < 6)
#define ISALNUM(c) (ISALPHA(c) || ISDIGIT(c))
#define ISBLANK(c) ((c) == ' ' || (c) == '\t')
#define ISCNTRL(c) ((unsigned)(c) < 0x20 || (c) == 0x7f)
#define TOUPPER(c) (ISLOWER(c) ? ((c) & 0x5f) : (c))
#define TOLOWER(c) (ISUPPER(c) ? ((c) | 0x20) : (c))
#endif

MRB_API mrb_value mrb_exc_new(mrb_state *mrb, struct RClass *c, const char *ptr, mrb_int len);
MRB_API mrb_noreturn void mrb_exc_raise(mrb_state *mrb, mrb_value exc);

MRB_API mrb_noreturn void mrb_raise(mrb_state *mrb, struct RClass *c, const char *msg);
MRB_API mrb_noreturn void mrb_raisef(mrb_state *mrb, struct RClass *c, const char *fmt, ...);
MRB_API mrb_noreturn void mrb_name_error(mrb_state *mrb, mrb_sym id, const char *fmt, ...);
MRB_API mrb_noreturn void mrb_frozen_error(mrb_state *mrb, void *frozen_obj);
MRB_API mrb_noreturn void mrb_argnum_error(mrb_state *mrb, mrb_int argc, int min, int max);
MRB_API void mrb_warn(mrb_state *mrb, const char *fmt, ...);
MRB_API mrb_noreturn void mrb_bug(mrb_state *mrb, const char *mesg);
MRB_API void mrb_print_backtrace(mrb_state *mrb);
MRB_API void mrb_print_error(mrb_state *mrb);
/* function for `raisef` formatting */
MRB_API mrb_value mrb_vformat(mrb_state *mrb, const char *format, va_list ap);

/* macros to get typical exception objects
   note:
   + those E_* macros requires mrb_state* variable named mrb.
   + exception objects obtained from those macros are local to mrb
*/
#define MRB_ERROR_SYM(sym) mrb_intern_lit(mrb, #sym)
#define E_EXCEPTION          mrb->eException_class
#define E_STANDARD_ERROR     mrb->eStandardError_class
#define E_RUNTIME_ERROR      mrb_exc_get_id(mrb, MRB_ERROR_SYM(RuntimeError))
#define E_TYPE_ERROR         mrb_exc_get_id(mrb, MRB_ERROR_SYM(TypeError))
#define E_ZERODIV_ERROR      mrb_exc_get_id(mrb, MRB_ERROR_SYM(ZeroDivisionError))
#define E_ARGUMENT_ERROR     mrb_exc_get_id(mrb, MRB_ERROR_SYM(ArgumentError))
#define E_INDEX_ERROR        mrb_exc_get_id(mrb, MRB_ERROR_SYM(IndexError))
#define E_RANGE_ERROR        mrb_exc_get_id(mrb, MRB_ERROR_SYM(RangeError))
#define E_NAME_ERROR         mrb_exc_get_id(mrb, MRB_ERROR_SYM(NameError))
#define E_NOMETHOD_ERROR     mrb_exc_get_id(mrb, MRB_ERROR_SYM(NoMethodError))
#define E_SCRIPT_ERROR       mrb_exc_get_id(mrb, MRB_ERROR_SYM(ScriptError))
#define E_SYNTAX_ERROR       mrb_exc_get_id(mrb, MRB_ERROR_SYM(SyntaxError))
#define E_LOCALJUMP_ERROR    mrb_exc_get_id(mrb, MRB_ERROR_SYM(LocalJumpError))
#define E_REGEXP_ERROR       mrb_exc_get_id(mrb, MRB_ERROR_SYM(RegexpError))
#define E_FROZEN_ERROR       mrb_exc_get_id(mrb, MRB_ERROR_SYM(FrozenError))
#define E_NOTIMP_ERROR       mrb_exc_get_id(mrb, MRB_ERROR_SYM(NotImplementedError))
#define E_KEY_ERROR          mrb_exc_get_id(mrb, MRB_ERROR_SYM(KeyError))
#ifndef MRB_NO_FLOAT
# define E_FLOATDOMAIN_ERROR mrb_exc_get_id(mrb, MRB_ERROR_SYM(FloatDomainError))
#endif

MRB_API mrb_value mrb_yield(mrb_state *mrb, mrb_value b, mrb_value arg);
MRB_API mrb_value mrb_yield_argv(mrb_state *mrb, mrb_value b, mrb_int argc, const mrb_value *argv);
MRB_API mrb_value mrb_yield_with_class(mrb_state *mrb, mrb_value b, mrb_int argc, const mrb_value *argv, mrb_value self, struct RClass *c);

/* continue execution to the proc */
/* this function should always be called as the last function of a method */
/* e.g. return mrb_yield_cont(mrb, proc, self, argc, argv); */
mrb_value mrb_yield_cont(mrb_state *mrb, mrb_value b, mrb_value self, mrb_int argc, const mrb_value *argv);

/* mrb_gc_protect() leaves the object in the arena */
MRB_API void mrb_gc_protect(mrb_state *mrb, mrb_value obj);
/* mrb_gc_register() keeps the object from GC. */
MRB_API void mrb_gc_register(mrb_state *mrb, mrb_value obj);
/* mrb_gc_unregister() removes the object from GC root. */
MRB_API void mrb_gc_unregister(mrb_state *mrb, mrb_value obj);

/* type conversion/check functions */
MRB_API mrb_value mrb_ensure_array_type(mrb_state *mrb, mrb_value self);
MRB_API mrb_value mrb_check_array_type(mrb_state *mrb, mrb_value self);
MRB_API mrb_value mrb_ensure_hash_type(mrb_state *mrb, mrb_value hash);
MRB_API mrb_value mrb_check_hash_type(mrb_state *mrb, mrb_value hash);
MRB_API mrb_value mrb_ensure_string_type(mrb_state *mrb, mrb_value str);
MRB_API mrb_value mrb_check_string_type(mrb_state *mrb, mrb_value str);
/* obsolete: use mrb_ensure_string_type() instead */
#define mrb_string_type(mrb, str) mrb_ensure_string_type(mrb,str)
#define mrb_to_str(mrb, str) mrb_ensure_string_type(mrb,str)
/* obsolete: use mrb_obj_as_string() instead */
#define mrb_str_to_str(mrb, str) mrb_obj_as_string(mrb, str)
/* check if val is an integer (including Bigint) */
MRB_API mrb_value mrb_ensure_integer_type(mrb_state *mrb, mrb_value val);
/* check if val fit in mrb_int */
MRB_API mrb_value mrb_ensure_int_type(mrb_state *mrb, mrb_value val);
#define mrb_as_int(mrb, val) mrb_integer(mrb_ensure_int_type(mrb, val))
/* obsolete: use mrb_ensure_int_type() instead */
#define mrb_to_integer(mrb, val) mrb_ensure_int_type(mrb, val)
#define mrb_to_int(mrb, val) mrb_ensure_int_type(mrb, val)

/* string type checking (contrary to the name, it doesn't convert) */
MRB_API void mrb_check_type(mrb_state *mrb, mrb_value x, enum mrb_vtype t);
MRB_API void mrb_check_frozen(mrb_state *mrb, void *);
MRB_API void mrb_check_frozen_value(mrb_state *mrb, mrb_value v);
MRB_API void mrb_define_alias(mrb_state *mrb, struct RClass *c, const char *a, const char *b);
MRB_API void mrb_define_alias_id(mrb_state *mrb, struct RClass *c, mrb_sym a, mrb_sym b);
MRB_API const char *mrb_class_name(mrb_state *mrb, struct RClass* klass);
MRB_API void mrb_define_global_const(mrb_state *mrb, const char *name, mrb_value val);

MRB_API mrb_value mrb_attr_get(mrb_state *mrb, mrb_value obj, mrb_sym id);

MRB_API mrb_bool mrb_respond_to(mrb_state *mrb, mrb_value obj, mrb_sym mid);
MRB_API mrb_bool mrb_obj_is_instance_of(mrb_state *mrb, mrb_value obj, const struct RClass* c);
MRB_API mrb_bool mrb_func_basic_p(mrb_state *mrb, mrb_value obj, mrb_sym mid, mrb_func_t func);

/* obsolete function(s); will be removed */
#define mrb_int(mrb, val) mrb_as_int(mrb, val)

/**
 * Create a new Fiber from proc object
 *
 * Implemented in mruby-fiber
 */
MRB_API mrb_value mrb_fiber_new(mrb_state *mrb, const struct RProc *proc);

/**
 * Resume a Fiber
 *
 * Implemented in mruby-fiber
 *
 * Switches to the specified fiber and executes. Like the `Fiber#resume` method.
 */
MRB_API mrb_value mrb_fiber_resume(mrb_state *mrb, mrb_value fib, mrb_int argc, const mrb_value *argv);

/**
 * Yield a Fiber
 *
 * Implemented in mruby-fiber
 *
 * Passes control to the caller fiber of the running fiber. Like the `Fiber.yield` method.
 *
 * @note This function is only available from inside a function defined as a method by,
 *       for example, `mrb_define_method()`.
 *       Also, the work following `mrb_fiber_yield()` cannot be performed,
 *       and the return value of `mrb_fiber_yield()` must be returned as is.
 *
 *           return mrb_fiber_yield(mrb, argc, argv);
 */
MRB_API mrb_value mrb_fiber_yield(mrb_state *mrb, mrb_int argc, const mrb_value *argv);

/**
 * Check if a Fiber is alive
 *
 * Implemented in mruby-fiber
 */
MRB_API mrb_value mrb_fiber_alive_p(mrb_state *mrb, mrb_value fib);

/**
 * FiberError reference
 *
 * Implemented in mruby-fiber
 */
#define E_FIBER_ERROR mrb_exc_get_id(mrb, MRB_ERROR_SYM(FiberError))
MRB_API void mrb_stack_extend(mrb_state*, mrb_int);

#ifdef MRB_USE_C_STACK_CHECK
/**
 * Sets the address the machine (C) stack may not pass while the VM runs.
 * The VM checks it where C enters it (mrb_funcall, mrb_yield and their
 * kin, and mrb_vm_run): an entry that finds the stack past the limit
 * raises SystemStackError ("stack level too deep"), as a call past
 * MRB_CALL_LEVEL_MAX does, instead of running off the stack. A send from
 * Ruby to Ruby runs in the same VM loop and is not checked: it grows no
 * machine stack. What reaches the limit is nesting through C, such as a
 * block called from a C method that calls a block from a C method again,
 * or a C method that recurses itself. Those are the paths that overrun a
 * small fixed stack on an MCU.
 *
 * Built only with MRB_USE_C_STACK_CHECK; without it the check and this
 * function compile to nothing. NULL, the default, turns the check off.
 * The stack is taken to grow downward, so the limit is a floor; with
 * MRB_C_STACK_GROWS_UP it grows upward and the limit is a ceiling. Leave
 * headroom past the limit: the raise itself, and any interrupt handler
 * that shares the stack, run past the point the check saw. A host whose
 * stack region is known from the linker sets, for example,
 * `mrb_c_stack_limit_set(mrb, &__StackLimit + 2048)`.
 *
 * @param mrb The mruby state.
 * @param limit The address the stack may not pass, or NULL.
 */
MRB_API void mrb_c_stack_limit_set(mrb_state *mrb, void *limit);

/**
 * The check the VM makes before a call, for a C function that recurses
 * without calling back into the VM. Raises SystemStackError when the
 * machine stack is below the limit set by mrb_c_stack_limit_set(); does
 * nothing when no limit is set.
 *
 * @param mrb The mruby state.
 */
MRB_API void mrb_c_stack_check(mrb_state *mrb);
#else
#define mrb_c_stack_limit_set(mrb, limit) ((void)(mrb), (void)(limit))
#define mrb_c_stack_check(mrb) ((void)(mrb))
#endif

/* temporary memory allocation, only effective while GC arena is kept */
MRB_API void* mrb_temp_alloc(mrb_state *mrb, size_t);
#define mrb_alloca(mrb, size) mrb_temp_alloc(mrb, size) /* for compatibility */

MRB_API void mrb_state_atexit(mrb_state *mrb, mrb_atexit_func func);

MRB_API void mrb_show_version(mrb_state *mrb);
MRB_API void mrb_show_copyright(mrb_state *mrb);

MRB_API mrb_value mrb_format(mrb_state *mrb, const char *format, ...);

#ifdef MRB_PRESYM_SCANNING

/* ======== mruby/presym/scanning.h (inlined) ======== */
/**
** @file mruby/presym/scanning.h - Scanning Preallocated Symbols
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_PRESYM_SCANNING_H

#define MRB_PRESYM_SCANNING_TAGGED(arg) <@! arg !@>

#undef mrb_intern_lit
#define mrb_intern_lit(mrb, name) MRB_PRESYM_SCANNING_TAGGED(name)
#define mrb_intern_cstr(mrb, name) MRB_PRESYM_SCANNING_TAGGED(name)
#define mrb_define_method(mrb, c, name, ...) MRB_PRESYM_SCANNING_TAGGED(name) (c) (__VA_ARGS__)
#define mrb_define_class_method(mrb, c, name, ...) MRB_PRESYM_SCANNING_TAGGED(name) (c) (__VA_ARGS__)
#define mrb_define_singleton_method(mrb, c, name, ...) MRB_PRESYM_SCANNING_TAGGED(name) (c) (__VA_ARGS__)
#define mrb_define_class(mrb, name, s) MRB_PRESYM_SCANNING_TAGGED(name) (s)
#define mrb_define_class_under(mrb, o, name, s) MRB_PRESYM_SCANNING_TAGGED(name) (o) (s)
#define mrb_define_module(mrb, name) MRB_PRESYM_SCANNING_TAGGED(name)
#define mrb_define_module_under(mrb, o, name) MRB_PRESYM_SCANNING_TAGGED(name) (o)
#define mrb_define_module_function(mrb, c, name, ...) MRB_PRESYM_SCANNING_TAGGED(name) (c) (__VA_ARGS__)
#define mrb_define_const(mrb, c, name, v) MRB_PRESYM_SCANNING_TAGGED(name) (c) (v)
#define mrb_define_global_const(mrb, name, v) MRB_PRESYM_SCANNING_TAGGED(name) (v)
#define mrb_define_alias(mrb, c, a, b) MRB_PRESYM_SCANNING_TAGGED(a) MRB_PRESYM_SCANNING_TAGGED(b) (c)
#define mrb_class_get(mrb, name) MRB_PRESYM_SCANNING_TAGGED(name)
#define mrb_class_get_under(mrb, outer, name) MRB_PRESYM_SCANNING_TAGGED(name) (outer)
#define mrb_module_get(mrb, name) MRB_PRESYM_SCANNING_TAGGED(name)
#define mrb_module_get_under(mrb, outer, name) MRB_PRESYM_SCANNING_TAGGED(name) (outer)
#define mrb_funcall(mrb, v, name, ...) MRB_PRESYM_SCANNING_TAGGED(name) (v) (__VA_ARGS__)

#define MRB_OPSYM(name) MRB_OPSYM__##name(mrb)
#define MRB_GVSYM(name) MRB_PRESYM_SCANNING_TAGGED("$" #name)
#define MRB_CVSYM(name) MRB_PRESYM_SCANNING_TAGGED("@@" #name)
#define MRB_IVSYM(name) MRB_PRESYM_SCANNING_TAGGED("@" #name)
#define MRB_SYM_B(name) MRB_PRESYM_SCANNING_TAGGED(#name "!")
#define MRB_SYM_Q(name) MRB_PRESYM_SCANNING_TAGGED(#name "?")
#define MRB_SYM_E(name) MRB_PRESYM_SCANNING_TAGGED(#name "=")
#define MRB_SYM(name) MRB_PRESYM_SCANNING_TAGGED(#name)

/* backward compatibility: _2 variants accept but ignore mrb_state* */
#define MRB_OPSYM_2(mrb, name) MRB_OPSYM(name)
#define MRB_GVSYM_2(mrb, name) MRB_GVSYM(name)
#define MRB_CVSYM_2(mrb, name) MRB_CVSYM(name)
#define MRB_IVSYM_2(mrb, name) MRB_IVSYM(name)
#define MRB_SYM_B_2(mrb, name) MRB_SYM_B(name)
#define MRB_SYM_Q_2(mrb, name) MRB_SYM_Q(name)
#define MRB_SYM_E_2(mrb, name) MRB_SYM_E(name)
#define MRB_SYM_2(mrb, name) MRB_SYM(name)

#define MRB_OPSYM__not(mrb) MRB_PRESYM_SCANNING_TAGGED("!")
#define MRB_OPSYM__mod(mrb) MRB_PRESYM_SCANNING_TAGGED("%")
#define MRB_OPSYM__and(mrb) MRB_PRESYM_SCANNING_TAGGED("&")
#define MRB_OPSYM__mul(mrb) MRB_PRESYM_SCANNING_TAGGED("*")
#define MRB_OPSYM__add(mrb) MRB_PRESYM_SCANNING_TAGGED("+")
#define MRB_OPSYM__sub(mrb) MRB_PRESYM_SCANNING_TAGGED("-")
#define MRB_OPSYM__div(mrb) MRB_PRESYM_SCANNING_TAGGED("/")
#define MRB_OPSYM__lt(mrb) MRB_PRESYM_SCANNING_TAGGED("<")
#define MRB_OPSYM__gt(mrb) MRB_PRESYM_SCANNING_TAGGED(">")
#define MRB_OPSYM__xor(mrb) MRB_PRESYM_SCANNING_TAGGED("^")
#define MRB_OPSYM__tick(mrb) MRB_PRESYM_SCANNING_TAGGED("`")
#define MRB_OPSYM__or(mrb) MRB_PRESYM_SCANNING_TAGGED("|")
#define MRB_OPSYM__neg(mrb) MRB_PRESYM_SCANNING_TAGGED("~")
#define MRB_OPSYM__neq(mrb) MRB_PRESYM_SCANNING_TAGGED("!=")
#define MRB_OPSYM__nmatch(mrb) MRB_PRESYM_SCANNING_TAGGED("!~")
#define MRB_OPSYM__andand(mrb) MRB_PRESYM_SCANNING_TAGGED("&&")
#define MRB_OPSYM__pow(mrb) MRB_PRESYM_SCANNING_TAGGED("**")
#define MRB_OPSYM__plus(mrb) MRB_PRESYM_SCANNING_TAGGED("+@")
#define MRB_OPSYM__minus(mrb) MRB_PRESYM_SCANNING_TAGGED("-@")
#define MRB_OPSYM__lshift(mrb) MRB_PRESYM_SCANNING_TAGGED("<<")
#define MRB_OPSYM__le(mrb) MRB_PRESYM_SCANNING_TAGGED("<=")
#define MRB_OPSYM__eq(mrb) MRB_PRESYM_SCANNING_TAGGED("==")
#define MRB_OPSYM__match(mrb) MRB_PRESYM_SCANNING_TAGGED("=~")
#define MRB_OPSYM__ge(mrb) MRB_PRESYM_SCANNING_TAGGED(">=")
#define MRB_OPSYM__rshift(mrb) MRB_PRESYM_SCANNING_TAGGED(">>")
#define MRB_OPSYM__aref(mrb) MRB_PRESYM_SCANNING_TAGGED("[]")
#define MRB_OPSYM__oror(mrb) MRB_PRESYM_SCANNING_TAGGED("||")
#define MRB_OPSYM__cmp(mrb) MRB_PRESYM_SCANNING_TAGGED("<=>")
#define MRB_OPSYM__eqq(mrb) MRB_PRESYM_SCANNING_TAGGED("===")
#define MRB_OPSYM__aset(mrb) MRB_PRESYM_SCANNING_TAGGED("[]=")


#else

/* ======== mruby/presym.h (inlined) ======== */
/**
** @file mruby/presym.h - Preallocated Symbols
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_PRESYM_H

#if !defined(MRB_PRESYM_SCANNING)

/*
 * The number of every preallocated symbol, written by the build
 * (`lib/mruby/presym.rb`) from what the sources ask for: a macro each, or
 * under `MRB_PRESYM_ENUM` the enumerators of `enum mruby_presym`, which
 * `src/symbol.c` asks for so that the names reach the debug information.
 */

/* ======== mruby/presym/id.h (inlined) ======== */
#ifdef MRB_PRESYM_ENUM
enum mruby_presym {
  MRB_OPSYM__not = 1,
  MRB_OPSYM__mod = 2,
  MRB_OPSYM__and = 3,
  MRB_OPSYM__mul = 4,
  MRB_OPSYM__add = 5,
  MRB_OPSYM__sub = 6,
  MRB_OPSYM__div = 7,
  MRB_OPSYM__lt = 8,
  MRB_OPSYM__gt = 9,
  MRB_OPSYM__xor = 10,
  MRB_OPSYM__tick = 11,
  MRB_SYM__a = 12,
  MRB_SYM__e = 13,
  MRB_SYM__h = 14,
  MRB_SYM__i = 15,
  MRB_SYM__k = 16,
  MRB_SYM__p = 17,
  MRB_SYM__r = 18,
  MRB_SYM__s = 19,
  MRB_SYM__v = 20,
  MRB_SYM__x = 21,
  MRB_SYM__y = 22,
  MRB_OPSYM__or = 23,
  MRB_OPSYM__neg = 24,
  MRB_OPSYM__neq = 25,
  MRB_OPSYM__nmatch = 26,
  MRB_OPSYM__pow = 28,
  MRB_OPSYM__plus = 29,
  MRB_OPSYM__minus = 30,
  MRB_OPSYM__lshift = 31,
  MRB_OPSYM__le = 32,
  MRB_OPSYM__eq = 33,
  MRB_OPSYM__match = 34,
  MRB_OPSYM__ge = 35,
  MRB_OPSYM__rshift = 36,
  MRB_SYM__GC = 37,
  MRB_OPSYM__aref = 38,
  MRB_SYM__sv = 39,
  MRB_OPSYM__cmp = 40,
  MRB_OPSYM__eqq = 41,
  MRB_SYM__NAN = 42,
  MRB_OPSYM__aset = 43,
  MRB_SYM__abs = 44,
  MRB_SYM__ary = 45,
  MRB_SYM__cmp = 46,
  MRB_SYM__div = 47,
  MRB_SYM__dup = 48,
  MRB_SYM__end = 49,
  MRB_SYM__idx = 50,
  MRB_SYM__key = 51,
  MRB_SYM__len = 52,
  MRB_SYM__lim = 53,
  MRB_SYM__map = 54,
  MRB_SYM__max = 55,
  MRB_SYM__mid = 56,
  MRB_SYM__min = 57,
  MRB_SYM__new = 58,
  MRB_SYM__num = 59,
  MRB_SYM__obj = 60,
  MRB_SYM__pop = 61,
  MRB_SYM__pos = 62,
  MRB_SYM__quo = 63,
  MRB_SYM__str = 64,
  MRB_SYM__sub = 65,
  MRB_SYM__sym = 66,
  MRB_SYM__val = 67,
  MRB_SYM__Hash = 68,
  MRB_SYM__NONE = 69,
  MRB_SYM__Proc = 70,
  MRB_SYM_Q__all = 71,
  MRB_SYM_Q__any = 72,
  MRB_SYM__args = 73,
  MRB_SYM__attr = 74,
  MRB_SYM__call = 75,
  MRB_SYM__ceil = 76,
  MRB_SYM__chop = 77,
  MRB_SYM__debt = 78,
  MRB_SYM__each = 79,
  MRB_SYM_Q__eql = 80,
  MRB_SYM__fdiv = 81,
  MRB_SYM__find = 82,
  MRB_SYM__flag = 83,
  MRB_SYM__full = 84,
  MRB_SYM__grep = 85,
  MRB_SYM__gsub = 86,
  MRB_SYM__hash = 87,
  MRB_SYM__join = 88,
  MRB_SYM_Q__key = 89,
  MRB_SYM__keys = 90,
  MRB_SYM__last = 91,
  MRB_SYM__live = 92,
  MRB_SYM__loop = 93,
  MRB_SYM_B__map = 94,
  MRB_SYM__name = 95,
  MRB_SYM_Q__nan = 96,
  MRB_SYM__next = 97,
  MRB_SYM_Q__nil = 98,
  MRB_SYM__opts = 99,
  MRB_SYM__plen = 100,
  MRB_SYM__push = 101,
  MRB_SYM__send = 102,
  MRB_SYM__size = 103,
  MRB_SYM__sort = 104,
  MRB_SYM__stat = 105,
  MRB_SYM__step = 106,
  MRB_SYM_B__sub = 107,
  MRB_SYM__succ = 108,
  MRB_SYM__to_a = 109,
  MRB_SYM__to_f = 110,
  MRB_SYM__to_i = 111,
  MRB_SYM__to_s = 112,
  MRB_SYM__upto = 113,
  MRB_SYM__vals = 114,
  MRB_SYM__warn = 115,
  MRB_IVSYM__args = 116,
  MRB_IVSYM__name = 117,
  MRB_SYM__Array = 118,
  MRB_SYM__Class = 119,
  MRB_SYM__Float = 120,
  MRB_SYM__Range = 121,
  MRB_SYM___keys = 122,
  MRB_SYM__arity = 123,
  MRB_SYM__ary_F = 124,
  MRB_SYM__ary_T = 125,
  MRB_SYM__assoc = 126,
  MRB_SYM__begin = 127,
  MRB_SYM__block = 128,
  MRB_SYM__bytes = 129,
  MRB_SYM__cause = 130,
  MRB_SYM__chomp = 131,
  MRB_SYM_B__chop = 132,
  MRB_SYM__class = 133,
  MRB_SYM__clear = 134,
  MRB_SYM__clone = 135,
  MRB_SYM__first = 136,
  MRB_SYM__floor = 137,
  MRB_SYM__found = 138,
  MRB_SYM_B__gsub = 139,
  MRB_SYM__index = 140,
  MRB_SYM_Q__is_a = 141,
  MRB_SYM__merge = 142,
  MRB_SYM__other = 143,
  MRB_SYM__print = 144,
  MRB_SYM__raise = 145,
  MRB_SYM__round = 146,
  MRB_SYM__shift = 147,
  MRB_SYM__slice = 148,
  MRB_SYM_B__sort = 149,
  MRB_SYM__split = 150,
  MRB_SYM__start = 151,
  MRB_SYM__state = 152,
  MRB_SYM__store = 153,
  MRB_SYM__times = 154,
  MRB_SYM__Fixnum = 155,
  MRB_SYM__Kernel = 156,
  MRB_SYM__Module = 157,
  MRB_SYM__Object = 158,
  MRB_SYM__String = 159,
  MRB_SYM__Symbol = 160,
  MRB_SYM____id__ = 161,
  MRB_SYM_B__chomp = 162,
  MRB_SYM__concat = 163,
  MRB_SYM__delete = 164,
  MRB_SYM__detect = 165,
  MRB_SYM__divmod = 166,
  MRB_SYM__downto = 167,
  MRB_SYM_Q__empty = 168,
  MRB_SYM__enable = 169,
  MRB_SYM_Q__equal = 170,
  MRB_SYM__extend = 171,
  MRB_SYM__freeze = 172,
  MRB_SYM__ifnone = 173,
  MRB_SYM__inject = 174,
  MRB_SYM__intern = 175,
  MRB_SYM__lambda = 176,
  MRB_SYM__length = 177,
  MRB_SYM__offset = 178,
  MRB_SYM__others = 179,
  MRB_SYM__public = 180,
  MRB_SYM__rassoc = 181,
  MRB_SYM__reduce = 182,
  MRB_SYM__rehash = 183,
  MRB_SYM__reject = 184,
  MRB_SYM__result = 185,
  MRB_SYM__rindex = 186,
  MRB_SYM__select = 187,
  MRB_SYM__string = 188,
  MRB_SYM__to_int = 189,
  MRB_SYM__to_str = 190,
  MRB_SYM__to_sym = 191,
  MRB_SYM__upcase = 192,
  MRB_SYM_Q__value = 193,
  MRB_SYM__values = 194,
  MRB_SYM__Integer = 195,
  MRB_SYM__Numeric = 196,
  MRB_SYM__Warning = 197,
  MRB_SYM____merge = 198,
  MRB_SYM__collect = 199,
  MRB_SYM__default = 200,
  MRB_SYM__disable = 201,
  MRB_SYM__entries = 202,
  MRB_SYM_Q__finite = 203,
  MRB_SYM_Q__frozen = 204,
  MRB_SYM__getbyte = 205,
  MRB_SYM__include = 206,
  MRB_SYM__inspect = 207,
  MRB_SYM_Q__member = 208,
  MRB_SYM__message = 209,
  MRB_SYM__pattern = 210,
  MRB_SYM__pointer = 211,
  MRB_SYM__prepend = 212,
  MRB_SYM__private = 213,
  MRB_SYM_B__reject = 214,
  MRB_SYM__replace = 215,
  MRB_SYM__require = 216,
  MRB_SYM__reverse = 217,
  MRB_SYM_B__select = 218,
  MRB_SYM__sep_len = 219,
  MRB_SYM__setbyte = 220,
  MRB_SYM__to_enum = 221,
  MRB_SYM__to_hash = 222,
  MRB_SYM__to_proc = 223,
  MRB_SYM__unshift = 224,
  MRB_SYM_B__upcase = 225,
  MRB_SYM__INFINITY = 226,
  MRB_SYM__KeyError = 227,
  MRB_SYM__NilClass = 228,
  MRB_SYM____delete = 229,
  MRB_SYM____ensure = 230,
  MRB_SYM____except = 231,
  MRB_SYM____send__ = 232,
  MRB_SYM____svalue = 233,
  MRB_SYM__allocate = 234,
  MRB_SYM__autoload = 235,
  MRB_SYM_Q__between = 236,
  MRB_SYM__bytesize = 237,
  MRB_SYM_B__collect = 238,
  MRB_SYM_E__default = 239,
  MRB_SYM__downcase = 240,
  MRB_SYM__each_key = 241,
  MRB_SYM__extended = 242,
  MRB_SYM__find_all = 243,
  MRB_SYM_Q__has_key = 244,
  MRB_SYM_Q__include = 245,
  MRB_SYM__included = 246,
  MRB_SYM_Q__kind_of = 247,
  MRB_SYM__receiver = 248,
  MRB_SYM_B__reverse = 249,
  MRB_SYM__self_len = 250,
  MRB_SYM__str_each = 251,
  MRB_SYM__truncate = 252,
  MRB_IVSYM__receiver = 253,
  MRB_SYM__Exception = 254,
  MRB_SYM__NameError = 255,
  MRB_SYM__TrueClass = 256,
  MRB_SYM__TypeError = 257,
  MRB_SYM____compact = 258,
  MRB_SYM____outer__ = 259,
  MRB_SYM___sys_fail = 260,
  MRB_SYM__ancestors = 261,
  MRB_SYM_Q__autoload = 262,
  MRB_SYM__backtrace = 263,
  MRB_SYM__byteindex = 264,
  MRB_SYM__byteslice = 265,
  MRB_SYM__const_get = 266,
  MRB_SYM__const_set = 267,
  MRB_SYM__delete_at = 268,
  MRB_SYM_B__downcase = 269,
  MRB_SYM__each_byte = 270,
  MRB_SYM__each_line = 271,
  MRB_SYM__exception = 272,
  MRB_SYM_Q__infinite = 273,
  MRB_SYM__inherited = 274,
  MRB_SYM_Q__iterator = 275,
  MRB_SYM__object_id = 276,
  MRB_SYM__partition = 277,
  MRB_SYM__prepended = 278,
  MRB_SYM__protected = 279,
  MRB_SYM__separator = 280,
  MRB_SYM__Comparable = 281,
  MRB_SYM__Enumerable = 282,
  MRB_SYM__FalseClass = 283,
  MRB_SYM__IndexError = 284,
  MRB_SYM__RangeError = 285,
  MRB_SYM____case_eqq = 286,
  MRB_SYM____num_to_a = 287,
  MRB_SYM__byterindex = 288,
  MRB_SYM__bytesplice = 289,
  MRB_SYM__capitalize = 290,
  MRB_SYM__class_eval = 291,
  MRB_SYM__deprecated = 292,
  MRB_SYM__each_index = 293,
  MRB_SYM__each_value = 294,
  MRB_SYM_Q__has_value = 295,
  MRB_SYM__initialize = 296,
  MRB_SYM__step_limit = 297,
  MRB_SYM__step_ratio = 298,
  MRB_SYM__superclass = 299,
  MRB_SYM__BasicObject = 300,
  MRB_SYM__FrozenError = 301,
  MRB_SYM__RUBY_ENGINE = 302,
  MRB_SYM__RegexpError = 303,
  MRB_SYM__ScriptError = 304,
  MRB_SYM__SyntaxError = 305,
  MRB_SYM____svalue_eq = 306,
  MRB_SYM__attr_reader = 307,
  MRB_SYM__attr_writer = 308,
  MRB_SYM_B__capitalize = 309,
  MRB_SYM__const_added = 310,
  MRB_SYM__deconstruct = 311,
  MRB_SYM__module_eval = 312,
  MRB_SYM_Q__respond_to = 313,
  MRB_SYM_E__step_limit = 314,
  MRB_SYM_E__step_ratio = 315,
  MRB_SYM__RUBY_VERSION = 316,
  MRB_SYM__RuntimeError = 317,
  MRB_SYM____ENCODING__ = 318,
  MRB_SYM____attached__ = 319,
  MRB_SYM____pat_values = 320,
  MRB_SYM__alias_method = 321,
  MRB_SYM_Q__block_given = 322,
  MRB_SYM__default_proc = 323,
  MRB_SYM_Q__exclude_end = 324,
  MRB_SYM__generational = 325,
  MRB_SYM_Q__instance_of = 326,
  MRB_SYM__method_added = 327,
  MRB_SYM__remove_const = 328,
  MRB_SYM__symbol_count = 329,
  MRB_SYM__undef_method = 330,
  MRB_SYM__ArgumentError = 331,
  MRB_SYM__MRUBY_VERSION = 332,
  MRB_SYM__NoMemoryError = 333,
  MRB_SYM__NoMethodError = 334,
  MRB_SYM__StandardError = 335,
  MRB_SYM__StopIteration = 336,
  MRB_SYM____backtrace__ = 337,
  MRB_SYM____classname__ = 338,
  MRB_SYM____sub_replace = 339,
  MRB_SYM____update_hash = 340,
  MRB_SYM__attr_accessor = 341,
  MRB_SYM__const_missing = 342,
  MRB_SYM_E__default_proc = 343,
  MRB_SYM__define_method = 344,
  MRB_SYM__extend_object = 345,
  MRB_SYM__instance_eval = 346,
  MRB_SYM__set_backtrace = 347,
  MRB_SYM__LocalJumpError = 348,
  MRB_SYM__MRUBY_PLATFORM = 349,
  MRB_SYM__MRUBY_REVISION = 350,
  MRB_SYM____upto_endless = 351,
  MRB_SYM_Q__const_defined = 352,
  MRB_SYM__interval_ratio = 353,
  MRB_SYM__method_missing = 354,
  MRB_SYM__method_removed = 355,
  MRB_SYM__paragraph_mode = 358,
  MRB_SYM__MRUBY_COPYRIGHT = 359,
  MRB_SYM__SystemCallError = 360,
  MRB_SYM____const_flags__ = 361,
  MRB_SYM_Q____defined_cvar = 362,
  MRB_SYM_Q____defined_gvar = 363,
  MRB_SYM_Q____defined_ivar = 364,
  MRB_SYM__append_features = 365,
  MRB_SYM__each_with_index = 366,
  MRB_SYM__initialize_copy = 367,
  MRB_SYM_E__interval_ratio = 368,
  MRB_SYM__malloc_increase = 369,
  MRB_SYM_Q__method_defined = 370,
  MRB_SYM__module_function = 371,
  MRB_SYM__public_constant = 374,
  MRB_SYM__FloatDomainError = 375,
  MRB_SYM__MRUBY_RELEASE_NO = 376,
  MRB_SYM__SystemStackError = 377,
  MRB_SYM_Q____defined_const = 378,
  MRB_SYM_Q____defined_super = 379,
  MRB_SYM_Q____defined_yield = 380,
  MRB_SYM__deconstruct_keys = 381,
  MRB_SYM__malloc_threshold = 382,
  MRB_SYM__method_undefined = 383,
  MRB_SYM__prepend_features = 388,
  MRB_SYM__private_constant = 389,
  MRB_SYM__MRUBY_DESCRIPTION = 390,
  MRB_SYM__ZeroDivisionError = 391,
  MRB_SYM_Q____defined_method = 392,
  MRB_SYM__generational_mode = 393,
  MRB_SYM_E__malloc_threshold = 394,
  MRB_SYM__MRUBY_RELEASE_DATE = 397,
  MRB_SYM__deprecate_constant = 398,
  MRB_SYM_E__generational_mode = 399,
  MRB_SYM__NotImplementedError = 400,
  MRB_SYM__RUBY_ENGINE_VERSION = 401,
  MRB_SYM_Q____method_recursive = 402,
  MRB_SYM__compare_by_identity = 403,
  MRB_SYM__public_class_method = 404,
  MRB_SYM_Q__respond_to_missing = 405,
  MRB_SYM_Q____defined_method_on = 406,
  MRB_SYM_Q__compare_by_identity = 407,
  MRB_SYM__dynamic_symbol_count = 408,
  MRB_SYM__private_class_method = 409,
  MRB_SYM____coerce_step_counter = 410,
  MRB_SYM_Q____defined_const_path = 411,
  MRB_SYM__NoMatchingPatternError = 412,
  MRB_SYM__singleton_method_added = 413,
  MRB_SYM__remove_instance_variable = 414,
  MRB_SYM__singleton_method_removed = 415,
  MRB_SYM__singleton_method_undefined = 416,
  MRB_SYM__format = 417,
  MRB_SYM__sprintf = 418,
  MRB_SYM__DIG = 420,
  MRB_SYM__MAX = 421,
  MRB_SYM__MIN = 422,
  MRB_SYM__gcd = 423,
  MRB_SYM__lcm = 424,
  MRB_SYM__pow = 425,
  MRB_SYM__mask = 426,
  MRB_SYM_Q__odd = 427,
  MRB_SYM__sqrt = 428,
  MRB_SYM__RADIX = 429,
  MRB_SYM_Q__even = 430,
  MRB_SYM_Q__zero = 431,
  MRB_SYM__digits = 432,
  MRB_SYM__modulo = 433,
  MRB_SYM__EPSILON = 434,
  MRB_SYM__MAX_EXP = 435,
  MRB_SYM__MIN_EXP = 436,
  MRB_SYM__ceildiv = 437,
  MRB_SYM_Q__nobits = 438,
  MRB_SYM__MANT_DIG = 439,
  MRB_SYM_Q__allbits = 440,
  MRB_SYM_Q__anybits = 441,
  MRB_SYM_Q__integer = 442,
  MRB_SYM_Q__nonzero = 443,
  MRB_SYM_Q__negative = 444,
  MRB_SYM_Q__positive = 445,
  MRB_SYM__remainder = 446,
  MRB_SYM__MAX_10_EXP = 447,
  MRB_SYM__MIN_10_EXP = 448,
  MRB_SYM__bit_length = 449,
  MRB_SYM__FREE = 451,
  MRB_SYM__TOTAL = 452,
  MRB_SYM__T_ENV = 453,
  MRB_SYM__T_CPTR = 454,
  MRB_SYM__T_DATA = 455,
  MRB_SYM__T_HASH = 456,
  MRB_SYM__T_PROC = 457,
  MRB_SYM__T_ARRAY = 458,
  MRB_SYM__T_BREAK = 459,
  MRB_SYM__T_CLASS = 460,
  MRB_SYM__T_FIBER = 461,
  MRB_SYM__T_FLOAT = 462,
  MRB_SYM__T_RANGE = 463,
  MRB_SYM__T_BIGINT = 464,
  MRB_SYM__T_ICLASS = 465,
  MRB_SYM__T_MODULE = 466,
  MRB_SYM__T_OBJECT = 467,
  MRB_SYM__T_SCLASS = 468,
  MRB_SYM__T_STRING = 469,
  MRB_SYM__T_STRUCT = 470,
  MRB_SYM__T_COMPLEX = 471,
  MRB_SYM__T_INTEGER = 472,
  MRB_SYM__T_ISTRUCT = 473,
  MRB_SYM__T_RATIONAL = 474,
  MRB_SYM__ObjectSpace = 475,
  MRB_SYM__T_EXCEPTION = 476,
  MRB_SYM__each_object = 477,
  MRB_SYM__count_objects = 478,
  MRB_SYM__n = 479,
  MRB_SYM__at = 480,
  MRB_SYM__blk = 481,
  MRB_SYM__dig = 482,
  MRB_SYM__gen = 483,
  MRB_SYM__low = 484,
  MRB_SYM__res = 485,
  MRB_SYM__row = 486,
  MRB_SYM__tmp = 487,
  MRB_SYM__arg0 = 488,
  MRB_SYM__arg1 = 489,
  MRB_SYM__arg2 = 490,
  MRB_SYM__arys = 491,
  MRB_SYM__elem = 492,
  MRB_SYM__fill = 493,
  MRB_SYM__high = 494,
  MRB_SYM__mode = 495,
  MRB_SYM__to_h = 496,
  MRB_SYM__uniq = 497,
  MRB_SYM____max = 498,
  MRB_SYM____min = 499,
  MRB_SYM__fetch = 500,
  MRB_SYM__group = 501,
  MRB_SYM__rfind = 502,
  MRB_SYM__union = 503,
  MRB_SYM_B__uniq = 504,
  MRB_SYM____uniq = 505,
  MRB_SYM__append = 506,
  MRB_SYM__insert = 507,
  MRB_SYM__rotate = 508,
  MRB_SYM_B__slice = 509,
  MRB_SYM____fetch = 510,
  MRB_SYM_B____uniq = 511,
  MRB_SYM__bsearch = 512,
  MRB_SYM__compact = 513,
  MRB_SYM_B__filter = 514,
  MRB_SYM__flatten = 515,
  MRB_SYM__keep_if = 516,
  MRB_SYM__product = 517,
  MRB_SYM_B__rotate = 518,
  MRB_SYM_B__compact = 519,
  MRB_SYM_B__flatten = 520,
  MRB_SYM__delete_if = 521,
  MRB_SYM__satisfied = 522,
  MRB_SYM__transpose = 523,
  MRB_SYM__values_at = 524,
  MRB_SYM__difference = 525,
  MRB_SYM_Q__intersect = 526,
  MRB_SYM____fill_exec = 527,
  MRB_SYM__combination = 528,
  MRB_SYM__permutation = 529,
  MRB_SYM__try_convert = 530,
  MRB_SYM__column_count = 531,
  MRB_SYM__column_index = 532,
  MRB_SYM__fetch_values = 533,
  MRB_SYM__intersection = 534,
  MRB_SYM__reverse_each = 535,
  MRB_SYM____combination = 536,
  MRB_SYM__bsearch_index = 537,
  MRB_SYM__in_lower_half = 538,
  MRB_SYM____product_next = 539,
  MRB_SYM____fill_parse_arg = 540,
  MRB_SYM__normalized_index = 541,
  MRB_SYM____normalize_index = 542,
  MRB_SYM____combination_init = 543,
  MRB_SYM____combination_next = 544,
  MRB_SYM____product_generate = 545,
  MRB_SYM__repeated_combination = 546,
  MRB_SYM__repeated_permutation = 547,
  MRB_SYM__Fiber = 549,
  MRB_SYM__yield = 550,
  MRB_SYM_Q__alive = 551,
  MRB_SYM__resume = 552,
  MRB_SYM__current = 553,
  MRB_SYM__storage = 554,
  MRB_SYM_E__storage = 555,
  MRB_SYM__transfer = 556,
  MRB_SYM__FiberError = 557,
  MRB_SYM____storage__ = 558,
  MRB_SYM__b = 559,
  MRB_SYM__none = 560,
  MRB_SYM__pair = 561,
  MRB_SYM__level = 562,
  MRB_SYM__except = 563,
  MRB_SYM__filter = 564,
  MRB_SYM__invert = 565,
  MRB_SYM_B__merge = 566,
  MRB_SYM__update = 567,
  MRB_SYM__new_key = 568,
  MRB_SYM__each_pair = 569,
  MRB_SYM____value_eq = 570,
  MRB_SYM__transform_keys = 571,
  MRB_SYM_B__transform_keys = 572,
  MRB_SYM__transform_values = 573,
  MRB_SYM_B__transform_values = 574,
  MRB_SYM__c = 576,
  MRB_SYM__bi = 577,
  MRB_SYM__bs = 578,
  MRB_SYM__cp = 579,
  MRB_SYM__ei = 580,
  MRB_SYM__tr = 581,
  MRB_SYM__chr = 582,
  MRB_SYM__hex = 583,
  MRB_SYM__oct = 584,
  MRB_SYM__ord = 585,
  MRB_SYM_B__tr = 586,
  MRB_SYM__bsiz = 587,
  MRB_SYM__dump = 588,
  MRB_SYM__line = 589,
  MRB_SYM__repl = 590,
  MRB_SYM__tr_s = 591,
  MRB_SYM__chars = 592,
  MRB_SYM__count = 593,
  MRB_SYM__dedup = 594,
  MRB_SYM__lines = 595,
  MRB_SYM__ljust = 596,
  MRB_SYM_B__next = 597,
  MRB_SYM__rjust = 598,
  MRB_SYM__scrub = 599,
  MRB_SYM__strip = 600,
  MRB_SYM_B__succ = 601,
  MRB_SYM_B__tr_s = 602,
  MRB_SYM__center = 603,
  MRB_SYM__chunks = 604,
  MRB_SYM__lstrip = 605,
  MRB_SYM__maxlen = 606,
  MRB_SYM__rstrip = 607,
  MRB_SYM_B__scrub = 608,
  MRB_SYM_B__strip = 609,
  MRB_SYM____chars = 610,
  MRB_SYM____lines = 611,
  MRB_SYM____scrub = 612,
  MRB_SYM__casecmp = 613,
  MRB_SYM_B__delete = 614,
  MRB_SYM_B__lstrip = 615,
  MRB_SYM_B__rstrip = 616,
  MRB_SYM__squeeze = 617,
  MRB_SYM_Q__casecmp = 618,
  MRB_SYM_B__squeeze = 619,
  MRB_SYM__swapcase = 620,
  MRB_SYM__after_max = 621,
  MRB_SYM__each_char = 622,
  MRB_SYM_Q__end_with = 623,
  MRB_SYM__exclusive = 624,
  MRB_SYM_B__swapcase = 625,
  MRB_SYM__codepoints = 626,
  MRB_SYM__rpartition = 627,
  MRB_SYM_Q__ascii_only = 628,
  MRB_SYM_Q__start_with = 629,
  MRB_SYM____codepoints = 630,
  MRB_SYM__delete_prefix = 631,
  MRB_SYM__delete_suffix = 632,
  MRB_SYM____scrub_chunks = 633,
  MRB_SYM_B__delete_prefix = 634,
  MRB_SYM_B__delete_suffix = 635,
  MRB_SYM__each_codepoint = 636,
  MRB_SYM__append_as_bytes = 637,
  MRB_SYM__opt = 640,
  MRB_SYM__req = 641,
  MRB_SYM__proc = 642,
  MRB_SYM__rest = 643,
  MRB_SYM__type = 644,
  MRB_SYM__curry = 645,
  MRB_SYM__nokey = 646,
  MRB_SYM__pproc = 647,
  MRB_SYM__keyrest = 648,
  MRB_SYM_Q__lambda = 649,
  MRB_SYM__min_req = 650,
  MRB_SYM__noblock = 651,
  MRB_SYM__expected = 652,
  MRB_SYM__has_rest = 653,
  MRB_SYM__new_args = 654,
  MRB_SYM__max_arity = 655,
  MRB_SYM__given_args = 656,
  MRB_SYM__make_curry = 657,
  MRB_SYM__parameters = 658,
  MRB_SYM__self_arity = 659,
  MRB_SYM__source_location = 660,
  MRB_SYM__class_exec = 662,
  MRB_SYM__subclasses = 663,
  MRB_SYM____tmpname__ = 664,
  MRB_SYM__module_exec = 665,
  MRB_SYM__attached_object = 666,
  MRB_SYM_Q__singleton_class = 667,
  MRB_SYM__set_temporary_name = 668,
  MRB_SYM__tap = 669,
  MRB_SYM__then = 670,
  MRB_SYM__itself = 671,
  MRB_SYM__yield_self = 672,
  MRB_SYM__instance_exec = 673,
  MRB_SYM__fail = 675,
  MRB_SYM__path = 676,
  MRB_SYM__label = 677,
  MRB_SYM__Thread = 678,
  MRB_SYM____bt__ = 679,
  MRB_SYM__caller = 680,
  MRB_SYM__lineno = 681,
  MRB_SYM____idx__ = 682,
  MRB_SYM__Location = 683,
  MRB_SYM__Backtrace = 684,
  MRB_SYM____callee__ = 685,
  MRB_SYM____method__ = 686,
  MRB_SYM__base_label = 687,
  MRB_SYM__absolute_path = 688,
  MRB_SYM__caller_locations = 689,
  MRB_SYM__backtrace_locations = 690,
  MRB_SYM__vs = 691,
  MRB_SYM__arg = 692,
  MRB_SYM__arr = 693,
  MRB_SYM__fib = 694,
  MRB_SYM__kwd = 695,
  MRB_SYM__zip = 696,
  MRB_IVSYM__dst = 697,
  MRB_IVSYM__fib = 698,
  MRB_IVSYM__kwd = 699,
  MRB_IVSYM__obj = 700,
  MRB_SYM__argv = 701,
  MRB_SYM__curr = 702,
  MRB_SYM__enum = 703,
  MRB_SYM__feed = 704,
  MRB_SYM__init = 705,
  MRB_SYM__meth = 706,
  MRB_SYM__peek = 707,
  MRB_IVSYM__meth = 708,
  MRB_IVSYM__proc = 709,
  MRB_IVSYM__size = 710,
  MRB_SYM__chunk = 711,
  MRB_SYM__value = 712,
  MRB_SYM___alone = 713,
  MRB_SYM__object = 714,
  MRB_SYM__rewind = 715,
  MRB_SYM__Yielder = 716,
  MRB_SYM__element = 717,
  MRB_SYM__produce = 718,
  MRB_SYM_E__result = 719,
  MRB_SYM__enum_for = 720,
  MRB_IVSYM__stop_exc = 721,
  MRB_SYM__Generator = 722,
  MRB_SYM__feedvalue = 723,
  MRB_IVSYM__feedvalue = 724,
  MRB_IVSYM__lookahead = 725,
  MRB_SYM__Enumerator = 726,
  MRB_SYM___separator = 727,
  MRB_SYM__last_value = 728,
  MRB_SYM__with_index = 729,
  MRB_SYM__chunk_while = 730,
  MRB_SYM__next_values = 731,
  MRB_SYM__peek_values = 732,
  MRB_SYM__with_object = 733,
  MRB_SYM____enumerator_block_call = 734,
  MRB_SYM__e2 = 736,
  MRB_SYM__nv = 737,
  MRB_SYM__pat = 738,
  MRB_SYM__sum = 739,
  MRB_SYM__drop = 740,
  MRB_SYM_Q__one = 741,
  MRB_SYM__take = 742,
  MRB_SYM__cycle = 743,
  MRB_SYM_Q__none = 744,
  MRB_SYM__tally = 745,
  MRB_SYM__grep_v = 746,
  MRB_SYM__max_by = 747,
  MRB_SYM__min_by = 748,
  MRB_SYM__minmax = 749,
  MRB_SYM____count = 750,
  MRB_SYM__max_cmp = 751,
  MRB_SYM__min_cmp = 752,
  MRB_SYM__sort_by = 753,
  MRB_SYM____minmax = 754,
  MRB_SYM__flat_map = 755,
  MRB_SYM__group_by = 756,
  MRB_SYM_B__sort_by = 757,
  MRB_SYM__each_cons = 758,
  MRB_SYM__minmax_by = 759,
  MRB_SYM__drop_while = 760,
  MRB_SYM__each_entry = 761,
  MRB_SYM__each_slice = 762,
  MRB_SYM__filter_map = 763,
  MRB_SYM__find_index = 764,
  MRB_SYM__take_while = 765,
  MRB_SYM__collect_concat = 766,
  MRB_SYM__each_with_object = 767,
  MRB_SYM__lz = 770,
  MRB_SYM__Lazy = 771,
  MRB_SYM__lazy = 772,
  MRB_SYM__enums = 773,
  MRB_SYM__force = 774,
  MRB_SYM__taken = 775,
  MRB_SYM__dropped = 776,
  MRB_SYM__yielder = 777,
  MRB_SYM__dropping = 778,
  MRB_SYM__tap_each = 779,
  MRB_SYM_Q__cover = 781,
  MRB_SYM_Q__overlap = 782,
  MRB_SYM__self_end = 783,
  MRB_SYM__other_end = 784,
  MRB_SYM__self_excl = 785,
  MRB_SYM__other_excl = 786,
  MRB_SYM__self_begin = 787,
  MRB_SYM__other_begin = 788,
  MRB_SYM_Q____empty_range = 789,
  MRB_SYM__clamp = 791,
  MRB_SYM__kw = 793,
  MRB_SYM__ret = 794,
  MRB_SYM__field = 795,
  MRB_SYM__Struct = 796,
  MRB_SYM____to_h = 797,
  MRB_SYM__members = 798,
  MRB_SYM____members__ = 799,
  MRB_SYM__keyword_init = 800,
  MRB_SYM_Q__keyword_init = 801,
  MRB_IVSYM____keyword_init__ = 802,
  MRB_SYM____struct_init_fwd = 803,
  MRB_SYM__pack = 805,
  MRB_SYM__unpack = 806,
  MRB_SYM__unpack1 = 807,
  MRB_SYM__E = 808,
  MRB_SYM__PI = 809,
  MRB_SYM__cos = 810,
  MRB_SYM__erf = 811,
  MRB_SYM__exp = 812,
  MRB_SYM__log = 813,
  MRB_SYM__sin = 814,
  MRB_SYM__tan = 815,
  MRB_SYM__Math = 816,
  MRB_SYM__acos = 817,
  MRB_SYM__asin = 818,
  MRB_SYM__atan = 819,
  MRB_SYM__cbrt = 820,
  MRB_SYM__cosh = 821,
  MRB_SYM__erfc = 822,
  MRB_SYM__log2 = 823,
  MRB_SYM__sinh = 824,
  MRB_SYM__tanh = 825,
  MRB_SYM__acosh = 826,
  MRB_SYM__asinh = 827,
  MRB_SYM__atan2 = 828,
  MRB_SYM__atanh = 829,
  MRB_SYM__expm1 = 830,
  MRB_SYM__frexp = 831,
  MRB_SYM__hypot = 832,
  MRB_SYM__ldexp = 833,
  MRB_SYM__log10 = 834,
  MRB_SYM__log1p = 835,
  MRB_SYM__DomainError = 836,
  MRB_SYM__tag = 837,
  MRB_IVSYM__tag = 838,
  MRB_SYM__catch = 839,
  MRB_SYM__throw = 840,
  MRB_IVSYM__value = 841,
  MRB_SYM__UncaughtThrowError = 842,
  MRB_SYM__methods = 844,
  MRB_SYM__nesting = 845,
  MRB_SYM__constants = 846,
  MRB_SYM__public_send = 847,
  MRB_SYM__remove_method = 848,
  MRB_SYM__public_methods = 849,
  MRB_SYM__class_variables = 850,
  MRB_SYM__local_variables = 851,
  MRB_SYM__private_methods = 852,
  MRB_SYM__singleton_class = 853,
  MRB_SYM__global_variables = 854,
  MRB_SYM__included_modules = 855,
  MRB_SYM__instance_methods = 856,
  MRB_SYM__protected_methods = 857,
  MRB_SYM__singleton_methods = 858,
  MRB_SYM__class_variable_get = 859,
  MRB_SYM__class_variable_set = 860,
  MRB_SYM__instance_variables = 861,
  MRB_SYM__instance_variable_get = 862,
  MRB_SYM__instance_variable_set = 863,
  MRB_SYM__remove_class_variable = 864,
  MRB_SYM_Q__public_method_defined = 865,
  MRB_SYM_Q__class_variable_defined = 866,
  MRB_SYM__define_singleton_method = 867,
  MRB_SYM_Q__private_method_defined = 868,
  MRB_SYM__public_instance_methods = 869,
  MRB_SYM__private_instance_methods = 870,
  MRB_SYM_Q__protected_method_defined = 871,
  MRB_SYM_Q__instance_variable_defined = 872,
  MRB_SYM__protected_instance_methods = 873,
  MRB_SYM__undefined_instance_methods = 874,
  MRB_SYM__m = 875,
  MRB_SYM__bind = 876,
  MRB_SYM___name = 877,
  MRB_SYM___proc = 878,
  MRB_SYM___recv = 879,
  MRB_SYM__owner = 880,
  MRB_SYM__Method = 881,
  MRB_SYM___klass = 882,
  MRB_SYM___owner = 883,
  MRB_SYM__method = 884,
  MRB_SYM__unbind = 885,
  MRB_SYM__bind_call = 886,
  MRB_SYM__super_method = 887,
  MRB_SYM__UnboundMethod = 888,
  MRB_SYM__instance_method = 889,
  MRB_SYM__singleton_method = 890,
  MRB_SYM__public_instance_method = 891,
  MRB_SYM__pc = 893,
  MRB_SYM__env = 894,
  MRB_SYM__recv = 895,
  MRB_SYM__Binding = 896,
  MRB_SYM__binding = 897,
  MRB_SYM__TOPLEVEL_BINDING = 898,
  MRB_SYM__local_variable_get = 899,
  MRB_SYM__local_variable_set = 900,
  MRB_SYM_Q__local_variable_defined = 901,
  MRB_SYM__eval = 902,
};
#else
#define MRB_OPSYM__not 1
#define MRB_OPSYM__mod 2
#define MRB_OPSYM__and 3
#define MRB_OPSYM__mul 4
#define MRB_OPSYM__add 5
#define MRB_OPSYM__sub 6
#define MRB_OPSYM__div 7
#define MRB_OPSYM__lt 8
#define MRB_OPSYM__gt 9
#define MRB_OPSYM__xor 10
#define MRB_OPSYM__tick 11
#define MRB_SYM__a 12
#define MRB_SYM__e 13
#define MRB_SYM__h 14
#define MRB_SYM__i 15
#define MRB_SYM__k 16
#define MRB_SYM__p 17
#define MRB_SYM__r 18
#define MRB_SYM__s 19
#define MRB_SYM__v 20
#define MRB_SYM__x 21
#define MRB_SYM__y 22
#define MRB_OPSYM__or 23
#define MRB_OPSYM__neg 24
#define MRB_OPSYM__neq 25
#define MRB_OPSYM__nmatch 26
#define MRB_OPSYM__pow 28
#define MRB_OPSYM__plus 29
#define MRB_OPSYM__minus 30
#define MRB_OPSYM__lshift 31
#define MRB_OPSYM__le 32
#define MRB_OPSYM__eq 33
#define MRB_OPSYM__match 34
#define MRB_OPSYM__ge 35
#define MRB_OPSYM__rshift 36
#define MRB_SYM__GC 37
#define MRB_OPSYM__aref 38
#define MRB_SYM__sv 39
#define MRB_OPSYM__cmp 40
#define MRB_OPSYM__eqq 41
#define MRB_SYM__NAN 42
#define MRB_OPSYM__aset 43
#define MRB_SYM__abs 44
#define MRB_SYM__ary 45
#define MRB_SYM__cmp 46
#define MRB_SYM__div 47
#define MRB_SYM__dup 48
#define MRB_SYM__end 49
#define MRB_SYM__idx 50
#define MRB_SYM__key 51
#define MRB_SYM__len 52
#define MRB_SYM__lim 53
#define MRB_SYM__map 54
#define MRB_SYM__max 55
#define MRB_SYM__mid 56
#define MRB_SYM__min 57
#define MRB_SYM__new 58
#define MRB_SYM__num 59
#define MRB_SYM__obj 60
#define MRB_SYM__pop 61
#define MRB_SYM__pos 62
#define MRB_SYM__quo 63
#define MRB_SYM__str 64
#define MRB_SYM__sub 65
#define MRB_SYM__sym 66
#define MRB_SYM__val 67
#define MRB_SYM__Hash 68
#define MRB_SYM__NONE 69
#define MRB_SYM__Proc 70
#define MRB_SYM_Q__all 71
#define MRB_SYM_Q__any 72
#define MRB_SYM__args 73
#define MRB_SYM__attr 74
#define MRB_SYM__call 75
#define MRB_SYM__ceil 76
#define MRB_SYM__chop 77
#define MRB_SYM__debt 78
#define MRB_SYM__each 79
#define MRB_SYM_Q__eql 80
#define MRB_SYM__fdiv 81
#define MRB_SYM__find 82
#define MRB_SYM__flag 83
#define MRB_SYM__full 84
#define MRB_SYM__grep 85
#define MRB_SYM__gsub 86
#define MRB_SYM__hash 87
#define MRB_SYM__join 88
#define MRB_SYM_Q__key 89
#define MRB_SYM__keys 90
#define MRB_SYM__last 91
#define MRB_SYM__live 92
#define MRB_SYM__loop 93
#define MRB_SYM_B__map 94
#define MRB_SYM__name 95
#define MRB_SYM_Q__nan 96
#define MRB_SYM__next 97
#define MRB_SYM_Q__nil 98
#define MRB_SYM__opts 99
#define MRB_SYM__plen 100
#define MRB_SYM__push 101
#define MRB_SYM__send 102
#define MRB_SYM__size 103
#define MRB_SYM__sort 104
#define MRB_SYM__stat 105
#define MRB_SYM__step 106
#define MRB_SYM_B__sub 107
#define MRB_SYM__succ 108
#define MRB_SYM__to_a 109
#define MRB_SYM__to_f 110
#define MRB_SYM__to_i 111
#define MRB_SYM__to_s 112
#define MRB_SYM__upto 113
#define MRB_SYM__vals 114
#define MRB_SYM__warn 115
#define MRB_IVSYM__args 116
#define MRB_IVSYM__name 117
#define MRB_SYM__Array 118
#define MRB_SYM__Class 119
#define MRB_SYM__Float 120
#define MRB_SYM__Range 121
#define MRB_SYM___keys 122
#define MRB_SYM__arity 123
#define MRB_SYM__ary_F 124
#define MRB_SYM__ary_T 125
#define MRB_SYM__assoc 126
#define MRB_SYM__begin 127
#define MRB_SYM__block 128
#define MRB_SYM__bytes 129
#define MRB_SYM__cause 130
#define MRB_SYM__chomp 131
#define MRB_SYM_B__chop 132
#define MRB_SYM__class 133
#define MRB_SYM__clear 134
#define MRB_SYM__clone 135
#define MRB_SYM__first 136
#define MRB_SYM__floor 137
#define MRB_SYM__found 138
#define MRB_SYM_B__gsub 139
#define MRB_SYM__index 140
#define MRB_SYM_Q__is_a 141
#define MRB_SYM__merge 142
#define MRB_SYM__other 143
#define MRB_SYM__print 144
#define MRB_SYM__raise 145
#define MRB_SYM__round 146
#define MRB_SYM__shift 147
#define MRB_SYM__slice 148
#define MRB_SYM_B__sort 149
#define MRB_SYM__split 150
#define MRB_SYM__start 151
#define MRB_SYM__state 152
#define MRB_SYM__store 153
#define MRB_SYM__times 154
#define MRB_SYM__Fixnum 155
#define MRB_SYM__Kernel 156
#define MRB_SYM__Module 157
#define MRB_SYM__Object 158
#define MRB_SYM__String 159
#define MRB_SYM__Symbol 160
#define MRB_SYM____id__ 161
#define MRB_SYM_B__chomp 162
#define MRB_SYM__concat 163
#define MRB_SYM__delete 164
#define MRB_SYM__detect 165
#define MRB_SYM__divmod 166
#define MRB_SYM__downto 167
#define MRB_SYM_Q__empty 168
#define MRB_SYM__enable 169
#define MRB_SYM_Q__equal 170
#define MRB_SYM__extend 171
#define MRB_SYM__freeze 172
#define MRB_SYM__ifnone 173
#define MRB_SYM__inject 174
#define MRB_SYM__intern 175
#define MRB_SYM__lambda 176
#define MRB_SYM__length 177
#define MRB_SYM__offset 178
#define MRB_SYM__others 179
#define MRB_SYM__public 180
#define MRB_SYM__rassoc 181
#define MRB_SYM__reduce 182
#define MRB_SYM__rehash 183
#define MRB_SYM__reject 184
#define MRB_SYM__result 185
#define MRB_SYM__rindex 186
#define MRB_SYM__select 187
#define MRB_SYM__string 188
#define MRB_SYM__to_int 189
#define MRB_SYM__to_str 190
#define MRB_SYM__to_sym 191
#define MRB_SYM__upcase 192
#define MRB_SYM_Q__value 193
#define MRB_SYM__values 194
#define MRB_SYM__Integer 195
#define MRB_SYM__Numeric 196
#define MRB_SYM__Warning 197
#define MRB_SYM____merge 198
#define MRB_SYM__collect 199
#define MRB_SYM__default 200
#define MRB_SYM__disable 201
#define MRB_SYM__entries 202
#define MRB_SYM_Q__finite 203
#define MRB_SYM_Q__frozen 204
#define MRB_SYM__getbyte 205
#define MRB_SYM__include 206
#define MRB_SYM__inspect 207
#define MRB_SYM_Q__member 208
#define MRB_SYM__message 209
#define MRB_SYM__pattern 210
#define MRB_SYM__pointer 211
#define MRB_SYM__prepend 212
#define MRB_SYM__private 213
#define MRB_SYM_B__reject 214
#define MRB_SYM__replace 215
#define MRB_SYM__require 216
#define MRB_SYM__reverse 217
#define MRB_SYM_B__select 218
#define MRB_SYM__sep_len 219
#define MRB_SYM__setbyte 220
#define MRB_SYM__to_enum 221
#define MRB_SYM__to_hash 222
#define MRB_SYM__to_proc 223
#define MRB_SYM__unshift 224
#define MRB_SYM_B__upcase 225
#define MRB_SYM__INFINITY 226
#define MRB_SYM__KeyError 227
#define MRB_SYM__NilClass 228
#define MRB_SYM____delete 229
#define MRB_SYM____ensure 230
#define MRB_SYM____except 231
#define MRB_SYM____send__ 232
#define MRB_SYM____svalue 233
#define MRB_SYM__allocate 234
#define MRB_SYM__autoload 235
#define MRB_SYM_Q__between 236
#define MRB_SYM__bytesize 237
#define MRB_SYM_B__collect 238
#define MRB_SYM_E__default 239
#define MRB_SYM__downcase 240
#define MRB_SYM__each_key 241
#define MRB_SYM__extended 242
#define MRB_SYM__find_all 243
#define MRB_SYM_Q__has_key 244
#define MRB_SYM_Q__include 245
#define MRB_SYM__included 246
#define MRB_SYM_Q__kind_of 247
#define MRB_SYM__receiver 248
#define MRB_SYM_B__reverse 249
#define MRB_SYM__self_len 250
#define MRB_SYM__str_each 251
#define MRB_SYM__truncate 252
#define MRB_IVSYM__receiver 253
#define MRB_SYM__Exception 254
#define MRB_SYM__NameError 255
#define MRB_SYM__TrueClass 256
#define MRB_SYM__TypeError 257
#define MRB_SYM____compact 258
#define MRB_SYM____outer__ 259
#define MRB_SYM___sys_fail 260
#define MRB_SYM__ancestors 261
#define MRB_SYM_Q__autoload 262
#define MRB_SYM__backtrace 263
#define MRB_SYM__byteindex 264
#define MRB_SYM__byteslice 265
#define MRB_SYM__const_get 266
#define MRB_SYM__const_set 267
#define MRB_SYM__delete_at 268
#define MRB_SYM_B__downcase 269
#define MRB_SYM__each_byte 270
#define MRB_SYM__each_line 271
#define MRB_SYM__exception 272
#define MRB_SYM_Q__infinite 273
#define MRB_SYM__inherited 274
#define MRB_SYM_Q__iterator 275
#define MRB_SYM__object_id 276
#define MRB_SYM__partition 277
#define MRB_SYM__prepended 278
#define MRB_SYM__protected 279
#define MRB_SYM__separator 280
#define MRB_SYM__Comparable 281
#define MRB_SYM__Enumerable 282
#define MRB_SYM__FalseClass 283
#define MRB_SYM__IndexError 284
#define MRB_SYM__RangeError 285
#define MRB_SYM____case_eqq 286
#define MRB_SYM____num_to_a 287
#define MRB_SYM__byterindex 288
#define MRB_SYM__bytesplice 289
#define MRB_SYM__capitalize 290
#define MRB_SYM__class_eval 291
#define MRB_SYM__deprecated 292
#define MRB_SYM__each_index 293
#define MRB_SYM__each_value 294
#define MRB_SYM_Q__has_value 295
#define MRB_SYM__initialize 296
#define MRB_SYM__step_limit 297
#define MRB_SYM__step_ratio 298
#define MRB_SYM__superclass 299
#define MRB_SYM__BasicObject 300
#define MRB_SYM__FrozenError 301
#define MRB_SYM__RUBY_ENGINE 302
#define MRB_SYM__RegexpError 303
#define MRB_SYM__ScriptError 304
#define MRB_SYM__SyntaxError 305
#define MRB_SYM____svalue_eq 306
#define MRB_SYM__attr_reader 307
#define MRB_SYM__attr_writer 308
#define MRB_SYM_B__capitalize 309
#define MRB_SYM__const_added 310
#define MRB_SYM__deconstruct 311
#define MRB_SYM__module_eval 312
#define MRB_SYM_Q__respond_to 313
#define MRB_SYM_E__step_limit 314
#define MRB_SYM_E__step_ratio 315
#define MRB_SYM__RUBY_VERSION 316
#define MRB_SYM__RuntimeError 317
#define MRB_SYM____ENCODING__ 318
#define MRB_SYM____attached__ 319
#define MRB_SYM____pat_values 320
#define MRB_SYM__alias_method 321
#define MRB_SYM_Q__block_given 322
#define MRB_SYM__default_proc 323
#define MRB_SYM_Q__exclude_end 324
#define MRB_SYM__generational 325
#define MRB_SYM_Q__instance_of 326
#define MRB_SYM__method_added 327
#define MRB_SYM__remove_const 328
#define MRB_SYM__symbol_count 329
#define MRB_SYM__undef_method 330
#define MRB_SYM__ArgumentError 331
#define MRB_SYM__MRUBY_VERSION 332
#define MRB_SYM__NoMemoryError 333
#define MRB_SYM__NoMethodError 334
#define MRB_SYM__StandardError 335
#define MRB_SYM__StopIteration 336
#define MRB_SYM____backtrace__ 337
#define MRB_SYM____classname__ 338
#define MRB_SYM____sub_replace 339
#define MRB_SYM____update_hash 340
#define MRB_SYM__attr_accessor 341
#define MRB_SYM__const_missing 342
#define MRB_SYM_E__default_proc 343
#define MRB_SYM__define_method 344
#define MRB_SYM__extend_object 345
#define MRB_SYM__instance_eval 346
#define MRB_SYM__set_backtrace 347
#define MRB_SYM__LocalJumpError 348
#define MRB_SYM__MRUBY_PLATFORM 349
#define MRB_SYM__MRUBY_REVISION 350
#define MRB_SYM____upto_endless 351
#define MRB_SYM_Q__const_defined 352
#define MRB_SYM__interval_ratio 353
#define MRB_SYM__method_missing 354
#define MRB_SYM__method_removed 355
#define MRB_SYM__paragraph_mode 358
#define MRB_SYM__MRUBY_COPYRIGHT 359
#define MRB_SYM__SystemCallError 360
#define MRB_SYM____const_flags__ 361
#define MRB_SYM_Q____defined_cvar 362
#define MRB_SYM_Q____defined_gvar 363
#define MRB_SYM_Q____defined_ivar 364
#define MRB_SYM__append_features 365
#define MRB_SYM__each_with_index 366
#define MRB_SYM__initialize_copy 367
#define MRB_SYM_E__interval_ratio 368
#define MRB_SYM__malloc_increase 369
#define MRB_SYM_Q__method_defined 370
#define MRB_SYM__module_function 371
#define MRB_SYM__public_constant 374
#define MRB_SYM__FloatDomainError 375
#define MRB_SYM__MRUBY_RELEASE_NO 376
#define MRB_SYM__SystemStackError 377
#define MRB_SYM_Q____defined_const 378
#define MRB_SYM_Q____defined_super 379
#define MRB_SYM_Q____defined_yield 380
#define MRB_SYM__deconstruct_keys 381
#define MRB_SYM__malloc_threshold 382
#define MRB_SYM__method_undefined 383
#define MRB_SYM__prepend_features 388
#define MRB_SYM__private_constant 389
#define MRB_SYM__MRUBY_DESCRIPTION 390
#define MRB_SYM__ZeroDivisionError 391
#define MRB_SYM_Q____defined_method 392
#define MRB_SYM__generational_mode 393
#define MRB_SYM_E__malloc_threshold 394
#define MRB_SYM__MRUBY_RELEASE_DATE 397
#define MRB_SYM__deprecate_constant 398
#define MRB_SYM_E__generational_mode 399
#define MRB_SYM__NotImplementedError 400
#define MRB_SYM__RUBY_ENGINE_VERSION 401
#define MRB_SYM_Q____method_recursive 402
#define MRB_SYM__compare_by_identity 403
#define MRB_SYM__public_class_method 404
#define MRB_SYM_Q__respond_to_missing 405
#define MRB_SYM_Q____defined_method_on 406
#define MRB_SYM_Q__compare_by_identity 407
#define MRB_SYM__dynamic_symbol_count 408
#define MRB_SYM__private_class_method 409
#define MRB_SYM____coerce_step_counter 410
#define MRB_SYM_Q____defined_const_path 411
#define MRB_SYM__NoMatchingPatternError 412
#define MRB_SYM__singleton_method_added 413
#define MRB_SYM__remove_instance_variable 414
#define MRB_SYM__singleton_method_removed 415
#define MRB_SYM__singleton_method_undefined 416
#define MRB_SYM__format 417
#define MRB_SYM__sprintf 418
#define MRB_SYM__DIG 420
#define MRB_SYM__MAX 421
#define MRB_SYM__MIN 422
#define MRB_SYM__gcd 423
#define MRB_SYM__lcm 424
#define MRB_SYM__pow 425
#define MRB_SYM__mask 426
#define MRB_SYM_Q__odd 427
#define MRB_SYM__sqrt 428
#define MRB_SYM__RADIX 429
#define MRB_SYM_Q__even 430
#define MRB_SYM_Q__zero 431
#define MRB_SYM__digits 432
#define MRB_SYM__modulo 433
#define MRB_SYM__EPSILON 434
#define MRB_SYM__MAX_EXP 435
#define MRB_SYM__MIN_EXP 436
#define MRB_SYM__ceildiv 437
#define MRB_SYM_Q__nobits 438
#define MRB_SYM__MANT_DIG 439
#define MRB_SYM_Q__allbits 440
#define MRB_SYM_Q__anybits 441
#define MRB_SYM_Q__integer 442
#define MRB_SYM_Q__nonzero 443
#define MRB_SYM_Q__negative 444
#define MRB_SYM_Q__positive 445
#define MRB_SYM__remainder 446
#define MRB_SYM__MAX_10_EXP 447
#define MRB_SYM__MIN_10_EXP 448
#define MRB_SYM__bit_length 449
#define MRB_SYM__FREE 451
#define MRB_SYM__TOTAL 452
#define MRB_SYM__T_ENV 453
#define MRB_SYM__T_CPTR 454
#define MRB_SYM__T_DATA 455
#define MRB_SYM__T_HASH 456
#define MRB_SYM__T_PROC 457
#define MRB_SYM__T_ARRAY 458
#define MRB_SYM__T_BREAK 459
#define MRB_SYM__T_CLASS 460
#define MRB_SYM__T_FIBER 461
#define MRB_SYM__T_FLOAT 462
#define MRB_SYM__T_RANGE 463
#define MRB_SYM__T_BIGINT 464
#define MRB_SYM__T_ICLASS 465
#define MRB_SYM__T_MODULE 466
#define MRB_SYM__T_OBJECT 467
#define MRB_SYM__T_SCLASS 468
#define MRB_SYM__T_STRING 469
#define MRB_SYM__T_STRUCT 470
#define MRB_SYM__T_COMPLEX 471
#define MRB_SYM__T_INTEGER 472
#define MRB_SYM__T_ISTRUCT 473
#define MRB_SYM__T_RATIONAL 474
#define MRB_SYM__ObjectSpace 475
#define MRB_SYM__T_EXCEPTION 476
#define MRB_SYM__each_object 477
#define MRB_SYM__count_objects 478
#define MRB_SYM__n 479
#define MRB_SYM__at 480
#define MRB_SYM__blk 481
#define MRB_SYM__dig 482
#define MRB_SYM__gen 483
#define MRB_SYM__low 484
#define MRB_SYM__res 485
#define MRB_SYM__row 486
#define MRB_SYM__tmp 487
#define MRB_SYM__arg0 488
#define MRB_SYM__arg1 489
#define MRB_SYM__arg2 490
#define MRB_SYM__arys 491
#define MRB_SYM__elem 492
#define MRB_SYM__fill 493
#define MRB_SYM__high 494
#define MRB_SYM__mode 495
#define MRB_SYM__to_h 496
#define MRB_SYM__uniq 497
#define MRB_SYM____max 498
#define MRB_SYM____min 499
#define MRB_SYM__fetch 500
#define MRB_SYM__group 501
#define MRB_SYM__rfind 502
#define MRB_SYM__union 503
#define MRB_SYM_B__uniq 504
#define MRB_SYM____uniq 505
#define MRB_SYM__append 506
#define MRB_SYM__insert 507
#define MRB_SYM__rotate 508
#define MRB_SYM_B__slice 509
#define MRB_SYM____fetch 510
#define MRB_SYM_B____uniq 511
#define MRB_SYM__bsearch 512
#define MRB_SYM__compact 513
#define MRB_SYM_B__filter 514
#define MRB_SYM__flatten 515
#define MRB_SYM__keep_if 516
#define MRB_SYM__product 517
#define MRB_SYM_B__rotate 518
#define MRB_SYM_B__compact 519
#define MRB_SYM_B__flatten 520
#define MRB_SYM__delete_if 521
#define MRB_SYM__satisfied 522
#define MRB_SYM__transpose 523
#define MRB_SYM__values_at 524
#define MRB_SYM__difference 525
#define MRB_SYM_Q__intersect 526
#define MRB_SYM____fill_exec 527
#define MRB_SYM__combination 528
#define MRB_SYM__permutation 529
#define MRB_SYM__try_convert 530
#define MRB_SYM__column_count 531
#define MRB_SYM__column_index 532
#define MRB_SYM__fetch_values 533
#define MRB_SYM__intersection 534
#define MRB_SYM__reverse_each 535
#define MRB_SYM____combination 536
#define MRB_SYM__bsearch_index 537
#define MRB_SYM__in_lower_half 538
#define MRB_SYM____product_next 539
#define MRB_SYM____fill_parse_arg 540
#define MRB_SYM__normalized_index 541
#define MRB_SYM____normalize_index 542
#define MRB_SYM____combination_init 543
#define MRB_SYM____combination_next 544
#define MRB_SYM____product_generate 545
#define MRB_SYM__repeated_combination 546
#define MRB_SYM__repeated_permutation 547
#define MRB_SYM__Fiber 549
#define MRB_SYM__yield 550
#define MRB_SYM_Q__alive 551
#define MRB_SYM__resume 552
#define MRB_SYM__current 553
#define MRB_SYM__storage 554
#define MRB_SYM_E__storage 555
#define MRB_SYM__transfer 556
#define MRB_SYM__FiberError 557
#define MRB_SYM____storage__ 558
#define MRB_SYM__b 559
#define MRB_SYM__none 560
#define MRB_SYM__pair 561
#define MRB_SYM__level 562
#define MRB_SYM__except 563
#define MRB_SYM__filter 564
#define MRB_SYM__invert 565
#define MRB_SYM_B__merge 566
#define MRB_SYM__update 567
#define MRB_SYM__new_key 568
#define MRB_SYM__each_pair 569
#define MRB_SYM____value_eq 570
#define MRB_SYM__transform_keys 571
#define MRB_SYM_B__transform_keys 572
#define MRB_SYM__transform_values 573
#define MRB_SYM_B__transform_values 574
#define MRB_SYM__c 576
#define MRB_SYM__bi 577
#define MRB_SYM__bs 578
#define MRB_SYM__cp 579
#define MRB_SYM__ei 580
#define MRB_SYM__tr 581
#define MRB_SYM__chr 582
#define MRB_SYM__hex 583
#define MRB_SYM__oct 584
#define MRB_SYM__ord 585
#define MRB_SYM_B__tr 586
#define MRB_SYM__bsiz 587
#define MRB_SYM__dump 588
#define MRB_SYM__line 589
#define MRB_SYM__repl 590
#define MRB_SYM__tr_s 591
#define MRB_SYM__chars 592
#define MRB_SYM__count 593
#define MRB_SYM__dedup 594
#define MRB_SYM__lines 595
#define MRB_SYM__ljust 596
#define MRB_SYM_B__next 597
#define MRB_SYM__rjust 598
#define MRB_SYM__scrub 599
#define MRB_SYM__strip 600
#define MRB_SYM_B__succ 601
#define MRB_SYM_B__tr_s 602
#define MRB_SYM__center 603
#define MRB_SYM__chunks 604
#define MRB_SYM__lstrip 605
#define MRB_SYM__maxlen 606
#define MRB_SYM__rstrip 607
#define MRB_SYM_B__scrub 608
#define MRB_SYM_B__strip 609
#define MRB_SYM____chars 610
#define MRB_SYM____lines 611
#define MRB_SYM____scrub 612
#define MRB_SYM__casecmp 613
#define MRB_SYM_B__delete 614
#define MRB_SYM_B__lstrip 615
#define MRB_SYM_B__rstrip 616
#define MRB_SYM__squeeze 617
#define MRB_SYM_Q__casecmp 618
#define MRB_SYM_B__squeeze 619
#define MRB_SYM__swapcase 620
#define MRB_SYM__after_max 621
#define MRB_SYM__each_char 622
#define MRB_SYM_Q__end_with 623
#define MRB_SYM__exclusive 624
#define MRB_SYM_B__swapcase 625
#define MRB_SYM__codepoints 626
#define MRB_SYM__rpartition 627
#define MRB_SYM_Q__ascii_only 628
#define MRB_SYM_Q__start_with 629
#define MRB_SYM____codepoints 630
#define MRB_SYM__delete_prefix 631
#define MRB_SYM__delete_suffix 632
#define MRB_SYM____scrub_chunks 633
#define MRB_SYM_B__delete_prefix 634
#define MRB_SYM_B__delete_suffix 635
#define MRB_SYM__each_codepoint 636
#define MRB_SYM__append_as_bytes 637
#define MRB_SYM__opt 640
#define MRB_SYM__req 641
#define MRB_SYM__proc 642
#define MRB_SYM__rest 643
#define MRB_SYM__type 644
#define MRB_SYM__curry 645
#define MRB_SYM__nokey 646
#define MRB_SYM__pproc 647
#define MRB_SYM__keyrest 648
#define MRB_SYM_Q__lambda 649
#define MRB_SYM__min_req 650
#define MRB_SYM__noblock 651
#define MRB_SYM__expected 652
#define MRB_SYM__has_rest 653
#define MRB_SYM__new_args 654
#define MRB_SYM__max_arity 655
#define MRB_SYM__given_args 656
#define MRB_SYM__make_curry 657
#define MRB_SYM__parameters 658
#define MRB_SYM__self_arity 659
#define MRB_SYM__source_location 660
#define MRB_SYM__class_exec 662
#define MRB_SYM__subclasses 663
#define MRB_SYM____tmpname__ 664
#define MRB_SYM__module_exec 665
#define MRB_SYM__attached_object 666
#define MRB_SYM_Q__singleton_class 667
#define MRB_SYM__set_temporary_name 668
#define MRB_SYM__tap 669
#define MRB_SYM__then 670
#define MRB_SYM__itself 671
#define MRB_SYM__yield_self 672
#define MRB_SYM__instance_exec 673
#define MRB_SYM__fail 675
#define MRB_SYM__path 676
#define MRB_SYM__label 677
#define MRB_SYM__Thread 678
#define MRB_SYM____bt__ 679
#define MRB_SYM__caller 680
#define MRB_SYM__lineno 681
#define MRB_SYM____idx__ 682
#define MRB_SYM__Location 683
#define MRB_SYM__Backtrace 684
#define MRB_SYM____callee__ 685
#define MRB_SYM____method__ 686
#define MRB_SYM__base_label 687
#define MRB_SYM__absolute_path 688
#define MRB_SYM__caller_locations 689
#define MRB_SYM__backtrace_locations 690
#define MRB_SYM__vs 691
#define MRB_SYM__arg 692
#define MRB_SYM__arr 693
#define MRB_SYM__fib 694
#define MRB_SYM__kwd 695
#define MRB_SYM__zip 696
#define MRB_IVSYM__dst 697
#define MRB_IVSYM__fib 698
#define MRB_IVSYM__kwd 699
#define MRB_IVSYM__obj 700
#define MRB_SYM__argv 701
#define MRB_SYM__curr 702
#define MRB_SYM__enum 703
#define MRB_SYM__feed 704
#define MRB_SYM__init 705
#define MRB_SYM__meth 706
#define MRB_SYM__peek 707
#define MRB_IVSYM__meth 708
#define MRB_IVSYM__proc 709
#define MRB_IVSYM__size 710
#define MRB_SYM__chunk 711
#define MRB_SYM__value 712
#define MRB_SYM___alone 713
#define MRB_SYM__object 714
#define MRB_SYM__rewind 715
#define MRB_SYM__Yielder 716
#define MRB_SYM__element 717
#define MRB_SYM__produce 718
#define MRB_SYM_E__result 719
#define MRB_SYM__enum_for 720
#define MRB_IVSYM__stop_exc 721
#define MRB_SYM__Generator 722
#define MRB_SYM__feedvalue 723
#define MRB_IVSYM__feedvalue 724
#define MRB_IVSYM__lookahead 725
#define MRB_SYM__Enumerator 726
#define MRB_SYM___separator 727
#define MRB_SYM__last_value 728
#define MRB_SYM__with_index 729
#define MRB_SYM__chunk_while 730
#define MRB_SYM__next_values 731
#define MRB_SYM__peek_values 732
#define MRB_SYM__with_object 733
#define MRB_SYM____enumerator_block_call 734
#define MRB_SYM__e2 736
#define MRB_SYM__nv 737
#define MRB_SYM__pat 738
#define MRB_SYM__sum 739
#define MRB_SYM__drop 740
#define MRB_SYM_Q__one 741
#define MRB_SYM__take 742
#define MRB_SYM__cycle 743
#define MRB_SYM_Q__none 744
#define MRB_SYM__tally 745
#define MRB_SYM__grep_v 746
#define MRB_SYM__max_by 747
#define MRB_SYM__min_by 748
#define MRB_SYM__minmax 749
#define MRB_SYM____count 750
#define MRB_SYM__max_cmp 751
#define MRB_SYM__min_cmp 752
#define MRB_SYM__sort_by 753
#define MRB_SYM____minmax 754
#define MRB_SYM__flat_map 755
#define MRB_SYM__group_by 756
#define MRB_SYM_B__sort_by 757
#define MRB_SYM__each_cons 758
#define MRB_SYM__minmax_by 759
#define MRB_SYM__drop_while 760
#define MRB_SYM__each_entry 761
#define MRB_SYM__each_slice 762
#define MRB_SYM__filter_map 763
#define MRB_SYM__find_index 764
#define MRB_SYM__take_while 765
#define MRB_SYM__collect_concat 766
#define MRB_SYM__each_with_object 767
#define MRB_SYM__lz 770
#define MRB_SYM__Lazy 771
#define MRB_SYM__lazy 772
#define MRB_SYM__enums 773
#define MRB_SYM__force 774
#define MRB_SYM__taken 775
#define MRB_SYM__dropped 776
#define MRB_SYM__yielder 777
#define MRB_SYM__dropping 778
#define MRB_SYM__tap_each 779
#define MRB_SYM_Q__cover 781
#define MRB_SYM_Q__overlap 782
#define MRB_SYM__self_end 783
#define MRB_SYM__other_end 784
#define MRB_SYM__self_excl 785
#define MRB_SYM__other_excl 786
#define MRB_SYM__self_begin 787
#define MRB_SYM__other_begin 788
#define MRB_SYM_Q____empty_range 789
#define MRB_SYM__clamp 791
#define MRB_SYM__kw 793
#define MRB_SYM__ret 794
#define MRB_SYM__field 795
#define MRB_SYM__Struct 796
#define MRB_SYM____to_h 797
#define MRB_SYM__members 798
#define MRB_SYM____members__ 799
#define MRB_SYM__keyword_init 800
#define MRB_SYM_Q__keyword_init 801
#define MRB_IVSYM____keyword_init__ 802
#define MRB_SYM____struct_init_fwd 803
#define MRB_SYM__pack 805
#define MRB_SYM__unpack 806
#define MRB_SYM__unpack1 807
#define MRB_SYM__E 808
#define MRB_SYM__PI 809
#define MRB_SYM__cos 810
#define MRB_SYM__erf 811
#define MRB_SYM__exp 812
#define MRB_SYM__log 813
#define MRB_SYM__sin 814
#define MRB_SYM__tan 815
#define MRB_SYM__Math 816
#define MRB_SYM__acos 817
#define MRB_SYM__asin 818
#define MRB_SYM__atan 819
#define MRB_SYM__cbrt 820
#define MRB_SYM__cosh 821
#define MRB_SYM__erfc 822
#define MRB_SYM__log2 823
#define MRB_SYM__sinh 824
#define MRB_SYM__tanh 825
#define MRB_SYM__acosh 826
#define MRB_SYM__asinh 827
#define MRB_SYM__atan2 828
#define MRB_SYM__atanh 829
#define MRB_SYM__expm1 830
#define MRB_SYM__frexp 831
#define MRB_SYM__hypot 832
#define MRB_SYM__ldexp 833
#define MRB_SYM__log10 834
#define MRB_SYM__log1p 835
#define MRB_SYM__DomainError 836
#define MRB_SYM__tag 837
#define MRB_IVSYM__tag 838
#define MRB_SYM__catch 839
#define MRB_SYM__throw 840
#define MRB_IVSYM__value 841
#define MRB_SYM__UncaughtThrowError 842
#define MRB_SYM__methods 844
#define MRB_SYM__nesting 845
#define MRB_SYM__constants 846
#define MRB_SYM__public_send 847
#define MRB_SYM__remove_method 848
#define MRB_SYM__public_methods 849
#define MRB_SYM__class_variables 850
#define MRB_SYM__local_variables 851
#define MRB_SYM__private_methods 852
#define MRB_SYM__singleton_class 853
#define MRB_SYM__global_variables 854
#define MRB_SYM__included_modules 855
#define MRB_SYM__instance_methods 856
#define MRB_SYM__protected_methods 857
#define MRB_SYM__singleton_methods 858
#define MRB_SYM__class_variable_get 859
#define MRB_SYM__class_variable_set 860
#define MRB_SYM__instance_variables 861
#define MRB_SYM__instance_variable_get 862
#define MRB_SYM__instance_variable_set 863
#define MRB_SYM__remove_class_variable 864
#define MRB_SYM_Q__public_method_defined 865
#define MRB_SYM_Q__class_variable_defined 866
#define MRB_SYM__define_singleton_method 867
#define MRB_SYM_Q__private_method_defined 868
#define MRB_SYM__public_instance_methods 869
#define MRB_SYM__private_instance_methods 870
#define MRB_SYM_Q__protected_method_defined 871
#define MRB_SYM_Q__instance_variable_defined 872
#define MRB_SYM__protected_instance_methods 873
#define MRB_SYM__undefined_instance_methods 874
#define MRB_SYM__m 875
#define MRB_SYM__bind 876
#define MRB_SYM___name 877
#define MRB_SYM___proc 878
#define MRB_SYM___recv 879
#define MRB_SYM__owner 880
#define MRB_SYM__Method 881
#define MRB_SYM___klass 882
#define MRB_SYM___owner 883
#define MRB_SYM__method 884
#define MRB_SYM__unbind 885
#define MRB_SYM__bind_call 886
#define MRB_SYM__super_method 887
#define MRB_SYM__UnboundMethod 888
#define MRB_SYM__instance_method 889
#define MRB_SYM__singleton_method 890
#define MRB_SYM__public_instance_method 891
#define MRB_SYM__pc 893
#define MRB_SYM__env 894
#define MRB_SYM__recv 895
#define MRB_SYM__Binding 896
#define MRB_SYM__binding 897
#define MRB_SYM__TOPLEVEL_BINDING 898
#define MRB_SYM__local_variable_get 899
#define MRB_SYM__local_variable_set 900
#define MRB_SYM_Q__local_variable_defined 901
#define MRB_SYM__eval 902
#endif


/*
 * Where `mrb_intern_lit` is allowed for symbol interning, it is directly
 * replaced by the symbol ID using the following macros.
 *
 *   MRB_OPSYM(xor)  //=> ^      (Operator)
 *   MRB_GVSYM(xor)  //=> $xor   (Global Variable)
 *   MRB_CVSYM(xor)  //=> @@xor  (Class Variable)
 *   MRB_IVSYM(xor)  //=> @xor   (Instance Variable)
 *   MRB_SYM_B(xor)  //=> xor!   (Method with Bang)
 *   MRB_SYM_Q(xor)  //=> xor?   (Method with Question mark)
 *   MRB_SYM_E(xor)  //=> xor=   (Method with Equal)
 *   MRB_SYM(xor)    //=> xor    (Word characters)
 *
 * For `MRB_OPSYM`, specify the names corresponding to operators (see
 * `MRuby::Presym::OPERATORS` in `lib/mruby/presym.rb` for the names that
 * can be specified for it). Other than that, describe only word characters
 * excluding leading and ending punctuation.
 *
 * These macros are expanded to compile-time integer constants.
 */

#define MRB_OPSYM(name) MRB_OPSYM__##name
#define MRB_GVSYM(name) MRB_GVSYM__##name
#define MRB_CVSYM(name) MRB_CVSYM__##name
#define MRB_IVSYM(name) MRB_IVSYM__##name
#define MRB_SYM_B(name) MRB_SYM_B__##name
#define MRB_SYM_Q(name) MRB_SYM_Q__##name
#define MRB_SYM_E(name) MRB_SYM_E__##name
#define MRB_SYM(name) MRB_SYM__##name

/* backward compatibility: _2 variants accept but ignore mrb_state* */
#define MRB_OPSYM_2(mrb, name) MRB_OPSYM(name)
#define MRB_GVSYM_2(mrb, name) MRB_GVSYM(name)
#define MRB_CVSYM_2(mrb, name) MRB_CVSYM(name)
#define MRB_IVSYM_2(mrb, name) MRB_IVSYM(name)
#define MRB_SYM_B_2(mrb, name) MRB_SYM_B(name)
#define MRB_SYM_Q_2(mrb, name) MRB_SYM_Q(name)
#define MRB_SYM_E_2(mrb, name) MRB_SYM_E(name)
#define MRB_SYM_2(mrb, name) MRB_SYM(name)

#define MRB_PRESYM_DEFINE_VAR_AND_INITER(name, size, ...)                     \
  static const mrb_sym name[] = {__VA_ARGS__};

#define MRB_PRESYM_INIT_SYMBOLS(mrb, name) (void)(mrb)

/* use MRB_SYM() for E_RUNTIME_ERROR etc. */
#undef MRB_ERROR_SYM
#define MRB_ERROR_SYM(sym) MRB_SYM(sym)

#endif  /* !MRB_PRESYM_SCANNING */


#endif

#if 0
/* memcpy and memset does not work with gdb reverse-next on my box */
/* use naive memcpy and memset instead */
#undef memcpy
#undef memset
static void*
mrbmemcpy(void *dst, const void *src, size_t n)
{
  char *d = (char*)dst;
  const char *s = (const char*)src;
  while (n--)
    *d++ = *s++;
  return d;
}
#define memcpy(a,b,c) mrbmemcpy(a,b,c)

static void*
mrbmemset(void *s, int c, size_t n)
{
  char *t = (char*)s;
  while (n--)
    *t++ = c;
  return s;
}
#define memset(a,b,c) mrbmemset(a,b,c)
#endif

#define mrb_int_hash_func(mrb,key) (uint32_t)((key)^((key)<<2)^((key)>>2))

#define MRB_UNIQNAME(name)         MRB_UNIQNAME_1(name, __LINE__)
#define MRB_UNIQNAME_1(name, line) MRB_UNIQNAME_2(name, line)
#define MRB_UNIQNAME_2(name, line) name##line

MRB_END_DECL


/* ======== mruby/array.h ======== */
/**
** @file mruby/array.h - Array class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_ARRAY_H

// #include "common.h" - in amalgam

/*
 * Array class
 */
MRB_BEGIN_DECL

typedef struct mrb_shared_array {
  int refcnt;
  mrb_ssize len;
  mrb_value *ptr;
} mrb_shared_array;

/* On 32-bit platforms whose ABI gives 8-byte members 8-byte alignment
   (ARM, MIPS, xtensa, ...), an embedded mrb_value array forces 8-byte
   alignment of the inner union, padding the heap-form layout and
   inflating struct size past the 5-word RVALUE limit.  Disable embedding
   whenever mrb_value contains an 8-byte aligned member: nan-boxing
   (uint64_t), or no-boxing with int64_t/double inside the union. */
#if defined(MRB_32BIT) && \
    (defined(MRB_NAN_BOXING) || \
     (defined(MRB_NO_BOXING) && \
      (!defined(MRB_USE_FLOAT32) || defined(MRB_INT64)))) && \
    !defined(MRB_ARY_NO_EMBED)
# define MRB_ARY_NO_EMBED
#endif

#ifdef MRB_ARY_NO_EMBED
# define MRB_ARY_EMBED_LEN_MAX 0
#else
# define MRB_ARY_EMBED_LEN_MAX ((mrb_int)(sizeof(void*)*3/sizeof(mrb_value)))
mrb_static_assert(MRB_ARY_EMBED_LEN_MAX > 0, "MRB_ARY_EMBED_LEN_MAX > 0");
#endif

struct RArray {
  MRB_OBJECT_HEADER;
  union {
    struct {
      mrb_ssize len;
      union {
        mrb_ssize capa;
        mrb_shared_array *shared;
      } aux;
      mrb_value *ptr;
    } heap;
#ifndef MRB_ARY_NO_EMBED
    mrb_value ary[MRB_ARY_EMBED_LEN_MAX];
#endif
  } as;
};

#define mrb_ary_ptr(v)    ((struct RArray*)(mrb_ptr(v)))
#define mrb_ary_value(p)  mrb_obj_value((void*)(p))
#define RARRAY(v)  ((struct RArray*)(mrb_ptr(v)))

#ifdef MRB_ARY_NO_EMBED
#define ARY_EMBED_P(a) 0
#define ARY_UNSET_EMBED_FLAG(a) (void)0
#define ARY_EMBED_LEN(a) 0
#define ARY_SET_EMBED_LEN(a,len) (void)0
#define ARY_EMBED_PTR(a) ((mrb_value*)NULL)
#else
#define MRB_ARY_EMBED_MASK  7
#define ARY_EMBED_P(a) ((a)->flags & MRB_ARY_EMBED_MASK)
#define ARY_UNSET_EMBED_FLAG(a) ((a)->flags &= ~(MRB_ARY_EMBED_MASK))
#define ARY_EMBED_LEN(a) ((mrb_int)(((a)->flags & MRB_ARY_EMBED_MASK) - 1))
#define ARY_SET_EMBED_LEN(a,len) ((a)->flags = ((a)->flags&~MRB_ARY_EMBED_MASK) | ((uint32_t)(len) + 1))
#define ARY_EMBED_PTR(a) ((a)->as.ary)
#endif

#define ARY_LEN(a) (ARY_EMBED_P(a)?ARY_EMBED_LEN(a):(mrb_int)(a)->as.heap.len)
#define ARY_PTR(a) (ARY_EMBED_P(a)?ARY_EMBED_PTR(a):(a)->as.heap.ptr)
#define RARRAY_LEN(a) ARY_LEN(RARRAY(a))
#define RARRAY_PTR(a) ARY_PTR(RARRAY(a))
#define RARRAY_GETMEM(a, ptr, len) ARY_GETMEM(RARRAY(a), ptr, len)
#define ARY_SET_LEN(a,n) do {\
  if (ARY_EMBED_P(a)) {\
    mrb_assert((n) <= MRB_ARY_EMBED_LEN_MAX); \
    ARY_SET_EMBED_LEN(a,n);\
  }\
  else\
    (a)->as.heap.len = (n);\
} while (0)
#define ARY_CAPA(a) (ARY_EMBED_P(a)?MRB_ARY_EMBED_LEN_MAX:(a)->as.heap.aux.capa)
#define MRB_ARY_SHARED      256
#define ARY_SHARED_P(a) ((a)->flags & MRB_ARY_SHARED)
#define ARY_SET_SHARED_FLAG(a) ((a)->flags |= MRB_ARY_SHARED)
#define ARY_UNSET_SHARED_FLAG(a) ((a)->flags &= ~MRB_ARY_SHARED)
#define ARY_GETMEM(a, ptr, len) do { \
  struct RArray *MRB_UNIQNAME(_a_) = (a); \
  if (ARY_EMBED_P(MRB_UNIQNAME(_a_))) { \
    (len) = ARY_EMBED_LEN(MRB_UNIQNAME(_a_)); \
    (ptr) = ARY_EMBED_PTR(MRB_UNIQNAME(_a_)); \
  } \
  else { \
    (len) = MRB_UNIQNAME(_a_)->as.heap.len; \
    (ptr) = MRB_UNIQNAME(_a_)->as.heap.ptr; \
  } \
} while (0)

MRB_API void mrb_ary_modify(mrb_state*, struct RArray*);
MRB_API mrb_value mrb_ary_dup(mrb_state*, mrb_value ary);
MRB_API mrb_value mrb_ary_make_shared_copy(mrb_state*, mrb_value ary);
MRB_API mrb_value mrb_ary_new_capa(mrb_state*, mrb_int);

/*
 * Initializes a new array.
 *
 * Equivalent to:
 *
 *      Array.new
 *
 * @param mrb The mruby state reference.
 * @return The initialized array.
 */
MRB_API mrb_value mrb_ary_new(mrb_state *mrb);

/*
 * Initializes a new array with initial values
 *
 * Equivalent to:
 *
 *      Array[value1, value2, ...]
 *
 * @param mrb The mruby state reference.
 * @param size The number of values.
 * @param vals The actual values.
 * @return The initialized array.
 */
MRB_API mrb_value mrb_ary_new_from_values(mrb_state *mrb, mrb_int size, const mrb_value *vals);

/*
 * Initializes a new array with two initial values
 *
 * Equivalent to:
 *
 *      Array[car, cdr]
 *
 * @param mrb The mruby state reference.
 * @param car The first value.
 * @param cdr The second value.
 * @return The initialized array.
 */
MRB_API mrb_value mrb_assoc_new(mrb_state *mrb, mrb_value car, mrb_value cdr);

/*
 * Concatenate two arrays. The target array will be modified
 *
 * Equivalent to:
 *      ary.concat(other)
 *
 * @param mrb The mruby state reference.
 * @param self The target array.
 * @param other The array that will be concatenated to self.
 */
MRB_API void mrb_ary_concat(mrb_state *mrb, mrb_value self, mrb_value other);

/*
 * Create an array from the input. It tries calling to_a on the
 * value. If value does not respond to that, it creates a new
 * array with just this value.
 *
 * @param mrb The mruby state reference.
 * @param value The value to change into an array.
 * @return An array representation of value.
 */
MRB_API mrb_value mrb_ary_splat(mrb_state *mrb, mrb_value value);

/*
 * Pushes value into array.
 *
 * Equivalent to:
 *
 *      ary << value
 *
 * @param mrb The mruby state reference.
 * @param ary The array in which the value will be pushed
 * @param value The value to be pushed into array
 */
MRB_API void mrb_ary_push(mrb_state *mrb, mrb_value array, mrb_value value);

/*
 * Pops the last element from the array.
 *
 * Equivalent to:
 *
 *      ary.pop
 *
 * @param mrb The mruby state reference.
 * @param ary The array from which the value will be popped.
 * @return The popped value.
 */
MRB_API mrb_value mrb_ary_pop(mrb_state *mrb, mrb_value ary);

/*
 * Sets a value on an array at the given index
 *
 * Equivalent to:
 *
 *      ary[n] = val
 *
 * @param mrb The mruby state reference.
 * @param ary The target array.
 * @param n The array index being referenced.
 * @param val The value being set.
 */
MRB_API void mrb_ary_set(mrb_state *mrb, mrb_value ary, mrb_int n, mrb_value val);

/*
 * Replace the array with another array
 *
 * Equivalent to:
 *
 *      ary.replace(other)
 *
 * @param mrb The mruby state reference
 * @param self The target array.
 * @param other The array to replace it with.
 */
MRB_API void mrb_ary_replace(mrb_state *mrb, mrb_value self, mrb_value other);

/*
 * Unshift many values into an array
 *
 * Equivalent to:
 *
 *      ary.unshift(*argv)
 *
 * @param mrb The mruby state reference.
 * @param self The target array.
 * @param argc The number of values to unshift.
 * @param argv The values to unshift.
 */
MRB_API mrb_value mrb_ary_unshift_values(mrb_state *mrb, mrb_value self, mrb_int argc, const mrb_value argv[]);

/*
 * Unshift an element into the array
 *
 * Equivalent to:
 *
 *     ary.unshift(item)
 *
 * @param mrb The mruby state reference.
 * @param self The target array.
 * @param item The item to unshift.
 */
MRB_API mrb_value mrb_ary_unshift(mrb_state *mrb, mrb_value self, mrb_value item);

/*
 * Get nth element in the array
 *
 * Equivalent to:
 *
 *     ary[offset]
 *
 * @param ary The target array.
 * @param offset The element position (negative counts from the tail).
 */
MRB_API mrb_value mrb_ary_entry(mrb_value ary, mrb_int offset);
#define mrb_ary_ref(mrb, ary, n) mrb_ary_entry(ary, n)

/*
 * Replace subsequence of an array.
 *
 * Equivalent to:
 *
 *      ary[head, len] = rpl
 *
 * @param mrb The mruby state reference.
 * @param self The array from which the value will be partiality replaced.
 * @param head Beginning position of a replacement subsequence.
 * @param len Length of a replacement subsequence.
 * @param rpl The array of replacement elements.
 *            It is possible to pass `mrb_undef_value()` instead of an empty array.
 * @return The receiver array.
 */
MRB_API mrb_value mrb_ary_splice(mrb_state *mrb, mrb_value self, mrb_int head, mrb_int len, mrb_value rpl);

/*
 * Shifts the first element from the array.
 *
 * Equivalent to:
 *
 *      ary.shift
 *
 * @param mrb The mruby state reference.
 * @param self The array from which the value will be shifted.
 * @return The shifted value.
 */
MRB_API mrb_value mrb_ary_shift(mrb_state *mrb, mrb_value self);

/*
 * Removes all elements from the array
 *
 * Equivalent to:
 *
 *      ary.clear
 *
 * @param mrb The mruby state reference.
 * @param self The target array.
 * @return self
 */
MRB_API mrb_value mrb_ary_clear(mrb_state *mrb, mrb_value self);

/*
 * Join the array elements together in a string
 *
 * Equivalent to:
 *
 *      ary.join(sep="")
 *
 * @param mrb The mruby state reference.
 * @param ary The target array
 * @param sep The separator, can be NULL
 */
MRB_API mrb_value mrb_ary_join(mrb_state *mrb, mrb_value ary, mrb_value sep);

/*
 * Update the capacity of the array
 *
 * @param mrb The mruby state reference.
 * @param ary The target array.
 * @param new_len The new capacity of the array
 */
MRB_API mrb_value mrb_ary_resize(mrb_state *mrb, mrb_value ary, mrb_int new_len);


MRB_END_DECL


/* ======== mruby/string.h ======== */
/**
** @file mruby/string.h - String class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_STRING_H

// #include "common.h" - in amalgam

/**
 * String class
 */
MRB_BEGIN_DECL

extern const char mrb_digitmap[];

#define RSTRING_EMBED_LEN_MAX \
  ((mrb_int)(sizeof(void*) * 3 + sizeof(void*) - 32 / CHAR_BIT - 1))

struct RString {
  MRB_OBJECT_HEADER;
  union {
    struct {
      mrb_ssize len;
      union {
        mrb_ssize capa;
        struct mrb_shared_string *shared;
        struct RString *fshared;
      } aux;
      char *ptr;
    } heap;
  } as;
};
struct RStringEmbed {
  MRB_OBJECT_HEADER;
  char ary[RSTRING_EMBED_LEN_MAX+1];
};

#define RSTR_SET_TYPE(s, type) ((s)->flags = ((s)->flags & ~(MRB_STR_TYPE_MASK|MRB_STR_EMBED_LEN_MASK)) | MRB_STR_##type)

#define MRB_STR_NORMAL    0
#define MRB_STR_SHARED    1
#define MRB_STR_FSHARED   2
#define MRB_STR_NOFREE    4
#define MRB_STR_EMBED     8
#define MRB_STR_TYPE_MASK 15

/* The four fields the flags word carries, in the order they sit in it:

     bit 0-3    the type, spelled by the MRB_STR_* words above
     bit 4-8    the embedded length
     bit 9-10   the coderange
     bit 11-12  the encoding index
     bit 13-19  free

   The order is the one that leaves what is free in a single run rather than in
   pieces, and puts the field likeliest to widen at the top of what is used. A
   field that widens from the top takes the free bits above it, which is a
   change to its own MRB_STR_*_BITS and nothing else; a field that widens
   anywhere else pushes every field above it along. Of the two that can widen
   it is the encoding index that is expected to first, since a build carrying
   more than the four encodings two bits name is what this field is here to
   allow. The embedded length is the other, and only where sizeof(void*) grows
   to 16: RSTRING_EMBED_LEN_MAX is 11 on 32-bit and 27 on 64-bit, both of which
   five bits hold. */
#define MRB_STR_EMBED_LEN_SHIFT 4
#define MRB_STR_EMBED_LEN_BITS 5
#define MRB_STR_EMBED_LEN_MASK (((1 << MRB_STR_EMBED_LEN_BITS) - 1) << MRB_STR_EMBED_LEN_SHIFT)

/* Where in the flags word the coderange sits. Its four answers are exclusive,
   so two bits spell every one of them and spell nothing else. */
#define MRB_STR_CODERANGE_SHIFT 9
#define MRB_STR_CODERANGE_BITS 2
#define MRB_STR_CODERANGE_MASK (((1 << MRB_STR_CODERANGE_BITS) - 1) << MRB_STR_CODERANGE_SHIFT)

/* Where in the flags word the encoding index sits. Two bits name four
   encodings, which is more than the two a build carries now; widening them is
   for whenever a third is carried. */
#define MRB_STR_ENCODING_SHIFT 11
#define MRB_STR_ENCODING_BITS 2
#define MRB_STR_ENCODING_MASK (((1 << MRB_STR_ENCODING_BITS) - 1) << MRB_STR_ENCODING_SHIFT)

#define RSTR_EMBED_P(s) ((s)->flags & MRB_STR_EMBED)
#define RSTR_SET_EMBED_FLAG(s) ((s)->flags |= MRB_STR_EMBED)
/* The length is shifted in without being masked to the field's width, unlike
   the coderange and the encoding index, and that is what a length wants: it is
   read at run time, so a mask is an instruction on every write rather than
   something a constant folds away. What the field needs of it is said here
   instead, the way ARY_SET_LEN says it in mruby/array.h. */
#define RSTR_SET_EMBED_LEN(s, n) do {\
  size_t tmp_n = (n);\
  mrb_assert(tmp_n <= (size_t)RSTRING_EMBED_LEN_MAX);\
  (s)->flags &= ~MRB_STR_EMBED_LEN_MASK;\
  (s)->flags |= (tmp_n) << MRB_STR_EMBED_LEN_SHIFT;\
} while (0)
#define RSTR_SET_LEN(s, n) do {\
  if (RSTR_EMBED_P(s)) {\
    RSTR_SET_EMBED_LEN((s),(n));\
  }\
  else {\
    (s)->as.heap.len = (mrb_ssize)(n);\
  }\
} while (0)
#define RSTR_EMBED_PTR(s) (((struct RStringEmbed*)(s))->ary)
#define RSTR_EMBED_LEN(s)\
  (mrb_int)(((s)->flags & MRB_STR_EMBED_LEN_MASK) >> MRB_STR_EMBED_LEN_SHIFT)
#define RSTR_EMBEDDABLE_P(len) ((len) <= RSTRING_EMBED_LEN_MAX)

#define RSTR_PTR(s) ((RSTR_EMBED_P(s)) ? RSTR_EMBED_PTR(s) : (s)->as.heap.ptr)
#define RSTR_LEN(s) ((RSTR_EMBED_P(s)) ? RSTR_EMBED_LEN(s) : (s)->as.heap.len)
#define RSTR_CAPA(s) (RSTR_EMBED_P(s) ? RSTRING_EMBED_LEN_MAX : (s)->as.heap.aux.capa)

#define RSTR_SHARED_P(s) ((s)->flags & MRB_STR_SHARED)
#define RSTR_FSHARED_P(s) ((s)->flags & MRB_STR_FSHARED)
#define RSTR_NOFREE_P(s) ((s)->flags & MRB_STR_NOFREE)

/* What reading the bytes as the encoding they carry has come back with: not
   asked yet, nothing but ASCII, read whole and sound, or read and found
   broken. The four are exclusive and cover every answer there is, so a string
   keeps one of them rather than a flag per answer. UNKNOWN is 0, which is what
   a fresh string is already filled with. */
#define MRB_STR_CODERANGE_UNKNOWN 0
#define MRB_STR_CODERANGE_7BIT    1
#define MRB_STR_CODERANGE_VALID   2
#define MRB_STR_CODERANGE_BROKEN  3

#ifdef MRB_UTF8_STRING
/* The answer read back is the field as it stands: the four are numbered 0..3
   and the field is two bits wide, so every value it can hold names one of
   them. That is what a field buys over a bit per answer, where a combination
   nothing writes had to be given a reading anyway.

   An answer is masked to the field's width on the way in, as an encoding index
   is, so a fifth one lands wrong rather than reaching the bits beside it. Here
   those bits are the encoding index rather than free ones, so an unmasked
   write would not merely be a wrong answer: it would have the bytes read as
   another encoding. What is written is one of the four either way, spelled
   outright or read back out of another string's field, so nothing is left of
   this at -O3. */
# define RSTR_CODERANGE(s) \
  (((s)->flags & MRB_STR_CODERANGE_MASK) >> MRB_STR_CODERANGE_SHIFT)
#else
/* A build that indexes by byte hands every byte back as a character and asks
   the bytes nothing, so every string in it stands where 7BIT stands and there
   is nothing to record. */
# define RSTR_CODERANGE(s) MRB_STR_CODERANGE_7BIT
#endif

/* The encoding a string's bytes are read as, named as an index into the set of
   encodings the build carries. Index 0 is that build's default, which is what
   a string that says nothing else holds: the literals the parser hands over,
   the strings numbers and times spell themselves with. The zero a fresh string
   is filled with therefore already says the default, and the path every string
   is made on stores nothing.

   A build without MRB_UTF8_STRING carries no UTF-8, so it names none: writing
   the name there is a compile error rather than a quiet no-op. Such a build
   still tells a byte-read string from a default one, since String#b and
   Integer#chr mark one there too. */
#define MRB_STR_ENCODING_DEFAULT 0
#define MRB_STR_ENCODING_BINARY  1
#ifdef MRB_UTF8_STRING
# define MRB_STR_ENCODING_UTF8   MRB_STR_ENCODING_DEFAULT
#endif

#define RSTR_ENCODING(s) \
  (((s)->flags & MRB_STR_ENCODING_MASK) >> MRB_STR_ENCODING_SHIFT)
#define RSTR_BINARY_P(s) (RSTR_ENCODING(s) == MRB_STR_ENCODING_BINARY)
/* Whether a character index into this string is already a byte index: every
   byte of it stands for a character of its own. That is so where the bytes are
   nothing but ASCII, and so where they are read as bytes to begin with. The
   two arrive at it from different sides, which is why this is derived from
   what the string carries rather than carried alongside it. */
#define RSTR_SINGLE_BYTE_P(s) \
  (RSTR_CODERANGE(s) == MRB_STR_CODERANGE_7BIT || RSTR_BINARY_P(s))

/* Writing either field is in mruby/internal.h. What is read back here is what
   the bytes were found to be; what is written there is a claim about them,
   which only what can make good on it should be spelling. */

/**
 * Returns a pointer from a Ruby string
 */
#define mrb_str_ptr(s)       ((struct RString*)(mrb_ptr(s)))
#define RSTRING(s)           mrb_str_ptr(s)
#define RSTRING_PTR(s)       RSTR_PTR(RSTRING(s))
#define RSTRING_EMBED_LEN(s) RSTR_EMBED_LEN(RSTRING(s))
#define RSTRING_LEN(s)       RSTR_LEN(RSTRING(s))
#define RSTRING_CAPA(s)      RSTR_CAPA(RSTRING(s))
#define RSTRING_END(s)       (RSTRING_PTR(s) + RSTRING_LEN(s))
#define RSTRING_CSTR(mrb,s)  mrb_string_cstr(mrb, s)

MRB_API void mrb_str_modify(mrb_state *mrb, struct RString *s);

/**
 * Finds the index of a substring in a string
 */
MRB_API mrb_int mrb_str_index(mrb_state *mrb, mrb_value str, const char *p, mrb_int len, mrb_int offset);
#define mrb_str_index_lit(mrb, str, lit, off) mrb_str_index(mrb, str, lit, mrb_strlen_lit(lit), off);

/**
 * Appends self to other. Returns self as a concatenated string.
 *
 *
 * Example:
 *
 *     int
 *     main(int argc,
 *          char **argv)
 *     {
 *       // Variable declarations.
 *       mrb_value str1;
 *       mrb_value str2;
 *
 *       mrb_state *mrb = mrb_open();
 *       if (!mrb)
 *       {
 *          // handle error
 *       }
 *
 *       // Creates new Ruby strings.
 *       str1 = mrb_str_new_lit(mrb, "abc");
 *       str2 = mrb_str_new_lit(mrb, "def");
 *
 *       // Concatenates str2 to str1.
 *       mrb_str_concat(mrb, str1, str2);
 *
 *       // Prints new Concatenated Ruby string.
 *       mrb_p(mrb, str1);
 *
 *       mrb_close(mrb);
 *       return 0;
 *     }
 *
 * Result:
 *
 *     => "abcdef"
 *
 * @param mrb The current mruby state.
 * @param self String to concatenate.
 * @param other String to append to self.
 * @return [mrb_value] Returns a new String appending other to self.
 */
MRB_API void mrb_str_concat(mrb_state *mrb, mrb_value self, mrb_value other);

/**
 * Adds two strings together.
 *
 *
 * Example:
 *
 *     int
 *     main(int argc,
 *          char **argv)
 *     {
 *       // Variable declarations.
 *       mrb_value a;
 *       mrb_value b;
 *       mrb_value c;
 *
 *       mrb_state *mrb = mrb_open();
 *       if (!mrb)
 *       {
 *          // handle error
 *       }
 *
 *       // Creates two Ruby strings from the passed in C strings.
 *       a = mrb_str_new_lit(mrb, "abc");
 *       b = mrb_str_new_lit(mrb, "def");
 *
 *       // Prints both C strings.
 *       mrb_p(mrb, a);
 *       mrb_p(mrb, b);
 *
 *       // Concatenates both Ruby strings.
 *       c = mrb_str_plus(mrb, a, b);
 *
 *       // Prints new Concatenated Ruby string.
 *       mrb_p(mrb, c);
 *
 *       mrb_close(mrb);
 *       return 0;
 *     }
 *
 *
 * Result:
 *
 *     => "abc"  # First string
 *     => "def"  # Second string
 *     => "abcdef" # First & Second concatenated.
 *
 * @param mrb The current mruby state.
 * @param a First string to concatenate.
 * @param b Second string to concatenate.
 * @return [mrb_value] Returns a new String containing a concatenated to b.
 */
MRB_API mrb_value mrb_str_plus(mrb_state *mrb, mrb_value a, mrb_value b);

/**
 * Converts pointer into a Ruby string.
 *
 * @param mrb The current mruby state.
 * @param p The pointer to convert to Ruby string.
 * @return [mrb_value] Returns a new Ruby String.
 */
MRB_API mrb_value mrb_ptr_to_str(mrb_state *mrb, void *p);

/**
 * Returns an object as a Ruby string.
 *
 * @param mrb The current mruby state.
 * @param obj An object to return as a Ruby string.
 * @return [mrb_value] An object as a Ruby string.
 */
MRB_API mrb_value mrb_obj_as_string(mrb_state *mrb, mrb_value obj);

/**
 * Resizes the string's length. Returns the amount of characters
 * in the specified by len.
 *
 * Example:
 *
 *     int
 *     main(int argc,
 *          char **argv)
 *     {
 *         // Variable declaration.
 *         mrb_value str;
 *
 *         mrb_state *mrb = mrb_open();
 *         if (!mrb)
 *         {
 *            // handle error
 *         }
 *         // Creates a new string.
 *         str = mrb_str_new_lit(mrb, "Hello, world!");
 *         // Returns 5 characters of
 *         mrb_str_resize(mrb, str, 5);
 *         mrb_p(mrb, str);
 *
 *         mrb_close(mrb);
 *         return 0;
 *      }
 *
 * Result:
 *
 *      => "Hello"
 *
 * @param mrb The current mruby state.
 * @param str The Ruby string to resize.
 * @param len The length.
 * @return [mrb_value] An object as a Ruby string.
 */
MRB_API mrb_value mrb_str_resize(mrb_state *mrb, mrb_value str, mrb_int len);

/**
 * Returns a sub string.
 *
 * Example:
 *
 *     int
 *     main(int argc,
 *     char const **argv)
 *     {
 *       // Variable declarations.
 *       mrb_value str1;
 *       mrb_value str2;
 *
 *       mrb_state *mrb = mrb_open();
 *       if (!mrb)
 *       {
 *         // handle error
 *       }
 *       // Creates new string.
 *       str1 = mrb_str_new_lit(mrb, "Hello, world!");
 *       // Returns a sub-string within the range of 0..2
 *       str2 = mrb_str_substr(mrb, str1, 0, 2);
 *
 *       // Prints sub-string.
 *       mrb_p(mrb, str2);
 *
 *       mrb_close(mrb);
 *       return 0;
 *     }
 *
 * Result:
 *
 *     => "He"
 *
 * @param mrb The current mruby state.
 * @param str Ruby string.
 * @param beg The beginning point of the sub-string.
 * @param len The end point of the sub-string.
 * @return [mrb_value] An object as a Ruby sub-string.
 */
MRB_API mrb_value mrb_str_substr(mrb_state *mrb, mrb_value str, mrb_int beg, mrb_int len);

/*
 * Returns a sub-string of a string by byte offsets.
 *
 * Where mrb_str_substr() counts characters under MRB_UTF8_STRING, this counts
 * bytes in every build, which is what a caller working from an offset it
 * found itself in the bytes wants.
 *
 * The range is the caller's to get right. It is not checked here: `beg` and
 * `len` must name bytes the string has, and a range past the end yields a
 * string over memory the original does not own. Ask mrb_str_substr() where
 * the range comes from outside.
 *
 * The result may share the original's buffer rather than copy it, so it is
 * only as long-lived as the original.
 *
 * @param mrb The current mruby state.
 * @param str Ruby string.
 * @param beg The beginning of the sub-string, in bytes from the start.
 * @param len The length of the sub-string, in bytes.
 * @return [mrb_value] An object as a Ruby sub-string.
 */
MRB_API mrb_value mrb_str_byte_subseq(mrb_state *mrb, mrb_value str, mrb_int beg, mrb_int len);

MRB_API mrb_value mrb_str_new_capa(mrb_state *mrb, mrb_int capa);
#define mrb_str_buf_new(mrb, capa) mrb_str_new_capa(mrb, (capa))

/* NULL terminated C string from mrb_value */
MRB_API const char *mrb_string_cstr(mrb_state *mrb, mrb_value str);
/* NULL terminated C string from mrb_value; `str` will be updated */
MRB_API const char *mrb_string_value_cstr(mrb_state *mrb, mrb_value *str);
/* obsolete: use RSTRING_PTR() */
#define mrb_string_value_ptr(mrb, str) RSTRING_PTR(str)
/* obsolete: use RSTRING_LEN() */
#define mrb_string_value_len(mrb, str) RSTRING_LEN(str)
/* obsolete: substituted by a macro; shall be removed */
#define mrb_str_strlen(mrb, s) strlen(RSTR_PTR(s))

/**
 * Duplicates a string object.
 *
 *
 * @param mrb The current mruby state.
 * @param str Ruby string.
 * @return [mrb_value] Duplicated Ruby string.
 */
MRB_API mrb_value mrb_str_dup(mrb_state *mrb, mrb_value str);

/**
 * Returns a frozen string object.
 * The string will be duplicated and frozen if it is not already frozen.
 *
 * @param mrb The current mruby state.
 * @param str An original Ruby string.
 * @return [mrb_value] Ruby frozen string.
 */
MRB_API mrb_value mrb_str_dup_frozen(mrb_state *mrb, mrb_value str);

/**
 * Returns a symbol from a passed in Ruby string.
 *
 * @param mrb The current mruby state.
 * @param self Ruby string.
 * @return [mrb_value] A symbol.
 */
MRB_API mrb_value mrb_str_intern(mrb_state *mrb, mrb_value self);

MRB_API mrb_value mrb_str_to_integer(mrb_state *mrb, mrb_value str, mrb_int base, mrb_bool badcheck);
/* obsolete: use mrb_str_to_integer() */
#define mrb_str_to_inum(mrb, str, base, badcheck) mrb_str_to_integer(mrb, str, base, badcheck)
MRB_API double mrb_str_to_dbl(mrb_state *mrb, mrb_value str, mrb_bool badcheck);

/**
 * Returns true if the strings match and false if the strings don't match.
 *
 * @param mrb The current mruby state.
 * @param str1 Ruby string to compare.
 * @param str2 Ruby string to compare.
 * @return [mrb_value] boolean value.
 */
MRB_API mrb_bool mrb_str_equal(mrb_state *mrb, mrb_value str1, mrb_value str2);

/**
 * Returns a concatenated string comprised of a Ruby string and a C string.
 *
 * @param mrb The current mruby state.
 * @param str Ruby string.
 * @param ptr A C string.
 * @param len length of C string.
 * @return [mrb_value] A Ruby string.
 * @see mrb_str_cat_cstr
 */
MRB_API mrb_value mrb_str_cat(mrb_state *mrb, mrb_value str, const char *ptr, size_t len);

/**
 * Returns a concatenated string comprised of a Ruby string and a C string.
 *
 * @param mrb The current mruby state.
 * @param str Ruby string.
 * @param ptr A C string.
 * @return [mrb_value] A Ruby string.
 * @see mrb_str_cat
 */
MRB_API mrb_value mrb_str_cat_cstr(mrb_state *mrb, mrb_value str, const char *ptr);
MRB_API mrb_value mrb_str_cat_str(mrb_state *mrb, mrb_value str, mrb_value str2);
#define mrb_str_cat_lit(mrb, str, lit) mrb_str_cat(mrb, str, lit, mrb_strlen_lit(lit))

/**
 * Adds str2 to the end of str1.
 */
MRB_API mrb_value mrb_str_append(mrb_state *mrb, mrb_value str, mrb_value str2);

/**
 * Returns 0 if both Ruby strings are equal. Returns a value < 0 if Ruby str1 is less than Ruby str2. Returns a value > 0 if Ruby str2 is greater than Ruby str1.
 */
MRB_API int mrb_str_cmp(mrb_state *mrb, mrb_value str1, mrb_value str2);

/**
 * Returns a newly allocated C string from a Ruby string.
 * This is an utility function to pass a Ruby string to C library functions.
 *
 * - Returned string does not contain any NUL characters (but terminator).
 * - It raises an ArgumentError exception if Ruby string contains
 *   NUL characters.
 * - Returned string will be freed automatically on next GC.
 * - Caller can modify returned string without affecting Ruby string
 *   (e.g. it can be used for mkstemp(3)).
 *
 * @param mrb The current mruby state.
 * @param str Ruby string. Must be an instance of String.
 * @return [char *] A newly allocated C string.
 */
MRB_API char *mrb_str_to_cstr(mrb_state *mrb, mrb_value str);

/* For backward compatibility */
#define mrb_str_cat2(mrb, str, ptr) mrb_str_cat_cstr(mrb, str, ptr)
#define mrb_str_buf_cat(mrb, str, ptr, len) mrb_str_cat(mrb, str, ptr, len)
#define mrb_str_buf_append(mrb, str, str2) mrb_str_cat_str(mrb, str, str2)

MRB_END_DECL


/* ======== mruby/hash.h ======== */
/**
** @file mruby/hash.h - Hash class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_HASH_H

// #include "common.h" - in amalgam

/**
 * Hash class
 */
MRB_BEGIN_DECL

/* offset of `iv` must match struct RObject */
struct RHash {
  MRB_OBJECT_HEADER;
#ifdef MRB_64BIT
  uint32_t size;
  struct iv_tbl *iv;
  uint32_t ea_capa;
  uint32_t ea_n_used;
#else
  struct iv_tbl *iv;
  uint32_t size;
#endif
  union {
    struct hash_entry *ea;
    struct hash_table *ht;
  } hsh;
};

#define mrb_hash_ptr(v)    ((struct RHash*)(mrb_ptr(v)))
#define mrb_hash_value(p)  mrb_obj_value((void*)(p))

MRB_API mrb_value mrb_hash_new_capa(mrb_state *mrb, mrb_int capa);

/*
 * Initializes a new hash.
 *
 * Equivalent to:
 *
 *      Hash.new
 *
 * @param mrb The mruby state reference.
 * @return The initialized hash.
 */
MRB_API mrb_value mrb_hash_new(mrb_state *mrb);

/*
 * Sets a keys and values to hashes.
 *
 * Equivalent to:
 *
 *      hash[key] = val
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @param key The key to set.
 * @param val The value to set.
 * @return The value.
 */
MRB_API void mrb_hash_set(mrb_state *mrb, mrb_value hash, mrb_value key, mrb_value val);

/*
 * Gets a value from a key. If the key is not found, the default of the
 * hash is used.
 *
 * Equivalent to:
 *
 *     hash[key]
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @param key The key to get.
 * @return The found value.
 */
MRB_API mrb_value mrb_hash_get(mrb_state *mrb, mrb_value hash, mrb_value key);

/*
 * Gets a value from a key. If the key is not found, the default parameter is
 * used.
 *
 * Equivalent to:
 *
 *     hash.key?(key) ? hash[key] : def
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @param key The key to get.
 * @param def The default value.
 * @return The found value.
 */
MRB_API mrb_value mrb_hash_fetch(mrb_state *mrb, mrb_value hash, mrb_value key, mrb_value def);

/*
 * Deletes hash key and value pair.
 *
 * Equivalent to:
 *
 *     hash.delete(key)
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @param key The key to delete.
 * @return The deleted value. This value is not protected from GC. Use `mrb_gc_protect()` if necessary.
 */
MRB_API mrb_value mrb_hash_delete_key(mrb_state *mrb, mrb_value hash, mrb_value key);

/*
 * Gets an array of keys.
 *
 * Equivalent to:
 *
 *     hash.keys
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @return An array with the keys of the hash.
 */
MRB_API mrb_value mrb_hash_keys(mrb_state *mrb, mrb_value hash);
/*
 * Check if the hash has the key.
 *
 * Equivalent to:
 *
 *     hash.key?(key)
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @param key The key to check existence.
 * @return True if the hash has the key
 */
MRB_API mrb_bool mrb_hash_key_p(mrb_state *mrb, mrb_value hash, mrb_value key);

/*
 * Check if the hash is empty
 *
 * Equivalent to:
 *
 *     hash.empty?
 *
 * @param mrb The mruby state reference.
 * @param self The target hash.
 * @return True if the hash is empty, false otherwise.
 */
MRB_API mrb_bool mrb_hash_empty_p(mrb_state *mrb, mrb_value self);

/*
 * Gets an array of values.
 *
 * Equivalent to:
 *
 *     hash.values
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @return An array with the values of the hash.
 */
MRB_API mrb_value mrb_hash_values(mrb_state *mrb, mrb_value hash);

/*
 * Clears the hash.
 *
 * Equivalent to:
 *
 *     hash.clear
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @return The hash
 */
MRB_API mrb_value mrb_hash_clear(mrb_state *mrb, mrb_value hash);

/*
 * Get hash size.
 *
 * Equivalent to:
 *
 *      hash.size
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @return The hash size.
 */
MRB_API mrb_int mrb_hash_size(mrb_state *mrb, mrb_value hash);

/*
 * Copies the hash. This function does NOT copy the instance variables
 * (except for the default value). Use mrb_obj_dup() to copy the instance
 * variables as well.
 *
 * @param mrb The mruby state reference.
 * @param hash The target hash.
 * @return The copy of the hash
 */
MRB_API mrb_value mrb_hash_dup(mrb_state *mrb, mrb_value hash);

/*
 * Merges two hashes. The first hash will be modified by the
 * second hash.
 *
 * @param mrb The mruby state reference.
 * @param hash1 The target hash.
 * @param hash2 Updating hash
 */
MRB_API void mrb_hash_merge(mrb_state *mrb, mrb_value hash1, mrb_value hash2);

#define RHASH(hash) ((struct RHash*)(mrb_ptr(hash)))

#define MRB_HASH_IB_BIT_BIT         5
#define MRB_HASH_AR_EA_CAPA_BIT     5
#define MRB_HASH_IB_BIT_SHIFT       0
#define MRB_HASH_AR_EA_CAPA_SHIFT   0
#define MRB_HASH_AR_EA_N_USED_SHIFT MRB_HASH_AR_EA_CAPA_BIT
#define MRB_HASH_SIZE_FLAGS_SHIFT   (MRB_HASH_AR_EA_CAPA_BIT * 2)
#define MRB_HASH_IB_BIT_MASK        ((1 << MRB_HASH_IB_BIT_BIT) - 1)
#define MRB_HASH_AR_EA_CAPA_MASK    ((1 << MRB_HASH_AR_EA_CAPA_BIT) - 1)
#define MRB_HASH_AR_EA_N_USED_MASK  (MRB_HASH_AR_EA_CAPA_MASK << MRB_HASH_AR_EA_N_USED_SHIFT)
#define MRB_HASH_DEFAULT            (1 << (MRB_HASH_SIZE_FLAGS_SHIFT + 0))
#define MRB_HASH_PROC_DEFAULT       (1 << (MRB_HASH_SIZE_FLAGS_SHIFT + 1))
#define MRB_HASH_HT                 (1 << (MRB_HASH_SIZE_FLAGS_SHIFT + 2))
#define MRB_HASH_COMPARE_BY_IDENTITY (1 << (MRB_HASH_SIZE_FLAGS_SHIFT + 3))
#define MRB_RHASH_DEFAULT_P(hash) (RHASH(hash)->flags & MRB_HASH_DEFAULT)
#define MRB_RHASH_PROCDEFAULT_P(hash) (RHASH(hash)->flags & MRB_HASH_PROC_DEFAULT)

/* return non zero to break the loop */
typedef int (mrb_hash_foreach_func)(mrb_state *mrb, mrb_value key, mrb_value val, void *data);
MRB_API void mrb_hash_foreach(mrb_state *mrb, struct RHash *hash, mrb_hash_foreach_func *func, void *p);

MRB_END_DECL


/* ======== mruby/class.h ======== */
/**
** @file mruby/class.h - Class class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_CLASS_H

// #include "common.h" - in amalgam

/**
 * Class class
 */
MRB_BEGIN_DECL

struct RClass {
  MRB_OBJECT_HEADER;
  struct iv_tbl *iv;
  struct mrb_mt_tbl *mt;
  struct RClass *super;
};

#define mrb_class_ptr(v)    ((struct RClass*)(mrb_ptr(v)))

MRB_INLINE struct RClass*
mrb_class(mrb_state *mrb, mrb_value v)
{
  if (!mrb_immediate_p(v)) {
    return mrb_obj_ptr(v)->c;
  }

  switch (mrb_type(v)) {
  case MRB_TT_FALSE:
    if (mrb_fixnum(v))
      return mrb->false_class;
    return mrb->nil_class;
  case MRB_TT_TRUE:
    return mrb->true_class;
  case MRB_TT_SYMBOL:
    return mrb->symbol_class;
  case MRB_TT_INTEGER:
    return mrb->integer_class;
#ifndef MRB_NO_FLOAT
  case MRB_TT_FLOAT:
    return mrb->float_class;
#endif
  case MRB_TT_CPTR:
    return mrb->object_class;
  default:
    return NULL;
  }
}

/* flags:
   20:   frozen
   19:   is_prepended
   18:   is_origin
   17:   is_inherited (used by method cache)
   16:   eq_defined (a class among the ancestors defines its own `==`)
   8:    is_refined (MRB_USE_REFINEMENTS)
   7:    is_refinement (MRB_USE_REFINEMENTS)
   10-15: unused
   9:    const_flags (a constant is private or deprecated)
   6:    prohibit Class#allocate
   0-5:  instance type
*/
#define MRB_FL_CLASS_IS_PREPENDED (1 << 19)
#define MRB_FL_CLASS_IS_ORIGIN (1 << 18)
#define MRB_CLASS_ORIGIN(c) do {\
  if ((c)->flags & MRB_FL_CLASS_IS_PREPENDED) {\
    (c) = (c)->super;\
    while (!((c)->flags & MRB_FL_CLASS_IS_ORIGIN)) {\
      (c) = (c)->super;\
    }\
  }\
} while (0)
#define MRB_FL_CLASS_IS_INHERITED (1 << 17)
/* A class among the ancestors defines a `==` that is not the builtin one.
   `OP_EQ` answers `obj == obj` from the identity of the operands only for a
   class without it; with it the class's own `==` is asked, as CRuby asks it.
   Set by `mrb_define_method_raw()` and carried to subclasses, singleton
   classes and includers; never cleared, since a stale flag only costs a
   send whose answer is the same. `OP_EQ` reads the flag itself for a heap
   receiver; for `nil`, `true` and `false`, which carry no class pointer, it
   reads `MRB_BOP_NIL_TRUE_FALSE_EQ`, which the flag of the three sets. */
#define MRB_FL_CLASS_EQ_DEFINED (1 << 16)
/* Module#private_constant or #deprecate_constant has marked a constant of
   the module; the marks are in the module's hidden `__const_flags__`. */
#define MRB_FL_CLASS_CONST_FLAGS (1 << 9)
#ifdef MRB_USE_REFINEMENTS
/* A module made by Module#refine: its `super` is the class it refines. */
#define MRB_FL_CLASS_IS_REFINEMENT (1 << 7)
#define MRB_CLASS_REFINEMENT_P(c) (((c)->flags & MRB_FL_CLASS_IS_REFINEMENT) != 0)
/* A class or module some refinement targets; never cleared. */
#define MRB_FL_CLASS_IS_REFINED (1 << 8)
#endif
#define MRB_INSTANCE_TT_MASK (0x1F)
#define MRB_SET_INSTANCE_TT(c, tt) ((c)->flags = (((c)->flags & ~MRB_INSTANCE_TT_MASK) | (char)(tt)))
#define MRB_INSTANCE_TT(c) (enum mrb_vtype)((c)->flags & MRB_INSTANCE_TT_MASK)
#define MRB_FL_UNDEF_ALLOCATE (1 << 6)
#define MRB_UNDEF_ALLOCATOR(c) (mrb_assert((c)->tt == MRB_TT_CLASS), (c)->flags |= MRB_FL_UNDEF_ALLOCATE)
#define MRB_UNDEF_ALLOCATOR_P(c) ((c)->flags & MRB_FL_UNDEF_ALLOCATE)
#define MRB_DEFINE_ALLOCATOR(c) ((c)->flags &= ~MRB_FL_UNDEF_ALLOCATE)

MRB_API void mrb_define_method_raw(mrb_state*, struct RClass*, mrb_sym, mrb_method_t);
MRB_API void mrb_alias_method(mrb_state*, struct RClass *c, mrb_sym a, mrb_sym b);
MRB_API void mrb_remove_method(mrb_state *mrb, struct RClass *c, mrb_sym sym);

MRB_API mrb_method_t mrb_method_search_vm(mrb_state*, struct RClass**, mrb_sym);
MRB_API mrb_method_t mrb_method_search(mrb_state*, struct RClass*, mrb_sym);

MRB_API struct RClass* mrb_class_real(struct RClass* cl);
MRB_API struct RClass* mrb_class_outer(mrb_state *mrb, struct RClass *c);

#ifndef MRB_NO_METHOD_CACHE
void mrb_mc_clear_by_class(mrb_state *mrb, struct RClass* c);
#else
#define mrb_mc_clear_by_class(mrb,c)
#endif

/* return non zero to break the loop */
typedef int (mrb_mt_foreach_func)(mrb_state*,mrb_sym,mrb_method_t,void*);
MRB_API void mrb_mt_foreach(mrb_state*, struct RClass*, mrb_mt_foreach_func*, void*);

/* ROM method table types for static method registration.
 * NOTE: `func` is kept as the first union member so that positional
 * aggregate initialization in MRB_MT_ENTRY works without C99
 * designated initializers (required for legacy C++ compilers). */
union mrb_mt_ptr {
  mrb_func_t func;
  const struct RProc *proc;
};

/* entry combining function pointer, symbol key, and flags */
typedef struct mrb_mt_entry {
  union mrb_mt_ptr val;
  mrb_sym key;              /* pure symbol ID (no flags packed) */
  uint32_t flags;           /* method flags + aspec */
} mrb_mt_entry;

typedef struct mrb_mt_tbl {
  int               size;
  int               alloc;  /* bit 30: MRB_MT_READONLY_BIT, bit 29: MRB_MT_FROZEN_BIT */
  mrb_mt_entry     *ptr;
  struct mrb_mt_tbl *next;
} mrb_mt_tbl;

#define MRB_MT_READONLY_BIT  (1 << 30)
#define MRB_MT_FROZEN_BIT    (1 << 29)
#define MRB_MT_FUNC    (1 << 24)  /* MRB_METHOD_FUNC_FL */
#define MRB_MT_PUBLIC  0
#define MRB_MT_PRIVATE (1 << 25)  /* MRB_METHOD_PRIVATE_FL */

/* ROM table entry: 3rd param is MRB_ARGS_*() optionally OR'd with MRB_MT_PRIVATE. */
#define MRB_MT_ENTRY(fn, sym, flags) \
  { { (fn) }, (sym), (flags) | MRB_MT_FUNC }
#define MRB_MT_ASPEC(flags) ((mrb_aspec)((flags) & 0xffffff))

/* "removed" tombstone: MRB_MT_FUNC flag set with NULL function pointer.
   This combination never occurs naturally (C functions are never NULL).
   Unlike undef (proc=NULL without MRB_MT_FUNC), a removed marker makes
   mt_get() return 0 ("not found"), blocking ROM chain walk while
   allowing superclass lookup. */
#define MRB_MT_REMOVED_P(e) (((e).flags&MRB_MT_FUNC) && (e).val.func==NULL)

/* Singly-linked list node for tracking heap-allocated ROM wrappers. */
struct mrb_mt_rom_list {
  mrb_mt_tbl *tbl;
  struct mrb_mt_rom_list *next;
};

/* Allocate a per-state ROM layer wrapping the const entries array,
   and push it onto the class's method table chain. */
void mrb_mt_init_rom(mrb_state *mrb, struct RClass *c,
                     const mrb_mt_entry *entries, int size);
#define MRB_MT_INIT_ROM(mrb, cls, entries) \
  mrb_mt_init_rom(mrb, cls, entries, \
                  (int)(sizeof(entries)/sizeof(entries[0])))

MRB_END_DECL


/* ======== mruby/proc.h ======== */
/**
** @file mruby/proc.h - Proc class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_PROC_H

// #include "common.h" - in amalgam

/* ======== mruby/irep.h (inlined) ======== */
/**
** @file mruby/irep.h - mrb_irep structure
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_IREP_H

// #include "common.h" - in amalgam

/* ======== mruby/compile.h (inlined) ======== */
/**
** @file mruby/compile.h - mruby parser
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_COMPILE_H

// #include "common.h" - in amalgam

/* ======== mruby/mempool.h (inlined) ======== */
/*
** mempool.h - memory pool
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_MEMPOOL_H

/* memory pool implementation */
typedef struct mempool mempool;
MRB_API struct mempool* mempool_open(void);
MRB_API void mempool_close(struct mempool*);
MRB_API void* mempool_alloc(struct mempool*, size_t);
MRB_API void* mempool_realloc(struct mempool*, void*, size_t oldlen, size_t newlen);

/* compatibility layer */
typedef struct mempool mrb_mempool;
#define mrb_mempool_open(m) mempool_open()
#define mrb_mempool_close(m) mempool_close(m)
#define mrb_mempool_alloc(m, size) mempool_alloc((m),(size))
#define mrb_mempool_realloc(m, ptr, oldlen, newlen) mempool_realloc((m),(ptr),(oldlen),(newlen))



/**
 * mruby Compiler
 */
MRB_BEGIN_DECL

// #include <mruby.h> - in amalgam

struct mrb_parser_state;
/* load context */
typedef struct mrb_ccontext {
  mrb_sym *syms;
  int slen;
  char *filename;
  uint16_t lineno;
  int (*partial_hook)(struct mrb_parser_state*);
  void *partial_data;
  struct RClass *target_class;
  mrb_bool capture_errors:1;
  mrb_bool dump_result:1;
  mrb_bool no_exec:1;
  mrb_bool keep_lv:1;
  mrb_bool no_optimize:1;
  mrb_bool no_ext_ops:1;
  mrb_bool no_return_value:1;
  const struct RProc *upper;

  size_t parser_nerr;
} mrb_ccontext;                 /* compiler context */

MRB_API mrb_ccontext* mrb_ccontext_new(mrb_state *mrb);
MRB_API void mrb_ccontext_free(mrb_state *mrb, mrb_ccontext *cxt);
MRB_API const char *mrb_ccontext_filename(mrb_state *mrb, mrb_ccontext *c, const char *s);
MRB_API void mrb_ccontext_partial_hook(mrb_ccontext *c, int (*partial_hook)(struct mrb_parser_state*), void*data);
MRB_API void mrb_ccontext_cleanup_local_variables(mrb_ccontext *c);

/* compatibility macros */
#define mrbc_context mrb_ccontext
#define mrbc_context_new mrb_ccontext_new
#define mrbc_context_free mrb_ccontext_free
#define mrbc_filename mrb_ccontext_filename
#define mrbc_partial_hook mrb_ccontext_partial_hook
#define mrbc_cleanup_local_variables mrb_ccontext_cleanup_local_variables

/* AST node structure */
typedef struct mrb_ast_node mrb_ast_node;

/* lexer states */
enum mrb_lex_state_enum {
  EXPR_BEG,                   /* ignore newline, +/- is a sign. */
  EXPR_END,                   /* newline significant, +/- is an operator. */
  EXPR_ENDARG,                /* ditto, and unbound braces. */
  EXPR_ENDFN,                 /* ditto, and unbound braces. */
  EXPR_ARG,                   /* newline significant, +/- is an operator. */
  EXPR_CMDARG,                /* newline significant, +/- is an operator. */
  EXPR_MID,                   /* newline significant, +/- is a sign. */
  EXPR_FNAME,                 /* ignore newline, no reserved words. */
  EXPR_DOT,                   /* right after '.' or '::', no reserved words. */
  EXPR_CLASS,                 /* immediate after 'class', no here document. */
  EXPR_VALUE,                 /* alike EXPR_BEG but label is disallowed. */
  EXPR_MAX_STATE
};

/* saved error message */
struct mrb_parser_message {
  uint16_t lineno;
  int column;
  char* message;
};

#define MRB_PARSER_TOKBUF_MAX (UINT16_MAX-1)
#define MRB_PARSER_TOKBUF_SIZE 256

/* parser structure */
struct mrb_parser_state {
  mrb_state *mrb;
  mempool *pool;
  mrb_ast_node *cells;
  const char *s, *send;
#ifndef MRB_NO_STDIO
  /* If both f and s are non-null, it will be taken preferentially from s until s < send. */
  FILE *f;
#endif
  mrb_ccontext *cxt;
  mrb_sym filename_sym;
  uint16_t lineno;
  int column;

  enum mrb_lex_state_enum lstate;
  struct parser_lex_strterm *lex_strterm;

  unsigned int cond_stack;
  unsigned int cmdarg_stack;
  int paren_nest;
  int lpar_beg;
  int in_def, in_single, in_kwarg;
  mrb_bool cmd_start:1;
  mrb_ast_node *locals;

  mrb_ast_node *pb;
  char *tokbuf;
  char buf[MRB_PARSER_TOKBUF_SIZE];
  int tidx;
  int tsiz;

  mrb_ast_node *heredocs_from_nextline;
  mrb_ast_node *parsing_heredoc;

  void *ylval;

  size_t nerr;
  size_t nwarn;
  mrb_ast_node *tree;

  mrb_bool no_optimize:1;
  mrb_bool capture_errors:1;
  mrb_bool no_ext_ops:1;
  mrb_bool no_return_value:1;
  const struct RProc *upper;
  struct mrb_parser_message error_buffer[10];
  struct mrb_parser_message warn_buffer[10];

  mrb_sym* filename_table;
  uint16_t filename_table_length;
  uint16_t current_filename_index;
  uint16_t prev_file_lineno;    /* saved lineno before partial_hook file switch */

  /* Variable-sized node management */
  mrb_ast_node *nvars;
};

MRB_API struct mrb_parser_state* mrb_parser_new(mrb_state*);
MRB_API void mrb_parser_free(struct mrb_parser_state*);
MRB_API void mrb_parser_parse(struct mrb_parser_state*,mrb_ccontext*);

MRB_API void mrb_parser_set_filename(struct mrb_parser_state*, char const*);
MRB_API mrb_sym mrb_parser_get_filename(struct mrb_parser_state*, uint16_t idx);

/* utility functions */
#ifndef MRB_NO_STDIO
MRB_API struct mrb_parser_state* mrb_parse_file(mrb_state*,FILE*,mrb_ccontext*);
#endif
MRB_API struct mrb_parser_state* mrb_parse_string(mrb_state*,const char*,mrb_ccontext*);
MRB_API struct mrb_parser_state* mrb_parse_nstring(mrb_state*,const char*,size_t,mrb_ccontext*);
MRB_API struct RProc* mrb_generate_code(mrb_state*, struct mrb_parser_state*);
MRB_API mrb_value mrb_load_exec(mrb_state *mrb, struct mrb_parser_state *p, mrb_ccontext *c);

/**
 * program load functions
 *
 * Please note! Currently due to interactions with the GC calling these functions will
 * leak one RProc object per function call.
 * To prevent this save the current memory arena before calling and restore the arena
 * right after, like so
 *
 *      int ai = mrb_gc_arena_save(mrb);
 *      mrb_value status = mrb_load_string(mrb, buffer);
 *      mrb_gc_arena_restore(mrb, ai);
 *
 * Also, when called from a C function defined as a method, the current stack is destroyed.
 * If processing continues after this function, the objects obtained from the arguments
 * must be protected as needed before this function.
 */
#ifndef MRB_NO_STDIO
MRB_API mrb_value mrb_load_file(mrb_state*,FILE*);
MRB_API mrb_value mrb_load_file_cxt(mrb_state*,FILE*, mrb_ccontext *cxt);
MRB_API mrb_value mrb_load_detect_file_cxt(mrb_state *mrb, FILE *fp, mrb_ccontext *c);

/**
 * Tests whether a stream that opened can actually be read.
 *
 * A directory opens for reading on POSIX systems and then fails every read
 * with EISDIR, so a successful fopen() says nothing about whether the caller
 * will get any bytes.  Call this on a freshly opened stream before handing it
 * to one of the loaders above, to tell a file that cannot be read from one
 * that is merely empty.
 *
 * It reads one byte and pushes it back, so the stream is left where it was
 * found, and it asks nothing about the kind of file: a character device or a
 * pipe answers false, the way an ordinary file does.
 *
 * @param file an open stream, positioned at the start.
 * @return TRUE if reading the stream fails, FALSE if it yields bytes or is
 *         at end of input.
 */
MRB_API mrb_bool mrb_stream_is_unreadable(FILE *file);
#endif
MRB_API mrb_value mrb_load_string(mrb_state *mrb, const char *s);
MRB_API mrb_value mrb_load_nstring(mrb_state *mrb, const char *s, size_t len);
MRB_API mrb_value mrb_load_string_cxt(mrb_state *mrb, const char *s, mrb_ccontext *cxt);
MRB_API mrb_value mrb_load_nstring_cxt(mrb_state *mrb, const char *s, size_t len, mrb_ccontext *cxt);

/** @} */
MRB_END_DECL



/**
 * Compiled mruby scripts.
 */
MRB_BEGIN_DECL

enum irep_pool_type {
  IREP_TT_STR = 0,    /* string (need free) */
  IREP_TT_SSTR = 2,   /* string (static) */
  IREP_TT_INT32 = 1,  /* 32-bit integer */
  IREP_TT_INT64 = 3,  /* 64-bit integer */
  IREP_TT_BIGINT = 7, /* big integer */
  IREP_TT_FLOAT = 5,  /* float (double/float) */
};

#define IREP_TT_NFLAG 1 /* number (non string) flag */
#define IREP_TT_SFLAG 2 /* static string flag */

/* The bytes a float pool entry takes in a .mrb from an mrbc with Float: an
   IEEE 754 binary64, little endian. A build without Float keeps them as they
   are (load.c); a build with Float reads and writes sizeof(double). */
#define MRB_DUMP_FLOAT_SIZE 8

typedef struct mrb_irep_pool {
  uint32_t tt; /* packed type and length (for string) */
  union {
    const char *str;
    int32_t i32;
    int64_t i64;
#ifndef MRB_NO_FLOAT
    mrb_float f;
#endif
  } u;
} mrb_irep_pool;

enum mrb_catch_type {
  MRB_CATCH_RESCUE = 0,
  MRB_CATCH_ENSURE = 1,
};

struct mrb_irep_catch_handler {
  uint8_t type; /* enum mrb_catch_type */
  uint8_t begin[4];  /* The starting address to match the handler. Includes this. */
  uint8_t end[4];    /* The endpoint address that matches the handler. Not Includes this. */
  uint8_t target[4]; /* The address to jump to if a match is made. */
};

/* Program data array struct */
struct mrb_irep {
  uint16_t nlocals; /* Number of local variables */
  uint16_t nregs;   /* Number of register variables */
  uint16_t clen;    /* Number of catch handlers */
  uint8_t flags;

  const mrb_code *iseq;
  /*
   * A catch handler table is placed after the iseq entity.
   * The reason it doesn't add fields to the structure is to keep the mrb_irep
   * structure from bloating. The catch handler table can be obtained with
   * `mrb_irep_catch_handler_table(irep)`.
   */
  const mrb_irep_pool *pool;
  const mrb_sym *syms;
  const struct mrb_irep *const *reps;

  const mrb_sym *lv;
  /* debug info */
  struct mrb_irep_debug_info *debug_info;

  uint32_t ilen;
  uint16_t plen, slen;
  uint16_t rlen;
  uint16_t refcnt;
};

#define MRB_ISEQ_NO_FREE 1
#define MRB_IREP_NO_FREE 2
#define MRB_IREP_STATIC (MRB_ISEQ_NO_FREE | MRB_IREP_NO_FREE)
#define MRB_IREP_CONSOLIDATED 4  /* pool/syms/reps packed with irep struct */

MRB_API mrb_irep *mrb_add_irep(mrb_state *mrb);

/**
 * load mruby bytecode functions
 *
 * Please note! Currently due to interactions with the GC calling these
 * functions will leak one RProc object per function call. To prevent this save
 * the current memory arena before calling and restore the arena right after,
 * like so
 *
 *      int ai = mrb_gc_arena_save(mrb);
 *      mrb_value status = mrb_load_irep(mrb, buffer);
 *      mrb_gc_arena_restore(mrb, ai);
 *
 * Also, when called from a C function defined as a method, the current stack is
 * destroyed. If processing continues after this function, the objects obtained
 * from the arguments must be protected as needed before this function.
 */

/* @param [const uint8_t*] irep code, expected as a literal */
MRB_API mrb_value mrb_load_irep(mrb_state *, const uint8_t *);

/*
 * @param [const void*] irep code
 * @param [size_t] size of irep buffer.
 */
MRB_API mrb_value mrb_load_irep_buf(mrb_state *, const void *, size_t);

/* @param [const uint8_t*] irep code, expected as a literal */
MRB_API mrb_value mrb_load_irep_cxt(mrb_state *, const uint8_t *,
                                    mrbc_context *);

/*
 * @param [const void*] irep code
 * @param [size_t] size of irep buffer.
 */
MRB_API mrb_value mrb_load_irep_buf_cxt(mrb_state *, const void *, size_t,
                                        mrbc_context *);

struct mrb_insn_data {
  uint8_t insn;
  uint32_t a;
  uint16_t b;
  uint16_t c;
  const mrb_code *addr;         /* the decoded instruction */
  const mrb_code *next;         /* the instruction after it */
};

#define mrb_irep_catch_handler_pack(n, v) uint32_to_bin(n, v)
#define mrb_irep_catch_handler_unpack(v) bin_to_uint32(v)

void mrb_irep_incref(mrb_state *, struct mrb_irep *);
void mrb_irep_decref(mrb_state *, struct mrb_irep *);
void mrb_irep_cutref(mrb_state *, struct mrb_irep *);

MRB_END_DECL


#include <string.h>

/**
 * Proc class
 */
MRB_BEGIN_DECL

/*
 * env object (for internal used)
 *
 * - don't create multiple envs on one ci.
 * - don't share a env to different ci.
 * - don't attach a closed env to any ci.
 */
struct REnv {
  MRB_OBJECT_HEADER;
  mrb_value *stack;
  struct mrb_context *cxt; /* if not null, it means that the stack is shared with the call frame */
  mrb_sym mid;
};

/* flags (20bits): 1(module_function):1(visibility break):2(visibility):1(given class):1(svar):6(bidx):8(stack_len)
 * The bit above the block argument index says whether the heap stack of a
 * closed env carries the special-variable slot past its locals; it is an
 * implementation detail of the core, so its accessors live in
 * mruby/internal.h (MRB_ENV_SVAR_P) rather than here.
 * The index range is 1..16. See also mrb_env_new(). */
#define MRB_ENV_SET_LEN(e,len) ((e)->flags = (((e)->flags & ~0xff)|((unsigned int)(len) & 0xff)))
#define MRB_ENV_LEN(e) ((mrb_int)((e)->flags & 0xff))
#define MRB_ENV_CLOSE(e) ((e)->cxt = NULL)
#define MRB_ENV_ONSTACK_P(e) ((e)->cxt != NULL)
#define MRB_ENV_BIDX(e) MRB_FLAGS_GET((e)->flags, 8, 6)
/* MRB_FLAGS_SET() masks to the width, so an index that does not fit is
   stored truncated rather than reaching the flag above it. That is silent,
   and this macro is public and was eight bits wide before, so a debug build
   says so instead. The tighter bound the VM itself works to, 43, is
   asserted where the VM computes the index (mrb_env_new()).
   Six bits, one fewer than it had: the bit that went is MRB_ENV_GIVEN_CLASS
   below, and every index the core stores is the 1..16 mrb_env_new() computes.
   A static inline function rather than a bare macro: mrb_assert() expands
   to nothing under release, so a macro body using it evaluates idx once in
   release and twice under MRB_DEBUG, which a public macro cannot ask a
   caller to plan around. */
static inline void
mrb_env_set_bidx(struct REnv *e, unsigned int idx)
{
  mrb_assert(idx < 64);
  MRB_FLAGS_SET(e->flags, 8, 6, idx);
}
#define MRB_ENV_SET_BIDX(e, idx) mrb_env_set_bidx((e), (unsigned int)(idx))
/* The class the scope this env belongs to runs under was given to it, the
   way `class_eval` and its kin give a block one, rather than being the class
   a method was found in.  A `def` written in that scope adds to it, and so
   does one written in a block made there, which closes over this env and
   reads the flag off it.  A constant is not looked up from it: see
   mrb_vm_cref_class() against mrb_vm_definee_class() in src/proc.c. */
#define MRB_ENV_GIVEN_CLASS_P(e) MRB_FLAG_CHECK((e)->flags, 14)
#define MRB_ENV_SET_GIVEN_CLASS(e) MRB_FLAG_ON((e)->flags, 14)
#define MRB_ENV_SET_VISIBILITY(e, vis) MRB_FLAGS_SET((e)->flags, 16, 2, vis)
#define MRB_ENV_VISIBILITY(e) MRB_FLAGS_GET((e)->flags, 16, 2)
#define MRB_ENV_VISIBILITY_BREAK_P(e) MRB_FLAG_CHECK((e)->flags, 18)
#define MRB_ENV_MODFUNC_P(e) MRB_FLAG_CHECK((e)->flags, 19)
#define MRB_ENV_SET_MODFUNC(e) MRB_FLAG_ON((e)->flags, 19)
#define MRB_ENV_CLEAR_MODFUNC(e) MRB_FLAG_OFF((e)->flags, 19)
/* copies visibility (2) + visibility-break (1) + module_function (1) = 4 bits */
#define MRB_ENV_COPY_FLAGS_FROM_CI(e, ci) MRB_FLAGS_SET((e)->flags, 16, 4, (ci)->vis)

/*
 * Returns TRUE on success.
 * If the function fails:
 * * Returns FALSE if noraise is TRUE.
 * * Raises a NoMemoryError exception if noraise is FALSE.
 */
mrb_bool mrb_env_unshare(mrb_state*, struct REnv*, mrb_bool noraise);

struct RProc {
  MRB_OBJECT_HEADER;
  union {
    const mrb_irep *irep;
    mrb_func_t func;
    mrb_sym mid;
  } body;
  const struct RProc *upper;
  union {
    struct RClass *target_class;
    struct REnv *env;
  } e;
};

/* aspec access */
#define MRB_ASPEC_REQ(a)          (((a) >> 18) & 0x1f)
#define MRB_ASPEC_OPT(a)          (((a) >> 13) & 0x1f)
#define MRB_ASPEC_REST(a)         (((a) >> 12) & 0x1)
#define MRB_ASPEC_POST(a)         (((a) >> 7) & 0x1f)
#define MRB_ASPEC_KEY(a)          (((a) >> 2) & 0x1f)
#define MRB_ASPEC_KDICT(a)        (((a) >> 1) & 0x1)
#define MRB_ASPEC_BLOCK(a)        ((a) & 1)
#define MRB_ASPEC_NOBLOCK(a)      (((a) >> 23) & 0x1)

#define MRB_PROC_CFUNC_FL 128
#define MRB_PROC_CFUNC_P(p) (((p)->flags & MRB_PROC_CFUNC_FL) != 0)
#define MRB_PROC_CFUNC(p) (p)->body.func
#define MRB_PROC_STRICT 256
#define MRB_PROC_STRICT_P(p) (((p)->flags & MRB_PROC_STRICT) != 0)
#define MRB_PROC_ORPHAN 512
#define MRB_PROC_ORPHAN_P(p) (((p)->flags & MRB_PROC_ORPHAN) != 0)
#define MRB_PROC_ENVSET 1024
#define MRB_PROC_ENV_P(p) (((p)->flags & MRB_PROC_ENVSET) != 0)
#define MRB_PROC_ENV(p) (MRB_PROC_ENV_P(p) ? (p)->e.env : NULL)
#define MRB_PROC_TARGET_CLASS(p) (MRB_PROC_ENV_P(p) ? (p)->e.env->c : (p)->e.target_class)
#define MRB_PROC_SET_TARGET_CLASS(p,tc) do {\
  if (MRB_PROC_ENV_P(p)) {\
    (p)->e.env->c = (tc);\
    mrb_field_write_barrier(mrb, (struct RBasic*)(p)->e.env, (struct RBasic*)(tc));\
  }\
  else {\
    (p)->e.target_class = (tc);\
    mrb_field_write_barrier(mrb, (struct RBasic*)p, (struct RBasic*)(tc));\
  }\
} while (0)
#define MRB_PROC_SCOPE 2048
#define MRB_PROC_SCOPE_P(p) (((p)->flags & MRB_PROC_SCOPE) != 0)
/* Where a walk up the `upper` chain looking for local variables has to
   stop.  A proc `def` made carries no env, and the locals of the scope it
   was written in are not its own.  `define_method` marks the block it
   installs a scope too, but that block keeps the closure it was made with:
   its `upper` chain is that closure chain, which is what the runtime walk
   (`uvenv()`) follows, so its locals go on up. */
#define MRB_PROC_LVAR_BOUNDARY_P(p) (MRB_PROC_SCOPE_P(p) && !MRB_PROC_ENV_P(p))
#define MRB_PROC_NOARG 4096 /* for MRB_PROC_CFUNC_FL, aspec == MRB_ARGS_NONE() */
#define MRB_PROC_NOARG_P(p) (((p)->flags & MRB_PROC_NOARG) != 0)
#define MRB_PROC_ALIAS 8192
/* A proc the VM made as a lexical scope: a class or module body, a method
   body, or an eval string given a class to run under.  What a `def` written
   in it adds to is the class the scope carries, and a walk up the `upper`
   chain looking for that class stops here.
   Not the same as MRB_PROC_SCOPE, which mrb_define_method_raw() also puts on
   a block installed by `define_method`: that block keeps the scope it was
   written in, its class along with its locals, and the walk goes on past
   it. */
#define MRB_PROC_CREF 16384
#define MRB_PROC_CREF_P(p) (((p)->flags & MRB_PROC_CREF) != 0)
/* A method body written in a block that was given the class to run under:
   a `Class.new`, `class_eval` or `instance_eval` block.  The class the proc
   carries is the given one, where a `def` in the body adds, and not its
   cref: the cref is the scope the block was written in, and a walk up the
   `upper` chain looking for the cref, or for the scopes a constant or a
   class variable is read from, passes over the proc as if it were a block.
   The bit is an aspec bit on a cfunc proc, and a walk that reads it may
   pass through one, so the test answers no for a cfunc proc. */
#define MRB_PROC_GIVEN 32768
#define MRB_PROC_GIVEN_P(p) (((p)->flags & (MRB_PROC_GIVEN | MRB_PROC_CFUNC_FL)) == MRB_PROC_GIVEN)
#define MRB_PROC_ALIAS_P(p) (((p)->flags & MRB_PROC_ALIAS) != 0)

/* Compressed aspec for cfunc procs (13 bits in RProc.flags).
 * Uses bits 0-6 and 14-19 to store a compressed argument spec.  Bits 14 and
 * 15 are also MRB_PROC_CREF and MRB_PROC_GIVEN; the two never meet, because
 * only mrb_proc_new() makes a proc that can be a scope and only
 * mrb_proc_new_cfunc() makes one that carries an aspec.  A walk that reads
 * MRB_PROC_CREF off the `upper` chain says so by stopping at
 * MRB_PROC_CFUNC_P(), and MRB_PROC_GIVEN_P() tests for a cfunc proc itself.
 * Layout: block(0) kdict(1) key(2-3) post(4-5) rest(6) opt(14-16) req(17-19)
 * Field widths are smaller than the full 24-bit aspec: req/opt max 7, post/key max 3.
 * Values exceeding the compressed range are clamped and rest is forced to 1. */
#define MRB_PROC_CASPEC_MASK  0xfc07fu  /* bits 0-6 and 14-19 */

#ifdef MRB_USE_REFINEMENTS
/* The refinement scope a proc carries, as an index+1 into mrb->refscopes
 * (0: none), packed into the flag bits an irep proc leaves unused: bits 0-6
 * and 16-19, which only a cfunc proc reads as its compressed aspec.  A scope
 * proc (MRB_PROC_CREF) carries the scope `using` gave it; a method body made
 * in a scope copies the scope's at definition, so a `using` written later
 * does not reach it; a block carries none and reads its scope's. */
#define MRB_PROC_REFSCOPE_MAX 2047
#define MRB_PROC_REFSCOPE(p) \
  (MRB_PROC_CFUNC_P(p) ? 0 : (((p)->flags & 0x7f) | (((p)->flags >> 9) & 0x780)))
#define MRB_PROC_SET_REFSCOPE(p, i) \
  ((p)->flags = ((p)->flags & ~0xf007fu) | ((i) & 0x7f) | (((i) & 0x780) << 9))
#endif

static inline uint32_t
mrb_proc_compress_aspec(mrb_aspec aspec)
{
  uint32_t req   = MRB_ASPEC_REQ(aspec);
  uint32_t opt   = MRB_ASPEC_OPT(aspec);
  uint32_t rest  = MRB_ASPEC_REST(aspec);
  uint32_t post  = MRB_ASPEC_POST(aspec);
  uint32_t key   = MRB_ASPEC_KEY(aspec);
  uint32_t kdict = MRB_ASPEC_KDICT(aspec);
  uint32_t block = MRB_ASPEC_BLOCK(aspec);

  if (req > 7 || opt > 7 || post > 3 || key > 3) {
    if (req > 7) req = 7;
    if (opt > 7) opt = 7;
    if (post > 3) post = 3;
    if (key > 3) key = 3;
    rest = 1;
  }

  return block | (kdict << 1) | (key << 2) | (post << 4) | (rest << 6)
       | (opt << 14) | (req << 17);
}

static inline mrb_aspec
mrb_proc_decompress_caspec(uint32_t flags)
{
  return (((flags >> 17) & 0x7) << 18)  /* req */
       | (((flags >> 14) & 0x7) << 13)  /* opt */
       | (((flags >> 6) & 0x1) << 12)   /* rest */
       | (((flags >> 4) & 0x3) << 7)    /* post */
       | (((flags >> 2) & 0x3) << 2)    /* key */
       | (((flags >> 1) & 0x1) << 1)    /* kdict */
       | (flags & 0x1);                 /* block */
}

static inline void
mrb_proc_set_cfunc_aspec(struct RProc *p, mrb_aspec aspec)
{
  p->flags &= ~(MRB_PROC_NOARG | MRB_PROC_CASPEC_MASK);
  if (aspec == 0) {
    p->flags |= MRB_PROC_NOARG;
  }
  else {
    p->flags |= mrb_proc_compress_aspec(aspec);
  }
}

#define mrb_proc_ptr(v)    ((struct RProc*)(mrb_ptr(v)))

struct RProc *mrb_proc_new(mrb_state*, const mrb_irep*);
MRB_API struct RProc *mrb_proc_new_cfunc(mrb_state*, mrb_func_t);
MRB_API struct RProc *mrb_closure_new_cfunc(mrb_state *mrb, mrb_func_t func, int nlocals);

/* following functions are defined in mruby-proc-ext so please include it when using */
MRB_API struct RProc *mrb_proc_new_cfunc_with_env(mrb_state *mrb, mrb_func_t func, mrb_int argc, const mrb_value *argv);
MRB_API mrb_value mrb_proc_cfunc_env_get(mrb_state *mrb, mrb_int idx);
/* old name */
#define mrb_cfunc_env_get(mrb, idx) mrb_proc_cfunc_env_get(mrb, idx)

#define MRB_METHOD_FUNC_FL    (1 << 24)
#define MRB_METHOD_PUBLIC_FL  0
#define MRB_METHOD_PRIVATE_FL (1 << 25)
#define MRB_METHOD_PROTECTED_FL (1 << 26)
#define MRB_METHOD_VDEFAULT_FL ((1 << 25) | (1 << 26))
#define MRB_METHOD_VISIBILITY_MASK ((1 << 25) | (1 << 26))

#define MRB_METHOD_FUNC_P(m) ((m).flags&MRB_METHOD_FUNC_FL)
#define MRB_METHOD_FUNC(m) ((m).as.func)
#define MRB_METHOD_FROM_FUNC(m,fn) do{(m).flags=MRB_METHOD_FUNC_FL;(m).as.func=(fn);}while(0)
#define MRB_METHOD_FROM_PROC(m,pr) do{(m).flags=0;(m).as.proc=(pr);}while(0)
#define MRB_METHOD_PROC_P(m) (!MRB_METHOD_FUNC_P(m))
#define MRB_METHOD_PROC(m) ((m).as.proc)
#define MRB_METHOD_UNDEF_P(m) ((m).as.proc==NULL)
/* A method whose body is `mrb_notimplement_m` stands for a feature the build
   does not have (`IO#pread` where there is no pread(2), etc.). It is defined,
   so it is listed and can be taken as a `Method`, but `respond_to?` answers
   false for it, as CRuby does for a method defined with `rb_f_notimplement`.
   The body is the mark: a table entry in ROM cannot be written at startup,
   and no flag bit is spent. */
#define MRB_METHOD_NOTIMPL_P(m) (MRB_METHOD_FUNC_P(m) && MRB_METHOD_FUNC(m)==mrb_notimplement_m)
#define MRB_METHOD_VISIBILITY(m) ((m).flags & MRB_METHOD_VISIBILITY_MASK)
#define MRB_SET_VISIBILITY_FLAGS(f,v) ((f)=(((f)&~MRB_METHOD_VISIBILITY_MASK)|(v)))
#define MRB_METHOD_SET_VISIBILITY(m,v) MRB_SET_VISIBILITY_FLAGS((m).flags,(v))

#define MRB_METHOD_CFUNC_P(m) (MRB_METHOD_FUNC_P(m) || (MRB_METHOD_PROC(m)?(MRB_PROC_CFUNC_P(MRB_METHOD_PROC(m))):FALSE))
/* use MRB_METHOD_CFUNC(m) only when MRB_METHOD_CFUNC_P(m) is true */
#define MRB_METHOD_CFUNC(m) (MRB_METHOD_FUNC_P(m)?MRB_METHOD_FUNC(m):MRB_PROC_CFUNC(MRB_METHOD_PROC(m)))

MRB_API mrb_value mrb_load_proc(mrb_state *mrb, const struct RProc *proc);

/**
 *  It can be used to isolate top-level scopes referenced by blocks generated by
 *  `mrb_load_string_cxt()` or similar called before entering the mruby VM (e.g. from `main()`).
 *  In that case, the `ci` parameter should be `mrb->c->cibase`.
 *
 *      #include <mruby.h>
 *      #include <mruby/compile.h>
 *      #include <mruby/proc.h>
 *
 *      int
 *      main(int argc, char **argv)
 *      {
 *        mrb_state *mrb;
 *        mrb_ccontext *cxt;
 *        mrb_value blk, ret;
 *
 *        mrb = mrb_open();
 *        cxt = mrb_ccontext_new(mrb);
 *        blk = mrb_load_string_cxt(mrb, "x, y, z = 1, 2, 3; proc { [x, y, z] }", cxt);
 *        mrb_vm_ci_env_clear(mrb, mrb->c->cibase);
 *        mrb_load_string_cxt(mrb, "x, y, z = 4, 5, 6", cxt);
 *        ret = mrb_funcall(mrb, blk, "call", 0);
 *        mrb_p(mrb, ret);  // => [1, 2, 3]
 *                          // => [4, 5, 6] if `mrb_vm_ci_env_clear()` is commented out
 *        mrb_ccontext_free(mrb, cxt);
 *        mrb_close(mrb);
 *
 *        return 0;
 *      }
 *
 *  The top-level local variable names stored in `mrb_ccontext` are retained.
 *  Use also `mrb_ccontext_cleanup_local_variables()` at the same time, if necessary.
 */
MRB_API void mrb_vm_ci_env_clear(mrb_state *mrb, mrb_callinfo *ci);

void mrb_vm_ci_proc_set(mrb_callinfo *ci, const struct RProc *p);
struct RClass * mrb_vm_ci_target_class(const mrb_callinfo *ci);
void mrb_vm_ci_target_class_set(mrb_callinfo *ci, struct RClass *tc);
struct REnv * mrb_vm_ci_env(const mrb_callinfo *ci);
void mrb_vm_ci_env_set(mrb_callinfo *ci, struct REnv *e);

MRB_END_DECL


/* ======== mruby/range.h ======== */
/**
** @file mruby/range.h - Range class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_RANGE_H

// #include "common.h" - in amalgam

/**
 * Range class
 */
MRB_BEGIN_DECL

#if defined(MRB_NAN_BOXING) && defined(MRB_64BIT) || defined(MRB_WORD_BOXING)
# define MRB_RANGE_EMBED
#endif

#ifdef MRB_RANGE_EMBED
struct RRange {
  MRB_OBJECT_HEADER;
  mrb_value beg;
  mrb_value end;
  mrb_bool excl;
};
# define mrb_gc_free_range(mrb, p) ((void)0)
# define RANGE_BEG(p) ((p)->beg)
# define RANGE_END(p) ((p)->end)
#else
typedef struct mrb_range_edges {
  mrb_value beg;
  mrb_value end;
} mrb_range_edges;
struct RRange {
  MRB_OBJECT_HEADER;
  mrb_range_edges *edges;
  mrb_bool excl;
};
# define mrb_gc_free_range(mrb, p) mrb_free(mrb, (p)->edges)
# define RANGE_BEG(p) ((p)->edges->beg)
# define RANGE_END(p) ((p)->edges->end)
#endif

#define mrb_range_beg(mrb, r) RANGE_BEG(mrb_range_ptr(mrb, r))
#define mrb_range_end(mrb, r) RANGE_END(mrb_range_ptr(mrb, r))
#define mrb_range_excl_p(mrb, r) RANGE_EXCL(mrb_range_ptr(mrb, r))
#define mrb_range_raw_ptr(r) ((struct RRange*)mrb_ptr(r))
#define mrb_range_value(p) mrb_obj_value((void*)(p))
#define RANGE_EXCL(p) ((p)->excl)

/* A range is born uninitialized: `Range.allocate` hands one out before
   `initialize` has set its ends, and reading them before that flag is on
   reads whatever the allocation left behind. */
#define RANGE_INITIALIZED_FLAG 1
#define RANGE_INITIALIZED(p) ((p)->flags |= RANGE_INITIALIZED_FLAG)
#define RANGE_INITIALIZED_P(p) ((p)->flags & RANGE_INITIALIZED_FLAG)

MRB_API struct RRange* mrb_range_ptr(mrb_state *mrb, mrb_value range);

/*
 * Initializes a Range.
 *
 * If the third parameter is FALSE then it includes the last value in the range.
 * If the third parameter is TRUE then it excludes the last value in the range.
 *
 * @param start the beginning value.
 * @param end the ending value.
 * @param exclude represents the inclusion or exclusion of the last value.
 */
MRB_API mrb_value mrb_range_new(mrb_state *mrb, mrb_value start, mrb_value end, mrb_bool exclude);

enum mrb_range_beg_len {
  MRB_RANGE_TYPE_MISMATCH = 0,  /* (failure) not range */
  MRB_RANGE_OK = 1,             /* (success) range */
  MRB_RANGE_OUT = 2             /* (failure) out of range */
};

MRB_API enum mrb_range_beg_len mrb_range_beg_len(mrb_state *mrb, mrb_value range, mrb_int *begp, mrb_int *lenp, mrb_int len, mrb_bool trunc);

MRB_END_DECL


/* ======== mruby/variable.h ======== */
/**
** @file mruby/variable.h - mruby variables
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_VARIABLE_H

#if defined(__GNUC__) || defined(__clang__)
#define MRB_MEM_PREFETCH(addr) __builtin_prefetch(addr, 0, 1)
#else
#define MRB_MEM_PREFETCH(addr)
#endif

// #include "common.h" - in amalgam

/**
 * Functions to access mruby variables.
 */
MRB_BEGIN_DECL

MRB_API mrb_value mrb_const_get(mrb_state*, mrb_value, mrb_sym);
MRB_API void mrb_const_set(mrb_state*, mrb_value, mrb_sym, mrb_value);
MRB_API mrb_bool mrb_const_defined(mrb_state*, mrb_value, mrb_sym);
MRB_API void mrb_const_remove(mrb_state*, mrb_value, mrb_sym);

MRB_API mrb_bool mrb_iv_name_sym_p(mrb_state *mrb, mrb_sym sym);
MRB_API void mrb_iv_name_sym_check(mrb_state *mrb, mrb_sym sym);
MRB_API mrb_value mrb_obj_iv_get(mrb_state *mrb, struct RObject *obj, mrb_sym sym);
MRB_API void mrb_obj_iv_set(mrb_state *mrb, struct RObject *obj, mrb_sym sym, mrb_value v);
MRB_API mrb_bool mrb_obj_iv_defined(mrb_state *mrb, struct RObject *obj, mrb_sym sym);
MRB_API mrb_value mrb_iv_get(mrb_state *mrb, mrb_value obj, mrb_sym sym);
MRB_API void mrb_iv_set(mrb_state *mrb, mrb_value obj, mrb_sym sym, mrb_value v);
MRB_API mrb_bool mrb_iv_defined(mrb_state*, mrb_value, mrb_sym);
MRB_API mrb_value mrb_iv_remove(mrb_state *mrb, mrb_value obj, mrb_sym sym);
MRB_API void mrb_iv_copy(mrb_state *mrb, mrb_value dst, mrb_value src);
MRB_API mrb_bool mrb_const_defined_at(mrb_state *mrb, mrb_value mod, mrb_sym id);

/**
 * Get a global variable. Will return nil if the var does not exist
 *
 * Example:
 *
 *     !!!ruby
 *     # Ruby style
 *     var = $value
 *
 *     !!!c
 *     // C style
 *     mrb_sym sym = mrb_intern_lit(mrb, "$value");
 *     mrb_value var = mrb_gv_get(mrb, sym);
 *
 * @param mrb The mruby state reference
 * @param sym The name of the global variable
 * @return The value of that global variable. May be nil
 */
MRB_API mrb_value mrb_gv_get(mrb_state *mrb, mrb_sym sym);

/**
 * Set a global variable
 *
 * Example:
 *
 *     !!!ruby
 *     # Ruby style
 *     $value = "foo"
 *
 *     !!!c
 *     // C style
 *     mrb_sym sym = mrb_intern_lit(mrb, "$value");
 *     mrb_gv_set(mrb, sym, mrb_str_new_lit("foo"));
 *
 * @param mrb The mruby state reference
 * @param sym The name of the global variable
 * @param val The value of the global variable
 */
MRB_API void mrb_gv_set(mrb_state *mrb, mrb_sym sym, mrb_value val);

/**
 * Remove a global variable.
 *
 * Example:
 *
 *     # Ruby style
 *     $value = nil
 *
 *     // C style
 *     mrb_sym sym = mrb_intern_lit(mrb, "$value");
 *     mrb_gv_remove(mrb, sym);
 *
 * @param mrb The mruby state reference
 * @param sym The name of the global variable
 */
MRB_API void mrb_gv_remove(mrb_state *mrb, mrb_sym sym);

/**
 * Turn a global variable name into a virtual one: `mrb_gv_get()` and
 * `mrb_gv_set()` on `sym` call `get` and `set` instead of touching the
 * stored value, so a name whose semantics are not "one process-wide slot"
 * (CRuby's `$~` is per method scope) can keep its global spelling. The
 * dispatch lives behind a sentinel stored in the globals table itself, so
 * the name stays defined and listed in `global_variables`, and an ordinary
 * global pays one type test on access. `set` may raise; removing the name
 * with `mrb_gv_remove()` removes the hook with it.
 *
 * @param mrb The mruby state reference
 * @param sym The name of the global variable
 * @param get Called to produce the variable's value
 * @param set Called with the value assigned to the variable
 */
MRB_API void mrb_gv_define_virtual(mrb_state *mrb, mrb_sym sym, mrb_value (*get)(mrb_state*), void (*set)(mrb_state*, mrb_value));

MRB_API mrb_value mrb_cv_get(mrb_state *mrb, mrb_value mod, mrb_sym sym);
MRB_API void mrb_mod_cv_set(mrb_state *mrb, struct RClass * c, mrb_sym sym, mrb_value v);
MRB_API void mrb_cv_set(mrb_state *mrb, mrb_value mod, mrb_sym sym, mrb_value v);
MRB_API mrb_bool mrb_cv_defined(mrb_state *mrb, mrb_value mod, mrb_sym sym);

/* return non zero to break the loop */
typedef int (mrb_iv_foreach_func)(mrb_state*,mrb_sym,mrb_value,void*);
MRB_API void mrb_iv_foreach(mrb_state *mrb, mrb_value obj, mrb_iv_foreach_func *func, void *p);

MRB_END_DECL


/* ======== mruby/numeric.h ======== */
/**
** @file mruby/numeric.h - Numeric, Integer, Float class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_NUMERIC_H

// #include "common.h" - in amalgam

/**
 * Numeric class and it's sub-classes.
 *
 * Integer and Float
 */
MRB_BEGIN_DECL

#define TYPED_POSFIXABLE(f,t) ((f) <= (t)MRB_FIXNUM_MAX)
#define TYPED_NEGFIXABLE(f,t) ((f) >= (t)MRB_FIXNUM_MIN)
#define TYPED_FIXABLE(f,t) (TYPED_POSFIXABLE(f,t) && TYPED_NEGFIXABLE(f,t))
#define POSFIXABLE(f) TYPED_POSFIXABLE(f,mrb_int)
#define NEGFIXABLE(f) TYPED_NEGFIXABLE(f,mrb_int)
#define FIXABLE(f) TYPED_FIXABLE(f,mrb_int)
#ifndef MRB_NO_FLOAT
/* whether a float fits in mrb_int; an mrb_int past MRB_FIXNUM_MAX is still
   an Integer (boxed), so the bound is the type's, written as powers of two
   that a float holds exactly */
#ifdef MRB_INT64
#define FIXABLE_FLOAT(f) ((f)>=-9223372036854775808.0 && (f)<9223372036854775808.0)
#else
#define FIXABLE_FLOAT(f) ((f)>=-2147483648.0 && (f)<2147483648.0)
#endif
#endif

/* utility functions */
MRB_API mrb_value mrb_num_add(mrb_state *mrb, mrb_value x, mrb_value y);
MRB_API mrb_value mrb_num_sub(mrb_state *mrb, mrb_value x, mrb_value y);
MRB_API mrb_value mrb_num_mul(mrb_state *mrb, mrb_value x, mrb_value y);
/* obsolete old names */
#define mrb_num_plus(mrb, x, y) mrb_num_add(mrb, x, y)
#define mrb_num_minus(mrb, x, y) mrb_num_sub(mrb, x, y)

/* Answer with the Integer that holds a C integer of a width mrb_int may be
   too narrow for: a time_t, a size_t, a count.  Inside mrb_int the answer is a
   Fixnum, outside it a Bignum, and where the build carries no mruby-bigint
   there is no Integer wide enough and the call raises RangeError.  Reach for
   these rather than mrb_bint_* so a caller needs neither the gem's headers nor
   an #ifdef of its own. */
MRB_API mrb_value mrb_uint64_value(mrb_state *mrb, uint64_t v);
MRB_API mrb_value mrb_int64_value(mrb_state *mrb, int64_t v);

/* The same boundary read from the other side: the C integer an Integer holds.
   A value inside the width answers itself however it is stored, a Fixnum and
   a Bignum alike, and one outside it raises RangeError, so what went through
   the calls above comes back through these.  A Float or a Rational is taken
   as mrb_ensure_integer_type() takes it, and what has no integer to give
   raises TypeError.

   Spelled `as` because that is what this direction is called here, as in
   mrb_as_int(), mrb_as_float() and mrb_bint_as_int64(). */
MRB_API uint64_t mrb_as_uint64(mrb_state *mrb, mrb_value x);
MRB_API int64_t mrb_as_int64(mrb_state *mrb, mrb_value x);

/* The same, spelled for the C types a library counts in, whose own width
   varies by platform: a size_t is 32 bits where the time_t beside it is 64.
   A caller passes what it holds and does not have to know which of the two
   above that is today.

   Named `value_from_` rather than `_value` on purpose.  `mrb_int_value` reads
   one way only, since an int is not a property something has; `mrb_size_value`
   would read as the size of a value as readily as a value from a size, beside
   mrb_hash_size and mrb_bint_bytes_size which are exactly that.  And `mrb_ssize`
   is already a type here, an mrb_int or an intptr_t, which is not the ssize_t
   this takes: they differ in width wherever mrb_int is 32 bits. */
#define mrb_value_from_size_t(mrb, v)   mrb_uint64_value((mrb), (uint64_t)(v))
#define mrb_value_from_ssize_t(mrb, v)  mrb_int64_value((mrb), (int64_t)(v))

#ifdef MRB_USE_BIGINT
/* An Integer as the bytes a wire format spells, most significant first, with
   the sign kept apart from them: what CBOR's bignum tags and ASN.1's INTEGER
   are written in.  This is not the order the limbs sit in, which is whatever
   this machine stores an integer in and is what mrb_bint_new_bytes() reads.

   mrb_integer_to_bytes() answers the bytes the magnitude needs, and writes
   them only when `buf` is not NULL and `len` is at least that, so asking with
   NULL is how a caller learns what to allocate.  `sign` takes -1, 0 or 1, and
   may be NULL.  Zero needs no bytes and answers 0.

   mrb_integer_from_bytes() reads them back.  Leading zero bytes are allowed
   and drop out, a `sign` of 0 answers 0 whatever the bytes say, and the
   answer is a Fixnum where the value fits one.

   Declared where the conversions above are, but carried by mruby-bigint: a
   build without it has no Integer these are for. */
MRB_API size_t mrb_integer_to_bytes(mrb_state *mrb, mrb_value x, uint8_t *buf, size_t len, int *sign);
MRB_API mrb_value mrb_integer_from_bytes(mrb_state *mrb, const uint8_t *bytes, size_t len, int sign);
#endif

MRB_API mrb_value mrb_integer_to_str(mrb_state *mrb, mrb_value x, mrb_int base);
MRB_API char *mrb_int_to_cstr(char *buf, size_t len, mrb_int n, mrb_int base);

/* obsolete function(s); will be removed */
#define mrb_fixnum_to_str(mrb, x, base) mrb_integer_to_str(mrb, x, base)

#ifndef __has_builtin
  #define __has_builtin(x) 0
#endif

#if (defined(__GNUC__) && __GNUC__ >= 5) ||   \
    (__has_builtin(__builtin_add_overflow) && \
     __has_builtin(__builtin_sub_overflow) && \
     __has_builtin(__builtin_mul_overflow))
# define MRB_HAVE_TYPE_GENERIC_CHECKED_ARITHMETIC_BUILTINS
#endif

/*
// Clang 3.8 and 3.9 have problem compiling mruby in 32-bit mode, when MRB_INT64 is set
// because of missing __mulodi4 and similar functions in its runtime. We need to use custom
// implementation for them.
*/
#ifdef MRB_HAVE_TYPE_GENERIC_CHECKED_ARITHMETIC_BUILTINS
#if defined(__clang__) && (__clang_major__ == 3) && (__clang_minor__ >= 8) && \
    defined(MRB_32BIT) && defined(MRB_INT64)
#undef MRB_HAVE_TYPE_GENERIC_CHECKED_ARITHMETIC_BUILTINS
#endif
#endif

#ifdef MRB_HAVE_TYPE_GENERIC_CHECKED_ARITHMETIC_BUILTINS

static inline mrb_bool
mrb_int_add_overflow(mrb_int augend, mrb_int addend, mrb_int *sum)
{
  return __builtin_add_overflow(augend, addend, sum);
}

static inline mrb_bool
mrb_int_sub_overflow(mrb_int minuend, mrb_int subtrahend, mrb_int *difference)
{
  return __builtin_sub_overflow(minuend, subtrahend, difference);
}

static inline mrb_bool
mrb_int_mul_overflow(mrb_int multiplier, mrb_int multiplicand, mrb_int *product)
{
  return __builtin_mul_overflow(multiplier, multiplicand, product);
}

#else

#define MRB_INT_OVERFLOW_MASK ((mrb_uint)1 << (MRB_INT_BIT - 1))

static inline mrb_bool
mrb_int_add_overflow(mrb_int a, mrb_int b, mrb_int *c)
{
  mrb_uint x = (mrb_uint)a;
  mrb_uint y = (mrb_uint)b;
  mrb_uint z = (mrb_uint)(x + y);
  *c = (mrb_int)z;
  return !!(((x ^ z) & (y ^ z)) & MRB_INT_OVERFLOW_MASK);
}

static inline mrb_bool
mrb_int_sub_overflow(mrb_int a, mrb_int b, mrb_int *c)
{
  mrb_uint x = (mrb_uint)a;
  mrb_uint y = (mrb_uint)b;
  mrb_uint z = (mrb_uint)(x - y);
  *c = (mrb_int)z;
  return !!(((x ^ z) & (~y ^ z)) & MRB_INT_OVERFLOW_MASK);
}

static inline mrb_bool
mrb_int_mul_overflow(mrb_int a, mrb_int b, mrb_int *c)
{
#ifdef MRB_INT32
  int64_t n = (int64_t)a * b;
  *c = (mrb_int)n;
  return n > MRB_INT_MAX || n < MRB_INT_MIN;
#else /* MRB_INT64 */
  *c = a * b;
  if (a > 0 && b > 0 && a > MRB_INT_MAX / b) return TRUE;
  if (a < 0 && b > 0 && a < MRB_INT_MIN / b) return TRUE;
  if (a > 0 && b < 0 && b < MRB_INT_MIN / a) return TRUE;
  if (a < 0 && b < 0 && (a <= MRB_INT_MIN || b <= MRB_INT_MIN || -a > MRB_INT_MAX / -b))
    return TRUE;
  return FALSE;
#endif
}

#undef MRB_INT_OVERFLOW_MASK

#endif

#ifndef MRB_NO_FLOAT

# define MRB_FLT_RADIX          FLT_RADIX

# ifdef MRB_USE_FLOAT32
#  define MRB_FLT_MANT_DIG      FLT_MANT_DIG
#  define MRB_FLT_EPSILON       FLT_EPSILON
#  define MRB_FLT_DIG           FLT_DIG
#  define MRB_FLT_MIN_EXP       FLT_MIN_EXP
#  define MRB_FLT_MIN           FLT_MIN
#  define MRB_FLT_MIN_10_EXP    FLT_MIN_10_EXP
#  define MRB_FLT_MAX_EXP       FLT_MAX_EXP
#  define MRB_FLT_MAX           FLT_MAX
#  define MRB_FLT_MAX_10_EXP    FLT_MAX_10_EXP

# else /* not MRB_USE_FLOAT32 */
#  define MRB_FLT_MANT_DIG      DBL_MANT_DIG
#  define MRB_FLT_EPSILON       DBL_EPSILON
#  define MRB_FLT_DIG           DBL_DIG
#  define MRB_FLT_MIN_EXP       DBL_MIN_EXP
#  define MRB_FLT_MIN           DBL_MIN
#  define MRB_FLT_MIN_10_EXP    DBL_MIN_10_EXP
#  define MRB_FLT_MAX_EXP       DBL_MAX_EXP
#  define MRB_FLT_MAX           DBL_MAX
#  define MRB_FLT_MAX_10_EXP    DBL_MAX_10_EXP
# endif /* MRB_USE_FLOAT32 */

MRB_API mrb_value mrb_float_to_integer(mrb_state *mrb, mrb_value val);

/* internal functions */
mrb_float mrb_div_float(mrb_float x, mrb_float y);
mrb_value mrb_float_to_str(mrb_state *mrb, mrb_value x, const char *fmt);
int mrb_format_float(mrb_float f, char *buf, size_t buf_size, char fmt, int prec, char sign);

#endif /* MRB_NO_FLOAT */

MRB_END_DECL


/* ======== mruby/error.h ======== */
/**
** @file mruby/error.h - Exception class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_ERROR_H

// #include "common.h" - in amalgam
#include <string.h>

/**
 * mruby error handling.
 */
MRB_BEGIN_DECL

struct RException {
  MRB_OBJECT_HEADER;
  struct iv_tbl *iv;
  struct RBasic *mesg;         // NULL or probably RString
  struct RBasic *backtrace;    // NULL, RArray or RData
};

/* error that should terminate execution */
#define MRB_EXC_EXIT 65536
#define MRB_EXC_EXIT_P(e) ((e)->flags & MRB_EXC_EXIT)
/* retrieve status value from exc; need <mruby/variable.h> and <mruby/presym.h> */
#define MRB_EXC_EXIT_STATUS(mrb,e) ((int)mrb_as_int((mrb),mrb_obj_iv_get((mrb),(e),MRB_IVSYM(status))))
/* exit with SystemExit status */
#define MRB_EXC_CHECK_EXIT(mrb,e) do {if (MRB_EXC_EXIT_P(e)) exit(MRB_EXC_EXIT_STATUS((mrb),(e)));} while (0)

#define mrb_exc_ptr(v) ((struct RException*)mrb_ptr(v))

MRB_API mrb_noreturn void mrb_sys_fail(mrb_state *mrb, const char *mesg);
MRB_API mrb_value mrb_exc_new_str(mrb_state *mrb, struct RClass* c, mrb_value str);
#define mrb_exc_new_lit(mrb, c, lit) mrb_exc_new_str(mrb, c, mrb_str_new_lit(mrb, lit))
MRB_API mrb_noreturn void mrb_no_method_error(mrb_state *mrb, mrb_sym id, mrb_value args, const char *fmt, ...);

/* On 32-bit platforms whose ABI gives uint64_t/double 8-byte alignment
   (ARM, MIPS, PowerPC, xtensa, ...), embedding mrb_value directly in
   RBreak forces 8-byte alignment that pushes the struct past the 5-word
   RVALUE budget via padding.  Store the value bits as a uint32_t array
   (4-byte aligned) to dodge that padding.  Word-boxing's mrb_value is
   just a uintptr_t with no over-alignment, and 64-bit platforms have no
   alignment gap to begin with, so neither needs the workaround. */
#if defined(MRB_64BIT) || defined(MRB_WORD_BOXING)
#undef MRB_USE_RBREAK_VALUE_UNION
#else
#define MRB_USE_RBREAK_VALUE_UNION 1
#endif

/*
 *  flags:
 *      0..7:   enum mrb_vtype (only when MRB_USE_RBREAK_VALUE_UNION and
 *              !MRB_NAN_BOXING; nan-boxing encodes the type in the bits)
 *      8..10:  RBREAK_TAGs in src/vm.c (otherwise, set to 0)
 */
struct RBreak {
  MRB_OBJECT_HEADER;
  uintptr_t ci_break_index; // The top-level ci index to break. One before the return destination.
#ifndef MRB_USE_RBREAK_VALUE_UNION
  mrb_value val;
#elif defined(MRB_NAN_BOXING)
  /* nan-boxing: mrb_value is a single 64-bit word (type encoded in NaN bits) */
  uint32_t value[sizeof(mrb_value) / sizeof(uint32_t)];
#else
  /* no-boxing: store only the union bits; tt goes in flags */
  uint32_t value[sizeof(union mrb_value_union) / sizeof(uint32_t)];
#endif
};

#ifndef MRB_USE_RBREAK_VALUE_UNION
#define mrb_break_value_get(brk) ((brk)->val)
#define mrb_break_value_set(brk, v) ((brk)->val = v)
#elif defined(MRB_NAN_BOXING)
static inline mrb_value
mrb_break_value_get(struct RBreak *brk)
{
  mrb_value val;
  memcpy(&val, brk->value, sizeof(val));
  return val;
}
static inline void
mrb_break_value_set(struct RBreak *brk, mrb_value val)
{
  memcpy(brk->value, &val, sizeof(val));
}
#else
#define RBREAK_VALUE_TT_MASK ((1 << 8) - 1)
static inline mrb_value
mrb_break_value_get(struct RBreak *brk)
{
  mrb_value val;
  memcpy(&val.value, brk->value, sizeof(val.value));
  val.tt = (enum mrb_vtype)(brk->flags & RBREAK_VALUE_TT_MASK);
  return val;
}
static inline void
mrb_break_value_set(struct RBreak *brk, mrb_value val)
{
  memcpy(brk->value, &val.value, sizeof(val.value));
  brk->flags &= ~RBREAK_VALUE_TT_MASK;
  brk->flags |= val.tt;
}
#endif  /* MRB_USE_RBREAK_VALUE_UNION */

/**
 * Error check
 *
 */
/* clear error status in the mrb_state structure */
MRB_API void mrb_clear_error(mrb_state *mrb);
/* returns TRUE if error in the previous call; internally calls mrb_clear_error() */
MRB_API mrb_bool mrb_check_error(mrb_state *mrb);

/**
 * Protect
 *
 */
typedef mrb_value mrb_protect_error_func(mrb_state *mrb, void *userdata);
MRB_API mrb_value mrb_protect_error(mrb_state *mrb, mrb_protect_error_func *body, void *userdata, mrb_bool *error);

/**
 * Protect (takes mrb_value for body argument)
 *
 * Implemented in the mruby-error mrbgem
 */
MRB_API mrb_value mrb_protect(mrb_state *mrb, mrb_func_t body, mrb_value data, mrb_bool *state);

/**
 * Ensure
 *
 * Implemented in the mruby-error mrbgem
 */
MRB_API mrb_value mrb_ensure(mrb_state *mrb, mrb_func_t body, mrb_value b_data,
                             mrb_func_t ensure, mrb_value e_data);

/**
 * Rescue
 *
 * Implemented in the mruby-error mrbgem
 */
MRB_API mrb_value mrb_rescue(mrb_state *mrb, mrb_func_t body, mrb_value b_data,
                             mrb_func_t rescue, mrb_value r_data);

/**
 * Rescue exception
 *
 * Implemented in the mruby-error mrbgem
 */
MRB_API mrb_value mrb_rescue_exceptions(mrb_state *mrb, mrb_func_t body, mrb_value b_data,
                                        mrb_func_t rescue, mrb_value r_data,
                                        mrb_int len, struct RClass **classes);

/**
 *  Calls `func` via `mrb_protect_error()` and then always executes the user block exactly once.
 *  Even if a global jump (similar to a Ruby exception) occurs within `func`, the block will be executed,
 *  and after the block's completion, the global jump will be re-thrown.
 *
 *  By checking `mrb->exc != NULL` within the block, you can determine if a global jump occurred in `func`.
 *
 *  If you want to suppress the global jump and continue processing, use `mrb_clear_error(mrb); break;`.
 *
 *  - `mrb`: The mruby state reference
 *  - `result_var`: Pre-defined mrb_value type variable (to receive `func`'s return value)
 *  - `func`: Function to call (compatible with `mrb_protect_error_func`)
 *  - `data`: User data to pass to `func`
 *
 *  Example:
 *
 *      mrb_value result;
 *      MRB_ENSURE(mrb, result, body_func, userdata) {
 *        // This block is always executed (equivalent to Ruby's ensure)
 *
 *        if (mrb->exc) {
 *          // Post-processing when an exception occurs
 *        }
 *
 *        // To ignore the global jump, use `mrb_clear_error(mrb); break;` here
 *      }
 */
#define MRB_ENSURE(mrb, result_var, func, data) \
        for (mrb_bool MRB_UNIQNAME(_break_) = FALSE; \
             !MRB_UNIQNAME(_break_) && \
                (((result_var) = mrb_protect_error(mrb, func, data, &MRB_UNIQNAME(_break_))), \
                 ((mrb)->exc = (MRB_UNIQNAME(_break_) ? mrb_obj_ptr((result_var)) : NULL)), \
                 TRUE); \
             (void)(MRB_UNIQNAME(_break_) && (mrb)->jmp && (mrb_exc_raise(mrb, result_var), TRUE)), \
                MRB_UNIQNAME(_break_) = TRUE)

MRB_END_DECL


/* ======== mruby/data.h ======== */
/**
** @file mruby/data.h - Data class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_DATA_H

// #include "common.h" - in amalgam

/**
 * Custom C wrapped data.
 *
 * Defining Ruby wrappers around native objects.
 */
MRB_BEGIN_DECL

/**
 * Custom data type description.
 */
typedef struct mrb_data_type {
  /** data type name */
  const char *struct_name;

  /** data type release function pointer */
  void (*dfree)(mrb_state *mrb, void*);
} mrb_data_type;

struct RData {
  MRB_OBJECT_HEADER;
  struct iv_tbl *iv;
  const mrb_data_type *type;
  void *data;
};

MRB_API struct RData *mrb_data_object_alloc(mrb_state *mrb, struct RClass* klass, void *datap, const mrb_data_type *type);

#define Data_Wrap_Struct(mrb,klass,type,ptr)\
  mrb_data_object_alloc(mrb,klass,ptr,type)

#define Data_Make_Struct(mrb,klass,strct,type,sval,data_obj) do { \
  (data_obj) = Data_Wrap_Struct(mrb,klass,type,NULL);\
  (sval) = (strct*)mrb_malloc(mrb, sizeof(strct));                     \
  { static const strct zero = { 0 }; *(sval) = zero; };\
  (data_obj)->data = (sval);\
} while (0)

#define RDATA(obj)         ((struct RData*)(mrb_ptr(obj)))
#define DATA_PTR(d)        (RDATA(d)->data)
#define DATA_TYPE(d)       (RDATA(d)->type)
MRB_API void mrb_data_check_type(mrb_state *mrb, mrb_value, const mrb_data_type*);
MRB_API void *mrb_data_get_ptr(mrb_state *mrb, mrb_value, const mrb_data_type*);
#define DATA_GET_PTR(mrb,obj,dtype,type) (type*)mrb_data_get_ptr(mrb,obj,dtype)
MRB_API void *mrb_data_check_get_ptr(mrb_state *mrb, mrb_value, const mrb_data_type*);
#define DATA_CHECK_GET_PTR(mrb,obj,dtype,type) (type*)mrb_data_check_get_ptr(mrb,obj,dtype)

/* obsolete functions and macros */
#define mrb_data_check_and_get(mrb,obj,dtype) mrb_data_get_ptr(mrb,obj,dtype)
#define mrb_get_datatype(mrb,val,type) mrb_data_get_ptr(mrb, val, type)
#define mrb_check_datatype(mrb,val,type) mrb_data_get_ptr(mrb, val, type)
#define Data_Get_Struct(mrb,obj,type,sval) do {\
  *(void**)&sval = mrb_data_get_ptr(mrb, obj, type); \
} while (0)

MRB_INLINE void
mrb_data_init(mrb_value v, void *ptr, const mrb_data_type *type)
{
  mrb_assert(mrb_data_p(v));
  DATA_PTR(v) = ptr;
  DATA_TYPE(v) = type;
}

MRB_END_DECL


/* ======== mruby/istruct.h ======== */
/**
** @file mruby/istruct.h - Inline structures
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_ISTRUCT_H

// #include "common.h" - in amalgam
#include <string.h>

/**
 * Inline structures that fit in RVALUE
 *
 * They cannot have finalizer, and cannot have instance variables.
 */
MRB_BEGIN_DECL

#define ISTRUCT_DATA_SIZE (sizeof(void*) * 3)

struct RIStruct {
  MRB_OBJECT_HEADER;
  union {
    intptr_t inline_alignment[3];
    char inline_data[ISTRUCT_DATA_SIZE];
  };
};

#define RISTRUCT(obj)         ((struct RIStruct*)(mrb_ptr(obj)))
#define ISTRUCT_PTR(obj)      (RISTRUCT(obj)->inline_data)

MRB_INLINE mrb_int mrb_istruct_size(void)
{
  return ISTRUCT_DATA_SIZE;
}

MRB_INLINE void* mrb_istruct_ptr(mrb_value object)
{
  return ISTRUCT_PTR(object);
}

MRB_INLINE void mrb_istruct_copy(mrb_value dest, mrb_value src)
{
  memcpy(ISTRUCT_PTR(dest), ISTRUCT_PTR(src), ISTRUCT_DATA_SIZE);
}

MRB_END_DECL

/* mruby/mempool.h - already included */

/* ======== mruby/debug.h ======== */
/**
** @file mruby/debug.h - mruby debug info
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_DEBUG_H

// #include "common.h" - in amalgam

/**
 * mruby Debugging.
 */
MRB_BEGIN_DECL

typedef enum mrb_debug_line_type {
  mrb_debug_line_ary = 0,
  mrb_debug_line_flat_map,
  mrb_debug_line_packed_map
} mrb_debug_line_type;

typedef struct mrb_irep_debug_info_line {
  uint32_t start_pos;
  uint16_t line;
} mrb_irep_debug_info_line;

typedef struct mrb_irep_debug_info_file {
  uint32_t start_pos;
  mrb_sym filename_sym;
  uint32_t line_entry_count;
  mrb_debug_line_type line_type;
  union {
    const char *s;
    void *ptr;
    const uint16_t *ary;
    const mrb_irep_debug_info_line *flat_map;
    const uint8_t *packed_map;
  } lines;
} mrb_irep_debug_info_file;

typedef struct mrb_irep_debug_info {
  uint32_t pc_count;
  uint16_t flen;
  mrb_irep_debug_info_file **files;
} mrb_irep_debug_info;

/*
 * get filename from irep's debug info and program counter
 * @return returns NULL if not found
 */
MRB_API const char *mrb_debug_get_filename(mrb_state *mrb, const mrb_irep *irep, uint32_t pc);

/*
 * get line from irep's debug info and program counter
 * @return returns -1 if not found
 */
MRB_API int32_t mrb_debug_get_line(mrb_state *mrb, const mrb_irep *irep, uint32_t pc);

/*
 * get line and filename from irep's debug info and program counter
 * @return returns FALSE if not found
 */
MRB_API mrb_bool mrb_debug_get_position(mrb_state *mrb, const mrb_irep *irep, uint32_t pc, int32_t *lp, const char **fp);

MRB_API void mrb_debug_info_free(mrb_state *mrb, mrb_irep_debug_info *d);

MRB_END_DECL


/* ======== mruby/dump.h ======== */
/**
** @file mruby/dump.h - mruby binary dumper (mrbc binary format)
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_DUMP_H

// #include <mruby.h> - in amalgam
// #include <mruby/irep.h> - in amalgam
// #include "common.h" - in amalgam

/**
 * Dumping compiled mruby script.
 */
MRB_BEGIN_DECL

/* flags for mrb_dump_irep and mrb_dump_irep_binary */
#define MRB_DUMP_DEBUG_INFO 1
#define MRB_DUMP_STATIC 2
#define MRB_DUMP_NO_LVAR 4

#ifndef MRB_NO_STDIO
MRB_API mrb_value mrb_load_irep_file(mrb_state*,FILE*);
MRB_API mrb_value mrb_load_irep_file_cxt(mrb_state*, FILE*, mrb_ccontext*);
MRB_API mrb_irep *mrb_read_irep_file(mrb_state*, FILE*);
MRB_API int mrb_dump_irep_binary(mrb_state*, const mrb_irep*, uint8_t, FILE*);
#endif

/* Write the binary representation of `irep` to a buffer this allocates and
 * stores in `*bin`, its size in `*bin_size`; the caller frees the buffer with
 * mrb_free(). Answers MRB_DUMP_OK, or one of the error codes below.
 *
 * What travels is the irep alone: the code, its pool, its symbols and its
 * child ireps. The environment around it does not. A proc built from a
 * loaded irep has no REnv, so a block that read an outer local reads nil
 * there rather than raising, where a method or a constant the other side
 * lacks raises as usual.
 */
MRB_API int mrb_dump_irep(mrb_state *mrb, const mrb_irep *irep, uint8_t flags, uint8_t **bin, size_t *bin_size);
/* avoid mrb_read_irep(); use mrb_read_irep_buf() instead (may cause buffer overflow) */
MRB_API mrb_irep *mrb_read_irep(mrb_state*, const uint8_t*);
MRB_API mrb_irep *mrb_read_irep_buf(mrb_state*, const void*, size_t);

/* dump/load error code
 *
 * NOTE: MRB_DUMP_GENERAL_FAILURE is caused by
 * unspecified issues like malloc failed.
 */
#define MRB_DUMP_OK                     0
#define MRB_DUMP_GENERAL_FAILURE      (-1)
#define MRB_DUMP_WRITE_FAULT          (-2)
#define MRB_DUMP_READ_FAULT           (-3)
#define MRB_DUMP_INVALID_FILE_HEADER  (-4)
#define MRB_DUMP_INVALID_IREP         (-5)
#define MRB_DUMP_INVALID_ARGUMENT     (-6)

/* null symbol length */
#define MRB_DUMP_NULL_SYM_LEN         0xFFFF

/* Rite Binary File header */
#define RITE_BINARY_IDENT              "RITE"
/* Binary Format Version Major:Minor */
/*   Major: Incompatible to prior versions */
/*   Minor: Upper-compatible to prior versions */
#define RITE_BINARY_MAJOR_VER          "04"
#define RITE_BINARY_MINOR_VER          "00"
#define RITE_BINARY_FORMAT_VER         RITE_BINARY_MAJOR_VER RITE_BINARY_MINOR_VER
#define RITE_COMPILER_NAME             "MATZ"
#define RITE_COMPILER_VERSION          "0000"

#define RITE_VM_VER                    "0400"

#define RITE_BINARY_EOF                "END\0"
#define RITE_SECTION_IREP_IDENT        "IREP"
#define RITE_SECTION_DEBUG_IDENT       "DBG\0"
#define RITE_SECTION_LV_IDENT          "LVAR"

#define MRB_DUMP_DEFAULT_STR_LEN      128
#define MRB_DUMP_ALIGNMENT            sizeof(uint32_t)

/* binary header */
struct rite_binary_header {
  uint8_t binary_ident[4];    /* Binary Identifier */
  uint8_t major_version[2];   /* Binary Format Major Version */
  uint8_t minor_version[2];   /* Binary Format Minor Version */
  uint8_t binary_size[4];     /* Binary Size */
  uint8_t compiler_name[4];   /* Compiler name */
  uint8_t compiler_version[4];
};

/* section header */
#define RITE_SECTION_HEADER \
  uint8_t section_ident[4]; \
  uint8_t section_size[4]

struct rite_section_header {
  RITE_SECTION_HEADER;
};

struct rite_section_irep_header {
  RITE_SECTION_HEADER;

  uint8_t rite_version[4];    /* Rite Instruction Specification Version */
};

struct rite_section_debug_header {
  RITE_SECTION_HEADER;
};

struct rite_section_lv_header {
  RITE_SECTION_HEADER;
};

#define RITE_LV_NULL_MARK              UINT16_MAX

struct rite_binary_footer {
  RITE_SECTION_HEADER;
};

static inline size_t
uint8_to_bin(uint8_t s, uint8_t *bin)
{
  *bin = s;
  return sizeof(uint8_t);
}

static inline size_t
uint16_to_bin(uint16_t s, uint8_t *bin)
{
  *bin++ = (s >> 8) & 0xff;
  *bin   = s & 0xff;
  return sizeof(uint16_t);
}

static inline size_t
uint32_to_bin(uint32_t l, uint8_t *bin)
{
  *bin++ = (l >> 24) & 0xff;
  *bin++ = (l >> 16) & 0xff;
  *bin++ = (l >> 8) & 0xff;
  *bin   = l & 0xff;
  return sizeof(uint32_t);
}

static inline uint32_t
bin_to_uint32(const uint8_t *bin)
{
  return (uint32_t)bin[0] << 24 |
         (uint32_t)bin[1] << 16 |
         (uint32_t)bin[2] << 8  |
         (uint32_t)bin[3];
}

static inline uint16_t
bin_to_uint16(const uint8_t *bin)
{
  return (uint16_t)bin[0] << 8 |
         (uint16_t)bin[1];
}

static inline uint8_t
bin_to_uint8(const uint8_t *bin)
{
  return (uint8_t)bin[0];
}

MRB_END_DECL

/* mruby/irep.h - already included */

/* ======== mruby/re.h ======== */
/**
** @file mruby/re.h - Regexp class
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_RE_H

MRB_BEGIN_DECL

#define REGEXP_CLASS          "Regexp"

MRB_END_DECL


/* ======== mruby/throw.h ======== */
/**
** @file mruby/throw.h - mruby exception throwing handler
**
** See Copyright Notice in mruby.h
**
** WARNING: This header is for mruby core internal use only.
** Do not include this header in user code or mrbgems.
**
** When MRB_USE_CXX_EXCEPTION is defined, this header requires C++
** compilation. C source files that include this header will fail
** to compile when linked into C++ projects using MRB_USE_CXX_EXCEPTION.
**
** For exception-safe code in mrbgems and user code, use the
** mrb_protect_error() API from <mruby/error.h> instead:
**
**   #include <mruby/error.h>
**
**   mrb_value my_func_body(mrb_state *mrb, void *data) {
**     // code that may raise exceptions
**     return result;
**   }
**
**   void my_func(mrb_state *mrb) {
**     mrb_bool error;
**     mrb_value result = mrb_protect_error(mrb, my_func_body, data, &error);
**     // cleanup code runs here regardless of exception
**     if (error) mrb_exc_raise(mrb, result);
**   }
*/

#define MRB_THROW_H

#if defined(MRB_USE_CXX_ABI) && !defined(__cplusplus)
#  error Trying to use C++ exception handling in C code
#endif

#if defined(MRB_USE_CXX_EXCEPTION)

# if defined(__cplusplus)

#define MRB_TRY(buf) try {
#define MRB_CATCH(buf) } catch(mrb_jmpbuf *e) { if (e != (buf)) { throw e; }
#define MRB_END_EXC(buf)  }

#define MRB_THROW(buf) throw(buf)
typedef void *mrb_jmpbuf_impl;

# else
# error "need to be compiled with C++ compiler"
# endif  /* __cplusplus */

#else

#include <setjmp.h>

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
#define MRB_SETJMP _setjmp
#define MRB_LONGJMP _longjmp
#elif defined(__MINGW64__) && !defined(_M_ARM64) && !defined(__clang__) && defined(__GNUC__) && __GNUC__ >= 4
#define MRB_SETJMP __builtin_setjmp
#define MRB_LONGJMP __builtin_longjmp
#else
#define MRB_SETJMP setjmp
#define MRB_LONGJMP longjmp
#endif

#define MRB_TRY(buf) if (MRB_SETJMP((buf)->impl) == 0) {
#define MRB_CATCH(buf) } else {
#define MRB_END_EXC(buf) }

#define MRB_THROW(buf) MRB_LONGJMP((buf)->impl, 1);
#define mrb_jmpbuf_impl jmp_buf

#endif

struct mrb_jmpbuf {
  mrb_jmpbuf_impl impl;
};


/* ======== mruby/khash.h ======== */
/**
** @file mruby/khash.h - Hash for mruby
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_KHASH_H

#include <string.h>

// #include <mruby.h> - in amalgam
// #include "common.h" - in amalgam

/**
 * khash definitions used in mruby's hash table.
 */
MRB_BEGIN_DECL

typedef uint32_t khint_t;
typedef khint_t khiter_t;

#ifndef KHASH_INITIAL_SIZE
# define KHASH_INITIAL_SIZE 32
#endif
#define KHASH_MIN_SIZE 8
#define KHASH_SMALL_LIMIT 4

#define KH_UPPER_BOUND(x) ((x) - ((x)>>3))   /* 87.5% load factor */

/* extern uint8_t __m[]; */

/* mask for flags */
static const uint8_t __m_empty[]  = {0x02, 0x08, 0x20, 0x80};
static const uint8_t __m_del[]    = {0x01, 0x04, 0x10, 0x40};
static const uint8_t __m_either[] = {0x03, 0x0c, 0x30, 0xc0};


#define __ac_isempty(ed_flag, i) (ed_flag[(i)/4]&__m_empty[(i)%4])
#define __ac_isdel(ed_flag, i) (ed_flag[(i)/4]&__m_del[(i)%4])
#define __ac_iseither(ed_flag, i) (ed_flag[(i)/4]&__m_either[(i)%4])
#define khash_power2(v) do { \
  v--;\
  v |= v >> 1;\
  v |= v >> 2;\
  v |= v >> 4;\
  v |= v >> 8;\
  v |= v >> 16;\
  v++;\
} while (0)
#define khash_mask(h) ((h)->n_buckets-1)
#define khash_upper_bound(h) (KH_UPPER_BOUND((h)->n_buckets))

/*
 * A hash/eql callback that dispatches into Ruby (as mruby-set does) can mutate
 * the same table mid-probe: a rehash frees h->data, leaving the keys/flags
 * pointers cached before the callback dangling. Snapshot h->data and
 * h->n_buckets around every such callback and raise if either changed, the
 * way Hash does with H_CHECK_MODIFIED, so the stale pointers are never
 * dereferenced. The address alone is not enough: the allocator can hand a
 * smaller replacement table back at the address the old one had.
 */
#define KHASH_CHECK_MODIFIED(mrb, h, data0, n0)                          \
  do {                                                                   \
    if ((h)->data != (data0) || (h)->n_buckets != (n0))                  \
      mrb_raise((mrb), E_RUNTIME_ERROR, "hash table modified during callback"); \
  } while (0)

/* BREAKING CHANGE: khash structure optimized for 50% memory reduction
 *
 * The structure now uses a single data pointer instead of separate keys,
 * vals, and ed_flags pointers, reducing size from 32 to 16 bytes.
 *
 * MIGRATION REQUIRED for field access macros:
 * - OLD: kh_key(h, x)      NEW: kh_key(typename, h, x)
 * - OLD: kh_val(h, x)      NEW: kh_val(typename, h, x)
 * - OLD: kh_exist(h, x)    NEW: kh_exist(typename, h, x)
 * - OLD: KHASH_FOREACH()   NEW: KHASH_FOREACH(typename, ...)
 *
 * Function-style macros (kh_get, kh_put, etc.) remain unchanged.
 */

/* declare struct kh_xxx and kh_xxx_funcs

   name: hash name
   khkey_t: key data type
   khval_t: value data type
   kh_is_map: (0: hash set / 1: hash map)
*/
#define KHASH_DECLARE(name, khkey_t, khval_t, kh_is_map)                \
  typedef struct kh_##name {                                            \
    void *data;          /* Single allocation: [keys][vals][flags] */   \
    khint_t n_buckets;   /* Number of buckets (power of 2) */           \
    khint_t size;        /* Number of elements */                       \
  } kh_##name##_t;                                                      \
  /* Address calculation functions for optimized memory layout */       \
  static inline khkey_t* kh_keys_##name(const kh_##name##_t *h) {       \
    return (khkey_t*)(h)->data;                                         \
  }                                                                     \
  static inline khval_t* kh_vals_##name(const kh_##name##_t *h) {       \
    return kh_is_map ?                                                  \
      (khval_t*)((uint8_t*)(h)->data + sizeof(khkey_t) * (h)->n_buckets) : NULL; \
  }                                                                     \
  static inline uint8_t* kh_flags_##name(const kh_##name##_t *h) {      \
    return (uint8_t*)(h)->data + sizeof(khkey_t) * (h)->n_buckets +     \
           (kh_is_map ? sizeof(khval_t) * (h)->n_buckets : 0);          \
  }                                                                     \
  kh_##name##_t *kh_init_##name##_size(mrb_state *mrb, khint_t size);   \
  kh_##name##_t *kh_init_##name(mrb_state *mrb);                        \
  void kh_destroy_##name(mrb_state *mrb, kh_##name##_t *h);             \
  void kh_clear_##name(mrb_state *mrb, kh_##name##_t *h);               \
  khint_t kh_get_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key);           \
  khint_t kh_put_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key, int *ret); \
  void kh_resize_##name(mrb_state *mrb, kh_##name##_t *h, khint_t new_n_buckets); \
  void kh_del_##name(mrb_state *mrb, kh_##name##_t *h, khint_t x);                \
  kh_##name##_t *kh_copy_##name(mrb_state *mrb, kh_##name##_t *h);                \
  void kh_init_data_##name(mrb_state *mrb, kh_##name##_t *h, khint_t size);       \
  void kh_destroy_data_##name(mrb_state *mrb, kh_##name##_t *h);                  \
  void kh_replace_##name(mrb_state *mrb, kh_##name##_t *dst, const kh_##name##_t *src);

/* define kh_xxx_funcs

   name: hash name
   khkey_t: key data type
   khval_t: value data type
   kh_is_map: (0: hash set / 1: hash map)
   __hash_func: hash function
   __hash_equal: hash comparison function
*/
#define KHASH_DEFINE(name, khkey_t, khval_t, kh_is_map, __hash_func, __hash_equal) \
  mrb_noreturn void mrb_raise_nomemory(mrb_state *mrb);                 \
  /* Internal helper functions */                                       \
  static inline size_t kh__kv_size_##name(khint_t count) {              \
    return sizeof(khkey_t) * count +                                    \
           (kh_is_map ? sizeof(khval_t) * count : 0);                   \
  }                                                                     \
  static inline size_t kh__htable_size_##name(khint_t n_buckets) {      \
    return kh__kv_size_##name(n_buckets) + n_buckets / 4;               \
  }                                                                     \
  static inline void kh__mark_occupied_##name(kh_##name##_t *h, khint_t i) { \
    uint8_t *flags = kh_flags_##name(h);                                \
    flags[i/4] &= ~__m_either[i%4];  /* Clear both empty and deleted bits */ \
  }                                                                     \
  static inline void kh__mark_deleted_##name(kh_##name##_t *h, khint_t i) {  \
    uint8_t *flags = kh_flags_##name(h);                                \
    flags[i/4] |= __m_del[i%4];      /* Set deleted bit */              \
  }                                                                     \
  static inline khint_t kh__key_idx_##name(mrb_state *mrb, khkey_t key, kh_##name##_t *h) { \
    return __hash_func(mrb, key) & khash_mask(h);                       \
  }                                                                     \
  static inline khint_t kh__next_probe_##name(khint_t k, khint_t *step, kh_##name##_t *h) { \
    return (k+(++(*step))) & khash_mask(h);                             \
  }                                                                     \
  static inline khint_t kh__insert_key_##name(kh_##name##_t *h, khint_t index, khkey_t key) { \
    khkey_t *keys = kh_keys_##name(h);                                  \
    keys[index] = key;                                                  \
    kh__mark_occupied_##name(h, index);                                 \
    h->size++;                                                          \
    return index;                                                       \
  }                                                                     \
  static inline void kh__clear_flags_##name(kh_##name##_t *h, khint_t n_buckets) { \
    memset(kh_flags_##name(h), 0xaa, n_buckets/4);                      \
  }                                                                     \
  static inline void kh__alloc_##name(mrb_state *mrb, kh_##name##_t *h) { \
    khint_t sz = h->n_buckets;                                          \
    uint8_t *p = (uint8_t*)mrb_malloc(mrb, kh__htable_size_##name(sz)); \
    h->size = 0;                                                        \
    h->data = p;  /* Single data pointer for optimized layout */        \
    kh__clear_flags_##name(h, sz);                                      \
  }                                                                     \
  /* Small table optimization functions */                              \
  static inline int kh__is_small_##name(const kh_##name##_t *h) {       \
    return h->n_buckets == 0;  /* Small table marker */                 \
  }                                                                     \
  static inline khint_t kh__get_small_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key) { \
    khkey_t *keys = kh_keys_##name(h);                                  \
    void *kh__data = h->data;                                           \
    for (khint_t i = 0; i < h->size; i++) {                             \
      mrb_bool kh__eq = __hash_equal(mrb, keys[i], key);                \
      KHASH_CHECK_MODIFIED(mrb, h, kh__data, 0);                        \
      if (kh__eq) return i;                                             \
    }                                                                   \
    return h->size;  /* Not found - return end position */              \
  }                                                                     \
  static inline void kh__rebuild_##name(mrb_state *mrb, kh_##name##_t *h, khint_t new_n_buckets) { \
    kh_##name##_t hh;                                                   \
    hh.data = NULL;                                                     \
    hh.size = 0;                                                        \
    kh_init_data_##name(mrb, &hh, new_n_buckets);                       \
    /* Rehash from old 'h' to 'hh' */                                   \
    khkey_t *old_keys = kh_keys_##name(h);                              \
    khval_t *old_vals = kh_vals_##name(h);                              \
    uint8_t *old_flags = kh__is_small_##name(h) ? NULL : kh_flags_##name(h); \
    khint_t limit = old_flags ? h->n_buckets : h->size;                 \
    void *kh__data = h->data;                                           \
    khint_t kh__n = h->n_buckets, kh__size = h->size;                   \
    for (khint_t i = 0; i < limit; i++) {                               \
      if (old_flags && __ac_iseither(old_flags, i)) continue;           \
      khint_t k = kh_put_##name(mrb, &hh, old_keys[i], NULL);           \
      /* Hashing an old key can call back into Ruby, which can change   \
         'h' under the loop; 'limit' and the old pointers are then      \
         stale, so give up on the copy rather than read through them. */ \
      if (h->data != kh__data || h->n_buckets != kh__n ||               \
          h->size != kh__size) {                                        \
        mrb_free(mrb, hh.data);                                         \
        mrb_raise(mrb, E_RUNTIME_ERROR, "hash table modified during callback"); \
      }                                                                 \
      if (kh_is_map) {                                                  \
        kh_val(name, &hh, k) = old_vals[i];                             \
      }                                                                 \
    }                                                                   \
    /* Final Swap */                                                    \
    mrb_free(mrb, h->data);                                             \
    h->data = hh.data;                                                  \
    h->n_buckets = hh.n_buckets;                                        \
    h->size = hh.size;                                                  \
  }                                                                     \
  static inline khint_t kh__put_small_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key, int *ret) { \
    /* First check if key exists */                                     \
    khint_t pos = kh__get_small_##name(mrb, h, key);                    \
    if (pos < h->size) {                                                \
      if (ret) *ret = 0;  /* Key exists */                              \
      return pos;                                                       \
    }                                                                   \
    /* Check if we need to convert to hash table */                     \
    if (h->size >= KHASH_SMALL_LIMIT) {                                 \
      /* Convert from small table to hash table */                      \
      kh__rebuild_##name(mrb, h, KHASH_MIN_SIZE);                       \
      /* Now add the new key using regular hash table */                \
      return kh_put_##name(mrb, h, key, ret);                           \
    }                                                                   \
    /* Add new element to small table */                                \
    khkey_t *keys = kh_keys_##name(h);                                  \
    keys[h->size] = key;                                                \
    h->size++;                                                          \
    if (ret) *ret = 1;  /* New key */                                   \
    return h->size - 1;                                                 \
  }                                                                     \
  kh_##name##_t *kh_init_##name##_size(mrb_state *mrb, khint_t size) {  \
    kh_##name##_t *h = (kh_##name##_t*)mrb_calloc(mrb, 1, sizeof(kh_##name##_t)); \
    kh_init_data_##name(mrb, h, size);                                  \
    return h;                                                           \
  }                                                                     \
  kh_##name##_t *kh_init_##name(mrb_state *mrb) {                       \
    return kh_init_##name##_size(mrb, KHASH_INITIAL_SIZE);              \
  }                                                                     \
  void kh_destroy_##name(mrb_state *mrb, kh_##name##_t *h)              \
  {                                                                     \
    kh_destroy_data_##name(mrb, h);                                     \
    mrb_free(mrb, h);                                                   \
  }                                                                     \
  void kh_clear_##name(mrb_state *mrb, kh_##name##_t *h)                \
  {                                                                     \
    (void)mrb;                                                          \
    if (h && h->data) {                                                 \
      kh__clear_flags_##name(h, h->n_buckets);                          \
      h->size = 0;                                                      \
    }                                                                   \
  }                                                                     \
  khint_t kh_get_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key)  \
  {                                                                     \
    if (kh__is_small_##name(h)) {                                       \
      return kh__get_small_##name(mrb, h, key);                         \
    }                                                                   \
    /* Cache calculated pointers for performance */                     \
    khkey_t *keys = kh_keys_##name(h);                                  \
    uint8_t *ed_flags = kh_flags_##name(h);                             \
    void *kh__data = h->data;                                           \
    khint_t kh__n = h->n_buckets;                                       \
    khint_t k = kh__key_idx_##name(mrb, key, h), step = 0;              \
    khint_t probes = h->n_buckets;                                      \
    KHASH_CHECK_MODIFIED(mrb, h, kh__data, kh__n);                      \
    (void)mrb;                                                          \
    /* A deleted bucket is not an empty one, so a table drained one      \
       element at a time can hold no empty bucket at all; this walk      \
       would then revisit the same buckets forever.  The probe visits    \
       every bucket once before it repeats, so a full round without a    \
       hit is a miss. */                                                 \
    while (!__ac_isempty(ed_flags, k) && probes-- > 0) {                \
      if (!__ac_isdel(ed_flags, k)) {                                   \
        mrb_bool kh__eq = __hash_equal(mrb, keys[k], key);              \
        KHASH_CHECK_MODIFIED(mrb, h, kh__data, kh__n);                  \
        if (kh__eq) return k;                                           \
      }                                                                 \
      k = kh__next_probe_##name(k, &step, h);                           \
    }                                                                   \
    return kh_end(h);                                                   \
  }                                                                     \
  void kh_resize_##name(mrb_state *mrb, kh_##name##_t *h, khint_t new_n_buckets) \
  {                                                                     \
    if (new_n_buckets < KHASH_MIN_SIZE)                                 \
      new_n_buckets = KHASH_MIN_SIZE;                                   \
    khash_power2(new_n_buckets);                                        \
    kh__rebuild_##name(mrb, h, new_n_buckets);                          \
  }                                                                     \
  khint_t kh_put_##name(mrb_state *mrb, kh_##name##_t *h, khkey_t key, int *ret) \
  {                                                                     \
    if (kh__is_small_##name(h)) {                                       \
      return kh__put_small_##name(mrb, h, key, ret);                    \
    }                                                                   \
    khint_t k, del_k, step = 0, probes;                                 \
    if (h->size >= khash_upper_bound(h)) {                              \
      kh_resize_##name(mrb, h, h->n_buckets*2);                         \
    }                                                                   \
   kh__put_retry:                                                       \
    step = 0;                                                           \
    probes = h->n_buckets;                                              \
    /* Cache calculated pointers for performance */                     \
    khkey_t *keys = kh_keys_##name(h);                                  \
    uint8_t *ed_flags = kh_flags_##name(h);                             \
    void *kh__data = h->data;                                           \
    khint_t kh__n = h->n_buckets;                                       \
    k = kh__key_idx_##name(mrb, key, h);                                \
    KHASH_CHECK_MODIFIED(mrb, h, kh__data, kh__n);                      \
    del_k = kh_end(h);                                                  \
    while (!__ac_isempty(ed_flags, k) && probes-- > 0) {                \
      if (!__ac_isdel(ed_flags, k)) {                                   \
        mrb_bool kh__eq = __hash_equal(mrb, keys[k], key);              \
        KHASH_CHECK_MODIFIED(mrb, h, kh__data, kh__n);                  \
        if (kh__eq) {                                                   \
          if (ret) *ret = 0;                                            \
          return k;                                                     \
        }                                                               \
      }                                                                 \
      else if (del_k == kh_end(h)) {                                    \
        del_k = k;                                                      \
      }                                                                 \
      k = kh__next_probe_##name(k, &step, h);                           \
    }                                                                   \
    if (del_k != kh_end(h)) {                                           \
      /* put at del */                                                  \
      kh__insert_key_##name(h, del_k, key);                             \
      if (ret) *ret = 2;                                                \
      return del_k;                                                     \
    }                                                                   \
    else if (!__ac_isempty(ed_flags, k)) {                              \
      /* A whole round of the probe without an empty bucket and without \
         a deleted one to take: every bucket is live.  The upper bound  \
         above keeps that from happening, so this is the table that has \
         been drained rather than filled and holds nothing but deleted  \
         buckets between the live ones.  Rebuilding is what gives those \
         back; the size is unchanged, and the bound above grows the     \
         table on the next call if the live count really has reached    \
         it. */                                                         \
      kh_resize_##name(mrb, h, h->n_buckets);                           \
      goto kh__put_retry;                                               \
    }                                                                   \
    else {                                                              \
      /* put at empty */                                                \
      kh__insert_key_##name(h, k, key);                                 \
      if (ret) *ret = 1;                                                \
      return k;                                                         \
    }                                                                   \
  }                                                                     \
  void kh_del_##name(mrb_state *mrb, kh_##name##_t *h, khint_t x)       \
  {                                                                     \
    (void)mrb;                                                          \
    if (kh__is_small_##name(h)) {                                       \
      /* Small table deletion: shift elements down */                   \
      mrb_assert(x < h->size);                                          \
      khkey_t *keys = kh_keys_##name(h);                                \
      khval_t *vals = kh_vals_##name(h);                                \
      for (khint_t i = x; i < h->size - 1; i++) {                       \
        keys[i] = keys[i + 1];                                          \
        if (kh_is_map) vals[i] = vals[i + 1];                           \
      }                                                                 \
      h->size--;                                                        \
    }                                                                   \
    else {                                                              \
      /* Regular hash table deletion */                                 \
      mrb_assert(x != h->n_buckets && !__ac_iseither(kh_flags_##name(h), x)); \
      kh__mark_deleted_##name(h, x);                                    \
      h->size--;                                                        \
    }                                                                   \
  }                                                                     \
  kh_##name##_t *kh_copy_##name(mrb_state *mrb, kh_##name##_t *h)       \
  {                                                                     \
    kh_##name##_t *h2 = (kh_##name##_t*)mrb_calloc(mrb, 1, sizeof(kh_##name##_t)); \
    kh_replace_##name(mrb, h2, h);                                      \
    return h2;                                                          \
  }                                                                     \
  void kh_init_data_##name(mrb_state *mrb, kh_##name##_t *h, khint_t size) { \
    if (size <= KHASH_SMALL_LIMIT) {                                    \
      /* Start as small table */                                        \
      h->n_buckets = 0;  /* Small table marker */                       \
      h->data = mrb_malloc(mrb, kh__kv_size_##name(KHASH_SMALL_LIMIT)); \
      h->size = 0;                                                      \
    }                                                                   \
    else {                                                              \
      /* Start as regular hash table */                                 \
      if (size < KHASH_MIN_SIZE)                                        \
        size = KHASH_MIN_SIZE;                                          \
      khash_power2(size);                                               \
      h->n_buckets = size;                                              \
      kh__alloc_##name(mrb, h);                                         \
    }                                                                   \
  }                                                                     \
  void kh_destroy_data_##name(mrb_state *mrb, kh_##name##_t *h)         \
  {                                                                     \
    if (h && h->data) {                                                 \
      mrb_free(mrb, h->data);  /* Free only the data allocation */      \
      h->data = NULL;                                                   \
    }                                                                   \
  }                                                                     \
  void kh_replace_##name(mrb_state *mrb, kh_##name##_t *dst, const kh_##name##_t *src) \
  {                                                                     \
    if (!src || (src->n_buckets == 0 && src->size == 0)) {              \
      /* Empty source */                                                \
      kh_destroy_data_##name(mrb, dst);                                 \
      dst->data = NULL;                                                 \
      dst->n_buckets = 0;                                               \
      dst->size = 0;                                                    \
    }                                                                   \
    else if (src->n_buckets == 0) {                                     \
      /* Small table case */                                            \
      size_t data_size = kh__kv_size_##name(KHASH_SMALL_LIMIT);         \
      dst->data = mrb_realloc(mrb, dst->data, data_size);               \
      dst->size = src->size;                                            \
      dst->n_buckets = 0;                                               \
      /* Copy only the used portion of keys and values */               \
      size_t copy_size = kh__kv_size_##name(src->size);                 \
      memcpy(dst->data, src->data, copy_size);                          \
    }                                                                   \
    else {                                                              \
      /* Regular hash table case */                                     \
      size_t data_size = kh__htable_size_##name(src->n_buckets);        \
      dst->data = mrb_realloc(mrb, dst->data, data_size);               \
      dst->size = src->size;                                            \
      dst->n_buckets = src->n_buckets;                                  \
      /* Copy the entire data block: [keys][vals][flags] */             \
      memcpy(dst->data, src->data, data_size);                          \
    }                                                                   \
  }


#define khash_t(name) kh_##name##_t

#define kh_init_size(name,mrb,size) kh_init_##name##_size(mrb,size)
#define kh_init(name,mrb) kh_init_##name(mrb)
#define kh_destroy(name, mrb, h) kh_destroy_##name(mrb, h)
#define kh_clear(name, mrb, h) kh_clear_##name(mrb, h)
#define kh_resize(name, mrb, h, s) kh_resize_##name(mrb, h, s)
#define kh_put(name, mrb, h, k) kh_put_##name(mrb, h, k, NULL)
#define kh_put2(name, mrb, h, k, r) kh_put_##name(mrb, h, k, r)
#define kh_get(name, mrb, h, k) kh_get_##name(mrb, h, k)
#define kh_del(name, mrb, h, k) kh_del_##name(mrb, h, k)
#define kh_copy(name, mrb, h) kh_copy_##name(mrb, h)
#define kh_init_data(name, mrb, h, size) kh_init_data_##name(mrb, h, size)
#define kh_destroy_data(name, mrb, h) kh_destroy_data_##name(mrb, h)
#define kh_replace(name, mrb, dst, src) kh_replace_##name(mrb, dst, src)

/* BREAKING CHANGE: Field access macros now require type name as first parameter
 * The macros keep their familiar names but now need the hash type name.
 *
 * MIGRATION: Add type name as first parameter:
 *   kh_key(h, x)      -> kh_key(typename, h, x)
 *   kh_val(h, x)      -> kh_val(typename, h, x)
 *   kh_exist(h, x)    -> kh_exist(typename, h, x)
 *   kh_value(h, x)    -> kh_value(typename, h, x)
 */

/* Type-aware access macros - same names, now with type parameter */
#define kh_exist(name, h, x) ((h)->n_buckets == 0 ? ((x) < (h)->size) : (!__ac_iseither(kh_flags_##name(h), (x))))
#define kh_key(name, h, x) (kh_keys_##name(h)[x])
#define kh_val(name, h, x) (kh_vals_##name(h)[x])
#define kh_value(name, h, x) (kh_vals_##name(h)[x])
#define kh_begin(h) (khint_t)(0)
#define kh_end(h) ((h)->n_buckets == 0 ? (h)->size : (h)->n_buckets)
#define kh_is_end(h, i) ((i) >= kh_end(h))
#define kh_size(h) ((h)->size)
#define kh_n_buckets(h) ((h)->n_buckets)

#define kh_int_hash_func(mrb,key) mrb_int_hash_func(mrb,key)
#define kh_int_hash_equal(mrb,a, b) (a == b)
#define kh_int64_hash_func(mrb,key) (khint_t)((key)>>33^(key)^(key)<<11)
#define kh_int64_hash_equal(mrb,a, b) (a == b)
static inline khint_t __ac_X31_hash_string(const char *s)
{
    khint_t h = *s;
    if (h) for (++s; *s; ++s) h = (h << 5) - h + *s;
    return h;
}
#define kh_str_hash_func(mrb,key) __ac_X31_hash_string(key)
#define kh_str_hash_equal(mrb,a, b) (strcmp(a, b) == 0)

typedef const char *kh_cstr_t;

MRB_END_DECL

/**
 * Macro for iterating over all elements in a khash.
 *
 * Usage:
 *   KHASH_FOREACH(typename, kh, k) {
 *     // k is the khiter_t iterator
 *     // Access the key with kh_key(typename, kh, k)
 *     // Access the value with kh_val(typename, kh, k) if applicable
 *     // Your code here
 *   }
 *
 * @param name The hash type name
 * @param kh   The khash to iterate over
 * @param k    The name to use for the khiter_t iterator variable
 */
/* BREAKING CHANGE: KHASH_FOREACH now requires type name as first parameter
 * OLD: KHASH_FOREACH(mrb, kh, k)
 * NEW: KHASH_FOREACH(name, kh, k)
 */
#define KHASH_FOREACH(name, kh, k) \
  if (kh) \
    for (khiter_t k = kh_begin(kh); !kh_is_end(kh, k); k++) \
      if (kh_exist(name, kh, k))


/* ======== mruby/endian.h ======== */
/**
** @file mruby/endian.h - detect endian-ness
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_ENDIAN_H

#include <limits.h>

MRB_BEGIN_DECL

#if !defined(BYTE_ORDER) && defined(__BYTE_ORDER__)
# define BYTE_ORDER __BYTE_ORDER__
#endif
#if !defined(BIG_ENDIAN) && defined(__ORDER_BIG_ENDIAN__)
# define BIG_ENDIAN __ORDER_BIG_ENDIAN__
#endif
#if !defined(LITTLE_ENDIAN) && defined(__ORDER_LITTLE_ENDIAN__)
# define LITTLE_ENDIAN __ORDER_LITTLE_ENDIAN__
#endif

#ifdef BYTE_ORDER
# if BYTE_ORDER == BIG_ENDIAN
#  define littleendian 0
# elif BYTE_ORDER == LITTLE_ENDIAN
#  define littleendian 1
# endif
#endif
#ifndef littleendian
/* can't distinguish endian in compile time */
static inline int
check_little_endian(void)
{
  unsigned int n = 1;
  return (*(unsigned char*)&n == 1);
}
#  define littleendian check_little_endian()
#endif

MRB_END_DECL

/* mruby/presym.h - already included */
/* mruby/compile.h - already included */

/* ======== mruby-compiler: mrc_common.h ======== */
#define MRC_COMMON_H

#define MRC_STRINGIZE0(expr) #expr
#define MRC_STRINGIZE(expr) MRC_STRINGIZE0(expr)

#if defined(PICORB_VM_MRUBY)
  #if !defined(MRC_TARGET_MRUBY)
    #define MRC_TARGET_MRUBY
  #endif
#endif
#if defined(PICORB_VM_MRUBYC)
  #if !defined(MRC_TARGET_MRUBYC)
    #define MRC_TARGET_MRUBYC
  #endif
#endif

/* mruby.h must be included before <stdint.h> (it enforces this ordering on
   some platforms) and it carries the core API's linkage, so include it up
   front -- and outside the extern "C" wrap below. prism.h pulls mruby.h in
   transitively through prism_xallocator.h; keeping it out of the wrap means
   that under MRB_USE_CXX_ABI the core keeps its C++ linkage while only Prism
   gets C linkage. */
#if defined(MRC_TARGET_MRUBY)
  // #include <mruby.h> - in amalgam
#elif defined(MRC_TARGET_MRUBYC)
  #include <mrubyc.h>
  #define mrb_state void
#else
  /* May be building standalone mrbc. mruby.h would declare a core API this
     binary does not link, but mrbconf.h on its own is self-contained, and it
     is what settles the target's mrb_int width -- which mrc_int has to match,
     because this mrbc dumps irep for that target (see MRC_INT32 below). */
  #include <stdint.h>
  // #include <mrbconf.h> - in amalgam
  #define mrb_state void
#endif

/* <sys/types.h> before <inttypes.h>: newlib's <inttypes.h> defines the
   64-bit PRI macros (cdump.c and codedump.c print with PRId64) only once its
   own <sys/_stdint.h> has been seen, and under a toolchain whose <stdint.h>
   is GCC's own that happens through <sys/types.h>. mruby.h takes care of it
   on the mruby target; mrubyc.h does not, so it is done here for every
   target. Prism's integer.c does the same for its own PRIu64. */
#include <sys/types.h>
#include <stdint.h>
#include <inttypes.h>

#if !defined(PRISM_XALLOCATOR)
  #define PRISM_XALLOCATOR
#endif
/* Prism is a vendored C library and is always compiled as C (its generated
   code uses C constructs -- designated initializers, implicit void* casts --
   that a C++ compiler cannot build). When this header is included from a C++
   translation unit -- e.g. an MRB_USE_CXX_ABI build -- its declarations must
   use C linkage so they match the C-compiled Prism objects. */
/* Prism 2 keeps the parser, the options and the constant pool opaque behind
   its public headers. The compiler uses the constant pool as its symbol
   table, switches the parser's file path as a parse crosses from one input
   file to the next, and embeds the parser in its context, so it reads the
   internal headers too. Prism is vendored and built with the compiler, so
   the two always agree on these layouts. */
#ifdef __cplusplus
extern "C" {
#endif

/* ======== prism.h (inlined) ======== */
/**
 * @file prism.h
 *
 * The main header file for the prism parser.
 */
#define PRISM_H


/* ======== prism/arena.h (inlined) ======== */
/**
 * @file arena.h
 *
 * A bump allocator for the prism parser.
 */
#define PRISM_ARENA_H


/* ======== prism/compiler/exported.h (inlined) ======== */
/**
 * @file compiler/exported.h
 */
#define PRISM_COMPILER_EXPORTED_H

/**
 * By default, we compile with -fvisibility=hidden. When this is enabled, we
 * need to mark certain functions as being publically-visible. This macro does
 * that in a compiler-agnostic way.
 */
#ifndef PRISM_EXPORTED_FUNCTION
#   ifdef PRISM_EXPORT_SYMBOLS
#       ifdef _WIN32
#          define PRISM_EXPORTED_FUNCTION __declspec(dllexport) extern
#       else
#          define PRISM_EXPORTED_FUNCTION __attribute__((__visibility__("default"))) extern
#       endif
#   else
#       define PRISM_EXPORTED_FUNCTION
#   endif
#endif



/* ======== prism/compiler/nodiscard.h (inlined) ======== */
/**
 * @file compiler/nodiscard.h
 */
#define PRISM_COMPILER_NODISCARD_H

/**
 * Mark the return value of a function as important so that the compiler warns
 * if a caller ignores it. This is useful for functions that return error codes
 * or allocated resources that must be freed.
 */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#   define PRISM_NODISCARD [[nodiscard]]
#elif defined(__GNUC__) || defined(__clang__)
#   define PRISM_NODISCARD __attribute__((__warn_unused_result__))
#elif defined(_MSC_VER)
#   define PRISM_NODISCARD _Check_return_
#else
#   define PRISM_NODISCARD
#endif



/* ======== prism/compiler/nonnull.h (inlined) ======== */
/**
 * @file compiler/nonnull.h
 */
#define PRISM_COMPILER_NONNULL_H

/**
 * Mark the parameters of a function as non-null. This allows the compiler to
 * warn if a caller passes NULL for a parameter that should never be NULL. The
 * arguments are the 1-based indices of the parameters.
 */
#if defined(__GNUC__) || defined(__clang__)
#   define PRISM_NONNULL(...) __attribute__((__nonnull__(__VA_ARGS__)))
#else
#   define PRISM_NONNULL(...)
#endif



#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * An opaque pointer to an arena that is used for allocations.
 */
typedef struct pm_arena_t pm_arena_t;

/**
 * Returns a newly allocated and initialized arena. If the arena cannot be
 * allocated, this function aborts the process.
 *
 * @returns A pointer to the newly allocated arena. It is the responsibility of
 *     the caller to free the arena using pm_arena_free when it is no longer
 *     needed.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_arena_t * pm_arena_new(void);

/**
 * Frees both the held memory and the arena itself.
 *
 * @param arena The arena to free.
 */
PRISM_EXPORTED_FUNCTION void pm_arena_free(pm_arena_t *arena) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/ast.h (inlined) ======== */
/*----------------------------------------------------------------------------*/
/* This file is generated by the templates/template.rb script and should not  */
/* be modified manually. See                                                  */
/* templates/include/prism/ast.h.erb                                          */
/* if you are looking to modify the                                           */
/* template                                                                   */
/*----------------------------------------------------------------------------*/

/**
 * @file ast.h
 *
 * The abstract syntax tree.
 *
 * --
 */
#define PRISM_AST_H


/* ======== prism/compiler/align.h (inlined) ======== */
/**
 * @file compiler/align.h
 */
#define PRISM_COMPILER_ALIGN_H

/**
 * Compiler-agnostic macros for specifying alignment of types and variables.
 */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L /* C11 or later */
    /** Specify alignment for a type or variable. */
    #define PRISM_ALIGNAS _Alignas

    /** Get the alignment requirement of a type. */
    #define PRISM_ALIGNOF _Alignof
#elif defined(__GNUC__) || defined(__clang__)
    /** Specify alignment for a type or variable. */
    #define PRISM_ALIGNAS(size) __attribute__((aligned(size)))

    /** Get the alignment requirement of a type. */
    #define PRISM_ALIGNOF(type) __alignof__(type)
#elif defined(_MSC_VER)
    /** Specify alignment for a type or variable. */
    #define PRISM_ALIGNAS(size) __declspec(align(size))

    /** Get the alignment requirement of a type. */
    #define PRISM_ALIGNOF(type) __alignof(type)
#else
    /** Void because this platform does not support specifying alignment. */
    #define PRISM_ALIGNAS(size)

    /** Fallback to sizeof as alignment requirement of a type. */
    #define PRISM_ALIGNOF(type) sizeof(type)
#endif


// #include "prism/compiler/exported.h" - in amalgam

// #include "prism/arena.h" - in amalgam

/* ======== prism/constant_pool.h (inlined) ======== */
/**
 * @file constant_pool.h
 *
 * A data structure that stores a set of strings.
 *
 * Each string is assigned a unique id, which can be used to compare strings for
 * equality. This comparison ends up being much faster than strcmp, since it
 * only requires a single integer comparison.
 */
#define PRISM_CONSTANT_POOL_H

// #include "prism/compiler/exported.h" - in amalgam

/* ======== prism/compiler/inline.h (inlined) ======== */
/**
 * @file compiler/inline.h
 */
#define PRISM_COMPILER_INLINE_H

/**
 * Old Visual Studio versions do not support the inline keyword, so we need to
 * define it to be __inline.
 */
#if defined(_MSC_VER) && !defined(inline)
#   define PRISM_INLINE __inline
#else
#   define PRISM_INLINE inline
#endif


// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/arena.h" - in amalgam

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A constant id is a unique identifier for a constant in the constant pool.
 */
typedef uint32_t pm_constant_id_t;

/**
 * Returns the index of the constant with the given id among the constants of
 * the parser that produced it. The indices run from 0 to one less than
 * pm_parser_constants_size, so they can index a cache with one entry per
 * constant that was filled using pm_parser_constant_at.
 *
 * @param constant_id the id of the constant. Optional constant fields on nodes
 *     hold 0 when they are absent, which is not a valid id, so check for it
 *     before calling this function.
 * @returns the index of the constant
 */
static PRISM_INLINE size_t
pm_constant_id_index(pm_constant_id_t constant_id) {
    return (size_t) constant_id - 1;
}

/**
 * A list of constant IDs. Usually used to represent a set of locals.
 */
typedef struct {
    /** The number of constant ids in the list. */
    size_t size;

    /** The number of constant ids that have been allocated in the list. */
    size_t capacity;

    /** The constant ids in the list. */
    pm_constant_id_t *ids;
} pm_constant_id_list_t;

/** A constant in the pool which effectively stores a string. */
typedef struct pm_constant_t pm_constant_t;

/**
 * The overall constant pool, which stores constants found while parsing.
 */
typedef struct pm_constant_pool_t pm_constant_pool_t;

/**
 * Return a raw pointer to the start of a constant.
 *
 * @param constant The constant to get the start of.
 * @returns A raw pointer to the start of the constant.
 */
PRISM_EXPORTED_FUNCTION const uint8_t * pm_constant_start(const pm_constant_t *constant) PRISM_NONNULL(1);

/**
 * Return the length of a constant.
 *
 * @param constant The constant to get the length of.
 * @returns The length of the constant.
 */
PRISM_EXPORTED_FUNCTION size_t pm_constant_length(const pm_constant_t *constant) PRISM_NONNULL(1);

/**
 * Initialize a list of constant ids.
 *
 * @param list The list to initialize.
 */
PRISM_EXPORTED_FUNCTION void pm_constant_id_list_init(pm_constant_id_list_t *list) PRISM_NONNULL(1);

/**
 * Append a constant id to a list of constant ids.
 *
 * @param arena The arena to use for allocations.
 * @param list The list to append to.
 * @param id The constant id to append.
 */
PRISM_EXPORTED_FUNCTION void pm_constant_id_list_append(pm_arena_t *arena, pm_constant_id_list_t *list, pm_constant_id_t id) PRISM_NONNULL(1, 2);

#ifdef __cplusplus
}
#endif



/* ======== prism/integer.h (inlined) ======== */
/**
 * @file integer.h
 *
 * This module provides functions for working with arbitrary-sized integers.
 */
#define PRISM_INTEGER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/**
 * A structure represents an arbitrary-sized integer.
 */
typedef struct {
    /**
     * The number of allocated values. length is set to 0 if the integer fits
     * into uint32_t.
     */
    size_t length;

    /**
     * List of 32-bit integers. Set to NULL if the integer fits into uint32_t.
     */
    uint32_t *values;

    /**
     * Embedded value for small integer. This value is set to 0 if the value
     * does not fit into uint32_t.
     */
    uint32_t value;

    /**
     * Whether or not the integer is negative. It is stored this way so that a
     * zeroed pm_integer_t is always positive zero.
     */
    bool negative;
} pm_integer_t;



/* ======== prism/stringy.h (inlined) ======== */
/**
 * @file stringy.h
 *
 * A view of a sequence of bytes owned by someone else.
 */
#define PRISM_STRINGY_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A view of a sequence of bytes. The string does not own the bytes, so they
 * must remain valid for as long as the string is in use.
 */
typedef struct {
    /** A pointer to the start of the string. */
    const uint8_t *source;

    /** The length of the string in bytes of memory. */
    size_t length;
} pm_string_t;

/**
 * Initialize a string that views the given bytes. The bytes are not copied, so
 * they must remain valid for as long as the string is in use.
 *
 * @param string The string to initialize.
 * @param source The start of the bytes.
 * @param length The number of bytes.
 */
PRISM_EXPORTED_FUNCTION void pm_string_init(pm_string_t *string, const uint8_t *source, size_t length) PRISM_NONNULL(1);

/**
 * Returns the length associated with the string.
 *
 * @param string The string to get the length of.
 * @returns The length of the string.
 */
PRISM_EXPORTED_FUNCTION size_t pm_string_length(const pm_string_t *string) PRISM_NONNULL(1);

/**
 * Returns the start pointer associated with the string.
 *
 * @param string The string to get the start pointer of.
 * @returns The start pointer of the string.
 */
PRISM_EXPORTED_FUNCTION const uint8_t * pm_string_source(const pm_string_t *string) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * This enum represents every type of token in the Ruby source.
 */
typedef enum pm_token_type {
    /** final token in the file */
    PM_TOKEN_EOF = 1,

    /** } */
    PM_TOKEN_BRACE_RIGHT,

    /** , */
    PM_TOKEN_COMMA,

    /** } */
    PM_TOKEN_EMBEXPR_END,

    /** do */
    PM_TOKEN_KEYWORD_DO,

    /** else */
    PM_TOKEN_KEYWORD_ELSE,

    /** elsif */
    PM_TOKEN_KEYWORD_ELSIF,

    /** end */
    PM_TOKEN_KEYWORD_END,

    /** ensure */
    PM_TOKEN_KEYWORD_ENSURE,

    /** in */
    PM_TOKEN_KEYWORD_IN,

    /** rescue */
    PM_TOKEN_KEYWORD_RESCUE,

    /** then */
    PM_TOKEN_KEYWORD_THEN,

    /** when */
    PM_TOKEN_KEYWORD_WHEN,

    /** a newline character outside of other tokens */
    PM_TOKEN_NEWLINE,

    /** a newline that terminates a construct where a newline is otherwise insignificant */
    PM_TOKEN_NEWLINE_TERMINATOR,

    /** ) */
    PM_TOKEN_PARENTHESIS_RIGHT,

    /** | */
    PM_TOKEN_PIPE,

    /** ; */
    PM_TOKEN_SEMICOLON,

    /** & */
    PM_TOKEN_AMPERSAND,

    /** && */
    PM_TOKEN_AMPERSAND_AMPERSAND,

    /** &&= */
    PM_TOKEN_AMPERSAND_AMPERSAND_EQUAL,

    /** &. */
    PM_TOKEN_AMPERSAND_DOT,

    /** &= */
    PM_TOKEN_AMPERSAND_EQUAL,

    /** \` as a method name */
    PM_TOKEN_BACKTICK,

    /** a back reference */
    PM_TOKEN_BACK_REFERENCE,

    /** \! or \!\@ */
    PM_TOKEN_BANG,

    /** \!= */
    PM_TOKEN_BANG_EQUAL,

    /** \!~ */
    PM_TOKEN_BANG_TILDE,

    /** { */
    PM_TOKEN_BRACE_LEFT,

    /** { for a block following a parenthesized argument */
    PM_TOKEN_BRACE_LEFT_ARGUMENT,

    /** { for a hash literal */
    PM_TOKEN_BRACE_LEFT_HASH,

    /** [ */
    PM_TOKEN_BRACKET_LEFT,

    /** [ for the beginning of an array */
    PM_TOKEN_BRACKET_LEFT_ARRAY,

    /** [] */
    PM_TOKEN_BRACKET_LEFT_RIGHT,

    /** []= */
    PM_TOKEN_BRACKET_LEFT_RIGHT_EQUAL,

    /** ] */
    PM_TOKEN_BRACKET_RIGHT,

    /** ^ */
    PM_TOKEN_CARET,

    /** ^= */
    PM_TOKEN_CARET_EQUAL,

    /** a character literal */
    PM_TOKEN_CHARACTER_LITERAL,

    /** a class variable */
    PM_TOKEN_CLASS_VARIABLE,

    /** : */
    PM_TOKEN_COLON,

    /** :: */
    PM_TOKEN_COLON_COLON,

    /** a comment */
    PM_TOKEN_COMMENT,

    /** a constant */
    PM_TOKEN_CONSTANT,

    /** the . call operator */
    PM_TOKEN_DOT,

    /** the .. range operator */
    PM_TOKEN_DOT_DOT,

    /** the ... range operator or forwarding parameter */
    PM_TOKEN_DOT_DOT_DOT,

    /** =begin */
    PM_TOKEN_EMBDOC_BEGIN,

    /** =end */
    PM_TOKEN_EMBDOC_END,

    /** a line inside of embedded documentation */
    PM_TOKEN_EMBDOC_LINE,

    /** \#{ */
    PM_TOKEN_EMBEXPR_BEGIN,

    /** \# */
    PM_TOKEN_EMBVAR,

    /** = */
    PM_TOKEN_EQUAL,

    /** == */
    PM_TOKEN_EQUAL_EQUAL,

    /** === */
    PM_TOKEN_EQUAL_EQUAL_EQUAL,

    /** =\> */
    PM_TOKEN_EQUAL_GREATER,

    /** =~ */
    PM_TOKEN_EQUAL_TILDE,

    /** a floating point number */
    PM_TOKEN_FLOAT,

    /** a floating pointer number with an imaginary suffix */
    PM_TOKEN_FLOAT_IMAGINARY,

    /** a floating pointer number with a rational suffix */
    PM_TOKEN_FLOAT_RATIONAL,

    /** a floating pointer number with a rational and imaginary suffix */
    PM_TOKEN_FLOAT_RATIONAL_IMAGINARY,

    /** a global variable */
    PM_TOKEN_GLOBAL_VARIABLE,

    /** \> */
    PM_TOKEN_GREATER,

    /** \>= */
    PM_TOKEN_GREATER_EQUAL,

    /** \>\> */
    PM_TOKEN_GREATER_GREATER,

    /** \>\>= */
    PM_TOKEN_GREATER_GREATER_EQUAL,

    /** the end of a heredoc */
    PM_TOKEN_HEREDOC_END,

    /** the start of a heredoc */
    PM_TOKEN_HEREDOC_START,

    /** an identifier */
    PM_TOKEN_IDENTIFIER,

    /** an ignored newline */
    PM_TOKEN_IGNORED_NEWLINE,

    /** an instance variable */
    PM_TOKEN_INSTANCE_VARIABLE,

    /** an integer (any base) */
    PM_TOKEN_INTEGER,

    /** an integer with an imaginary suffix */
    PM_TOKEN_INTEGER_IMAGINARY,

    /** an integer with a rational suffix */
    PM_TOKEN_INTEGER_RATIONAL,

    /** an integer with a rational and imaginary suffix */
    PM_TOKEN_INTEGER_RATIONAL_IMAGINARY,

    /** alias */
    PM_TOKEN_KEYWORD_ALIAS,

    /** and */
    PM_TOKEN_KEYWORD_AND,

    /** begin */
    PM_TOKEN_KEYWORD_BEGIN,

    /** BEGIN */
    PM_TOKEN_KEYWORD_BEGIN_UPCASE,

    /** break */
    PM_TOKEN_KEYWORD_BREAK,

    /** case */
    PM_TOKEN_KEYWORD_CASE,

    /** class */
    PM_TOKEN_KEYWORD_CLASS,

    /** def */
    PM_TOKEN_KEYWORD_DEF,

    /** defined? */
    PM_TOKEN_KEYWORD_DEFINED,

    /** do keyword for a block attached to a command */
    PM_TOKEN_KEYWORD_DO_BLOCK,

    /** do keyword that opens the body of a lambda literal */
    PM_TOKEN_KEYWORD_DO_LAMBDA,

    /** do keyword for a predicate in a while, until, or for loop */
    PM_TOKEN_KEYWORD_DO_LOOP,

    /** END */
    PM_TOKEN_KEYWORD_END_UPCASE,

    /** false */
    PM_TOKEN_KEYWORD_FALSE,

    /** for */
    PM_TOKEN_KEYWORD_FOR,

    /** if */
    PM_TOKEN_KEYWORD_IF,

    /** if in the modifier form */
    PM_TOKEN_KEYWORD_IF_MODIFIER,

    /** module */
    PM_TOKEN_KEYWORD_MODULE,

    /** next */
    PM_TOKEN_KEYWORD_NEXT,

    /** nil */
    PM_TOKEN_KEYWORD_NIL,

    /** not */
    PM_TOKEN_KEYWORD_NOT,

    /** or */
    PM_TOKEN_KEYWORD_OR,

    /** redo */
    PM_TOKEN_KEYWORD_REDO,

    /** rescue in the modifier form */
    PM_TOKEN_KEYWORD_RESCUE_MODIFIER,

    /** retry */
    PM_TOKEN_KEYWORD_RETRY,

    /** return */
    PM_TOKEN_KEYWORD_RETURN,

    /** self */
    PM_TOKEN_KEYWORD_SELF,

    /** super */
    PM_TOKEN_KEYWORD_SUPER,

    /** true */
    PM_TOKEN_KEYWORD_TRUE,

    /** undef */
    PM_TOKEN_KEYWORD_UNDEF,

    /** unless */
    PM_TOKEN_KEYWORD_UNLESS,

    /** unless in the modifier form */
    PM_TOKEN_KEYWORD_UNLESS_MODIFIER,

    /** until */
    PM_TOKEN_KEYWORD_UNTIL,

    /** until in the modifier form */
    PM_TOKEN_KEYWORD_UNTIL_MODIFIER,

    /** while */
    PM_TOKEN_KEYWORD_WHILE,

    /** while in the modifier form */
    PM_TOKEN_KEYWORD_WHILE_MODIFIER,

    /** yield */
    PM_TOKEN_KEYWORD_YIELD,

    /** \_\_ENCODING\_\_ */
    PM_TOKEN_KEYWORD___ENCODING__,

    /** \_\_FILE\_\_ */
    PM_TOKEN_KEYWORD___FILE__,

    /** \_\_LINE\_\_ */
    PM_TOKEN_KEYWORD___LINE__,

    /** a label */
    PM_TOKEN_LABEL,

    /** the end of a label */
    PM_TOKEN_LABEL_END,

    /** { */
    PM_TOKEN_LAMBDA_BEGIN,

    /** \< */
    PM_TOKEN_LESS,

    /** \<= */
    PM_TOKEN_LESS_EQUAL,

    /** \<=\> */
    PM_TOKEN_LESS_EQUAL_GREATER,

    /** \<\< */
    PM_TOKEN_LESS_LESS,

    /** \<\<= */
    PM_TOKEN_LESS_LESS_EQUAL,

    /** a method name */
    PM_TOKEN_METHOD_NAME,

    /** \- */
    PM_TOKEN_MINUS,

    /** \-= */
    PM_TOKEN_MINUS_EQUAL,

    /** \-\> */
    PM_TOKEN_MINUS_GREATER,

    /** a numbered reference to a capture group in the previous regular expression match */
    PM_TOKEN_NUMBERED_REFERENCE,

    /** ( */
    PM_TOKEN_PARENTHESIS_LEFT,

    /** ( scanned at the beginning of an expression */
    PM_TOKEN_PARENTHESIS_LEFT_GROUPING,

    /** ( for a parentheses node */
    PM_TOKEN_PARENTHESIS_LEFT_PARENTHESES,

    /** \% */
    PM_TOKEN_PERCENT,

    /** \%= */
    PM_TOKEN_PERCENT_EQUAL,

    /** \%i */
    PM_TOKEN_PERCENT_LOWER_I,

    /** \%w */
    PM_TOKEN_PERCENT_LOWER_W,

    /** \%x */
    PM_TOKEN_PERCENT_LOWER_X,

    /** \%I */
    PM_TOKEN_PERCENT_UPPER_I,

    /** \%W */
    PM_TOKEN_PERCENT_UPPER_W,

    /** |= */
    PM_TOKEN_PIPE_EQUAL,

    /** || */
    PM_TOKEN_PIPE_PIPE,

    /** ||= */
    PM_TOKEN_PIPE_PIPE_EQUAL,

    /** \+ */
    PM_TOKEN_PLUS,

    /** \+= */
    PM_TOKEN_PLUS_EQUAL,

    /** ? */
    PM_TOKEN_QUESTION_MARK,

    /** the beginning of a regular expression */
    PM_TOKEN_REGEXP_BEGIN,

    /** the end of a regular expression */
    PM_TOKEN_REGEXP_END,

    /** / */
    PM_TOKEN_SLASH,

    /** /= */
    PM_TOKEN_SLASH_EQUAL,

    /** \* */
    PM_TOKEN_STAR,

    /** \*= */
    PM_TOKEN_STAR_EQUAL,

    /** \*\* */
    PM_TOKEN_STAR_STAR,

    /** \*\*= */
    PM_TOKEN_STAR_STAR_EQUAL,

    /** the beginning of a string */
    PM_TOKEN_STRING_BEGIN,

    /** the contents of a string */
    PM_TOKEN_STRING_CONTENT,

    /** the end of a string */
    PM_TOKEN_STRING_END,

    /** the beginning of a symbol */
    PM_TOKEN_SYMBOL_BEGIN,

    /** ~ or ~\@ */
    PM_TOKEN_TILDE,

    /** unary & */
    PM_TOKEN_UAMPERSAND,

    /** unary :: */
    PM_TOKEN_UCOLON_COLON,

    /** unary .. operator */
    PM_TOKEN_UDOT_DOT,

    /** unary ... operator */
    PM_TOKEN_UDOT_DOT_DOT,

    /** \-\@ */
    PM_TOKEN_UMINUS,

    /** \-\@ for a number */
    PM_TOKEN_UMINUS_NUM,

    /** \+\@ */
    PM_TOKEN_UPLUS,

    /** unary \* */
    PM_TOKEN_USTAR,

    /** unary \*\* */
    PM_TOKEN_USTAR_STAR,

    /** a separator between words in a list */
    PM_TOKEN_WORDS_SEP,

    /** a separator between words in a list that has no source characters */
    PM_TOKEN_WORDS_SEP_IMPLICIT,

    /** the beginning of an execution string */
    PM_TOKEN_XSTRING_BEGIN,

    /** marker for the point in the file at which the parser should stop */
    PM_TOKEN___END__,

    /** The maximum token value. */
    PM_TOKEN_MAXIMUM,
} pm_token_type_t;

/**
 * This struct represents a token in the Ruby source. We use it to track both
 * type and location information.
 */
typedef struct {
    /** The type of the token. */
    pm_token_type_t type;

    /** A pointer to the start location of the token in the source. */
    const uint8_t *start;

    /** A pointer to the end location of the token in the source. */
    const uint8_t *end;
} pm_token_t;

/**
 * Returns a string representation of the given token type.
 *
 * @param token_type The type of the token to get the string representation of.
 * @returns A string representation of the given token type. This is meant for
 *     debugging purposes and is not guaranteed to be stable across versions.
 */
PRISM_EXPORTED_FUNCTION const char * pm_token_type(pm_token_type_t token_type);

/**
 * This struct represents a slice in the source code, defined by an offset and
 * a length. Note that we have confirmation that we can represent all locations
 * within Ruby source files using 32-bit integers per:
 *
 *     https://bugs.ruby-lang.org/issues/20488#note-1
 *
 */
typedef struct {
    /** The offset of the location from the start of the source. */
    uint32_t start;

    /** The length of the location. */
    uint32_t length;
} pm_location_t;

struct pm_node;

/**
 * A list of nodes in the source, most often used for lists of children.
 */
typedef struct pm_node_list {
    /** The number of nodes in the list. */
    size_t size;

    /** The capacity of the list that has been allocated. */
    size_t capacity;

    /** The nodes in the list. */
    struct pm_node **nodes;
} pm_node_list_t;

/**
 * This enum represents every type of node in the Ruby syntax tree.
 */
enum pm_node_type {
    /** AliasGlobalVariableNode */
    PM_ALIAS_GLOBAL_VARIABLE_NODE = 1,

    /** AliasMethodNode */
    PM_ALIAS_METHOD_NODE = 2,

    /** AlternationPatternNode */
    PM_ALTERNATION_PATTERN_NODE = 3,

    /** AndNode */
    PM_AND_NODE = 4,

    /** ArgumentsNode */
    PM_ARGUMENTS_NODE = 5,

    /** ArrayNode */
    PM_ARRAY_NODE = 6,

    /** ArrayPatternNode */
    PM_ARRAY_PATTERN_NODE = 7,

    /** AssocNode */
    PM_ASSOC_NODE = 8,

    /** AssocSplatNode */
    PM_ASSOC_SPLAT_NODE = 9,

    /** BackReferenceReadNode */
    PM_BACK_REFERENCE_READ_NODE = 10,

    /** BeginNode */
    PM_BEGIN_NODE = 11,

    /** BlockArgumentNode */
    PM_BLOCK_ARGUMENT_NODE = 12,

    /** BlockLocalVariableNode */
    PM_BLOCK_LOCAL_VARIABLE_NODE = 13,

    /** BlockNode */
    PM_BLOCK_NODE = 14,

    /** BlockParameterNode */
    PM_BLOCK_PARAMETER_NODE = 15,

    /** BlockParametersNode */
    PM_BLOCK_PARAMETERS_NODE = 16,

    /** BreakNode */
    PM_BREAK_NODE = 17,

    /** CallAndWriteNode */
    PM_CALL_AND_WRITE_NODE = 18,

    /** CallNode */
    PM_CALL_NODE = 19,

    /** CallOperatorWriteNode */
    PM_CALL_OPERATOR_WRITE_NODE = 20,

    /** CallOrWriteNode */
    PM_CALL_OR_WRITE_NODE = 21,

    /** CallTargetNode */
    PM_CALL_TARGET_NODE = 22,

    /** CapturePatternNode */
    PM_CAPTURE_PATTERN_NODE = 23,

    /** CaseMatchNode */
    PM_CASE_MATCH_NODE = 24,

    /** CaseNode */
    PM_CASE_NODE = 25,

    /** ClassNode */
    PM_CLASS_NODE = 26,

    /** ClassVariableAndWriteNode */
    PM_CLASS_VARIABLE_AND_WRITE_NODE = 27,

    /** ClassVariableOperatorWriteNode */
    PM_CLASS_VARIABLE_OPERATOR_WRITE_NODE = 28,

    /** ClassVariableOrWriteNode */
    PM_CLASS_VARIABLE_OR_WRITE_NODE = 29,

    /** ClassVariableReadNode */
    PM_CLASS_VARIABLE_READ_NODE = 30,

    /** ClassVariableTargetNode */
    PM_CLASS_VARIABLE_TARGET_NODE = 31,

    /** ClassVariableWriteNode */
    PM_CLASS_VARIABLE_WRITE_NODE = 32,

    /** ConstantAndWriteNode */
    PM_CONSTANT_AND_WRITE_NODE = 33,

    /** ConstantOperatorWriteNode */
    PM_CONSTANT_OPERATOR_WRITE_NODE = 34,

    /** ConstantOrWriteNode */
    PM_CONSTANT_OR_WRITE_NODE = 35,

    /** ConstantPathAndWriteNode */
    PM_CONSTANT_PATH_AND_WRITE_NODE = 36,

    /** ConstantPathNode */
    PM_CONSTANT_PATH_NODE = 37,

    /** ConstantPathOperatorWriteNode */
    PM_CONSTANT_PATH_OPERATOR_WRITE_NODE = 38,

    /** ConstantPathOrWriteNode */
    PM_CONSTANT_PATH_OR_WRITE_NODE = 39,

    /** ConstantPathTargetNode */
    PM_CONSTANT_PATH_TARGET_NODE = 40,

    /** ConstantPathWriteNode */
    PM_CONSTANT_PATH_WRITE_NODE = 41,

    /** ConstantReadNode */
    PM_CONSTANT_READ_NODE = 42,

    /** ConstantTargetNode */
    PM_CONSTANT_TARGET_NODE = 43,

    /** ConstantWriteNode */
    PM_CONSTANT_WRITE_NODE = 44,

    /** DefNode */
    PM_DEF_NODE = 45,

    /** DefinedNode */
    PM_DEFINED_NODE = 46,

    /** ElseNode */
    PM_ELSE_NODE = 47,

    /** EmbeddedStatementsNode */
    PM_EMBEDDED_STATEMENTS_NODE = 48,

    /** EmbeddedVariableNode */
    PM_EMBEDDED_VARIABLE_NODE = 49,

    /** EnsureNode */
    PM_ENSURE_NODE = 50,

    /** ErrorRecoveryNode */
    PM_ERROR_RECOVERY_NODE = 51,

    /** FalseNode */
    PM_FALSE_NODE = 52,

    /** FindPatternNode */
    PM_FIND_PATTERN_NODE = 53,

    /** FlipFlopNode */
    PM_FLIP_FLOP_NODE = 54,

    /** FloatNode */
    PM_FLOAT_NODE = 55,

    /** ForNode */
    PM_FOR_NODE = 56,

    /** ForwardingArgumentsNode */
    PM_FORWARDING_ARGUMENTS_NODE = 57,

    /** ForwardingParameterNode */
    PM_FORWARDING_PARAMETER_NODE = 58,

    /** ForwardingSuperNode */
    PM_FORWARDING_SUPER_NODE = 59,

    /** GlobalVariableAndWriteNode */
    PM_GLOBAL_VARIABLE_AND_WRITE_NODE = 60,

    /** GlobalVariableOperatorWriteNode */
    PM_GLOBAL_VARIABLE_OPERATOR_WRITE_NODE = 61,

    /** GlobalVariableOrWriteNode */
    PM_GLOBAL_VARIABLE_OR_WRITE_NODE = 62,

    /** GlobalVariableReadNode */
    PM_GLOBAL_VARIABLE_READ_NODE = 63,

    /** GlobalVariableTargetNode */
    PM_GLOBAL_VARIABLE_TARGET_NODE = 64,

    /** GlobalVariableWriteNode */
    PM_GLOBAL_VARIABLE_WRITE_NODE = 65,

    /** HashNode */
    PM_HASH_NODE = 66,

    /** HashPatternNode */
    PM_HASH_PATTERN_NODE = 67,

    /** IfNode */
    PM_IF_NODE = 68,

    /** ImaginaryNode */
    PM_IMAGINARY_NODE = 69,

    /** ImplicitNode */
    PM_IMPLICIT_NODE = 70,

    /** ImplicitRestNode */
    PM_IMPLICIT_REST_NODE = 71,

    /** InNode */
    PM_IN_NODE = 72,

    /** IndexAndWriteNode */
    PM_INDEX_AND_WRITE_NODE = 73,

    /** IndexOperatorWriteNode */
    PM_INDEX_OPERATOR_WRITE_NODE = 74,

    /** IndexOrWriteNode */
    PM_INDEX_OR_WRITE_NODE = 75,

    /** IndexTargetNode */
    PM_INDEX_TARGET_NODE = 76,

    /** InstanceVariableAndWriteNode */
    PM_INSTANCE_VARIABLE_AND_WRITE_NODE = 77,

    /** InstanceVariableOperatorWriteNode */
    PM_INSTANCE_VARIABLE_OPERATOR_WRITE_NODE = 78,

    /** InstanceVariableOrWriteNode */
    PM_INSTANCE_VARIABLE_OR_WRITE_NODE = 79,

    /** InstanceVariableReadNode */
    PM_INSTANCE_VARIABLE_READ_NODE = 80,

    /** InstanceVariableTargetNode */
    PM_INSTANCE_VARIABLE_TARGET_NODE = 81,

    /** InstanceVariableWriteNode */
    PM_INSTANCE_VARIABLE_WRITE_NODE = 82,

    /** IntegerNode */
    PM_INTEGER_NODE = 83,

    /** InterpolatedMatchLastLineNode */
    PM_INTERPOLATED_MATCH_LAST_LINE_NODE = 84,

    /** InterpolatedRegularExpressionNode */
    PM_INTERPOLATED_REGULAR_EXPRESSION_NODE = 85,

    /** InterpolatedStringNode */
    PM_INTERPOLATED_STRING_NODE = 86,

    /** InterpolatedSymbolNode */
    PM_INTERPOLATED_SYMBOL_NODE = 87,

    /** InterpolatedXStringNode */
    PM_INTERPOLATED_X_STRING_NODE = 88,

    /** ItLocalVariableReadNode */
    PM_IT_LOCAL_VARIABLE_READ_NODE = 89,

    /** ItParametersNode */
    PM_IT_PARAMETERS_NODE = 90,

    /** KeywordHashNode */
    PM_KEYWORD_HASH_NODE = 91,

    /** KeywordRestParameterNode */
    PM_KEYWORD_REST_PARAMETER_NODE = 92,

    /** LambdaNode */
    PM_LAMBDA_NODE = 93,

    /** LocalVariableAndWriteNode */
    PM_LOCAL_VARIABLE_AND_WRITE_NODE = 94,

    /** LocalVariableOperatorWriteNode */
    PM_LOCAL_VARIABLE_OPERATOR_WRITE_NODE = 95,

    /** LocalVariableOrWriteNode */
    PM_LOCAL_VARIABLE_OR_WRITE_NODE = 96,

    /** LocalVariableReadNode */
    PM_LOCAL_VARIABLE_READ_NODE = 97,

    /** LocalVariableTargetNode */
    PM_LOCAL_VARIABLE_TARGET_NODE = 98,

    /** LocalVariableWriteNode */
    PM_LOCAL_VARIABLE_WRITE_NODE = 99,

    /** MatchLastLineNode */
    PM_MATCH_LAST_LINE_NODE = 100,

    /** MatchPredicateNode */
    PM_MATCH_PREDICATE_NODE = 101,

    /** MatchRequiredNode */
    PM_MATCH_REQUIRED_NODE = 102,

    /** MatchWriteNode */
    PM_MATCH_WRITE_NODE = 103,

    /** ModuleNode */
    PM_MODULE_NODE = 104,

    /** MultiTargetNode */
    PM_MULTI_TARGET_NODE = 105,

    /** MultiWriteNode */
    PM_MULTI_WRITE_NODE = 106,

    /** NextNode */
    PM_NEXT_NODE = 107,

    /** NilNode */
    PM_NIL_NODE = 108,

    /** NoBlockParameterNode */
    PM_NO_BLOCK_PARAMETER_NODE = 109,

    /** NoKeywordsParameterNode */
    PM_NO_KEYWORDS_PARAMETER_NODE = 110,

    /** NumberedParametersNode */
    PM_NUMBERED_PARAMETERS_NODE = 111,

    /** NumberedReferenceReadNode */
    PM_NUMBERED_REFERENCE_READ_NODE = 112,

    /** OptionalKeywordParameterNode */
    PM_OPTIONAL_KEYWORD_PARAMETER_NODE = 113,

    /** OptionalParameterNode */
    PM_OPTIONAL_PARAMETER_NODE = 114,

    /** OrNode */
    PM_OR_NODE = 115,

    /** ParametersNode */
    PM_PARAMETERS_NODE = 116,

    /** ParenthesesNode */
    PM_PARENTHESES_NODE = 117,

    /** PinnedExpressionNode */
    PM_PINNED_EXPRESSION_NODE = 118,

    /** PinnedVariableNode */
    PM_PINNED_VARIABLE_NODE = 119,

    /** PostExecutionNode */
    PM_POST_EXECUTION_NODE = 120,

    /** PreExecutionNode */
    PM_PRE_EXECUTION_NODE = 121,

    /** ProgramNode */
    PM_PROGRAM_NODE = 122,

    /** RangeNode */
    PM_RANGE_NODE = 123,

    /** RationalNode */
    PM_RATIONAL_NODE = 124,

    /** RedoNode */
    PM_REDO_NODE = 125,

    /** RegularExpressionNode */
    PM_REGULAR_EXPRESSION_NODE = 126,

    /** RequiredKeywordParameterNode */
    PM_REQUIRED_KEYWORD_PARAMETER_NODE = 127,

    /** RequiredParameterNode */
    PM_REQUIRED_PARAMETER_NODE = 128,

    /** RescueModifierNode */
    PM_RESCUE_MODIFIER_NODE = 129,

    /** RescueNode */
    PM_RESCUE_NODE = 130,

    /** RestParameterNode */
    PM_REST_PARAMETER_NODE = 131,

    /** RetryNode */
    PM_RETRY_NODE = 132,

    /** ReturnNode */
    PM_RETURN_NODE = 133,

    /** SelfNode */
    PM_SELF_NODE = 134,

    /** ShareableConstantNode */
    PM_SHAREABLE_CONSTANT_NODE = 135,

    /** SingletonClassNode */
    PM_SINGLETON_CLASS_NODE = 136,

    /** SourceEncodingNode */
    PM_SOURCE_ENCODING_NODE = 137,

    /** SourceFileNode */
    PM_SOURCE_FILE_NODE = 138,

    /** SourceLineNode */
    PM_SOURCE_LINE_NODE = 139,

    /** SplatNode */
    PM_SPLAT_NODE = 140,

    /** StatementsNode */
    PM_STATEMENTS_NODE = 141,

    /** StringNode */
    PM_STRING_NODE = 142,

    /** SuperNode */
    PM_SUPER_NODE = 143,

    /** SymbolNode */
    PM_SYMBOL_NODE = 144,

    /** TrueNode */
    PM_TRUE_NODE = 145,

    /** UndefNode */
    PM_UNDEF_NODE = 146,

    /** UnlessNode */
    PM_UNLESS_NODE = 147,

    /** UntilNode */
    PM_UNTIL_NODE = 148,

    /** WhenNode */
    PM_WHEN_NODE = 149,

    /** WhileNode */
    PM_WHILE_NODE = 150,

    /** XStringNode */
    PM_X_STRING_NODE = 151,

    /** YieldNode */
    PM_YIELD_NODE = 152,

    /** A special kind of node used for compilation. */
    PM_SCOPE_NODE
};

/**
 * This is the type of node embedded in the node struct. We explicitly control
 * the size of it here to avoid having the variable-width enum.
 */
typedef uint16_t pm_node_type_t;

/**
 * These are the flags embedded in the node struct. We explicitly control the
 * size of it here to avoid having the variable-width enum.
 */
typedef uint16_t pm_node_flags_t;

/**
 * We store the flags enum in every node in the tree. Some flags are common to
 * all nodes (the ones listed below). Others are specific to certain node types.
 */
static const pm_node_flags_t PM_NODE_FLAG_NEWLINE = 0x1;
static const pm_node_flags_t PM_NODE_FLAG_STATIC_LITERAL = 0x2;

/**
 * This is the base structure that represents a node in the syntax tree. It is
 * embedded into every node type.
 */
typedef struct pm_node {
    /**
     * This represents the type of the node. It somewhat maps to the nodes that
     * existed in the original grammar and ripper, but it is not a 1:1 mapping.
     */
    pm_node_type_t type;

    /**
     * This represents any flags on the node. Some are common to all nodes, and
     * some are specific to the type of node.
     */
    pm_node_flags_t flags;

    /**
     * The unique identifier for this node, which is deterministic based on the
     * source. It is used to identify unique nodes across parses. Nodes created
     * outside of parsing have no position in the source and can use 0, which
     * no parsed node uses.
     */
    uint32_t node_id;

    /**
     * This is the location of the node in the source. It is a range of bytes
     * containing a start and an end.
     */
    pm_location_t location;
} pm_node_t;

/**
 * Cast the given node to the base pm_node_t type.
 */
#define PM_NODE_UPCAST(node_) ((pm_node_t *) (node_))

/**
 * Cast the type to an enum to allow the compiler to provide exhaustiveness
 * checking.
 */
#define PM_NODE_TYPE(node_) ((enum pm_node_type) (node_)->type)

/**
 * Return true if the type of the given node matches the given type.
 */
#define PM_NODE_TYPE_P(node_, type_) (PM_NODE_TYPE(node_) == (type_))

/**
 * Return the flags associated with the given node.
 */
#define PM_NODE_FLAGS(node_) (PM_NODE_UPCAST(node_)->flags)

/**
 * Return true if the given flag is set on the given node.
 */
#define PM_NODE_FLAG_P(node_, flag_) ((PM_NODE_FLAGS(node_) & (flag_)) != 0)

/**
 * The alignment required for a child node within a parent node.
 */
#ifdef _MSC_VER
#define PM_NODE_ALIGNAS __declspec(align(8))
#else
#define PM_NODE_ALIGNAS PRISM_ALIGNAS(PRISM_ALIGNOF(void *))
#endif

/**
 * AliasGlobalVariableNode
 *
 * Represents the use of the `alias` keyword to alias a global variable.
 *
 *     alias $foo $bar
 *     ^^^^^^^^^^^^^^^
 *
 * Type: ::PM_ALIAS_GLOBAL_VARIABLE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_alias_global_variable_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AliasGlobalVariableNode#new_name
     *
     * Represents the new name of the global variable that can be used after aliasing.
     *
     *     alias $foo $bar
     *           ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *new_name;

    /**
     * AliasGlobalVariableNode#old_name
     *
     * Represents the old name of the global variable that can be used before aliasing.
     *
     *     alias $foo $bar
     *                ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *old_name;

    /**
     * AliasGlobalVariableNode#keyword_loc
     *
     * The Location of the `alias` keyword.
     *
     *     alias $foo $bar
     *     ^^^^^
     */
    pm_location_t keyword_loc;
} pm_alias_global_variable_node_t;

/**
 * AliasMethodNode
 *
 * Represents the use of the `alias` keyword to alias a method.
 *
 *     alias foo bar
 *     ^^^^^^^^^^^^^
 *
 * Type: ::PM_ALIAS_METHOD_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_alias_method_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AliasMethodNode#new_name
     *
     * Represents the new name of the method that will be aliased.
     *
     *     alias foo bar
     *           ^^^
     *
     *     alias :foo :bar
     *           ^^^^
     *
     *     alias :"#{foo}" :"#{bar}"
     *           ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *new_name;

    /**
     * AliasMethodNode#old_name
     *
     * Represents the old name of the method that will be aliased.
     *
     *     alias foo bar
     *               ^^^
     *
     *     alias :foo :bar
     *                ^^^^
     *
     *     alias :"#{foo}" :"#{bar}"
     *                     ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *old_name;

    /**
     * AliasMethodNode#keyword_loc
     *
     * Represents the Location of the `alias` keyword.
     *
     *     alias foo bar
     *     ^^^^^
     */
    pm_location_t keyword_loc;
} pm_alias_method_node_t;

/**
 * AlternationPatternNode
 *
 * Represents an alternation pattern in pattern matching.
 *
 *     foo => bar | baz
 *            ^^^^^^^^^
 *
 * Type: ::PM_ALTERNATION_PATTERN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_alternation_pattern_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AlternationPatternNode#left
     *
     * Represents the left side of the expression.
     *
     *     foo => bar | baz
     *            ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *left;

    /**
     * AlternationPatternNode#right
     *
     * Represents the right side of the expression.
     *
     *     foo => bar | baz
     *                  ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *right;

    /**
     * AlternationPatternNode#operator_loc
     *
     * Represents the alternation operator Location.
     *
     *     foo => bar | baz
     *                ^
     */
    pm_location_t operator_loc;
} pm_alternation_pattern_node_t;

/**
 * AndNode
 *
 * Represents the use of the `&&` operator or the `and` keyword.
 *
 *     left and right
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_AND_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_and_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AndNode#left
     *
     * Represents the left side of the expression. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     left and right
     *     ^^^^
     *
     *     1 && 2
     *     ^
     */
    PM_NODE_ALIGNAS struct pm_node *left;

    /**
     * AndNode#right
     *
     * Represents the right side of the expression.
     *
     *     left && right
     *             ^^^^^
     *
     *     1 and 2
     *           ^
     */
    PM_NODE_ALIGNAS struct pm_node *right;

    /**
     * AndNode#operator_loc
     *
     * The Location of the `and` keyword or the `&&` operator.
     *
     *     left and right
     *          ^^^
     */
    pm_location_t operator_loc;
} pm_and_node_t;

/**
 * ArgumentsNode
 *
 * Represents a set of arguments to a method or a keyword.
 *
 *     return foo, bar, baz
 *            ^^^^^^^^^^^^^
 *
 * Type: ::PM_ARGUMENTS_NODE

 * Flags (#pm_arguments_node_flags):
 * * ::PM_ARGUMENTS_NODE_FLAGS_CONTAINS_FORWARDING
 * * ::PM_ARGUMENTS_NODE_FLAGS_CONTAINS_KEYWORDS
 * * ::PM_ARGUMENTS_NODE_FLAGS_CONTAINS_KEYWORD_SPLAT
 * * ::PM_ARGUMENTS_NODE_FLAGS_CONTAINS_SPLAT
 * * ::PM_ARGUMENTS_NODE_FLAGS_CONTAINS_MULTIPLE_SPLATS
 *
 * @extends pm_node_t
 */
typedef struct pm_arguments_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ArgumentsNode#arguments
     *
     * The list of arguments, if present. These can be any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo(bar, baz)
     *         ^^^^^^^^
     */
    struct pm_node_list arguments;
} pm_arguments_node_t;

/**
 * ArrayNode
 *
 * Represents an array literal. This can be a regular array using brackets or a special array using % like %w or %i.
 *
 *     [1, 2, 3]
 *     ^^^^^^^^^
 *
 * Type: ::PM_ARRAY_NODE

 * Flags (#pm_array_node_flags):
 * * ::PM_ARRAY_NODE_FLAGS_CONTAINS_SPLAT
 *
 * @extends pm_node_t
 */
typedef struct pm_array_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ArrayNode#elements
     *
     * Represent the list of zero or more [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression) within the array.
     */
    struct pm_node_list elements;

    /**
     * ArrayNode#opening_loc
     *
     * Represents the optional source Location for the opening token.
     *
     *     [1,2,3]                 # "["
     *     %w[foo bar baz]         # "%w["
     *     %I(apple orange banana) # "%I("
     *     foo = 1, 2, 3           # nil
     */
    pm_location_t opening_loc;

    /**
     * ArrayNode#closing_loc
     *
     * Represents the optional source Location for the closing token.
     *
     *     [1,2,3]                 # "]"
     *     %w[foo bar baz]         # "]"
     *     %I(apple orange banana) # ")"
     *     foo = 1, 2, 3           # nil
     */
    pm_location_t closing_loc;
} pm_array_node_t;

/**
 * ArrayPatternNode
 *
 * Represents an array pattern in pattern matching.
 *
 *     foo in 1, 2
 *            ^^^^
 *
 *     foo in [1, 2]
 *            ^^^^^^
 *
 *     foo in *bar
 *            ^^^^
 *
 *     foo in Bar[]
 *            ^^^^^
 *
 *     foo in Bar[1, 2, 3]
 *            ^^^^^^^^^^^^
 *
 * Type: ::PM_ARRAY_PATTERN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_array_pattern_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ArrayPatternNode#constant
     *
     * Represents the optional constant preceding the Array
     *
     *     foo in Bar[]
     *            ^^^
     *
     *     foo in Bar[1, 2, 3]
     *            ^^^
     *
     *     foo in Bar::Baz[1, 2, 3]
     *            ^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *constant;

    /**
     * ArrayPatternNode#requireds
     *
     * Represents the required elements of the array pattern.
     *
     *     foo in [1, 2]
     *             ^  ^
     */
    struct pm_node_list requireds;

    /**
     * ArrayPatternNode#rest
     *
     * Represents the rest element of the array pattern.
     *
     *     foo in *bar
     *            ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *rest;

    /**
     * ArrayPatternNode#posts
     *
     * Represents the elements after the rest element of the array pattern.
     *
     *     foo in *bar, baz
     *                  ^^^
     */
    struct pm_node_list posts;

    /**
     * ArrayPatternNode#opening_loc
     *
     * Represents the opening Location of the array pattern.
     *
     *     foo in [1, 2]
     *            ^
     */
    pm_location_t opening_loc;

    /**
     * ArrayPatternNode#closing_loc
     *
     * Represents the closing Location of the array pattern.
     *
     *     foo in [1, 2]
     *                 ^
     */
    pm_location_t closing_loc;
} pm_array_pattern_node_t;

/**
 * AssocNode
 *
 * Represents a hash key/value pair.
 *
 *     { a => b }
 *       ^^^^^^
 *
 * Type: ::PM_ASSOC_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_assoc_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AssocNode#key
     *
     * The key of the association. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     { a: b }
     *       ^
     *
     *     { foo => bar }
     *       ^^^
     *
     *     { def a; end => 1 }
     *       ^^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *key;

    /**
     * AssocNode#value
     *
     * The value of the association, if present. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     { foo => bar }
     *              ^^^
     *
     *     { x: 1 }
     *          ^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * AssocNode#operator_loc
     *
     * The Location of the `=>` operator, if present.
     *
     *     { foo => bar }
     *           ^^
     */
    pm_location_t operator_loc;
} pm_assoc_node_t;

/**
 * AssocSplatNode
 *
 * Represents a splat in a hash literal.
 *
 *     { **foo }
 *       ^^^^^
 *
 * Type: ::PM_ASSOC_SPLAT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_assoc_splat_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * AssocSplatNode#value
     *
     * The value to be splatted, if present. Will be missing when keyword rest argument forwarding is used.
     *
     *     { **foo }
     *         ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * AssocSplatNode#operator_loc
     *
     * The Location of the `**` operator.
     *
     *     { **x }
     *       ^^
     */
    pm_location_t operator_loc;
} pm_assoc_splat_node_t;

/**
 * BackReferenceReadNode
 *
 * Represents reading a reference to a field in the previous match.
 *
 *     $'
 *     ^^
 *
 * Type: ::PM_BACK_REFERENCE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_back_reference_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BackReferenceReadNode#name
     *
     * The name of the back-reference variable, including the leading `$`.
     *
     *     $& # name `:$&`
     *
     *     $+ # name `:$+`
     */
    pm_constant_id_t name;
} pm_back_reference_read_node_t;

/**
 * BeginNode
 *
 * Represents a begin statement.
 *
 *     begin
 *       foo
 *     end
 *     ^^^^^
 *
 * Type: ::PM_BEGIN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_begin_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BeginNode#begin_keyword_loc
     *
     * Represents the Location of the `begin` keyword.
     *
     *     begin x end
     *     ^^^^^
     */
    pm_location_t begin_keyword_loc;

    /**
     * BeginNode#statements
     *
     * Represents the statements within the begin block.
     *
     *     begin x end
     *           ^
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * BeginNode#rescue_clause
     *
     * Represents the rescue clause within the begin block.
     *
     *     begin x; rescue y; end
     *              ^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_rescue_node *rescue_clause;

    /**
     * BeginNode#else_clause
     *
     * Represents the else clause within the begin block.
     *
     *     begin x; rescue y; else z; end
     *                        ^^^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_else_node *else_clause;

    /**
     * BeginNode#ensure_clause
     *
     * Represents the ensure clause within the begin block.
     *
     *     begin x; ensure y; end
     *              ^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_ensure_node *ensure_clause;

    /**
     * BeginNode#end_keyword_loc
     *
     * Represents the Location of the `end` keyword.
     *
     *     begin x end
     *             ^^^
     */
    pm_location_t end_keyword_loc;
} pm_begin_node_t;

/**
 * BlockArgumentNode
 *
 * Represents a block argument using `&`.
 *
 *     bar(&args)
 *         ^^^^^
 *
 * Type: ::PM_BLOCK_ARGUMENT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_block_argument_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BlockArgumentNode#expression
     *
     * The expression that is being passed as a block argument. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo(&args)
     *          ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *expression;

    /**
     * BlockArgumentNode#operator_loc
     *
     * Represents the Location of the `&` operator.
     *
     *     foo(&args)
     *         ^
     */
    pm_location_t operator_loc;
} pm_block_argument_node_t;

/**
 * BlockLocalVariableNode
 *
 * Represents a block local variable.
 *
 *     a { |; b| }
 *            ^
 *
 * Type: ::PM_BLOCK_LOCAL_VARIABLE_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_block_local_variable_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BlockLocalVariableNode#name
     *
     * The name of the block local variable.
     *
     *     a { |; b| } # name `:b`
     *            ^
     */
    pm_constant_id_t name;
} pm_block_local_variable_node_t;

/**
 * BlockNode
 *
 * Represents a block of ruby code.
 *
 *     [1, 2, 3].each { |i| puts x }
 *                    ^^^^^^^^^^^^^^
 *
 * Type: ::PM_BLOCK_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_block_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BlockNode#locals
     *
     * The local variables declared in the block.
     *
     *     [1, 2, 3].each { |i| puts x } # locals: [:i]
     *                       ^
     */
    pm_constant_id_list_t locals;

    /**
     * BlockNode#parameters
     *
     * The parameters of the block.
     *
     *     [1, 2, 3].each { |i| puts x }
     *                      ^^^
     *     [1, 2, 3].each { puts _1 }
     *                    ^^^^^^^^^^^
     *     [1, 2, 3].each { puts it }
     *                    ^^^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *parameters;

    /**
     * BlockNode#body
     *
     * The body of the block.
     *
     *     [1, 2, 3].each { |i| puts x }
     *                          ^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * BlockNode#opening_loc
     *
     * Represents the Location of the opening `{` or `do`.
     *
     *     [1, 2, 3].each { |i| puts x }
     *                    ^
     */
    pm_location_t opening_loc;

    /**
     * BlockNode#closing_loc
     *
     * Represents the Location of the closing `}` or `end`.
     *
     *     [1, 2, 3].each { |i| puts x }
     *                                 ^
     */
    pm_location_t closing_loc;
} pm_block_node_t;

/**
 * BlockParameterNode
 *
 * Represents a block parameter of a method, block, or lambda definition.
 *
 *     def a(&b)
 *           ^^
 *     end
 *
 * Type: ::PM_BLOCK_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_block_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BlockParameterNode#name
     *
     * The name of the block parameter.
     *
     *     def a(&b) # name `:b`
     *            ^
     *     end
     */
    pm_constant_id_t name;

    /**
     * BlockParameterNode#name_loc
     *
     * Represents the Location of the block parameter name.
     *
     *     def a(&b)
     *            ^
     */
    pm_location_t name_loc;

    /**
     * BlockParameterNode#operator_loc
     *
     * Represents the Location of the `&` operator.
     *
     *     def a(&b)
     *           ^
     *     end
     */
    pm_location_t operator_loc;
} pm_block_parameter_node_t;

/**
 * BlockParametersNode
 *
 * Represents a block's parameters declaration.
 *
 *     -> (a, b = 1; local) { }
 *        ^^^^^^^^^^^^^^^^^
 *
 *     foo do |a, b = 1; local|
 *            ^^^^^^^^^^^^^^^^^
 *     end
 *
 * Type: ::PM_BLOCK_PARAMETERS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_block_parameters_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BlockParametersNode#parameters
     *
     * Represents the parameters of the block.
     *
     *     -> (a, b = 1; local) { }
     *         ^^^^^^^^
     *
     *     foo do |a, b = 1; local|
     *             ^^^^^^^^
     *     end
     */
    PM_NODE_ALIGNAS struct pm_parameters_node *parameters;

    /**
     * BlockParametersNode#locals
     *
     * Represents the local variables of the block.
     *
     *     -> (a, b = 1; local) { }
     *                   ^^^^^
     *
     *     foo do |a, b = 1; local|
     *                       ^^^^^
     *     end
     */
    struct pm_node_list locals;

    /**
     * BlockParametersNode#opening_loc
     *
     * Represents the opening Location of the block parameters.
     *
     *     -> (a, b = 1; local) { }
     *        ^
     *
     *     foo do |a, b = 1; local|
     *            ^
     *     end
     */
    pm_location_t opening_loc;

    /**
     * BlockParametersNode#closing_loc
     *
     * Represents the closing Location of the block parameters.
     *
     *     -> (a, b = 1; local) { }
     *                        ^
     *
     *     foo do |a, b = 1; local|
     *                            ^
     *     end
     */
    pm_location_t closing_loc;
} pm_block_parameters_node_t;

/**
 * BreakNode
 *
 * Represents the use of the `break` keyword.
 *
 *     break foo
 *     ^^^^^^^^^
 *
 * Type: ::PM_BREAK_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_break_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * BreakNode#arguments
     *
     * The arguments to the break statement, if present. These can be any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     break foo
     *           ^^^
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * BreakNode#keyword_loc
     *
     * The Location of the `break` keyword.
     *
     *     break foo
     *     ^^^^^
     */
    pm_location_t keyword_loc;
} pm_break_node_t;

/**
 * CallAndWriteNode
 *
 * Represents the use of the `&&=` operator on a call.
 *
 *     foo.bar &&= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CALL_AND_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_call_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CallAndWriteNode#receiver
     *
     * The object that the method is being called on. This can be either `nil` or any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo.bar &&= value
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * CallAndWriteNode#call_operator_loc
     *
     * Represents the Location of the call operator.
     *
     *     foo.bar &&= value
     *        ^
     */
    pm_location_t call_operator_loc;

    /**
     * CallAndWriteNode#message_loc
     *
     * Represents the Location of the message.
     *
     *     foo.bar &&= value
     *         ^^^
     */
    pm_location_t message_loc;

    /**
     * CallAndWriteNode#read_name
     *
     * Represents the name of the method being called.
     *
     *     foo.bar &&= value # read_name `:bar`
     *         ^^^
     */
    pm_constant_id_t read_name;

    /**
     * CallAndWriteNode#write_name
     *
     * Represents the name of the method being written to.
     *
     *     foo.bar &&= value # write_name `:bar=`
     *         ^^^
     */
    pm_constant_id_t write_name;

    /**
     * CallAndWriteNode#operator_loc
     *
     * Represents the Location of the operator.
     *
     *     foo.bar &&= value
     *             ^^^
     */
    pm_location_t operator_loc;

    /**
     * CallAndWriteNode#value
     *
     * Represents the value being assigned.
     *
     *     foo.bar &&= value
     *                 ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_call_and_write_node_t;

/**
 * CallNode
 *
 * Represents a method call, in all of the various forms that can take.
 *
 *     foo
 *     ^^^
 *
 *     foo()
 *     ^^^^^
 *
 *     +foo
 *     ^^^^
 *
 *     foo + bar
 *     ^^^^^^^^^
 *
 *     foo.bar
 *     ^^^^^^^
 *
 *     foo&.bar
 *     ^^^^^^^^
 *
 * Type: ::PM_CALL_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_call_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CallNode#receiver
     *
     * The object that the method is being called on. This can be either `nil` or any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo.bar
     *     ^^^
     *
     *     +foo
     *      ^^^
     *
     *     foo + bar
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * CallNode#call_operator_loc
     *
     * Represents the Location of the call operator.
     *
     *     foo.bar
     *        ^
     *
     *     foo&.bar
     *        ^^
     */
    pm_location_t call_operator_loc;

    /**
     * CallNode#name
     *
     * Represents the name of the method being called.
     *
     *     foo.bar # name `:foo`
     *     ^^^
     */
    pm_constant_id_t name;

    /**
     * CallNode#message_loc
     *
     * Represents the Location of the message.
     *
     *     foo.bar
     *         ^^^
     */
    pm_location_t message_loc;

    /**
     * CallNode#opening_loc
     *
     * Represents the Location of the left parenthesis.
     *
     *     foo(bar)
     *        ^
     */
    pm_location_t opening_loc;

    /**
     * CallNode#arguments
     *
     * Represents the arguments to the method call. These can be any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo(bar)
     *         ^^^
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * CallNode#closing_loc
     *
     * Represents the Location of the right parenthesis.
     *
     *     foo(bar)
     *            ^
     */
    pm_location_t closing_loc;

    /**
     * CallNode#equal_loc
     *
     * Represents the Location of the equal sign, in the case that this is an attribute write.
     *
     *     foo.bar = value
     *             ^
     *
     *     foo[bar] = value
     *              ^
     */
    pm_location_t equal_loc;

    /**
     * CallNode#block
     *
     * Represents the block that is being passed to the method.
     *
     *     foo { |a| a }
     *         ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *block;
} pm_call_node_t;

/**
 * CallOperatorWriteNode
 *
 * Represents the use of an assignment operator on a call.
 *
 *     foo.bar += baz
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_CALL_OPERATOR_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_call_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CallOperatorWriteNode#receiver
     *
     * The object that the method is being called on. This can be either `nil` or any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo.bar += value
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * CallOperatorWriteNode#call_operator_loc
     *
     * Represents the Location of the call operator.
     *
     *     foo.bar += value
     *        ^
     */
    pm_location_t call_operator_loc;

    /**
     * CallOperatorWriteNode#message_loc
     *
     * Represents the Location of the message.
     *
     *     foo.bar += value
     *         ^^^
     */
    pm_location_t message_loc;

    /**
     * CallOperatorWriteNode#read_name
     *
     * Represents the name of the method being called.
     *
     *     foo.bar += value # read_name `:bar`
     *         ^^^
     */
    pm_constant_id_t read_name;

    /**
     * CallOperatorWriteNode#write_name
     *
     * Represents the name of the method being written to.
     *
     *     foo.bar += value # write_name `:bar=`
     *         ^^^
     */
    pm_constant_id_t write_name;

    /**
     * CallOperatorWriteNode#binary_operator
     *
     * Represents the binary operator being used.
     *
     *     foo.bar += value # binary_operator `:+`
     *             ^
     */
    pm_constant_id_t binary_operator;

    /**
     * CallOperatorWriteNode#binary_operator_loc
     *
     * Represents the Location of the binary operator.
     *
     *     foo.bar += value
     *             ^^
     */
    pm_location_t binary_operator_loc;

    /**
     * CallOperatorWriteNode#value
     *
     * Represents the value being assigned.
     *
     *     foo.bar += value
     *                ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_call_operator_write_node_t;

/**
 * CallOrWriteNode
 *
 * Represents the use of the `||=` operator on a call.
 *
 *     foo.bar ||= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CALL_OR_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_call_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CallOrWriteNode#receiver
     *
     * The object that the method is being called on. This can be either `nil` or any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo.bar ||= value
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * CallOrWriteNode#call_operator_loc
     *
     * Represents the Location of the call operator.
     *
     *     foo.bar ||= value
     *        ^
     */
    pm_location_t call_operator_loc;

    /**
     * CallOrWriteNode#message_loc
     *
     * Represents the Location of the message.
     *
     *     foo.bar ||= value
     *         ^^^
     */
    pm_location_t message_loc;

    /**
     * CallOrWriteNode#read_name
     *
     * Represents the name of the method being called.
     *
     *     foo.bar ||= value # read_name `:bar`
     *         ^^^
     */
    pm_constant_id_t read_name;

    /**
     * CallOrWriteNode#write_name
     *
     * Represents the name of the method being written to.
     *
     *     foo.bar ||= value # write_name `:bar=`
     *         ^^^
     */
    pm_constant_id_t write_name;

    /**
     * CallOrWriteNode#operator_loc
     *
     * Represents the Location of the operator.
     *
     *     foo.bar ||= value
     *             ^^^
     */
    pm_location_t operator_loc;

    /**
     * CallOrWriteNode#value
     *
     * Represents the value being assigned.
     *
     *     foo.bar ||= value
     *                 ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_call_or_write_node_t;

/**
 * CallTargetNode
 *
 * Represents assigning to a method call.
 *
 *     foo.bar, = 1
 *     ^^^^^^^
 *
 *     begin
 *     rescue => foo.bar
 *               ^^^^^^^
 *     end
 *
 *     for foo.bar in baz do end
 *         ^^^^^^^
 *
 * Type: ::PM_CALL_TARGET_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_call_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CallTargetNode#receiver
     *
     * The object that the method is being called on. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo.bar = 1
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * CallTargetNode#call_operator_loc
     *
     * Represents the Location of the call operator.
     *
     *     foo.bar = 1
     *        ^
     */
    pm_location_t call_operator_loc;

    /**
     * CallTargetNode#name
     *
     * Represents the name of the method being called.
     *
     *     foo.bar = 1 # name `:foo`
     *     ^^^
     */
    pm_constant_id_t name;

    /**
     * CallTargetNode#message_loc
     *
     * Represents the Location of the message.
     *
     *     foo.bar = 1
     *         ^^^
     */
    pm_location_t message_loc;
} pm_call_target_node_t;

/**
 * CapturePatternNode
 *
 * Represents assigning to a local variable in pattern matching.
 *
 *     foo => [bar => baz]
 *             ^^^^^^^^^^
 *
 * Type: ::PM_CAPTURE_PATTERN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_capture_pattern_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CapturePatternNode#value
     *
     * Represents the value to capture.
     *
     *     foo => bar
     *            ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * CapturePatternNode#target
     *
     * Represents the target of the capture.
     *
     *     foo => bar
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_local_variable_target_node *target;

    /**
     * CapturePatternNode#operator_loc
     *
     * Represents the Location of the `=>` operator.
     *
     *     foo => bar
     *         ^^
     */
    pm_location_t operator_loc;
} pm_capture_pattern_node_t;

/**
 * CaseMatchNode
 *
 * Represents the use of a case statement for pattern matching.
 *
 *     case true
 *     in false
 *     end
 *     ^^^^^^^^^
 *
 * Type: ::PM_CASE_MATCH_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_case_match_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CaseMatchNode#predicate
     *
     * Represents the predicate of the case match. This can be either `nil` or any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     case true; in false; end
     *          ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * CaseMatchNode#conditions
     *
     * Represents the conditions of the case match.
     *
     *     case true; in false; end
     *                ^^^^^^^^
     */
    struct pm_node_list conditions;

    /**
     * CaseMatchNode#else_clause
     *
     * Represents the else clause of the case match.
     *
     *     case true; in false; else; end
     *                          ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_else_node *else_clause;

    /**
     * CaseMatchNode#case_keyword_loc
     *
     * Represents the Location of the `case` keyword.
     *
     *     case true; in false; end
     *     ^^^^
     */
    pm_location_t case_keyword_loc;

    /**
     * CaseMatchNode#end_keyword_loc
     *
     * Represents the Location of the `end` keyword.
     *
     *     case true; in false; end
     *                          ^^^
     */
    pm_location_t end_keyword_loc;
} pm_case_match_node_t;

/**
 * CaseNode
 *
 * Represents the use of a case statement.
 *
 *     case true
 *     when false
 *     end
 *     ^^^^^^^^^^
 *
 * Type: ::PM_CASE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_case_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * CaseNode#predicate
     *
     * Represents the predicate of the case statement. This can be either `nil` or any [non-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     case true; when false; end
     *          ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * CaseNode#conditions
     *
     * Represents the conditions of the case statement.
     *
     *     case true; when false; end
     *                ^^^^^^^^^^
     */
    struct pm_node_list conditions;

    /**
     * CaseNode#else_clause
     *
     * Represents the else clause of the case statement.
     *
     *     case true; when false; else; end
     *                            ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_else_node *else_clause;

    /**
     * CaseNode#case_keyword_loc
     *
     * Represents the Location of the `case` keyword.
     *
     *     case true; when false; end
     *     ^^^^
     */
    pm_location_t case_keyword_loc;

    /**
     * CaseNode#end_keyword_loc
     *
     * Represents the Location of the `end` keyword.
     *
     *     case true; when false; end
     *                            ^^^
     */
    pm_location_t end_keyword_loc;
} pm_case_node_t;

/**
 * ClassNode
 *
 * Represents a class declaration involving the `class` keyword.
 *
 *     class Foo end
 *     ^^^^^^^^^^^^^
 *
 * Type: ::PM_CLASS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * ClassNode#class_keyword_loc
     *
     * Represents the Location of the `class` keyword.
     *
     *     class Foo end
     *     ^^^^^
     */
    pm_location_t class_keyword_loc;

    /**
     * ClassNode#constant_path
     */
    PM_NODE_ALIGNAS struct pm_node *constant_path;

    /**
     * ClassNode#inheritance_operator_loc
     *
     * Represents the Location of the `<` operator.
     *
     *     class Foo < Bar
     *               ^
     */
    pm_location_t inheritance_operator_loc;

    /**
     * ClassNode#superclass
     *
     * Represents the superclass of the class.
     *
     *     class Foo < Bar
     *                 ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *superclass;

    /**
     * ClassNode#body
     *
     * Represents the body of the class.
     *
     *     class Foo; bar; end
     *                ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * ClassNode#end_keyword_loc
     *
     * Represents the Location of the `end` keyword.
     *
     *     class Foo end
     *               ^^^
     */
    pm_location_t end_keyword_loc;

    /**
     * ClassNode#name
     *
     * The name of the class.
     *
     *     class Foo end # name `:Foo`
     */
    pm_constant_id_t name;
} pm_class_node_t;

/**
 * ClassVariableAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to a class variable.
 *
 *     @@target &&= value
 *     ^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableAndWriteNode#name
     *
     * The name of the class variable, which is a `@@` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     @@target &&= value # name `:@@target`
     *     ^^^^^^^^
     */
    pm_constant_id_t name;

    /**
     * ClassVariableAndWriteNode#name_loc
     *
     * Represents the Location of the variable name.
     *
     *     @@target &&= value
     *     ^^^^^^^^
     */
    pm_location_t name_loc;

    /**
     * ClassVariableAndWriteNode#operator_loc
     *
     * Represents the Location of the `&&=` operator.
     *
     *     @@target &&= value
     *              ^^^
     */
    pm_location_t operator_loc;

    /**
     * ClassVariableAndWriteNode#value
     *
     * Represents the value being assigned. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     @@target &&= value
     *                  ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_class_variable_and_write_node_t;

/**
 * ClassVariableOperatorWriteNode
 *
 * Represents assigning to a class variable using an operator that isn't `=`.
 *
 *     @@target += value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableOperatorWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * ClassVariableOperatorWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * ClassVariableOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * ClassVariableOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * ClassVariableOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;
} pm_class_variable_operator_write_node_t;

/**
 * ClassVariableOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to a class variable.
 *
 *     @@target ||= value
 *     ^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableOrWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * ClassVariableOrWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * ClassVariableOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * ClassVariableOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_class_variable_or_write_node_t;

/**
 * ClassVariableReadNode
 *
 * Represents referencing a class variable.
 *
 *     @@foo
 *     ^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableReadNode#name
     *
     * The name of the class variable, which is a `@@` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     @@abc   # name `:@@abc`
     *
     *     @@_test # name `:@@_test`
     */
    pm_constant_id_t name;
} pm_class_variable_read_node_t;

/**
 * ClassVariableTargetNode
 *
 * Represents writing to a class variable in a context that doesn't have an explicit value.
 *
 *     @@foo, @@bar = baz
 *     ^^^^^  ^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableTargetNode#name
     */
    pm_constant_id_t name;
} pm_class_variable_target_node_t;

/**
 * ClassVariableWriteNode
 *
 * Represents writing to a class variable.
 *
 *     @@foo = 1
 *     ^^^^^^^^^
 *
 * Type: ::PM_CLASS_VARIABLE_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_class_variable_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ClassVariableWriteNode#name
     *
     * The name of the class variable, which is a `@@` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     @@abc = 123     # name `@@abc`
     *
     *     @@_test = :test # name `@@_test`
     */
    pm_constant_id_t name;

    /**
     * ClassVariableWriteNode#name_loc
     *
     * The Location of the variable name.
     *
     *     @@foo = :bar
     *     ^^^^^
     */
    pm_location_t name_loc;

    /**
     * ClassVariableWriteNode#value
     *
     * The value to write to the class variable. This can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     @@foo = :bar
     *             ^^^^
     *
     *     @@_xyz = 123
     *              ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * ClassVariableWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     @@foo = :bar
     *           ^
     */
    pm_location_t operator_loc;
} pm_class_variable_write_node_t;

/**
 * ConstantAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to a constant.
 *
 *     Target &&= value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantAndWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * ConstantAndWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * ConstantAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * ConstantAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_constant_and_write_node_t;

/**
 * ConstantOperatorWriteNode
 *
 * Represents assigning to a constant using an operator that isn't `=`.
 *
 *     Target += value
 *     ^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantOperatorWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * ConstantOperatorWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * ConstantOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * ConstantOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * ConstantOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;
} pm_constant_operator_write_node_t;

/**
 * ConstantOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to a constant.
 *
 *     Target ||= value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantOrWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * ConstantOrWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * ConstantOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * ConstantOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_constant_or_write_node_t;

/**
 * ConstantPathAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to a constant path.
 *
 *     Parent::Child &&= value
 *     ^^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathAndWriteNode#target
     */
    PM_NODE_ALIGNAS struct pm_constant_path_node *target;

    /**
     * ConstantPathAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * ConstantPathAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_constant_path_and_write_node_t;

/**
 * ConstantPathNode
 *
 * Represents accessing a constant through a path of `::` operators.
 *
 *     Foo::Bar
 *     ^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathNode#parent
     *
     * The left-hand node of the path, if present. It can be `nil` or any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression). It will be `nil` when the constant lookup is at the root of the module tree.
     *
     *     Foo::Bar
     *     ^^^
     *
     *     self::Test
     *     ^^^^
     *
     *     a.b::C
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *parent;

    /**
     * ConstantPathNode#name
     *
     * The name of the constant being accessed. This could be `nil` in the event of a syntax error.
     */
    pm_constant_id_t name;

    /**
     * ConstantPathNode#delimiter_loc
     *
     * The Location of the `::` delimiter.
     *
     *     ::Foo
     *     ^^
     *
     *     One::Two
     *        ^^
     */
    pm_location_t delimiter_loc;

    /**
     * ConstantPathNode#name_loc
     *
     * The Location of the name of the constant.
     *
     *     ::Foo
     *       ^^^
     *
     *     One::Two
     *          ^^^
     */
    pm_location_t name_loc;
} pm_constant_path_node_t;

/**
 * ConstantPathOperatorWriteNode
 *
 * Represents assigning to a constant path using an operator that isn't `=`.
 *
 *     Parent::Child += value
 *     ^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathOperatorWriteNode#target
     */
    PM_NODE_ALIGNAS struct pm_constant_path_node *target;

    /**
     * ConstantPathOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * ConstantPathOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * ConstantPathOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;
} pm_constant_path_operator_write_node_t;

/**
 * ConstantPathOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to a constant path.
 *
 *     Parent::Child ||= value
 *     ^^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathOrWriteNode#target
     */
    PM_NODE_ALIGNAS struct pm_constant_path_node *target;

    /**
     * ConstantPathOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * ConstantPathOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_constant_path_or_write_node_t;

/**
 * ConstantPathTargetNode
 *
 * Represents writing to a constant path in a context that doesn't have an explicit value.
 *
 *     Foo::Foo, Bar::Bar = baz
 *     ^^^^^^^^  ^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathTargetNode#parent
     */
    PM_NODE_ALIGNAS struct pm_node *parent;

    /**
     * ConstantPathTargetNode#name
     */
    pm_constant_id_t name;

    /**
     * ConstantPathTargetNode#delimiter_loc
     */
    pm_location_t delimiter_loc;

    /**
     * ConstantPathTargetNode#name_loc
     */
    pm_location_t name_loc;
} pm_constant_path_target_node_t;

/**
 * ConstantPathWriteNode
 *
 * Represents writing to a constant path.
 *
 *     ::Foo = 1
 *     ^^^^^^^^^
 *
 *     Foo::Bar = 1
 *     ^^^^^^^^^^^^
 *
 *     ::Foo::Bar = 1
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_CONSTANT_PATH_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_path_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantPathWriteNode#target
     *
     * A node representing the constant path being written to.
     *
     *     Foo::Bar = 1
     *     ^^^^^^^^
     *
     *     ::Foo = :abc
     *     ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_constant_path_node *target;

    /**
     * ConstantPathWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     ::ABC = 123
     *           ^
     */
    pm_location_t operator_loc;

    /**
     * ConstantPathWriteNode#value
     *
     * The value to write to the constant path. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     FOO::BAR = :abc
     *                ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_constant_path_write_node_t;

/**
 * ConstantReadNode
 *
 * Represents referencing a constant.
 *
 *     Foo
 *     ^^^
 *
 * Type: ::PM_CONSTANT_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantReadNode#name
     *
     * The name of the [constant](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#constants).
     *
     *     X              # name `:X`
     *
     *     SOME_CONSTANT  # name `:SOME_CONSTANT`
     */
    pm_constant_id_t name;
} pm_constant_read_node_t;

/**
 * ConstantTargetNode
 *
 * Represents writing to a constant in a context that doesn't have an explicit value.
 *
 *     Foo, Bar = baz
 *     ^^^  ^^^
 *
 * Type: ::PM_CONSTANT_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantTargetNode#name
     */
    pm_constant_id_t name;
} pm_constant_target_node_t;

/**
 * ConstantWriteNode
 *
 * Represents writing to a constant.
 *
 *     Foo = 1
 *     ^^^^^^^
 *
 * Type: ::PM_CONSTANT_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_constant_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ConstantWriteNode#name
     *
     * The name of the [constant](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#constants).
     *
     *     Foo = :bar # name `:Foo`
     *
     *     XYZ = 1    # name `:XYZ`
     */
    pm_constant_id_t name;

    /**
     * ConstantWriteNode#name_loc
     *
     * The Location of the constant name.
     *
     *     FOO = 1
     *     ^^^
     */
    pm_location_t name_loc;

    /**
     * ConstantWriteNode#value
     *
     * The value to write to the constant. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     FOO = :bar
     *           ^^^^
     *
     *     MyClass = Class.new
     *               ^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * ConstantWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     FOO = :bar
     *         ^
     */
    pm_location_t operator_loc;
} pm_constant_write_node_t;

/**
 * DefNode
 *
 * Represents a method definition.
 *
 *     def method
 *     end
 *     ^^^^^^^^^^
 *
 * Type: ::PM_DEF_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_def_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * DefNode#name
     */
    pm_constant_id_t name;

    /**
     * DefNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * DefNode#receiver
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * DefNode#parameters
     */
    PM_NODE_ALIGNAS struct pm_parameters_node *parameters;

    /**
     * DefNode#body
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * DefNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * DefNode#def_keyword_loc
     */
    pm_location_t def_keyword_loc;

    /**
     * DefNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * DefNode#lparen_loc
     */
    pm_location_t lparen_loc;

    /**
     * DefNode#rparen_loc
     */
    pm_location_t rparen_loc;

    /**
     * DefNode#equal_loc
     */
    pm_location_t equal_loc;

    /**
     * DefNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;
} pm_def_node_t;

/**
 * DefinedNode
 *
 * Represents the use of the `defined?` keyword.
 *
 *     defined?(a)
 *     ^^^^^^^^^^^
 *
 * Type: ::PM_DEFINED_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_defined_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * DefinedNode#lparen_loc
     */
    pm_location_t lparen_loc;

    /**
     * DefinedNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * DefinedNode#rparen_loc
     */
    pm_location_t rparen_loc;

    /**
     * DefinedNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_defined_node_t;

/**
 * ElseNode
 *
 * Represents an `else` clause in a `case`, `if`, or `unless` statement.
 *
 *     if a then b else c end
 *                 ^^^^^^^^^^
 *
 * Type: ::PM_ELSE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_else_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ElseNode#else_keyword_loc
     */
    pm_location_t else_keyword_loc;

    /**
     * ElseNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * ElseNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;
} pm_else_node_t;

/**
 * EmbeddedStatementsNode
 *
 * Represents an interpolated set of statements.
 *
 *     "foo #{bar}"
 *          ^^^^^^
 *
 * Type: ::PM_EMBEDDED_STATEMENTS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_embedded_statements_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * EmbeddedStatementsNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * EmbeddedStatementsNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * EmbeddedStatementsNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_embedded_statements_node_t;

/**
 * EmbeddedVariableNode
 *
 * Represents an interpolated variable.
 *
 *     "foo #@bar"
 *          ^^^^^
 *
 * Type: ::PM_EMBEDDED_VARIABLE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_embedded_variable_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * EmbeddedVariableNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * EmbeddedVariableNode#variable
     */
    PM_NODE_ALIGNAS struct pm_node *variable;
} pm_embedded_variable_node_t;

/**
 * EnsureNode
 *
 * Represents an `ensure` clause in a `begin` statement.
 *
 *     begin
 *       foo
 *     ensure
 *     ^^^^^^
 *       bar
 *     end
 *
 * Type: ::PM_ENSURE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_ensure_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * EnsureNode#ensure_keyword_loc
     */
    pm_location_t ensure_keyword_loc;

    /**
     * EnsureNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * EnsureNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;
} pm_ensure_node_t;

/**
 * ErrorRecoveryNode
 *
 * Represents a node that is either missing or unexpected and results in a syntax error.
 *
 * Type: ::PM_ERROR_RECOVERY_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_error_recovery_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ErrorRecoveryNode#unexpected
     *
     * The unexpected node that was found in the tree, if there was one.
     */
    PM_NODE_ALIGNAS struct pm_node *unexpected;
} pm_error_recovery_node_t;

/**
 * FalseNode
 *
 * Represents the use of the literal `false` keyword.
 *
 *     false
 *     ^^^^^
 *
 * Type: ::PM_FALSE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_false_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_false_node_t;

/**
 * FindPatternNode
 *
 * Represents a find pattern in pattern matching.
 *
 *     foo in *bar, baz, *qux
 *            ^^^^^^^^^^^^^^^
 *
 *     foo in [*bar, baz, *qux]
 *            ^^^^^^^^^^^^^^^^^
 *
 *     foo in Foo(*bar, baz, *qux)
 *            ^^^^^^^^^^^^^^^^^^^^
 *
 *     foo => *bar, baz, *qux
 *            ^^^^^^^^^^^^^^^
 *
 * Type: ::PM_FIND_PATTERN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_find_pattern_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * FindPatternNode#constant
     *
     * Represents the optional constant preceding the pattern
     *
     *     foo in Foo(*bar, baz, *qux)
     *            ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *constant;

    /**
     * FindPatternNode#left
     *
     * Represents the first wildcard node in the pattern.
     *
     *     foo in *bar, baz, *qux
     *            ^^^^
     *
     *     foo in Foo(*bar, baz, *qux)
     *                ^^^^
     */
    PM_NODE_ALIGNAS struct pm_splat_node *left;

    /**
     * FindPatternNode#requireds
     *
     * Represents the nodes in between the wildcards.
     *
     *     foo in *bar, baz, *qux
     *                  ^^^
     *
     *     foo in Foo(*bar, baz, 1, *qux)
     *                      ^^^^^^
     */
    struct pm_node_list requireds;

    /**
     * FindPatternNode#right
     *
     * Represents the second wildcard node in the pattern.
     *
     *     foo in *bar, baz, *qux
     *                       ^^^^
     *
     *     foo in Foo(*bar, baz, *qux)
     *                           ^^^^
     */
    PM_NODE_ALIGNAS struct pm_splat_node *right;

    /**
     * FindPatternNode#opening_loc
     *
     * The Location of the opening brace.
     *
     *     foo in [*bar, baz, *qux]
     *            ^
     *
     *     foo in Foo(*bar, baz, *qux)
     *               ^
     */
    pm_location_t opening_loc;

    /**
     * FindPatternNode#closing_loc
     *
     * The Location of the closing brace.
     *
     *     foo in [*bar, baz, *qux]
     *                            ^
     *
     *     foo in Foo(*bar, baz, *qux)
     *                               ^
     */
    pm_location_t closing_loc;
} pm_find_pattern_node_t;

/**
 * FlipFlopNode
 *
 * Represents the use of the `..` or `...` operators to create flip flops.
 *
 *     baz if foo .. bar
 *            ^^^^^^^^^^
 *
 * Type: ::PM_FLIP_FLOP_NODE

 * Flags (#pm_range_flags):
 * * ::PM_RANGE_FLAGS_EXCLUDE_END
 *
 * @extends pm_node_t
 */
typedef struct pm_flip_flop_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * FlipFlopNode#left
     */
    PM_NODE_ALIGNAS struct pm_node *left;

    /**
     * FlipFlopNode#right
     */
    PM_NODE_ALIGNAS struct pm_node *right;

    /**
     * FlipFlopNode#operator_loc
     */
    pm_location_t operator_loc;
} pm_flip_flop_node_t;

/**
 * FloatNode
 *
 * Represents a floating point number literal.
 *
 *     1.0
 *     ^^^
 *
 * Type: ::PM_FLOAT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_float_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * FloatNode#value
     *
     * The value of the floating point number as a Float.
     */
    double value;
} pm_float_node_t;

/**
 * ForNode
 *
 * Represents the use of the `for` keyword.
 *
 *     for i in a end
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_FOR_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_for_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ForNode#index
     *
     * The index expression for `for` loops.
     *
     *     for i in a end
     *         ^
     */
    PM_NODE_ALIGNAS struct pm_node *index;

    /**
     * ForNode#collection
     *
     * The collection to iterate over.
     *
     *     for i in a end
     *              ^
     */
    PM_NODE_ALIGNAS struct pm_node *collection;

    /**
     * ForNode#statements
     *
     * Represents the body of statements to execute for each iteration of the loop.
     *
     *     for i in a
     *       foo(i)
     *       ^^^^^^
     *     end
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * ForNode#for_keyword_loc
     *
     * The Location of the `for` keyword.
     *
     *     for i in a end
     *     ^^^
     */
    pm_location_t for_keyword_loc;

    /**
     * ForNode#in_keyword_loc
     *
     * The Location of the `in` keyword.
     *
     *     for i in a end
     *           ^^
     */
    pm_location_t in_keyword_loc;

    /**
     * ForNode#do_keyword_loc
     *
     * The Location of the `do` keyword, if present.
     *
     *     for i in a do end
     *                ^^
     */
    pm_location_t do_keyword_loc;

    /**
     * ForNode#end_keyword_loc
     *
     * The Location of the `end` keyword.
     *
     *     for i in a end
     *                ^^^
     */
    pm_location_t end_keyword_loc;
} pm_for_node_t;

/**
 * ForwardingArgumentsNode
 *
 * Represents forwarding all arguments to this method to another method.
 *
 *     def foo(...)
 *       bar(...)
 *           ^^^
 *     end
 *
 * Type: ::PM_FORWARDING_ARGUMENTS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_forwarding_arguments_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_forwarding_arguments_node_t;

/**
 * ForwardingParameterNode
 *
 * Represents the use of the forwarding parameter in a method, block, or lambda declaration.
 *
 *     def foo(...)
 *             ^^^
 *     end
 *
 * Type: ::PM_FORWARDING_PARAMETER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_forwarding_parameter_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_forwarding_parameter_node_t;

/**
 * ForwardingSuperNode
 *
 * Represents the use of the `super` keyword without parentheses or arguments, but which might have a block.
 *
 *     super
 *     ^^^^^
 *
 *     super { 123 }
 *     ^^^^^^^^^^^^^
 *
 * If it has any other arguments, it would be a `SuperNode` instead.
 *
 * Type: ::PM_FORWARDING_SUPER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_forwarding_super_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ForwardingSuperNode#keyword_loc
     *
     * super
     * ^^^^^
     *
     * super { 123 }
     * ^^^^^
     */
    pm_location_t keyword_loc;

    /**
     * ForwardingSuperNode#block
     *
     * All other arguments are forwarded as normal, except the original block is replaced with the new block.
     */
    PM_NODE_ALIGNAS struct pm_block_node *block;
} pm_forwarding_super_node_t;

/**
 * GlobalVariableAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to a global variable.
 *
 *     $target &&= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableAndWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * GlobalVariableAndWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * GlobalVariableAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * GlobalVariableAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_global_variable_and_write_node_t;

/**
 * GlobalVariableOperatorWriteNode
 *
 * Represents assigning to a global variable using an operator that isn't `=`.
 *
 *     $target += value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableOperatorWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * GlobalVariableOperatorWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * GlobalVariableOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * GlobalVariableOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * GlobalVariableOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;
} pm_global_variable_operator_write_node_t;

/**
 * GlobalVariableOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to a global variable.
 *
 *     $target ||= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableOrWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * GlobalVariableOrWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * GlobalVariableOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * GlobalVariableOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_global_variable_or_write_node_t;

/**
 * GlobalVariableReadNode
 *
 * Represents referencing a global variable.
 *
 *     $foo
 *     ^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableReadNode#name
     *
     * The name of the global variable, which is a `$` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifier). Alternatively, it can be one of the special global variables designated by a symbol.
     *
     *     $foo   # name `:$foo`
     *
     *     $_Test # name `:$_Test`
     */
    pm_constant_id_t name;
} pm_global_variable_read_node_t;

/**
 * GlobalVariableTargetNode
 *
 * Represents writing to a global variable in a context that doesn't have an explicit value.
 *
 *     $foo, $bar = baz
 *     ^^^^  ^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableTargetNode#name
     */
    pm_constant_id_t name;
} pm_global_variable_target_node_t;

/**
 * GlobalVariableWriteNode
 *
 * Represents writing to a global variable.
 *
 *     $foo = 1
 *     ^^^^^^^^
 *
 * Type: ::PM_GLOBAL_VARIABLE_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_global_variable_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * GlobalVariableWriteNode#name
     *
     * The name of the global variable, which is a `$` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifier). Alternatively, it can be one of the special global variables designated by a symbol.
     *
     *     $foo = :bar  # name `:$foo`
     *
     *     $_Test = 123 # name `:$_Test`
     */
    pm_constant_id_t name;

    /**
     * GlobalVariableWriteNode#name_loc
     *
     * The Location of the global variable's name.
     *
     *     $foo = :bar
     *     ^^^^
     */
    pm_location_t name_loc;

    /**
     * GlobalVariableWriteNode#value
     *
     * The value to write to the global variable. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     $foo = :bar
     *            ^^^^
     *
     *     $-xyz = 123
     *             ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * GlobalVariableWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     $foo = :bar
     *          ^
     */
    pm_location_t operator_loc;
} pm_global_variable_write_node_t;

/**
 * HashNode
 *
 * Represents a hash literal.
 *
 *     { a => b }
 *     ^^^^^^^^^^
 *
 * Type: ::PM_HASH_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_hash_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * HashNode#opening_loc
     *
     * The Location of the opening brace.
     *
     *     { a => b }
     *     ^
     */
    pm_location_t opening_loc;

    /**
     * HashNode#elements
     *
     * The elements of the hash. These can be either `AssocNode`s or `AssocSplatNode`s.
     *
     *     { a: b }
     *       ^^^^
     *
     *     { **foo }
     *       ^^^^^
     */
    struct pm_node_list elements;

    /**
     * HashNode#closing_loc
     *
     * The Location of the closing brace.
     *
     *     { a => b }
     *              ^
     */
    pm_location_t closing_loc;
} pm_hash_node_t;

/**
 * HashPatternNode
 *
 * Represents a hash pattern in pattern matching.
 *
 *     foo => { a: 1, b: 2 }
 *            ^^^^^^^^^^^^^^
 *
 *     foo => { a: 1, b: 2, **c }
 *            ^^^^^^^^^^^^^^^^^^^
 *
 *     foo => Bar[a: 1, b: 2]
 *            ^^^^^^^^^^^^^^^
 *
 *     foo in { a: 1, b: 2 }
 *            ^^^^^^^^^^^^^^
 *
 * Type: ::PM_HASH_PATTERN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_hash_pattern_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * HashPatternNode#constant
     *
     * Represents the optional constant preceding the Hash.
     *
     *     foo => Bar[a: 1, b: 2]
     *          ^^^
     *
     *     foo => Bar::Baz[a: 1, b: 2]
     *          ^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *constant;

    /**
     * HashPatternNode#elements
     *
     * Represents the explicit named hash keys and values.
     *
     *     foo => { a: 1, b:, ** }
     *              ^^^^^^^^
     */
    struct pm_node_list elements;

    /**
     * HashPatternNode#rest
     *
     * Represents the rest of the Hash keys and values. This can be named, unnamed, or explicitly forbidden via `**nil`, this last one results in a `NoKeywordsParameterNode`.
     *
     *     foo => { a: 1, b:, **c }
     *                        ^^^
     *
     *     foo => { a: 1, b:, ** }
     *                        ^^
     *
     *     foo => { a: 1, b:, **nil }
     *                        ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *rest;

    /**
     * HashPatternNode#opening_loc
     *
     * The Location of the opening brace.
     *
     *     foo => { a: 1 }
     *            ^
     *
     *     foo => Bar[a: 1]
     *               ^
     */
    pm_location_t opening_loc;

    /**
     * HashPatternNode#closing_loc
     *
     * The Location of the closing brace.
     *
     *     foo => { a: 1 }
     *                   ^
     *
     *     foo => Bar[a: 1]
     *                    ^
     */
    pm_location_t closing_loc;
} pm_hash_pattern_node_t;

/**
 * IfNode
 *
 * Represents the use of the `if` keyword, either in the block form or the modifier form, or a ternary expression.
 *
 *     bar if foo
 *     ^^^^^^^^^^
 *
 *     if foo then bar end
 *     ^^^^^^^^^^^^^^^^^^^
 *
 *     foo ? bar : baz
 *     ^^^^^^^^^^^^^^^
 *
 * Type: ::PM_IF_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_if_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IfNode#if_keyword_loc
     *
     * The Location of the `if` keyword if present.
     *
     *     bar if foo
     *         ^^
     *
     * The `if_keyword_loc` field will be `nil` when the `IfNode` represents a ternary expression.
     */
    pm_location_t if_keyword_loc;

    /**
     * IfNode#predicate
     *
     * The node for the condition the `IfNode` is testing.
     *
     *     if foo
     *        ^^^
     *       bar
     *     end
     *
     *     bar if foo
     *            ^^^
     *
     *     foo ? bar : baz
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * IfNode#then_keyword_loc
     *
     * The Location of the `then` keyword (if present) or the `?` in a ternary expression, `nil` otherwise.
     *
     *     if foo then bar end
     *            ^^^^
     *
     *     a ? b : c
     *       ^
     */
    pm_location_t then_keyword_loc;

    /**
     * IfNode#statements
     *
     * Represents the body of statements that will be executed when the predicate is evaluated as truthy. Will be `nil` when no body is provided.
     *
     *     if foo
     *       bar
     *       ^^^
     *       baz
     *       ^^^
     *     end
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * IfNode#subsequent
     *
     * Represents an `ElseNode` or an `IfNode` when there is an `else` or an `elsif` in the `if` statement.
     *
     *     if foo
     *       bar
     *     elsif baz
     *     ^^^^^^^^^
     *       qux
     *       ^^^
     *     end
     *     ^^^
     *
     *     if foo then bar else baz end
     *                     ^^^^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *subsequent;

    /**
     * IfNode#end_keyword_loc
     *
     * The Location of the `end` keyword if present, `nil` otherwise.
     *
     *     if foo
     *       bar
     *     end
     *     ^^^
     */
    pm_location_t end_keyword_loc;
} pm_if_node_t;

/**
 * ImaginaryNode
 *
 * Represents an imaginary number literal.
 *
 *     1.0i
 *     ^^^^
 *
 * Type: ::PM_IMAGINARY_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_imaginary_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ImaginaryNode#numeric
     */
    PM_NODE_ALIGNAS struct pm_node *numeric;
} pm_imaginary_node_t;

/**
 * ImplicitNode
 *
 * Represents a node that is implicitly being added to the tree but doesn't correspond directly to a node in the source.
 *
 *     { foo: }
 *       ^^^^
 *
 *     { Foo: }
 *       ^^^^
 *
 *     foo in { bar: }
 *              ^^^^
 *
 * Type: ::PM_IMPLICIT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_implicit_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ImplicitNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_implicit_node_t;

/**
 * ImplicitRestNode
 *
 * Represents using a trailing comma to indicate an implicit rest parameter.
 *
 *     foo { |bar,| }
 *               ^
 *
 *     foo in [bar,]
 *                ^
 *
 *     for foo, in bar do end
 *            ^
 *
 *     foo, = bar
 *        ^
 *
 * Type: ::PM_IMPLICIT_REST_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_implicit_rest_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_implicit_rest_node_t;

/**
 * InNode
 *
 * Represents the use of the `in` keyword in a case statement.
 *
 *     case a; in b then c end
 *             ^^^^^^^^^^^
 *
 * Type: ::PM_IN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_in_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InNode#pattern
     */
    PM_NODE_ALIGNAS struct pm_node *pattern;

    /**
     * InNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * InNode#in_keyword_loc
     */
    pm_location_t in_keyword_loc;

    /**
     * InNode#then_keyword_loc
     */
    pm_location_t then_keyword_loc;
} pm_in_node_t;

/**
 * IndexAndWriteNode
 *
 * Represents the use of the `&&=` operator on a call to the `[]` method.
 *
 *     foo.bar[baz] &&= value
 *     ^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INDEX_AND_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_index_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IndexAndWriteNode#receiver
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * IndexAndWriteNode#call_operator_loc
     */
    pm_location_t call_operator_loc;

    /**
     * IndexAndWriteNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * IndexAndWriteNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * IndexAndWriteNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * IndexAndWriteNode#block
     */
    PM_NODE_ALIGNAS struct pm_block_argument_node *block;

    /**
     * IndexAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * IndexAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_index_and_write_node_t;

/**
 * IndexOperatorWriteNode
 *
 * Represents the use of an assignment operator on a call to `[]`.
 *
 *     foo.bar[baz] += value
 *     ^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INDEX_OPERATOR_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_index_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IndexOperatorWriteNode#receiver
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * IndexOperatorWriteNode#call_operator_loc
     */
    pm_location_t call_operator_loc;

    /**
     * IndexOperatorWriteNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * IndexOperatorWriteNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * IndexOperatorWriteNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * IndexOperatorWriteNode#block
     */
    PM_NODE_ALIGNAS struct pm_block_argument_node *block;

    /**
     * IndexOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;

    /**
     * IndexOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * IndexOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_index_operator_write_node_t;

/**
 * IndexOrWriteNode
 *
 * Represents the use of the `||=` operator on a call to `[]`.
 *
 *     foo.bar[baz] ||= value
 *     ^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INDEX_OR_WRITE_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_index_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IndexOrWriteNode#receiver
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * IndexOrWriteNode#call_operator_loc
     */
    pm_location_t call_operator_loc;

    /**
     * IndexOrWriteNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * IndexOrWriteNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * IndexOrWriteNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * IndexOrWriteNode#block
     */
    PM_NODE_ALIGNAS struct pm_block_argument_node *block;

    /**
     * IndexOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * IndexOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_index_or_write_node_t;

/**
 * IndexTargetNode
 *
 * Represents assigning to an index.
 *
 *     foo[bar], = 1
 *     ^^^^^^^^
 *
 *     begin
 *     rescue => foo[bar]
 *               ^^^^^^^^
 *     end
 *
 *     for foo[bar] in baz do end
 *         ^^^^^^^^
 *
 * Type: ::PM_INDEX_TARGET_NODE

 * Flags (#pm_call_node_flags):
 * * ::PM_CALL_NODE_FLAGS_SAFE_NAVIGATION
 * * ::PM_CALL_NODE_FLAGS_VARIABLE_CALL
 * * ::PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE
 * * ::PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY
 *
 * @extends pm_node_t
 */
typedef struct pm_index_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IndexTargetNode#receiver
     */
    PM_NODE_ALIGNAS struct pm_node *receiver;

    /**
     * IndexTargetNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * IndexTargetNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * IndexTargetNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * IndexTargetNode#block
     */
    PM_NODE_ALIGNAS struct pm_block_argument_node *block;
} pm_index_target_node_t;

/**
 * InstanceVariableAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to an instance variable.
 *
 *     @target &&= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableAndWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * InstanceVariableAndWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * InstanceVariableAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * InstanceVariableAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_instance_variable_and_write_node_t;

/**
 * InstanceVariableOperatorWriteNode
 *
 * Represents assigning to an instance variable using an operator that isn't `=`.
 *
 *     @target += value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableOperatorWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * InstanceVariableOperatorWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * InstanceVariableOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * InstanceVariableOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * InstanceVariableOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;
} pm_instance_variable_operator_write_node_t;

/**
 * InstanceVariableOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to an instance variable.
 *
 *     @target ||= value
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableOrWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * InstanceVariableOrWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * InstanceVariableOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * InstanceVariableOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_instance_variable_or_write_node_t;

/**
 * InstanceVariableReadNode
 *
 * Represents referencing an instance variable.
 *
 *     @foo
 *     ^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableReadNode#name
     *
     * The name of the instance variable, which is a `@` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     @x     # name `:@x`
     *
     *     @_test # name `:@_test`
     */
    pm_constant_id_t name;
} pm_instance_variable_read_node_t;

/**
 * InstanceVariableTargetNode
 *
 * Represents writing to an instance variable in a context that doesn't have an explicit value.
 *
 *     @foo, @bar = baz
 *     ^^^^  ^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableTargetNode#name
     */
    pm_constant_id_t name;
} pm_instance_variable_target_node_t;

/**
 * InstanceVariableWriteNode
 *
 * Represents writing to an instance variable.
 *
 *     @foo = 1
 *     ^^^^^^^^
 *
 * Type: ::PM_INSTANCE_VARIABLE_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_instance_variable_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InstanceVariableWriteNode#name
     *
     * The name of the instance variable, which is a `@` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     @x = :y       # name `:@x`
     *
     *     @_foo = "bar" # name `@_foo`
     */
    pm_constant_id_t name;

    /**
     * InstanceVariableWriteNode#name_loc
     *
     * The Location of the variable name.
     *
     *     @_x = 1
     *     ^^^
     */
    pm_location_t name_loc;

    /**
     * InstanceVariableWriteNode#value
     *
     * The value to write to the instance variable. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     @foo = :bar
     *            ^^^^
     *
     *     @_x = 1234
     *           ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * InstanceVariableWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     @x = y
     *        ^
     */
    pm_location_t operator_loc;
} pm_instance_variable_write_node_t;

/**
 * IntegerNode
 *
 * Represents an integer number literal.
 *
 *     1
 *     ^
 *
 * Type: ::PM_INTEGER_NODE

 * Flags (#pm_integer_base_flags):
 * * ::PM_INTEGER_BASE_FLAGS_BINARY
 * * ::PM_INTEGER_BASE_FLAGS_DECIMAL
 * * ::PM_INTEGER_BASE_FLAGS_OCTAL
 * * ::PM_INTEGER_BASE_FLAGS_HEXADECIMAL
 *
 * @extends pm_node_t
 */
typedef struct pm_integer_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * IntegerNode#value
     *
     * The value of the integer literal as a number.
     */
    pm_integer_t value;
} pm_integer_node_t;

/**
 * InterpolatedMatchLastLineNode
 *
 * Represents a regular expression literal that contains interpolation that is being used in the predicate of a conditional to implicitly match against the last line read by an IO object.
 *
 *     if /foo #{bar} baz/ then end
 *        ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INTERPOLATED_MATCH_LAST_LINE_NODE

 * Flags (#pm_regular_expression_flags):
 * * ::PM_REGULAR_EXPRESSION_FLAGS_IGNORE_CASE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EXTENDED
 * * ::PM_REGULAR_EXPRESSION_FLAGS_MULTI_LINE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ONCE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EUC_JP
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ASCII_8BIT
 * * ::PM_REGULAR_EXPRESSION_FLAGS_WINDOWS_31J
 * * ::PM_REGULAR_EXPRESSION_FLAGS_UTF_8
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_US_ASCII_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_interpolated_match_last_line_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InterpolatedMatchLastLineNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * InterpolatedMatchLastLineNode#parts
     */
    struct pm_node_list parts;

    /**
     * InterpolatedMatchLastLineNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_interpolated_match_last_line_node_t;

/**
 * InterpolatedRegularExpressionNode
 *
 * Represents a regular expression literal that contains interpolation.
 *
 *     /foo #{bar} baz/
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INTERPOLATED_REGULAR_EXPRESSION_NODE

 * Flags (#pm_regular_expression_flags):
 * * ::PM_REGULAR_EXPRESSION_FLAGS_IGNORE_CASE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EXTENDED
 * * ::PM_REGULAR_EXPRESSION_FLAGS_MULTI_LINE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ONCE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EUC_JP
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ASCII_8BIT
 * * ::PM_REGULAR_EXPRESSION_FLAGS_WINDOWS_31J
 * * ::PM_REGULAR_EXPRESSION_FLAGS_UTF_8
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_US_ASCII_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_interpolated_regular_expression_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InterpolatedRegularExpressionNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * InterpolatedRegularExpressionNode#parts
     */
    struct pm_node_list parts;

    /**
     * InterpolatedRegularExpressionNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_interpolated_regular_expression_node_t;

/**
 * InterpolatedStringNode
 *
 * Represents a string literal that contains interpolation.
 *
 *     "foo #{bar} baz"
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INTERPOLATED_STRING_NODE

 * Flags (#pm_interpolated_string_node_flags):
 * * ::PM_INTERPOLATED_STRING_NODE_FLAGS_FROZEN
 * * ::PM_INTERPOLATED_STRING_NODE_FLAGS_MUTABLE
 *
 * @extends pm_node_t
 */
typedef struct pm_interpolated_string_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InterpolatedStringNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * InterpolatedStringNode#parts
     */
    struct pm_node_list parts;

    /**
     * InterpolatedStringNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_interpolated_string_node_t;

/**
 * InterpolatedSymbolNode
 *
 * Represents a symbol literal that contains interpolation.
 *
 *     :"foo #{bar} baz"
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INTERPOLATED_SYMBOL_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_interpolated_symbol_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InterpolatedSymbolNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * InterpolatedSymbolNode#parts
     */
    struct pm_node_list parts;

    /**
     * InterpolatedSymbolNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_interpolated_symbol_node_t;

/**
 * InterpolatedXStringNode
 *
 * Represents an xstring literal that contains interpolation.
 *
 *     `foo #{bar} baz`
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_INTERPOLATED_X_STRING_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_interpolated_x_string_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * InterpolatedXStringNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * InterpolatedXStringNode#parts
     */
    struct pm_node_list parts;

    /**
     * InterpolatedXStringNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_interpolated_x_string_node_t;

/**
 * ItLocalVariableReadNode
 *
 * Represents reading from the implicit `it` local variable.
 *
 *     -> { it }
 *          ^^
 *
 * Type: ::PM_IT_LOCAL_VARIABLE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_it_local_variable_read_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_it_local_variable_read_node_t;

/**
 * ItParametersNode
 *
 * Represents an implicit set of parameters through the use of the `it` keyword within a block or lambda.
 *
 *     -> { it + it }
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_IT_PARAMETERS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_it_parameters_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_it_parameters_node_t;

/**
 * KeywordHashNode
 *
 * Represents a hash literal without opening and closing braces.
 *
 *     foo(a: b)
 *         ^^^^
 *
 * Type: ::PM_KEYWORD_HASH_NODE

 * Flags (#pm_keyword_hash_node_flags):
 * * ::PM_KEYWORD_HASH_NODE_FLAGS_SYMBOL_KEYS
 *
 * @extends pm_node_t
 */
typedef struct pm_keyword_hash_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * KeywordHashNode#elements
     */
    struct pm_node_list elements;
} pm_keyword_hash_node_t;

/**
 * KeywordRestParameterNode
 *
 * Represents a keyword rest parameter to a method, block, or lambda definition.
 *
 *     def a(**b)
 *           ^^^
 *     end
 *
 * Type: ::PM_KEYWORD_REST_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_keyword_rest_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * KeywordRestParameterNode#name
     */
    pm_constant_id_t name;

    /**
     * KeywordRestParameterNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * KeywordRestParameterNode#operator_loc
     */
    pm_location_t operator_loc;
} pm_keyword_rest_parameter_node_t;

/**
 * LambdaNode
 *
 * Represents using a lambda literal (not the lambda method call).
 *
 *     ->(value) { value * 2 }
 *     ^^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_LAMBDA_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_lambda_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LambdaNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * LambdaNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * LambdaNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * LambdaNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * LambdaNode#parameters
     */
    PM_NODE_ALIGNAS struct pm_node *parameters;

    /**
     * LambdaNode#body
     */
    PM_NODE_ALIGNAS struct pm_node *body;
} pm_lambda_node_t;

/**
 * LocalVariableAndWriteNode
 *
 * Represents the use of the `&&=` operator for assignment to a local variable.
 *
 *     target &&= value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_AND_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_and_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableAndWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * LocalVariableAndWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * LocalVariableAndWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * LocalVariableAndWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * LocalVariableAndWriteNode#depth
     */
    uint32_t depth;
} pm_local_variable_and_write_node_t;

/**
 * LocalVariableOperatorWriteNode
 *
 * Represents assigning to a local variable using an operator that isn't `=`.
 *
 *     target += value
 *     ^^^^^^^^^^^^^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_OPERATOR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_operator_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableOperatorWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * LocalVariableOperatorWriteNode#binary_operator_loc
     */
    pm_location_t binary_operator_loc;

    /**
     * LocalVariableOperatorWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * LocalVariableOperatorWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * LocalVariableOperatorWriteNode#binary_operator
     */
    pm_constant_id_t binary_operator;

    /**
     * LocalVariableOperatorWriteNode#depth
     */
    uint32_t depth;
} pm_local_variable_operator_write_node_t;

/**
 * LocalVariableOrWriteNode
 *
 * Represents the use of the `||=` operator for assignment to a local variable.
 *
 *     target ||= value
 *     ^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_OR_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_or_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableOrWriteNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * LocalVariableOrWriteNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * LocalVariableOrWriteNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * LocalVariableOrWriteNode#name
     */
    pm_constant_id_t name;

    /**
     * LocalVariableOrWriteNode#depth
     */
    uint32_t depth;
} pm_local_variable_or_write_node_t;

/**
 * LocalVariableReadNode
 *
 * Represents reading a local variable. Note that this requires that a local variable of the same name has already been written to in the same scope, otherwise it is parsed as a method call.
 *
 *     foo
 *     ^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableReadNode#name
     *
     * The name of the local variable, which is an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     x      # name `:x`
     *
     *     _Test  # name `:_Test`
     *
     * Note that this can also be an underscore followed by a number for the default block parameters.
     *
     *     _1     # name `:_1`
     */
    pm_constant_id_t name;

    /**
     * LocalVariableReadNode#depth
     *
     * The number of visible scopes that should be searched to find the origin of this local variable.
     *
     *     foo = 1; foo # depth 0
     *
     *     bar = 2; tap { bar } # depth 1
     *
     * The specific rules for calculating the depth may differ from individual Ruby implementations, as they are not specified by the language. For more information, see [the Prism documentation](https://github.com/ruby/prism/blob/main/docs/local_variable_depth.md).
     */
    uint32_t depth;
} pm_local_variable_read_node_t;

/**
 * LocalVariableTargetNode
 *
 * Represents writing to a local variable in a context that doesn't have an explicit value.
 *
 *     foo, bar = baz
 *     ^^^  ^^^
 *
 *     foo => baz
 *            ^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableTargetNode#name
     */
    pm_constant_id_t name;

    /**
     * LocalVariableTargetNode#depth
     */
    uint32_t depth;
} pm_local_variable_target_node_t;

/**
 * LocalVariableWriteNode
 *
 * Represents writing to a local variable.
 *
 *     foo = 1
 *     ^^^^^^^
 *
 * Type: ::PM_LOCAL_VARIABLE_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_local_variable_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * LocalVariableWriteNode#name
     *
     * The name of the local variable, which is an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#identifiers).
     *
     *     foo = :bar # name `:foo`
     *
     *     abc = 123  # name `:abc`
     */
    pm_constant_id_t name;

    /**
     * LocalVariableWriteNode#depth
     *
     * The number of semantic scopes we have to traverse to find the declaration of this variable.
     *
     *     foo = 1         # depth 0
     *
     *     tap { foo = 1 } # depth 1
     *
     * The specific rules for calculating the depth may differ from individual Ruby implementations, as they are not specified by the language. For more information, see [the Prism documentation](https://github.com/ruby/prism/blob/main/docs/local_variable_depth.md).
     */
    uint32_t depth;

    /**
     * LocalVariableWriteNode#name_loc
     *
     * The Location of the variable name.
     *
     *     foo = :bar
     *     ^^^
     */
    pm_location_t name_loc;

    /**
     * LocalVariableWriteNode#value
     *
     * The value to write to the local variable. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     foo = :bar
     *           ^^^^
     *
     *     abc = 1234
     *           ^^^^
     *
     * Note that since the name of a local variable is known before the value is parsed, it is valid for a local variable to appear within the value of its own write.
     *
     *     foo = foo
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * LocalVariableWriteNode#operator_loc
     *
     * The Location of the `=` operator.
     *
     *     x = :y
     *       ^
     */
    pm_location_t operator_loc;
} pm_local_variable_write_node_t;

/**
 * MatchLastLineNode
 *
 * Represents a regular expression literal used in the predicate of a conditional to implicitly match against the last line read by an IO object.
 *
 *     if /foo/i then end
 *        ^^^^^^
 *
 * Type: ::PM_MATCH_LAST_LINE_NODE

 * Flags (#pm_regular_expression_flags):
 * * ::PM_REGULAR_EXPRESSION_FLAGS_IGNORE_CASE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EXTENDED
 * * ::PM_REGULAR_EXPRESSION_FLAGS_MULTI_LINE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ONCE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EUC_JP
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ASCII_8BIT
 * * ::PM_REGULAR_EXPRESSION_FLAGS_WINDOWS_31J
 * * ::PM_REGULAR_EXPRESSION_FLAGS_UTF_8
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_US_ASCII_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_match_last_line_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MatchLastLineNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * MatchLastLineNode#content_loc
     */
    pm_location_t content_loc;

    /**
     * MatchLastLineNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * MatchLastLineNode#unescaped
     */
    pm_string_t unescaped;
} pm_match_last_line_node_t;

/**
 * MatchPredicateNode
 *
 * Represents the use of the modifier `in` operator.
 *
 *     foo in bar
 *     ^^^^^^^^^^
 *
 * Type: ::PM_MATCH_PREDICATE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_match_predicate_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MatchPredicateNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * MatchPredicateNode#pattern
     */
    PM_NODE_ALIGNAS struct pm_node *pattern;

    /**
     * MatchPredicateNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_match_predicate_node_t;

/**
 * MatchRequiredNode
 *
 * Represents the use of the `=>` operator.
 *
 *     foo => bar
 *     ^^^^^^^^^^
 *
 * Type: ::PM_MATCH_REQUIRED_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_match_required_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MatchRequiredNode#value
     *
     * Represents the left-hand side of the operator.
     *
     *     foo => bar
     *     ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;

    /**
     * MatchRequiredNode#pattern
     *
     * Represents the right-hand side of the operator. The type of the node depends on the expression.
     *
     * Anything that looks like a local variable name (including `_`) will result in a `LocalVariableTargetNode`.
     *
     *     foo => a # This is equivalent to writing `a = foo`
     *            ^
     *
     * Using an explicit `Array` or combining expressions with `,` will result in a `ArrayPatternNode`. This can be preceded by a constant.
     *
     *     foo => [a]
     *            ^^^
     *
     *     foo => a, b
     *            ^^^^
     *
     *     foo => Bar[a, b]
     *            ^^^^^^^^^
     *
     * If the array pattern contains at least two wildcard matches, a `FindPatternNode` is created instead.
     *
     *     foo => *, 1, *a
     *            ^^^^^
     *
     * Using an explicit `Hash` or a constant with square brackets and hash keys in the square brackets will result in a `HashPatternNode`.
     *
     *     foo => { a: 1, b: }
     *
     *     foo => Bar[a: 1, b:]
     *
     *     foo => Bar[**]
     *
     * To use any variable that needs run time evaluation, pinning is required. This results in a `PinnedVariableNode`
     *
     *     foo => ^a
     *            ^^
     *
     * Similar, any expression can be used with pinning. This results in a `PinnedExpressionNode`.
     *
     *     foo => ^(a + 1)
     *
     * Anything else will result in the regular node for that expression, for example a `ConstantReadNode`.
     *
     *     foo => CONST
     */
    PM_NODE_ALIGNAS struct pm_node *pattern;

    /**
     * MatchRequiredNode#operator_loc
     *
     * The Location of the operator.
     *
     *     foo => bar
     *         ^^
     */
    pm_location_t operator_loc;
} pm_match_required_node_t;

/**
 * MatchWriteNode
 *
 * Represents writing local variables using a regular expression match with named capture groups.
 *
 *     /(?<foo>bar)/ =~ baz
 *     ^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_MATCH_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_match_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MatchWriteNode#call
     */
    PM_NODE_ALIGNAS struct pm_call_node *call;

    /**
     * MatchWriteNode#targets
     */
    struct pm_node_list targets;
} pm_match_write_node_t;

/**
 * ModuleNode
 *
 * Represents a module declaration involving the `module` keyword.
 *
 *     module Foo end
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_MODULE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_module_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ModuleNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * ModuleNode#module_keyword_loc
     */
    pm_location_t module_keyword_loc;

    /**
     * ModuleNode#constant_path
     */
    PM_NODE_ALIGNAS struct pm_node *constant_path;

    /**
     * ModuleNode#body
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * ModuleNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;

    /**
     * ModuleNode#name
     */
    pm_constant_id_t name;
} pm_module_node_t;

/**
 * MultiTargetNode
 *
 * Represents a multi-target expression.
 *
 *     a, (b, c) = 1, 2, 3
 *        ^^^^^^
 *
 * This can be a part of `MultiWriteNode` as above, or the target of a `for` loop
 *
 *     for a, b in [[1, 2], [3, 4]]
 *         ^^^^
 *
 * Type: ::PM_MULTI_TARGET_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_multi_target_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MultiTargetNode#lefts
     *
     * Represents the targets expressions before a splat node.
     *
     *     a, (b, c, *) = 1, 2, 3, 4, 5
     *         ^^^^
     *
     * The splat node can be absent, in that case all target expressions are in the left field.
     *
     *     a, (b, c) = 1, 2, 3, 4, 5
     *         ^^^^
     */
    struct pm_node_list lefts;

    /**
     * MultiTargetNode#rest
     *
     * Represents a splat node in the target expression.
     *
     *     a, (b, *c) = 1, 2, 3, 4
     *            ^^
     *
     * The variable can be empty, this results in a `SplatNode` with a `nil` expression field.
     *
     *     a, (b, *) = 1, 2, 3, 4
     *            ^
     *
     * If the `*` is omitted, this field will contain an `ImplicitRestNode`
     *
     *     a, (b,) = 1, 2, 3, 4
     *          ^
     */
    PM_NODE_ALIGNAS struct pm_node *rest;

    /**
     * MultiTargetNode#rights
     *
     * Represents the targets expressions after a splat node.
     *
     *     a, (*, b, c) = 1, 2, 3, 4, 5
     *            ^^^^
     */
    struct pm_node_list rights;

    /**
     * MultiTargetNode#lparen_loc
     *
     * The Location of the opening parenthesis.
     *
     *     a, (b, c) = 1, 2, 3
     *        ^
     */
    pm_location_t lparen_loc;

    /**
     * MultiTargetNode#rparen_loc
     *
     * The Location of the closing parenthesis.
     *
     *     a, (b, c) = 1, 2, 3
     *             ^
     */
    pm_location_t rparen_loc;
} pm_multi_target_node_t;

/**
 * MultiWriteNode
 *
 * Represents a write to a multi-target expression.
 *
 *     a, b, c = 1, 2, 3
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_MULTI_WRITE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_multi_write_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * MultiWriteNode#lefts
     *
     * Represents the targets expressions before a splat node.
     *
     *     a, b, * = 1, 2, 3, 4, 5
     *     ^^^^
     *
     * The splat node can be absent, in that case all target expressions are in the left field.
     *
     *     a, b, c = 1, 2, 3, 4, 5
     *     ^^^^^^^
     */
    struct pm_node_list lefts;

    /**
     * MultiWriteNode#rest
     *
     * Represents a splat node in the target expression.
     *
     *     a, b, *c = 1, 2, 3, 4
     *           ^^
     *
     * The variable can be empty, this results in a `SplatNode` with a `nil` expression field.
     *
     *     a, b, * = 1, 2, 3, 4
     *           ^
     *
     * If the `*` is omitted, this field will contain an `ImplicitRestNode`
     *
     *     a, b, = 1, 2, 3, 4
     *         ^
     */
    PM_NODE_ALIGNAS struct pm_node *rest;

    /**
     * MultiWriteNode#rights
     *
     * Represents the targets expressions after a splat node.
     *
     *     a, *, b, c = 1, 2, 3, 4, 5
     *           ^^^^
     */
    struct pm_node_list rights;

    /**
     * MultiWriteNode#lparen_loc
     *
     * The Location of the opening parenthesis.
     *
     *     (a, b, c) = 1, 2, 3
     *     ^
     */
    pm_location_t lparen_loc;

    /**
     * MultiWriteNode#rparen_loc
     *
     * The Location of the closing parenthesis.
     *
     *     (a, b, c) = 1, 2, 3
     *             ^
     */
    pm_location_t rparen_loc;

    /**
     * MultiWriteNode#operator_loc
     *
     * The Location of the operator.
     *
     *     a, b, c = 1, 2, 3
     *             ^
     */
    pm_location_t operator_loc;

    /**
     * MultiWriteNode#value
     *
     * The value to write to the targets. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     a, b, c = 1, 2, 3
     *               ^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_multi_write_node_t;

/**
 * NextNode
 *
 * Represents the use of the `next` keyword.
 *
 *     next 1
 *     ^^^^^^
 *
 * Type: ::PM_NEXT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_next_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * NextNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * NextNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_next_node_t;

/**
 * NilNode
 *
 * Represents the use of the `nil` keyword.
 *
 *     nil
 *     ^^^
 *
 * Type: ::PM_NIL_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_nil_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_nil_node_t;

/**
 * NoBlockParameterNode
 *
 * Represents the use of `&nil` inside method arguments.
 *
 *     def a(&nil)
 *           ^^^^
 *     end
 *
 * Type: ::PM_NO_BLOCK_PARAMETER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_no_block_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * NoBlockParameterNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * NoBlockParameterNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_no_block_parameter_node_t;

/**
 * NoKeywordsParameterNode
 *
 * Represents the use of `**nil` inside method arguments.
 *
 *     def a(**nil)
 *           ^^^^^
 *     end
 *
 * Type: ::PM_NO_KEYWORDS_PARAMETER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_no_keywords_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * NoKeywordsParameterNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * NoKeywordsParameterNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_no_keywords_parameter_node_t;

/**
 * NumberedParametersNode
 *
 * Represents an implicit set of parameters through the use of numbered parameters within a block or lambda.
 *
 *     -> { _1 + _2 }
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_NUMBERED_PARAMETERS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_numbered_parameters_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * NumberedParametersNode#maximum
     */
    uint8_t maximum;
} pm_numbered_parameters_node_t;

/**
 * NumberedReferenceReadNode
 *
 * Represents reading a numbered reference to a capture in the previous match.
 *
 *     $1
 *     ^^
 *
 * Type: ::PM_NUMBERED_REFERENCE_READ_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_numbered_reference_read_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * NumberedReferenceReadNode#number
     *
     * The (1-indexed, from the left) number of the capture group. Numbered references that are too large result in this value being `0`.
     *
     *     $1          # number `1`
     *
     *     $5432       # number `5432`
     *
     *     $4294967296 # number `0`
     */
    uint32_t number;
} pm_numbered_reference_read_node_t;

/**
 * OptionalKeywordParameterNode
 *
 * Represents an optional keyword parameter to a method, block, or lambda definition.
 *
 *     def a(b: 1)
 *           ^^^^
 *     end
 *
 * Type: ::PM_OPTIONAL_KEYWORD_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_optional_keyword_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * OptionalKeywordParameterNode#name
     */
    pm_constant_id_t name;

    /**
     * OptionalKeywordParameterNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * OptionalKeywordParameterNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_optional_keyword_parameter_node_t;

/**
 * OptionalParameterNode
 *
 * Represents an optional parameter to a method, block, or lambda definition.
 *
 *     def a(b = 1)
 *           ^^^^^
 *     end
 *
 * Type: ::PM_OPTIONAL_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_optional_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * OptionalParameterNode#name
     */
    pm_constant_id_t name;

    /**
     * OptionalParameterNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * OptionalParameterNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * OptionalParameterNode#value
     */
    PM_NODE_ALIGNAS struct pm_node *value;
} pm_optional_parameter_node_t;

/**
 * OrNode
 *
 * Represents the use of the `||` operator or the `or` keyword.
 *
 *     left or right
 *     ^^^^^^^^^^^^^
 *
 * Type: ::PM_OR_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_or_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * OrNode#left
     *
     * Represents the left side of the expression. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     left or right
     *     ^^^^
     *
     *     1 || 2
     *     ^
     */
    PM_NODE_ALIGNAS struct pm_node *left;

    /**
     * OrNode#right
     *
     * Represents the right side of the expression.
     *
     *     left || right
     *             ^^^^^
     *
     *     1 or 2
     *          ^
     */
    PM_NODE_ALIGNAS struct pm_node *right;

    /**
     * OrNode#operator_loc
     *
     * The Location of the `or` keyword or the `||` operator.
     *
     *     left or right
     *          ^^
     */
    pm_location_t operator_loc;
} pm_or_node_t;

/**
 * ParametersNode
 *
 * Represents the list of parameters on a method, block, or lambda definition.
 *
 *     def a(b, c, d)
 *           ^^^^^^^
 *     end
 *
 * Type: ::PM_PARAMETERS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_parameters_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ParametersNode#requireds
     */
    struct pm_node_list requireds;

    /**
     * ParametersNode#optionals
     */
    struct pm_node_list optionals;

    /**
     * ParametersNode#rest
     */
    PM_NODE_ALIGNAS struct pm_node *rest;

    /**
     * ParametersNode#posts
     */
    struct pm_node_list posts;

    /**
     * ParametersNode#keywords
     */
    struct pm_node_list keywords;

    /**
     * ParametersNode#keyword_rest
     */
    PM_NODE_ALIGNAS struct pm_node *keyword_rest;

    /**
     * ParametersNode#block
     */
    PM_NODE_ALIGNAS struct pm_node *block;
} pm_parameters_node_t;

/**
 * ParenthesesNode
 *
 * Represents a parenthesized expression
 *
 *     (10 + 34)
 *     ^^^^^^^^^
 *
 * Type: ::PM_PARENTHESES_NODE

 * Flags (#pm_parentheses_node_flags):
 * * ::PM_PARENTHESES_NODE_FLAGS_MULTIPLE_STATEMENTS
 *
 * @extends pm_node_t
 */
typedef struct pm_parentheses_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ParenthesesNode#body
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * ParenthesesNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * ParenthesesNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_parentheses_node_t;

/**
 * PinnedExpressionNode
 *
 * Represents the use of the `^` operator for pinning an expression in a pattern matching expression.
 *
 *     foo in ^(bar)
 *            ^^^^^^
 *
 * Type: ::PM_PINNED_EXPRESSION_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_pinned_expression_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * PinnedExpressionNode#expression
     *
     * The expression used in the pinned expression
     *
     *     foo in ^(bar)
     *              ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *expression;

    /**
     * PinnedExpressionNode#operator_loc
     *
     * The Location of the `^` operator
     *
     *     foo in ^(bar)
     *            ^
     */
    pm_location_t operator_loc;

    /**
     * PinnedExpressionNode#lparen_loc
     *
     * The Location of the opening parenthesis.
     *
     *     foo in ^(bar)
     *             ^
     */
    pm_location_t lparen_loc;

    /**
     * PinnedExpressionNode#rparen_loc
     *
     * The Location of the closing parenthesis.
     *
     *     foo in ^(bar)
     *                 ^
     */
    pm_location_t rparen_loc;
} pm_pinned_expression_node_t;

/**
 * PinnedVariableNode
 *
 * Represents the use of the `^` operator for pinning a variable in a pattern matching expression.
 *
 *     foo in ^bar
 *            ^^^^
 *
 * Type: ::PM_PINNED_VARIABLE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_pinned_variable_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * PinnedVariableNode#variable
     *
     * The variable used in the pinned expression
     *
     *     foo in ^bar
     *             ^^^
     */
    PM_NODE_ALIGNAS struct pm_node *variable;

    /**
     * PinnedVariableNode#operator_loc
     *
     * The Location of the `^` operator
     *
     *     foo in ^bar
     *            ^
     */
    pm_location_t operator_loc;
} pm_pinned_variable_node_t;

/**
 * PostExecutionNode
 *
 * Represents the use of the `END` keyword.
 *
 *     END { foo }
 *     ^^^^^^^^^^^
 *
 * Type: ::PM_POST_EXECUTION_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_post_execution_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * PostExecutionNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * PostExecutionNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * PostExecutionNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * PostExecutionNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_post_execution_node_t;

/**
 * PreExecutionNode
 *
 * Represents the use of the `BEGIN` keyword.
 *
 *     BEGIN { foo }
 *     ^^^^^^^^^^^^^
 *
 * Type: ::PM_PRE_EXECUTION_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_pre_execution_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * PreExecutionNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * PreExecutionNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * PreExecutionNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * PreExecutionNode#closing_loc
     */
    pm_location_t closing_loc;
} pm_pre_execution_node_t;

/**
 * ProgramNode
 *
 * The top level node of any parse tree.
 *
 * Type: ::PM_PROGRAM_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_program_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ProgramNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * ProgramNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;
} pm_program_node_t;

/**
 * RangeNode
 *
 * Represents the use of the `..` or `...` operators.
 *
 *     1..2
 *     ^^^^
 *
 *     c if a =~ /left/ ... b =~ /right/
 *          ^^^^^^^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_RANGE_NODE

 * Flags (#pm_range_flags):
 * * ::PM_RANGE_FLAGS_EXCLUDE_END
 *
 * @extends pm_node_t
 */
typedef struct pm_range_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RangeNode#left
     *
     * The left-hand side of the range, if present. It can be either `nil` or any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     1...
     *     ^
     *
     *     hello...goodbye
     *     ^^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *left;

    /**
     * RangeNode#right
     *
     * The right-hand side of the range, if present. It can be either `nil` or any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     ..5
     *       ^
     *
     *     1...foo
     *         ^^^
     * If neither right-hand or left-hand side was included, this will be an ErrorRecoveryNode.
     */
    PM_NODE_ALIGNAS struct pm_node *right;

    /**
     * RangeNode#operator_loc
     *
     * The Location of the `..` or `...` operator.
     */
    pm_location_t operator_loc;
} pm_range_node_t;

/**
 * RationalNode
 *
 * Represents a rational number literal.
 *
 *     1.0r
 *     ^^^^
 *
 * Type: ::PM_RATIONAL_NODE

 * Flags (#pm_integer_base_flags):
 * * ::PM_INTEGER_BASE_FLAGS_BINARY
 * * ::PM_INTEGER_BASE_FLAGS_DECIMAL
 * * ::PM_INTEGER_BASE_FLAGS_OCTAL
 * * ::PM_INTEGER_BASE_FLAGS_HEXADECIMAL
 *
 * @extends pm_node_t
 */
typedef struct pm_rational_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RationalNode#numerator
     *
     * The numerator of the rational number.
     *
     *     1.5r # numerator 3
     */
    pm_integer_t numerator;

    /**
     * RationalNode#denominator
     *
     * The denominator of the rational number.
     *
     *     1.5r # denominator 2
     */
    pm_integer_t denominator;
} pm_rational_node_t;

/**
 * RedoNode
 *
 * Represents the use of the `redo` keyword.
 *
 *     redo
 *     ^^^^
 *
 * Type: ::PM_REDO_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_redo_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_redo_node_t;

/**
 * RegularExpressionNode
 *
 * Represents a regular expression literal with no interpolation.
 *
 *     /foo/i
 *     ^^^^^^
 *
 * Type: ::PM_REGULAR_EXPRESSION_NODE

 * Flags (#pm_regular_expression_flags):
 * * ::PM_REGULAR_EXPRESSION_FLAGS_IGNORE_CASE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EXTENDED
 * * ::PM_REGULAR_EXPRESSION_FLAGS_MULTI_LINE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ONCE
 * * ::PM_REGULAR_EXPRESSION_FLAGS_EUC_JP
 * * ::PM_REGULAR_EXPRESSION_FLAGS_ASCII_8BIT
 * * ::PM_REGULAR_EXPRESSION_FLAGS_WINDOWS_31J
 * * ::PM_REGULAR_EXPRESSION_FLAGS_UTF_8
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_REGULAR_EXPRESSION_FLAGS_FORCED_US_ASCII_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_regular_expression_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RegularExpressionNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * RegularExpressionNode#content_loc
     */
    pm_location_t content_loc;

    /**
     * RegularExpressionNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * RegularExpressionNode#unescaped
     */
    pm_string_t unescaped;
} pm_regular_expression_node_t;

/**
 * RequiredKeywordParameterNode
 *
 * Represents a required keyword parameter to a method, block, or lambda definition.
 *
 *     def a(b: )
 *           ^^
 *     end
 *
 * Type: ::PM_REQUIRED_KEYWORD_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_required_keyword_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RequiredKeywordParameterNode#name
     */
    pm_constant_id_t name;

    /**
     * RequiredKeywordParameterNode#name_loc
     */
    pm_location_t name_loc;
} pm_required_keyword_parameter_node_t;

/**
 * RequiredParameterNode
 *
 * Represents a required parameter to a method, block, or lambda definition.
 *
 *     def a(b)
 *           ^
 *     end
 *
 * Type: ::PM_REQUIRED_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_required_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RequiredParameterNode#name
     */
    pm_constant_id_t name;
} pm_required_parameter_node_t;

/**
 * RescueModifierNode
 *
 * Represents an expression modified with a rescue.
 *
 *     foo rescue nil
 *     ^^^^^^^^^^^^^^
 *
 * Type: ::PM_RESCUE_MODIFIER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_rescue_modifier_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RescueModifierNode#expression
     */
    PM_NODE_ALIGNAS struct pm_node *expression;

    /**
     * RescueModifierNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * RescueModifierNode#rescue_expression
     */
    PM_NODE_ALIGNAS struct pm_node *rescue_expression;
} pm_rescue_modifier_node_t;

/**
 * RescueNode
 *
 * Represents a rescue statement.
 *
 *     begin
 *     rescue Foo, *splat, Bar => ex
 *       foo
 *     ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
 *     end
 *
 * `Foo, *splat, Bar` are in the `exceptions` field. `ex` is in the `reference` field.
 *
 * Type: ::PM_RESCUE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_rescue_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RescueNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * RescueNode#exceptions
     */
    struct pm_node_list exceptions;

    /**
     * RescueNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * RescueNode#reference
     */
    PM_NODE_ALIGNAS struct pm_node *reference;

    /**
     * RescueNode#then_keyword_loc
     */
    pm_location_t then_keyword_loc;

    /**
     * RescueNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * RescueNode#subsequent
     */
    PM_NODE_ALIGNAS struct pm_rescue_node *subsequent;
} pm_rescue_node_t;

/**
 * RestParameterNode
 *
 * Represents a rest parameter to a method, block, or lambda definition.
 *
 *     def a(*b)
 *           ^^
 *     end
 *
 * Type: ::PM_REST_PARAMETER_NODE

 * Flags (#pm_parameter_flags):
 * * ::PM_PARAMETER_FLAGS_REPEATED_PARAMETER
 *
 * @extends pm_node_t
 */
typedef struct pm_rest_parameter_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * RestParameterNode#name
     */
    pm_constant_id_t name;

    /**
     * RestParameterNode#name_loc
     */
    pm_location_t name_loc;

    /**
     * RestParameterNode#operator_loc
     */
    pm_location_t operator_loc;
} pm_rest_parameter_node_t;

/**
 * RetryNode
 *
 * Represents the use of the `retry` keyword.
 *
 *     retry
 *     ^^^^^
 *
 * Type: ::PM_RETRY_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_retry_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_retry_node_t;

/**
 * ReturnNode
 *
 * Represents the use of the `return` keyword.
 *
 *     return 1
 *     ^^^^^^^^
 *
 * Type: ::PM_RETURN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_return_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ReturnNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * ReturnNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;
} pm_return_node_t;

/**
 * SelfNode
 *
 * Represents the `self` keyword.
 *
 *     self
 *     ^^^^
 *
 * Type: ::PM_SELF_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_self_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_self_node_t;

/**
 * ShareableConstantNode
 *
 * This node wraps a constant write to indicate that when the value is written, it should have its shareability state modified.
 *
 *     # shareable_constant_value: literal
 *     C = { a: 1 }
 *     ^^^^^^^^^^^^
 *
 * Type: ::PM_SHAREABLE_CONSTANT_NODE

 * Flags (#pm_shareable_constant_node_flags):
 * * ::PM_SHAREABLE_CONSTANT_NODE_FLAGS_LITERAL
 * * ::PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_EVERYTHING
 * * ::PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_COPY
 *
 * @extends pm_node_t
 */
typedef struct pm_shareable_constant_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * ShareableConstantNode#write
     *
     * The constant write that should be modified with the shareability state.
     */
    PM_NODE_ALIGNAS struct pm_node *write;
} pm_shareable_constant_node_t;

/**
 * SingletonClassNode
 *
 * Represents a singleton class declaration involving the `class` keyword.
 *
 *     class << self end
 *     ^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_SINGLETON_CLASS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_singleton_class_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * SingletonClassNode#locals
     */
    pm_constant_id_list_t locals;

    /**
     * SingletonClassNode#class_keyword_loc
     */
    pm_location_t class_keyword_loc;

    /**
     * SingletonClassNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * SingletonClassNode#expression
     */
    PM_NODE_ALIGNAS struct pm_node *expression;

    /**
     * SingletonClassNode#body
     */
    PM_NODE_ALIGNAS struct pm_node *body;

    /**
     * SingletonClassNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;
} pm_singleton_class_node_t;

/**
 * SourceEncodingNode
 *
 * Represents the use of the `__ENCODING__` keyword.
 *
 *     __ENCODING__
 *     ^^^^^^^^^^^^
 *
 * Type: ::PM_SOURCE_ENCODING_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_source_encoding_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_source_encoding_node_t;

/**
 * SourceFileNode
 *
 * Represents the use of the `__FILE__` keyword.
 *
 *     __FILE__
 *     ^^^^^^^^
 *
 * Type: ::PM_SOURCE_FILE_NODE

 * Flags (#pm_string_flags):
 * * ::PM_STRING_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_STRING_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_STRING_FLAGS_FROZEN
 * * ::PM_STRING_FLAGS_MUTABLE
 *
 * @extends pm_node_t
 */
typedef struct pm_source_file_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * SourceFileNode#filepath
     *
     * Represents the file path being parsed. This corresponds directly to the `filepath` option given to the various `Prism.parse*` APIs.
     */
    pm_string_t filepath;
} pm_source_file_node_t;

/**
 * SourceLineNode
 *
 * Represents the use of the `__LINE__` keyword.
 *
 *     __LINE__
 *     ^^^^^^^^
 *
 * Type: ::PM_SOURCE_LINE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_source_line_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_source_line_node_t;

/**
 * SplatNode
 *
 * Represents the use of the splat operator.
 *
 *     [*a]
 *      ^^
 *
 * Type: ::PM_SPLAT_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_splat_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * SplatNode#operator_loc
     */
    pm_location_t operator_loc;

    /**
     * SplatNode#expression
     */
    PM_NODE_ALIGNAS struct pm_node *expression;
} pm_splat_node_t;

/**
 * StatementsNode
 *
 * Represents a set of statements contained within some scope.
 *
 *     foo; bar; baz
 *     ^^^^^^^^^^^^^
 *
 * Type: ::PM_STATEMENTS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_statements_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * StatementsNode#body
     */
    struct pm_node_list body;
} pm_statements_node_t;

/**
 * StringNode
 *
 * Represents a string literal, a string contained within a `%w` list, or plain string content within an interpolated string.
 *
 *     "foo"
 *     ^^^^^
 *
 *     %w[foo]
 *        ^^^
 *
 *     "foo #{bar} baz"
 *      ^^^^      ^^^^
 *
 * Type: ::PM_STRING_NODE

 * Flags (#pm_string_flags):
 * * ::PM_STRING_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_STRING_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_STRING_FLAGS_FROZEN
 * * ::PM_STRING_FLAGS_MUTABLE
 *
 * @extends pm_node_t
 */
typedef struct pm_string_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * StringNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * StringNode#content_loc
     */
    pm_location_t content_loc;

    /**
     * StringNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * StringNode#unescaped
     */
    pm_string_t unescaped;
} pm_string_node_t;

/**
 * SuperNode
 *
 * Represents the use of the `super` keyword with parentheses or arguments.
 *
 *     super()
 *     ^^^^^^^
 *
 *     super foo, bar
 *     ^^^^^^^^^^^^^^
 *
 * If no arguments are provided (except for a block), it would be a `ForwardingSuperNode` instead.
 *
 * Type: ::PM_SUPER_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_super_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * SuperNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * SuperNode#lparen_loc
     */
    pm_location_t lparen_loc;

    /**
     * SuperNode#arguments
     *
     * Can be only `nil` when there are empty parentheses, like `super()`.
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * SuperNode#rparen_loc
     */
    pm_location_t rparen_loc;

    /**
     * SuperNode#block
     */
    PM_NODE_ALIGNAS struct pm_node *block;
} pm_super_node_t;

/**
 * SymbolNode
 *
 * Represents a symbol literal or a symbol contained within a `%i` list.
 *
 *     :foo
 *     ^^^^
 *
 *     %i[foo]
 *        ^^^
 *
 * Type: ::PM_SYMBOL_NODE

 * Flags (#pm_symbol_flags):
 * * ::PM_SYMBOL_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_SYMBOL_FLAGS_FORCED_BINARY_ENCODING
 * * ::PM_SYMBOL_FLAGS_FORCED_US_ASCII_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_symbol_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * SymbolNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * SymbolNode#content_loc
     */
    pm_location_t content_loc;

    /**
     * SymbolNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * SymbolNode#unescaped
     */
    pm_string_t unescaped;
} pm_symbol_node_t;

/**
 * TrueNode
 *
 * Represents the use of the literal `true` keyword.
 *
 *     true
 *     ^^^^
 *
 * Type: ::PM_TRUE_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_true_node {
    /** The embedded base node. */
    pm_node_t base;
} pm_true_node_t;

/**
 * UndefNode
 *
 * Represents the use of the `undef` keyword.
 *
 *     undef :foo, :bar, :baz
 *     ^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_UNDEF_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_undef_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * UndefNode#names
     */
    struct pm_node_list names;

    /**
     * UndefNode#keyword_loc
     */
    pm_location_t keyword_loc;
} pm_undef_node_t;

/**
 * UnlessNode
 *
 * Represents the use of the `unless` keyword, either in the block form or the modifier form.
 *
 *     bar unless foo
 *     ^^^^^^^^^^^^^^
 *
 *     unless foo then bar end
 *     ^^^^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_UNLESS_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_unless_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * UnlessNode#unless_keyword_loc
     *
     * The Location of the `unless` keyword.
     *
     *     unless cond then bar end
     *     ^^^^^^
     *
     *     bar unless cond
     *         ^^^^^^
     */
    pm_location_t unless_keyword_loc;

    /**
     * UnlessNode#predicate
     *
     * The condition to be evaluated for the unless expression. It can be any [non-void expression](https://github.com/ruby/prism/blob/main/docs/parsing_rules.md#non-void-expression).
     *
     *     unless cond then bar end
     *            ^^^^
     *
     *     bar unless cond
     *                ^^^^
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * UnlessNode#then_keyword_loc
     *
     * The Location of the `then` keyword, if present.
     *
     *     unless cond then bar end
     *                 ^^^^
     */
    pm_location_t then_keyword_loc;

    /**
     * UnlessNode#statements
     *
     * The body of statements that will executed if the unless condition is
     * falsey. Will be `nil` if no body is provided.
     *
     *     unless cond then bar end
     *                      ^^^
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;

    /**
     * UnlessNode#else_clause
     *
     * The else clause of the unless expression, if present.
     *
     *     unless cond then bar else baz end
     *                          ^^^^^^^^^^^^
     */
    PM_NODE_ALIGNAS struct pm_else_node *else_clause;

    /**
     * UnlessNode#end_keyword_loc
     *
     * The Location of the `end` keyword, if present.
     *
     *     unless cond then bar end
     *                          ^^^
     */
    pm_location_t end_keyword_loc;
} pm_unless_node_t;

/**
 * UntilNode
 *
 * Represents the use of the `until` keyword, either in the block form or the modifier form.
 *
 *     bar until foo
 *     ^^^^^^^^^^^^^
 *
 *     until foo do bar end
 *     ^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_UNTIL_NODE

 * Flags (#pm_loop_flags):
 * * ::PM_LOOP_FLAGS_BEGIN_MODIFIER
 *
 * @extends pm_node_t
 */
typedef struct pm_until_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * UntilNode#until_keyword_loc
     */
    pm_location_t until_keyword_loc;

    /**
     * UntilNode#do_keyword_loc
     */
    pm_location_t do_keyword_loc;

    /**
     * UntilNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;

    /**
     * UntilNode#predicate
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * UntilNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;
} pm_until_node_t;

/**
 * WhenNode
 *
 * Represents the use of the `when` keyword within a case statement.
 *
 *     case true
 *     when true
 *     ^^^^^^^^^
 *     end
 *
 * Type: ::PM_WHEN_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_when_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * WhenNode#when_keyword_loc
     */
    pm_location_t when_keyword_loc;

    /**
     * WhenNode#conditions
     */
    struct pm_node_list conditions;

    /**
     * WhenNode#then_keyword_loc
     */
    pm_location_t then_keyword_loc;

    /**
     * WhenNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;
} pm_when_node_t;

/**
 * WhileNode
 *
 * Represents the use of the `while` keyword, either in the block form or the modifier form.
 *
 *     bar while foo
 *     ^^^^^^^^^^^^^
 *
 *     while foo do bar end
 *     ^^^^^^^^^^^^^^^^^^^^
 *
 * Type: ::PM_WHILE_NODE

 * Flags (#pm_loop_flags):
 * * ::PM_LOOP_FLAGS_BEGIN_MODIFIER
 *
 * @extends pm_node_t
 */
typedef struct pm_while_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * WhileNode#while_keyword_loc
     */
    pm_location_t while_keyword_loc;

    /**
     * WhileNode#do_keyword_loc
     */
    pm_location_t do_keyword_loc;

    /**
     * WhileNode#end_keyword_loc
     */
    pm_location_t end_keyword_loc;

    /**
     * WhileNode#predicate
     */
    PM_NODE_ALIGNAS struct pm_node *predicate;

    /**
     * WhileNode#statements
     */
    PM_NODE_ALIGNAS struct pm_statements_node *statements;
} pm_while_node_t;

/**
 * XStringNode
 *
 * Represents an xstring literal with no interpolation.
 *
 *     `foo`
 *     ^^^^^
 *
 * Type: ::PM_X_STRING_NODE

 * Flags (#pm_encoding_flags):
 * * ::PM_ENCODING_FLAGS_FORCED_UTF8_ENCODING
 * * ::PM_ENCODING_FLAGS_FORCED_BINARY_ENCODING
 *
 * @extends pm_node_t
 */
typedef struct pm_x_string_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * XStringNode#opening_loc
     */
    pm_location_t opening_loc;

    /**
     * XStringNode#content_loc
     */
    pm_location_t content_loc;

    /**
     * XStringNode#closing_loc
     */
    pm_location_t closing_loc;

    /**
     * XStringNode#unescaped
     */
    pm_string_t unescaped;
} pm_x_string_node_t;

/**
 * YieldNode
 *
 * Represents the use of the `yield` keyword.
 *
 *     yield 1
 *     ^^^^^^^
 *
 * Type: ::PM_YIELD_NODE
 *
 * @extends pm_node_t
 */
typedef struct pm_yield_node {
    /** The embedded base node. */
    pm_node_t base;

    /**
     * YieldNode#keyword_loc
     */
    pm_location_t keyword_loc;

    /**
     * YieldNode#lparen_loc
     */
    pm_location_t lparen_loc;

    /**
     * YieldNode#arguments
     */
    PM_NODE_ALIGNAS struct pm_arguments_node *arguments;

    /**
     * YieldNode#rparen_loc
     */
    pm_location_t rparen_loc;
} pm_yield_node_t;

/**
 * Flags for arguments nodes.
 */
typedef enum pm_arguments_node_flags {
    /** if the arguments contain forwarding */
    PM_ARGUMENTS_NODE_FLAGS_CONTAINS_FORWARDING = 4,

    /** if the arguments contain keywords */
    PM_ARGUMENTS_NODE_FLAGS_CONTAINS_KEYWORDS = 8,

    /** if the arguments contain a keyword splat */
    PM_ARGUMENTS_NODE_FLAGS_CONTAINS_KEYWORD_SPLAT = 16,

    /** if the arguments contain a splat */
    PM_ARGUMENTS_NODE_FLAGS_CONTAINS_SPLAT = 32,

    /** if the arguments contain multiple splats */
    PM_ARGUMENTS_NODE_FLAGS_CONTAINS_MULTIPLE_SPLATS = 64,

    PM_ARGUMENTS_NODE_FLAGS_LAST,
} pm_arguments_node_flags_t;

/**
 * Flags for array nodes.
 */
typedef enum pm_array_node_flags {
    /** if array contains splat nodes */
    PM_ARRAY_NODE_FLAGS_CONTAINS_SPLAT = 4,

    PM_ARRAY_NODE_FLAGS_LAST,
} pm_array_node_flags_t;

/**
 * Flags for call nodes.
 */
typedef enum pm_call_node_flags {
    /** &. operator */
    PM_CALL_NODE_FLAGS_SAFE_NAVIGATION = 4,

    /** a call that could have been a local variable */
    PM_CALL_NODE_FLAGS_VARIABLE_CALL = 8,

    /** a call that is an attribute write, so the value being written should be returned */
    PM_CALL_NODE_FLAGS_ATTRIBUTE_WRITE = 16,

    /** a call that ignores method visibility */
    PM_CALL_NODE_FLAGS_IGNORE_VISIBILITY = 32,

    PM_CALL_NODE_FLAGS_LAST,
} pm_call_node_flags_t;

/**
 * Flags for nodes that have unescaped content.
 */
typedef enum pm_encoding_flags {
    /** internal bytes forced the encoding to UTF-8 */
    PM_ENCODING_FLAGS_FORCED_UTF8_ENCODING = 4,

    /** internal bytes forced the encoding to binary */
    PM_ENCODING_FLAGS_FORCED_BINARY_ENCODING = 8,

    PM_ENCODING_FLAGS_LAST,
} pm_encoding_flags_t;

/**
 * Flags for integer nodes that correspond to the base of the integer.
 */
typedef enum pm_integer_base_flags {
    /** 0b prefix */
    PM_INTEGER_BASE_FLAGS_BINARY = 4,

    /** 0d or no prefix */
    PM_INTEGER_BASE_FLAGS_DECIMAL = 8,

    /** 0o or 0 prefix */
    PM_INTEGER_BASE_FLAGS_OCTAL = 16,

    /** 0x prefix */
    PM_INTEGER_BASE_FLAGS_HEXADECIMAL = 32,

    PM_INTEGER_BASE_FLAGS_LAST,
} pm_integer_base_flags_t;

/**
 * Flags for interpolated string nodes that indicated mutability if they are also marked as literals.
 */
typedef enum pm_interpolated_string_node_flags {
    /** frozen by virtue of a `frozen_string_literal: true` comment or `--enable-frozen-string-literal`; only for adjacent string literals like `'a' 'b'` */
    PM_INTERPOLATED_STRING_NODE_FLAGS_FROZEN = 4,

    /** mutable by virtue of a `frozen_string_literal: false` comment or `--disable-frozen-string-literal`; only for adjacent string literals like `'a' 'b'` */
    PM_INTERPOLATED_STRING_NODE_FLAGS_MUTABLE = 8,

    PM_INTERPOLATED_STRING_NODE_FLAGS_LAST,
} pm_interpolated_string_node_flags_t;

/**
 * Flags for keyword hash nodes.
 */
typedef enum pm_keyword_hash_node_flags {
    /** a keyword hash which only has `AssocNode` elements all with symbol keys, which means the elements can be treated as keyword arguments */
    PM_KEYWORD_HASH_NODE_FLAGS_SYMBOL_KEYS = 4,

    PM_KEYWORD_HASH_NODE_FLAGS_LAST,
} pm_keyword_hash_node_flags_t;

/**
 * Flags for while and until loop nodes.
 */
typedef enum pm_loop_flags {
    /** a loop after a begin statement, so the body is executed first before the condition */
    PM_LOOP_FLAGS_BEGIN_MODIFIER = 4,

    PM_LOOP_FLAGS_LAST,
} pm_loop_flags_t;

/**
 * Flags for parameter nodes.
 */
typedef enum pm_parameter_flags {
    /** a parameter name that has been repeated in the method signature */
    PM_PARAMETER_FLAGS_REPEATED_PARAMETER = 4,

    PM_PARAMETER_FLAGS_LAST,
} pm_parameter_flags_t;

/**
 * Flags for parentheses nodes.
 */
typedef enum pm_parentheses_node_flags {
    /** parentheses that contain multiple potentially void statements */
    PM_PARENTHESES_NODE_FLAGS_MULTIPLE_STATEMENTS = 4,

    PM_PARENTHESES_NODE_FLAGS_LAST,
} pm_parentheses_node_flags_t;

/**
 * Flags for range and flip-flop nodes.
 */
typedef enum pm_range_flags {
    /** ... operator */
    PM_RANGE_FLAGS_EXCLUDE_END = 4,

    PM_RANGE_FLAGS_LAST,
} pm_range_flags_t;

/**
 * Flags for regular expression and match last line nodes.
 */
typedef enum pm_regular_expression_flags {
    /** i - ignores the case of characters when matching */
    PM_REGULAR_EXPRESSION_FLAGS_IGNORE_CASE = 4,

    /** x - ignores whitespace and allows comments in regular expressions */
    PM_REGULAR_EXPRESSION_FLAGS_EXTENDED = 8,

    /** m - allows $ to match the end of lines within strings */
    PM_REGULAR_EXPRESSION_FLAGS_MULTI_LINE = 16,

    /** o - only interpolates values into the regular expression once */
    PM_REGULAR_EXPRESSION_FLAGS_ONCE = 32,

    /** e - forces the EUC-JP encoding */
    PM_REGULAR_EXPRESSION_FLAGS_EUC_JP = 64,

    /** n - forces the ASCII-8BIT encoding */
    PM_REGULAR_EXPRESSION_FLAGS_ASCII_8BIT = 128,

    /** s - forces the Windows-31J encoding */
    PM_REGULAR_EXPRESSION_FLAGS_WINDOWS_31J = 256,

    /** u - forces the UTF-8 encoding */
    PM_REGULAR_EXPRESSION_FLAGS_UTF_8 = 512,

    /** internal bytes forced the encoding to UTF-8 */
    PM_REGULAR_EXPRESSION_FLAGS_FORCED_UTF8_ENCODING = 1024,

    /** internal bytes forced the encoding to binary */
    PM_REGULAR_EXPRESSION_FLAGS_FORCED_BINARY_ENCODING = 2048,

    /** internal bytes forced the encoding to US-ASCII */
    PM_REGULAR_EXPRESSION_FLAGS_FORCED_US_ASCII_ENCODING = 4096,

    PM_REGULAR_EXPRESSION_FLAGS_LAST,
} pm_regular_expression_flags_t;

/**
 * Flags for shareable constant nodes.
 */
typedef enum pm_shareable_constant_node_flags {
    /** constant writes that should be modified with shareable constant value literal */
    PM_SHAREABLE_CONSTANT_NODE_FLAGS_LITERAL = 4,

    /** constant writes that should be modified with shareable constant value experimental everything */
    PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_EVERYTHING = 8,

    /** constant writes that should be modified with shareable constant value experimental copy */
    PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_COPY = 16,

    PM_SHAREABLE_CONSTANT_NODE_FLAGS_LAST,
} pm_shareable_constant_node_flags_t;

/**
 * Flags for string nodes.
 */
typedef enum pm_string_flags {
    /** internal bytes forced the encoding to UTF-8 */
    PM_STRING_FLAGS_FORCED_UTF8_ENCODING = 4,

    /** internal bytes forced the encoding to binary */
    PM_STRING_FLAGS_FORCED_BINARY_ENCODING = 8,

    /** frozen by virtue of a `frozen_string_literal: true` comment or `--enable-frozen-string-literal` */
    PM_STRING_FLAGS_FROZEN = 16,

    /** mutable by virtue of a `frozen_string_literal: false` comment or `--disable-frozen-string-literal` */
    PM_STRING_FLAGS_MUTABLE = 32,

    PM_STRING_FLAGS_LAST,
} pm_string_flags_t;

/**
 * Flags for symbol nodes.
 */
typedef enum pm_symbol_flags {
    /** internal bytes forced the encoding to UTF-8 */
    PM_SYMBOL_FLAGS_FORCED_UTF8_ENCODING = 4,

    /** internal bytes forced the encoding to binary */
    PM_SYMBOL_FLAGS_FORCED_BINARY_ENCODING = 8,

    /** internal bytes forced the encoding to US-ASCII */
    PM_SYMBOL_FLAGS_FORCED_US_ASCII_ENCODING = 16,

    PM_SYMBOL_FLAGS_LAST,
} pm_symbol_flags_t;

/**
 * Allocate and initialize a new AliasGlobalVariableNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param new_name Represents the new name of the global variable that can be used after aliasing.
 * @param old_name Represents the old name of the global variable that can be used before aliasing.
 * @param keyword_loc The Location of the \`alias\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_alias_global_variable_node_t * pm_alias_global_variable_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *new_name, struct pm_node *old_name, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new AliasMethodNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param new_name Represents the new name of the method that will be aliased.
 * @param old_name Represents the old name of the method that will be aliased.
 * @param keyword_loc Represents the Location of the \`alias\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_alias_method_node_t * pm_alias_method_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *new_name, struct pm_node *old_name, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new AlternationPatternNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param left Represents the left side of the expression.
 * @param right Represents the right side of the expression.
 * @param operator_loc Represents the alternation operator Location.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_alternation_pattern_node_t * pm_alternation_pattern_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *left, struct pm_node *right, pm_location_t operator_loc);

/**
 * Allocate and initialize a new AndNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param left Represents the left side of the expression. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param right Represents the right side of the expression.
 * @param operator_loc The Location of the \`and\` keyword or the \`&&\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_and_node_t * pm_and_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *left, struct pm_node *right, pm_location_t operator_loc);

/**
 * Allocate and initialize a new ArgumentsNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param arguments The list of arguments, if present. These can be any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_arguments_node_t * pm_arguments_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t arguments);

/**
 * Allocate and initialize a new ArrayNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param elements Represent the list of zero or more [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression) within the array.
 * @param opening_loc Represents the optional source Location for the opening token.
 * @param closing_loc Represents the optional source Location for the closing token.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_array_node_t * pm_array_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t elements, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new ArrayPatternNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param constant Represents the optional constant preceding the Array
 * @param requireds Represents the required elements of the array pattern.
 * @param rest Represents the rest element of the array pattern.
 * @param posts Represents the elements after the rest element of the array pattern.
 * @param opening_loc Represents the opening Location of the array pattern.
 * @param closing_loc Represents the closing Location of the array pattern.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_array_pattern_node_t * pm_array_pattern_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *constant, pm_node_list_t requireds, struct pm_node *rest, pm_node_list_t posts, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new AssocNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param key The key of the association. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param value The value of the association, if present. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\>\` operator, if present.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_assoc_node_t * pm_assoc_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *key, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new AssocSplatNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value The value to be splatted, if present. Will be missing when keyword rest argument forwarding is used.
 * @param operator_loc The Location of the \`\*\*\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_assoc_splat_node_t * pm_assoc_splat_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new BackReferenceReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the back\-reference variable, including the leading \`$\`.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_back_reference_read_node_t * pm_back_reference_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new BeginNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param begin_keyword_loc Represents the Location of the \`begin\` keyword.
 * @param statements Represents the statements within the begin block.
 * @param rescue_clause Represents the rescue clause within the begin block.
 * @param else_clause Represents the else clause within the begin block.
 * @param ensure_clause Represents the ensure clause within the begin block.
 * @param end_keyword_loc Represents the Location of the \`end\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_begin_node_t * pm_begin_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t begin_keyword_loc, struct pm_statements_node *statements, struct pm_rescue_node *rescue_clause, struct pm_else_node *else_clause, struct pm_ensure_node *ensure_clause, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new BlockArgumentNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param expression The expression that is being passed as a block argument. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc Represents the Location of the \`&\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_block_argument_node_t * pm_block_argument_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *expression, pm_location_t operator_loc);

/**
 * Allocate and initialize a new BlockLocalVariableNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the block local variable.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_block_local_variable_node_t * pm_block_local_variable_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new BlockNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The local variables declared in the block.
 * @param parameters The parameters of the block.
 * @param body The body of the block.
 * @param opening_loc Represents the Location of the opening \`{\` or \`do\`.
 * @param closing_loc Represents the Location of the closing \`}\` or \`end\`.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_block_node_t * pm_block_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, struct pm_node *parameters, struct pm_node *body, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new BlockParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the block parameter.
 * @param name_loc Represents the Location of the block parameter name.
 * @param operator_loc Represents the Location of the \`&\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_block_parameter_node_t * pm_block_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc);

/**
 * Allocate and initialize a new BlockParametersNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param parameters Represents the parameters of the block.
 * @param locals Represents the local variables of the block.
 * @param opening_loc Represents the opening Location of the block parameters.
 * @param closing_loc Represents the closing Location of the block parameters.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_block_parameters_node_t * pm_block_parameters_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_parameters_node *parameters, pm_node_list_t locals, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new BreakNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param arguments The arguments to the break statement, if present. These can be any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param keyword_loc The Location of the \`break\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_break_node_t * pm_break_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_arguments_node *arguments, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new CallAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The object that the method is being called on. This can be either \`nil\` or any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param call_operator_loc Represents the Location of the call operator.
 * @param message_loc Represents the Location of the message.
 * @param read_name Represents the name of the method being called.
 * @param write_name Represents the name of the method being written to.
 * @param operator_loc Represents the Location of the operator.
 * @param value Represents the value being assigned.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_call_and_write_node_t * pm_call_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t message_loc, pm_constant_id_t read_name, pm_constant_id_t write_name, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new CallNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The object that the method is being called on. This can be either \`nil\` or any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param call_operator_loc Represents the Location of the call operator.
 * @param name Represents the name of the method being called.
 * @param message_loc Represents the Location of the message.
 * @param opening_loc Represents the Location of the left parenthesis.
 * @param arguments Represents the arguments to the method call. These can be any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param closing_loc Represents the Location of the right parenthesis.
 * @param equal_loc Represents the Location of the equal sign, in the case that this is an attribute write.
 * @param block Represents the block that is being passed to the method.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_call_node_t * pm_call_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_constant_id_t name, pm_location_t message_loc, pm_location_t opening_loc, struct pm_arguments_node *arguments, pm_location_t closing_loc, pm_location_t equal_loc, struct pm_node *block);

/**
 * Allocate and initialize a new CallOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The object that the method is being called on. This can be either \`nil\` or any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param call_operator_loc Represents the Location of the call operator.
 * @param message_loc Represents the Location of the message.
 * @param read_name Represents the name of the method being called.
 * @param write_name Represents the name of the method being written to.
 * @param binary_operator Represents the binary operator being used.
 * @param binary_operator_loc Represents the Location of the binary operator.
 * @param value Represents the value being assigned.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_call_operator_write_node_t * pm_call_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t message_loc, pm_constant_id_t read_name, pm_constant_id_t write_name, pm_constant_id_t binary_operator, pm_location_t binary_operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new CallOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The object that the method is being called on. This can be either \`nil\` or any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param call_operator_loc Represents the Location of the call operator.
 * @param message_loc Represents the Location of the message.
 * @param read_name Represents the name of the method being called.
 * @param write_name Represents the name of the method being written to.
 * @param operator_loc Represents the Location of the operator.
 * @param value Represents the value being assigned.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_call_or_write_node_t * pm_call_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t message_loc, pm_constant_id_t read_name, pm_constant_id_t write_name, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new CallTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The object that the method is being called on. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param call_operator_loc Represents the Location of the call operator.
 * @param name Represents the name of the method being called.
 * @param message_loc Represents the Location of the message.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_call_target_node_t * pm_call_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_constant_id_t name, pm_location_t message_loc);

/**
 * Allocate and initialize a new CapturePatternNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value Represents the value to capture.
 * @param target Represents the target of the capture.
 * @param operator_loc Represents the Location of the \`=\>\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_capture_pattern_node_t * pm_capture_pattern_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *value, struct pm_local_variable_target_node *target, pm_location_t operator_loc);

/**
 * Allocate and initialize a new CaseMatchNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param predicate Represents the predicate of the case match. This can be either \`nil\` or any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param conditions Represents the conditions of the case match.
 * @param else_clause Represents the else clause of the case match.
 * @param case_keyword_loc Represents the Location of the \`case\` keyword.
 * @param end_keyword_loc Represents the Location of the \`end\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_case_match_node_t * pm_case_match_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *predicate, pm_node_list_t conditions, struct pm_else_node *else_clause, pm_location_t case_keyword_loc, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new CaseNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param predicate Represents the predicate of the case statement. This can be either \`nil\` or any [non\-void expressions](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param conditions Represents the conditions of the case statement.
 * @param else_clause Represents the else clause of the case statement.
 * @param case_keyword_loc Represents the Location of the \`case\` keyword.
 * @param end_keyword_loc Represents the Location of the \`end\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_case_node_t * pm_case_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *predicate, pm_node_list_t conditions, struct pm_else_node *else_clause, pm_location_t case_keyword_loc, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new ClassNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The locals field.
 * @param class_keyword_loc Represents the Location of the \`class\` keyword.
 * @param constant_path The constant_path field.
 * @param inheritance_operator_loc Represents the Location of the \`\<\` operator.
 * @param superclass Represents the superclass of the class.
 * @param body Represents the body of the class.
 * @param end_keyword_loc Represents the Location of the \`end\` keyword.
 * @param name The name of the class.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_node_t * pm_class_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, pm_location_t class_keyword_loc, struct pm_node *constant_path, pm_location_t inheritance_operator_loc, struct pm_node *superclass, struct pm_node *body, pm_location_t end_keyword_loc, pm_constant_id_t name);

/**
 * Allocate and initialize a new ClassVariableAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the class variable, which is a \`\@\@\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @param name_loc Represents the Location of the variable name.
 * @param operator_loc Represents the Location of the \`&&=\` operator.
 * @param value Represents the value being assigned. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_and_write_node_t * pm_class_variable_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ClassVariableOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param binary_operator The binary_operator field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_operator_write_node_t * pm_class_variable_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t binary_operator);

/**
 * Allocate and initialize a new ClassVariableOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_or_write_node_t * pm_class_variable_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ClassVariableReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the class variable, which is a \`\@\@\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_read_node_t * pm_class_variable_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new ClassVariableTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_target_node_t * pm_class_variable_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new ClassVariableWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the class variable, which is a \`\@\@\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @param name_loc The Location of the variable name.
 * @param value The value to write to the class variable. This can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_class_variable_write_node_t * pm_class_variable_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new ConstantAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_and_write_node_t * pm_constant_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ConstantOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param binary_operator The binary_operator field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_operator_write_node_t * pm_constant_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t binary_operator);

/**
 * Allocate and initialize a new ConstantOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_or_write_node_t * pm_constant_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ConstantPathAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param target The target field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_and_write_node_t * pm_constant_path_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_constant_path_node *target, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ConstantPathNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param parent The left\-hand node of the path, if present. It can be \`nil\` or any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression). It will be \`nil\` when the constant lookup is at the root of the module tree.
 * @param name The name of the constant being accessed. This could be \`nil\` in the event of a syntax error.
 * @param delimiter_loc The Location of the \`::\` delimiter.
 * @param name_loc The Location of the name of the constant.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_node_t * pm_constant_path_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *parent, pm_constant_id_t name, pm_location_t delimiter_loc, pm_location_t name_loc);

/**
 * Allocate and initialize a new ConstantPathOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param target The target field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param binary_operator The binary_operator field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_operator_write_node_t * pm_constant_path_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_constant_path_node *target, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t binary_operator);

/**
 * Allocate and initialize a new ConstantPathOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param target The target field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_or_write_node_t * pm_constant_path_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_constant_path_node *target, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ConstantPathTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param parent The parent field.
 * @param name The name field.
 * @param delimiter_loc The delimiter_loc field.
 * @param name_loc The name_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_target_node_t * pm_constant_path_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *parent, pm_constant_id_t name, pm_location_t delimiter_loc, pm_location_t name_loc);

/**
 * Allocate and initialize a new ConstantPathWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param target A node representing the constant path being written to.
 * @param operator_loc The Location of the \`=\` operator.
 * @param value The value to write to the constant path. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_path_write_node_t * pm_constant_path_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_constant_path_node *target, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new ConstantReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the [constant](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#constants).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_read_node_t * pm_constant_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new ConstantTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_target_node_t * pm_constant_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new ConstantWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the [constant](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#constants).
 * @param name_loc The Location of the constant name.
 * @param value The value to write to the constant. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_constant_write_node_t * pm_constant_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new DefNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param receiver The receiver field.
 * @param parameters The parameters field.
 * @param body The body field.
 * @param locals The locals field.
 * @param def_keyword_loc The def_keyword_loc field.
 * @param operator_loc The operator_loc field.
 * @param lparen_loc The lparen_loc field.
 * @param rparen_loc The rparen_loc field.
 * @param equal_loc The equal_loc field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_def_node_t * pm_def_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *receiver, struct pm_parameters_node *parameters, struct pm_node *body, pm_constant_id_list_t locals, pm_location_t def_keyword_loc, pm_location_t operator_loc, pm_location_t lparen_loc, pm_location_t rparen_loc, pm_location_t equal_loc, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new DefinedNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param lparen_loc The lparen_loc field.
 * @param value The value field.
 * @param rparen_loc The rparen_loc field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_defined_node_t * pm_defined_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t lparen_loc, struct pm_node *value, pm_location_t rparen_loc, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new ElseNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param else_keyword_loc The else_keyword_loc field.
 * @param statements The statements field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_else_node_t * pm_else_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t else_keyword_loc, struct pm_statements_node *statements, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new EmbeddedStatementsNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param statements The statements field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_embedded_statements_node_t * pm_embedded_statements_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, struct pm_statements_node *statements, pm_location_t closing_loc);

/**
 * Allocate and initialize a new EmbeddedVariableNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param operator_loc The operator_loc field.
 * @param variable The variable field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_embedded_variable_node_t * pm_embedded_variable_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t operator_loc, struct pm_node *variable);

/**
 * Allocate and initialize a new EnsureNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param ensure_keyword_loc The ensure_keyword_loc field.
 * @param statements The statements field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_ensure_node_t * pm_ensure_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t ensure_keyword_loc, struct pm_statements_node *statements, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new ErrorRecoveryNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param unexpected The unexpected node that was found in the tree, if there was one.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_error_recovery_node_t * pm_error_recovery_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *unexpected);

/**
 * Allocate and initialize a new FalseNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_false_node_t * pm_false_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new FindPatternNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param constant Represents the optional constant preceding the pattern
 * @param left Represents the first wildcard node in the pattern.
 * @param requireds Represents the nodes in between the wildcards.
 * @param right Represents the second wildcard node in the pattern.
 * @param opening_loc The Location of the opening brace.
 * @param closing_loc The Location of the closing brace.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_find_pattern_node_t * pm_find_pattern_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *constant, struct pm_splat_node *left, pm_node_list_t requireds, struct pm_splat_node *right, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new FlipFlopNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param left The left field.
 * @param right The right field.
 * @param operator_loc The operator_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_flip_flop_node_t * pm_flip_flop_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *left, struct pm_node *right, pm_location_t operator_loc);

/**
 * Allocate and initialize a new FloatNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value The value of the floating point number as a Float.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_float_node_t * pm_float_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, double value);

/**
 * Allocate and initialize a new ForNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param index The index expression for \`for\` loops.
 * @param collection The collection to iterate over.
 * @param statements Represents the body of statements to execute for each iteration of the loop.
 * @param for_keyword_loc The Location of the \`for\` keyword.
 * @param in_keyword_loc The Location of the \`in\` keyword.
 * @param do_keyword_loc The Location of the \`do\` keyword, if present.
 * @param end_keyword_loc The Location of the \`end\` keyword.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_for_node_t * pm_for_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *index, struct pm_node *collection, struct pm_statements_node *statements, pm_location_t for_keyword_loc, pm_location_t in_keyword_loc, pm_location_t do_keyword_loc, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new ForwardingArgumentsNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_forwarding_arguments_node_t * pm_forwarding_arguments_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new ForwardingParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_forwarding_parameter_node_t * pm_forwarding_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new ForwardingSuperNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param keyword_loc super
 * @param block All other arguments are forwarded as normal, except the original block is replaced with the new block.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_forwarding_super_node_t * pm_forwarding_super_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t keyword_loc, struct pm_block_node *block);

/**
 * Allocate and initialize a new GlobalVariableAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_and_write_node_t * pm_global_variable_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new GlobalVariableOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param binary_operator The binary_operator field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_operator_write_node_t * pm_global_variable_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t binary_operator);

/**
 * Allocate and initialize a new GlobalVariableOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_or_write_node_t * pm_global_variable_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new GlobalVariableReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the global variable, which is a \`$\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifier). Alternatively, it can be one of the special global variables designated by a symbol.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_read_node_t * pm_global_variable_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new GlobalVariableTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_target_node_t * pm_global_variable_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new GlobalVariableWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the global variable, which is a \`$\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifier). Alternatively, it can be one of the special global variables designated by a symbol.
 * @param name_loc The Location of the global variable's name.
 * @param value The value to write to the global variable. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_global_variable_write_node_t * pm_global_variable_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new HashNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The Location of the opening brace.
 * @param elements The elements of the hash. These can be either \`AssocNode\`s or \`AssocSplatNode\`s.
 * @param closing_loc The Location of the closing brace.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_hash_node_t * pm_hash_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t elements, pm_location_t closing_loc);

/**
 * Allocate and initialize a new HashPatternNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param constant Represents the optional constant preceding the Hash.
 * @param elements Represents the explicit named hash keys and values.
 * @param rest Represents the rest of the Hash keys and values. This can be named, unnamed, or explicitly forbidden via \`\*\*nil\`, this last one results in a \`NoKeywordsParameterNode\`.
 * @param opening_loc The Location of the opening brace.
 * @param closing_loc The Location of the closing brace.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_hash_pattern_node_t * pm_hash_pattern_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *constant, pm_node_list_t elements, struct pm_node *rest, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new IfNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param if_keyword_loc The Location of the \`if\` keyword if present.
 * @param predicate The node for the condition the \`IfNode\` is testing.
 * @param then_keyword_loc The Location of the \`then\` keyword (if present) or the \`?\` in a ternary expression, \`nil\` otherwise.
 * @param statements Represents the body of statements that will be executed when the predicate is evaluated as truthy. Will be \`nil\` when no body is provided.
 * @param subsequent Represents an \`ElseNode\` or an \`IfNode\` when there is an \`else\` or an \`elsif\` in the \`if\` statement.
 * @param end_keyword_loc The Location of the \`end\` keyword if present, \`nil\` otherwise.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_if_node_t * pm_if_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t if_keyword_loc, struct pm_node *predicate, pm_location_t then_keyword_loc, struct pm_statements_node *statements, struct pm_node *subsequent, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new ImaginaryNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param numeric The numeric field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_imaginary_node_t * pm_imaginary_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *numeric);

/**
 * Allocate and initialize a new ImplicitNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_implicit_node_t * pm_implicit_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *value);

/**
 * Allocate and initialize a new ImplicitRestNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_implicit_rest_node_t * pm_implicit_rest_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new InNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param pattern The pattern field.
 * @param statements The statements field.
 * @param in_keyword_loc The in_keyword_loc field.
 * @param then_keyword_loc The then_keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_in_node_t * pm_in_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *pattern, struct pm_statements_node *statements, pm_location_t in_keyword_loc, pm_location_t then_keyword_loc);

/**
 * Allocate and initialize a new IndexAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The receiver field.
 * @param call_operator_loc The call_operator_loc field.
 * @param opening_loc The opening_loc field.
 * @param arguments The arguments field.
 * @param closing_loc The closing_loc field.
 * @param block The block field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_index_and_write_node_t * pm_index_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t opening_loc, struct pm_arguments_node *arguments, pm_location_t closing_loc, struct pm_block_argument_node *block, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new IndexOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The receiver field.
 * @param call_operator_loc The call_operator_loc field.
 * @param opening_loc The opening_loc field.
 * @param arguments The arguments field.
 * @param closing_loc The closing_loc field.
 * @param block The block field.
 * @param binary_operator The binary_operator field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_index_operator_write_node_t * pm_index_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t opening_loc, struct pm_arguments_node *arguments, pm_location_t closing_loc, struct pm_block_argument_node *block, pm_constant_id_t binary_operator, pm_location_t binary_operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new IndexOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The receiver field.
 * @param call_operator_loc The call_operator_loc field.
 * @param opening_loc The opening_loc field.
 * @param arguments The arguments field.
 * @param closing_loc The closing_loc field.
 * @param block The block field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_index_or_write_node_t * pm_index_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t call_operator_loc, pm_location_t opening_loc, struct pm_arguments_node *arguments, pm_location_t closing_loc, struct pm_block_argument_node *block, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new IndexTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param receiver The receiver field.
 * @param opening_loc The opening_loc field.
 * @param arguments The arguments field.
 * @param closing_loc The closing_loc field.
 * @param block The block field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_index_target_node_t * pm_index_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *receiver, pm_location_t opening_loc, struct pm_arguments_node *arguments, pm_location_t closing_loc, struct pm_block_argument_node *block);

/**
 * Allocate and initialize a new InstanceVariableAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_and_write_node_t * pm_instance_variable_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new InstanceVariableOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param binary_operator The binary_operator field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_operator_write_node_t * pm_instance_variable_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t binary_operator);

/**
 * Allocate and initialize a new InstanceVariableOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_or_write_node_t * pm_instance_variable_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new InstanceVariableReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the instance variable, which is a \`\@\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_read_node_t * pm_instance_variable_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new InstanceVariableTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_target_node_t * pm_instance_variable_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new InstanceVariableWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the instance variable, which is a \`\@\` followed by an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @param name_loc The Location of the variable name.
 * @param value The value to write to the instance variable. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_instance_variable_write_node_t * pm_instance_variable_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new IntegerNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value The value of the integer literal as a number.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_integer_node_t * pm_integer_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_integer_t value);

/**
 * Allocate and initialize a new InterpolatedMatchLastLineNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param parts The parts field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_interpolated_match_last_line_node_t * pm_interpolated_match_last_line_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t parts, pm_location_t closing_loc);

/**
 * Allocate and initialize a new InterpolatedRegularExpressionNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param parts The parts field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_interpolated_regular_expression_node_t * pm_interpolated_regular_expression_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t parts, pm_location_t closing_loc);

/**
 * Allocate and initialize a new InterpolatedStringNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param parts The parts field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_interpolated_string_node_t * pm_interpolated_string_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t parts, pm_location_t closing_loc);

/**
 * Allocate and initialize a new InterpolatedSymbolNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param parts The parts field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_interpolated_symbol_node_t * pm_interpolated_symbol_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t parts, pm_location_t closing_loc);

/**
 * Allocate and initialize a new InterpolatedXStringNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param parts The parts field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_interpolated_x_string_node_t * pm_interpolated_x_string_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_node_list_t parts, pm_location_t closing_loc);

/**
 * Allocate and initialize a new ItLocalVariableReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_it_local_variable_read_node_t * pm_it_local_variable_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new ItParametersNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_it_parameters_node_t * pm_it_parameters_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new KeywordHashNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param elements The elements field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_keyword_hash_node_t * pm_keyword_hash_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t elements);

/**
 * Allocate and initialize a new KeywordRestParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_keyword_rest_parameter_node_t * pm_keyword_rest_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc);

/**
 * Allocate and initialize a new LambdaNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The locals field.
 * @param operator_loc The operator_loc field.
 * @param opening_loc The opening_loc field.
 * @param closing_loc The closing_loc field.
 * @param parameters The parameters field.
 * @param body The body field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_lambda_node_t * pm_lambda_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, pm_location_t operator_loc, pm_location_t opening_loc, pm_location_t closing_loc, struct pm_node *parameters, struct pm_node *body);

/**
 * Allocate and initialize a new LocalVariableAndWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @param name The name field.
 * @param depth The depth field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_and_write_node_t * pm_local_variable_and_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value, pm_constant_id_t name, uint32_t depth);

/**
 * Allocate and initialize a new LocalVariableOperatorWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name_loc The name_loc field.
 * @param binary_operator_loc The binary_operator_loc field.
 * @param value The value field.
 * @param name The name field.
 * @param binary_operator The binary_operator field.
 * @param depth The depth field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_operator_write_node_t * pm_local_variable_operator_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t name_loc, pm_location_t binary_operator_loc, struct pm_node *value, pm_constant_id_t name, pm_constant_id_t binary_operator, uint32_t depth);

/**
 * Allocate and initialize a new LocalVariableOrWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @param name The name field.
 * @param depth The depth field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_or_write_node_t * pm_local_variable_or_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value, pm_constant_id_t name, uint32_t depth);

/**
 * Allocate and initialize a new LocalVariableReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the local variable, which is an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @param depth The number of visible scopes that should be searched to find the origin of this local variable.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_read_node_t * pm_local_variable_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, uint32_t depth);

/**
 * Allocate and initialize a new LocalVariableTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param depth The depth field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_target_node_t * pm_local_variable_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, uint32_t depth);

/**
 * Allocate and initialize a new LocalVariableWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name of the local variable, which is an [identifier](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#identifiers).
 * @param depth The number of semantic scopes we have to traverse to find the declaration of this variable.
 * @param name_loc The Location of the variable name.
 * @param value The value to write to the local variable. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`=\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_local_variable_write_node_t * pm_local_variable_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, uint32_t depth, pm_location_t name_loc, struct pm_node *value, pm_location_t operator_loc);

/**
 * Allocate and initialize a new MatchLastLineNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param content_loc The content_loc field.
 * @param closing_loc The closing_loc field.
 * @param unescaped The unescaped field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_match_last_line_node_t * pm_match_last_line_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_location_t content_loc, pm_location_t closing_loc, pm_string_t unescaped);

/**
 * Allocate and initialize a new MatchPredicateNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value The value field.
 * @param pattern The pattern field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_match_predicate_node_t * pm_match_predicate_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *value, struct pm_node *pattern, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new MatchRequiredNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param value Represents the left\-hand side of the operator.
 * @param pattern Represents the right\-hand side of the operator. The type of the node depends on the expression.
 * @param operator_loc The Location of the operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_match_required_node_t * pm_match_required_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *value, struct pm_node *pattern, pm_location_t operator_loc);

/**
 * Allocate and initialize a new MatchWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param call The call field.
 * @param targets The targets field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_match_write_node_t * pm_match_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_call_node *call, pm_node_list_t targets);

/**
 * Allocate and initialize a new ModuleNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The locals field.
 * @param module_keyword_loc The module_keyword_loc field.
 * @param constant_path The constant_path field.
 * @param body The body field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_module_node_t * pm_module_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, pm_location_t module_keyword_loc, struct pm_node *constant_path, struct pm_node *body, pm_location_t end_keyword_loc, pm_constant_id_t name);

/**
 * Allocate and initialize a new MultiTargetNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param lefts Represents the targets expressions before a splat node.
 * @param rest Represents a splat node in the target expression.
 * @param rights Represents the targets expressions after a splat node.
 * @param lparen_loc The Location of the opening parenthesis.
 * @param rparen_loc The Location of the closing parenthesis.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_multi_target_node_t * pm_multi_target_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t lefts, struct pm_node *rest, pm_node_list_t rights, pm_location_t lparen_loc, pm_location_t rparen_loc);

/**
 * Allocate and initialize a new MultiWriteNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param lefts Represents the targets expressions before a splat node.
 * @param rest Represents a splat node in the target expression.
 * @param rights Represents the targets expressions after a splat node.
 * @param lparen_loc The Location of the opening parenthesis.
 * @param rparen_loc The Location of the closing parenthesis.
 * @param operator_loc The Location of the operator.
 * @param value The value to write to the targets. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_multi_write_node_t * pm_multi_write_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t lefts, struct pm_node *rest, pm_node_list_t rights, pm_location_t lparen_loc, pm_location_t rparen_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new NextNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param arguments The arguments field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_next_node_t * pm_next_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_arguments_node *arguments, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new NilNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_nil_node_t * pm_nil_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new NoBlockParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param operator_loc The operator_loc field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_no_block_parameter_node_t * pm_no_block_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t operator_loc, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new NoKeywordsParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param operator_loc The operator_loc field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_no_keywords_parameter_node_t * pm_no_keywords_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t operator_loc, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new NumberedParametersNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param maximum The maximum field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_numbered_parameters_node_t * pm_numbered_parameters_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, uint8_t maximum);

/**
 * Allocate and initialize a new NumberedReferenceReadNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param number The (1\-indexed, from the left) number of the capture group. Numbered references that are too large result in this value being \`0\`.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_numbered_reference_read_node_t * pm_numbered_reference_read_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, uint32_t number);

/**
 * Allocate and initialize a new OptionalKeywordParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_optional_keyword_parameter_node_t * pm_optional_keyword_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, struct pm_node *value);

/**
 * Allocate and initialize a new OptionalParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @param value The value field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_optional_parameter_node_t * pm_optional_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc, struct pm_node *value);

/**
 * Allocate and initialize a new OrNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param left Represents the left side of the expression. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param right Represents the right side of the expression.
 * @param operator_loc The Location of the \`or\` keyword or the \`||\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_or_node_t * pm_or_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *left, struct pm_node *right, pm_location_t operator_loc);

/**
 * Allocate and initialize a new ParametersNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param requireds The requireds field.
 * @param optionals The optionals field.
 * @param rest The rest field.
 * @param posts The posts field.
 * @param keywords The keywords field.
 * @param keyword_rest The keyword_rest field.
 * @param block The block field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_parameters_node_t * pm_parameters_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t requireds, pm_node_list_t optionals, struct pm_node *rest, pm_node_list_t posts, pm_node_list_t keywords, struct pm_node *keyword_rest, struct pm_node *block);

/**
 * Allocate and initialize a new ParenthesesNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param body The body field.
 * @param opening_loc The opening_loc field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_parentheses_node_t * pm_parentheses_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *body, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new PinnedExpressionNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param expression The expression used in the pinned expression
 * @param operator_loc The Location of the \`^\` operator
 * @param lparen_loc The Location of the opening parenthesis.
 * @param rparen_loc The Location of the closing parenthesis.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_pinned_expression_node_t * pm_pinned_expression_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *expression, pm_location_t operator_loc, pm_location_t lparen_loc, pm_location_t rparen_loc);

/**
 * Allocate and initialize a new PinnedVariableNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param variable The variable used in the pinned expression
 * @param operator_loc The Location of the \`^\` operator
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_pinned_variable_node_t * pm_pinned_variable_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *variable, pm_location_t operator_loc);

/**
 * Allocate and initialize a new PostExecutionNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param statements The statements field.
 * @param keyword_loc The keyword_loc field.
 * @param opening_loc The opening_loc field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_post_execution_node_t * pm_post_execution_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_statements_node *statements, pm_location_t keyword_loc, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new PreExecutionNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param statements The statements field.
 * @param keyword_loc The keyword_loc field.
 * @param opening_loc The opening_loc field.
 * @param closing_loc The closing_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_pre_execution_node_t * pm_pre_execution_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_statements_node *statements, pm_location_t keyword_loc, pm_location_t opening_loc, pm_location_t closing_loc);

/**
 * Allocate and initialize a new ProgramNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The locals field.
 * @param statements The statements field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_program_node_t * pm_program_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, struct pm_statements_node *statements);

/**
 * Allocate and initialize a new RangeNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param left The left\-hand side of the range, if present. It can be either \`nil\` or any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param right The right\-hand side of the range, if present. It can be either \`nil\` or any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param operator_loc The Location of the \`..\` or \`...\` operator.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_range_node_t * pm_range_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *left, struct pm_node *right, pm_location_t operator_loc);

/**
 * Allocate and initialize a new RationalNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param numerator The numerator of the rational number.
 * @param denominator The denominator of the rational number.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_rational_node_t * pm_rational_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_integer_t numerator, pm_integer_t denominator);

/**
 * Allocate and initialize a new RedoNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_redo_node_t * pm_redo_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new RegularExpressionNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param content_loc The content_loc field.
 * @param closing_loc The closing_loc field.
 * @param unescaped The unescaped field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_regular_expression_node_t * pm_regular_expression_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_location_t content_loc, pm_location_t closing_loc, pm_string_t unescaped);

/**
 * Allocate and initialize a new RequiredKeywordParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_required_keyword_parameter_node_t * pm_required_keyword_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc);

/**
 * Allocate and initialize a new RequiredParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_required_parameter_node_t * pm_required_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name);

/**
 * Allocate and initialize a new RescueModifierNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param expression The expression field.
 * @param keyword_loc The keyword_loc field.
 * @param rescue_expression The rescue_expression field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_rescue_modifier_node_t * pm_rescue_modifier_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *expression, pm_location_t keyword_loc, struct pm_node *rescue_expression);

/**
 * Allocate and initialize a new RescueNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param keyword_loc The keyword_loc field.
 * @param exceptions The exceptions field.
 * @param operator_loc The operator_loc field.
 * @param reference The reference field.
 * @param then_keyword_loc The then_keyword_loc field.
 * @param statements The statements field.
 * @param subsequent The subsequent field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_rescue_node_t * pm_rescue_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t keyword_loc, pm_node_list_t exceptions, pm_location_t operator_loc, struct pm_node *reference, pm_location_t then_keyword_loc, struct pm_statements_node *statements, struct pm_rescue_node *subsequent);

/**
 * Allocate and initialize a new RestParameterNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param name The name field.
 * @param name_loc The name_loc field.
 * @param operator_loc The operator_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_rest_parameter_node_t * pm_rest_parameter_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_t name, pm_location_t name_loc, pm_location_t operator_loc);

/**
 * Allocate and initialize a new RetryNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_retry_node_t * pm_retry_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new ReturnNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param keyword_loc The keyword_loc field.
 * @param arguments The arguments field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_return_node_t * pm_return_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t keyword_loc, struct pm_arguments_node *arguments);

/**
 * Allocate and initialize a new SelfNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_self_node_t * pm_self_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new ShareableConstantNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param write The constant write that should be modified with the shareability state.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_shareable_constant_node_t * pm_shareable_constant_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, struct pm_node *write);

/**
 * Allocate and initialize a new SingletonClassNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param locals The locals field.
 * @param class_keyword_loc The class_keyword_loc field.
 * @param operator_loc The operator_loc field.
 * @param expression The expression field.
 * @param body The body field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_singleton_class_node_t * pm_singleton_class_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_constant_id_list_t locals, pm_location_t class_keyword_loc, pm_location_t operator_loc, struct pm_node *expression, struct pm_node *body, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new SourceEncodingNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_source_encoding_node_t * pm_source_encoding_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new SourceFileNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param filepath Represents the file path being parsed. This corresponds directly to the \`filepath\` option given to the various \`Prism.parse\*\` APIs.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_source_file_node_t * pm_source_file_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_string_t filepath);

/**
 * Allocate and initialize a new SourceLineNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_source_line_node_t * pm_source_line_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new SplatNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param operator_loc The operator_loc field.
 * @param expression The expression field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_splat_node_t * pm_splat_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t operator_loc, struct pm_node *expression);

/**
 * Allocate and initialize a new StatementsNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param body The body field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_statements_node_t * pm_statements_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t body);

/**
 * Allocate and initialize a new StringNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param content_loc The content_loc field.
 * @param closing_loc The closing_loc field.
 * @param unescaped The unescaped field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_string_node_t * pm_string_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_location_t content_loc, pm_location_t closing_loc, pm_string_t unescaped);

/**
 * Allocate and initialize a new SuperNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param keyword_loc The keyword_loc field.
 * @param lparen_loc The lparen_loc field.
 * @param arguments Can be only \`nil\` when there are empty parentheses, like \`super()\`.
 * @param rparen_loc The rparen_loc field.
 * @param block The block field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_super_node_t * pm_super_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t keyword_loc, pm_location_t lparen_loc, struct pm_arguments_node *arguments, pm_location_t rparen_loc, struct pm_node *block);

/**
 * Allocate and initialize a new SymbolNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param content_loc The content_loc field.
 * @param closing_loc The closing_loc field.
 * @param unescaped The unescaped field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_symbol_node_t * pm_symbol_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_location_t content_loc, pm_location_t closing_loc, pm_string_t unescaped);

/**
 * Allocate and initialize a new TrueNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_true_node_t * pm_true_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location);

/**
 * Allocate and initialize a new UndefNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param names The names field.
 * @param keyword_loc The keyword_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_undef_node_t * pm_undef_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_node_list_t names, pm_location_t keyword_loc);

/**
 * Allocate and initialize a new UnlessNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param unless_keyword_loc The Location of the \`unless\` keyword.
 * @param predicate The condition to be evaluated for the unless expression. It can be any [non\-void expression](https://github.com/ruby/prism/blob/main/docs/parsing\_rules.md\#non\-void\-expression).
 * @param then_keyword_loc The Location of the \`then\` keyword, if present.
 * @param statements The body of statements that will executed if the unless condition is
 * @param else_clause The else clause of the unless expression, if present.
 * @param end_keyword_loc The Location of the \`end\` keyword, if present.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_unless_node_t * pm_unless_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t unless_keyword_loc, struct pm_node *predicate, pm_location_t then_keyword_loc, struct pm_statements_node *statements, struct pm_else_node *else_clause, pm_location_t end_keyword_loc);

/**
 * Allocate and initialize a new UntilNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param until_keyword_loc The until_keyword_loc field.
 * @param do_keyword_loc The do_keyword_loc field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @param predicate The predicate field.
 * @param statements The statements field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_until_node_t * pm_until_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t until_keyword_loc, pm_location_t do_keyword_loc, pm_location_t end_keyword_loc, struct pm_node *predicate, struct pm_statements_node *statements);

/**
 * Allocate and initialize a new WhenNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param when_keyword_loc The when_keyword_loc field.
 * @param conditions The conditions field.
 * @param then_keyword_loc The then_keyword_loc field.
 * @param statements The statements field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_when_node_t * pm_when_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t when_keyword_loc, pm_node_list_t conditions, pm_location_t then_keyword_loc, struct pm_statements_node *statements);

/**
 * Allocate and initialize a new WhileNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param while_keyword_loc The while_keyword_loc field.
 * @param do_keyword_loc The do_keyword_loc field.
 * @param end_keyword_loc The end_keyword_loc field.
 * @param predicate The predicate field.
 * @param statements The statements field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_while_node_t * pm_while_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t while_keyword_loc, pm_location_t do_keyword_loc, pm_location_t end_keyword_loc, struct pm_node *predicate, struct pm_statements_node *statements);

/**
 * Allocate and initialize a new XStringNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param opening_loc The opening_loc field.
 * @param content_loc The content_loc field.
 * @param closing_loc The closing_loc field.
 * @param unescaped The unescaped field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_x_string_node_t * pm_x_string_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t opening_loc, pm_location_t content_loc, pm_location_t closing_loc, pm_string_t unescaped);

/**
 * Allocate and initialize a new YieldNode node.
 *
 * @param arena The arena to allocate from.
 * @param node_id The unique identifier for this node.
 * @param flags The flags for this node.
 * @param location The location of this node in the source.
 * @param keyword_loc The keyword_loc field.
 * @param lparen_loc The lparen_loc field.
 * @param arguments The arguments field.
 * @param rparen_loc The rparen_loc field.
 * @returns The newly allocated and initialized node.
 */
PRISM_EXPORTED_FUNCTION pm_yield_node_t * pm_yield_node_new(pm_arena_t *arena, uint32_t node_id, pm_node_flags_t flags, pm_location_t location, pm_location_t keyword_loc, pm_location_t lparen_loc, struct pm_arguments_node *arguments, pm_location_t rparen_loc);

/**
 * When we're serializing to Java, we want to skip serializing the location
 * fields as they won't be used by JRuby or TruffleRuby. This boolean allows us
 * to specify that through the environment. It will never be true except for in
 * those build systems.
 */
#define PRISM_SERIALIZE_ONLY_SEMANTICS_FIELDS 0

#ifdef __cplusplus
}
#endif



/* ======== prism/buffer.h (inlined) ======== */
/**
 * @file buffer.h
 *
 * A wrapper around a contiguous block of allocated memory.
 */
#define PRISM_BUFFER_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A wrapper around a contiguous block of allocated memory.
 */
typedef struct pm_buffer_t pm_buffer_t;

/**
 * Allocate and initialize a new buffer. If the buffer cannot be allocated, this
 * function will abort the process.
 *
 * @returns A pointer to the initialized buffer. The caller is responsible for
 *     freeing the buffer with pm_buffer_free.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_buffer_t * pm_buffer_new(void);

/**
 * Free both the memory held by the buffer and the buffer itself.
 *
 * @param buffer The buffer to free.
 */
PRISM_EXPORTED_FUNCTION void pm_buffer_free(pm_buffer_t *buffer) PRISM_NONNULL(1);

/**
 * Return the value of the buffer.
 *
 * @param buffer The buffer to get the value of.
 * @returns The value of the buffer.
 */
PRISM_EXPORTED_FUNCTION char * pm_buffer_value(const pm_buffer_t *buffer) PRISM_NONNULL(1);

/**
 * Return the length of the buffer.
 *
 * @param buffer The buffer to get the length of.
 * @returns The length of the buffer.
 */
PRISM_EXPORTED_FUNCTION size_t pm_buffer_length(const pm_buffer_t *buffer) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/diagnostic.h (inlined) ======== */
/**
 * @file diagnostic.h
 *
 * A list of diagnostics generated during parsing.
 */
#define PRISM_DIAGNOSTIC_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * An opaque pointer to a diagnostic generated during parsing.
 */
typedef struct pm_diagnostic_t pm_diagnostic_t;

/**
 * The levels of errors generated during parsing.
 */
typedef enum {
    /** For errors that should raise a syntax error. */
    PM_ERROR_LEVEL_SYNTAX = 0,

    /** For errors that should raise an argument error. */
    PM_ERROR_LEVEL_ARGUMENT = 1,

    /** For errors that should raise a load error. */
    PM_ERROR_LEVEL_LOAD = 2
} pm_error_level_t;

/**
 * The levels of warnings generated during parsing.
 */
typedef enum {
    /** For warnings which should be emitted if $VERBOSE != nil. */
    PM_WARNING_LEVEL_DEFAULT = 0,

    /** For warnings which should be emitted if $VERBOSE == true. */
    PM_WARNING_LEVEL_VERBOSE = 1
} pm_warning_level_t;

/**
 * Get the type of the given diagnostic.
 *
 * @param diagnostic The diagnostic to get the type of.
 * @returns The type of the given diagnostic. Note that this is a string
 *     representation of an internal ID, and is not meant to be relied upon as a
 *     stable identifier for the diagnostic. We do not guarantee that these will
 *     not change in the future. This is meant to be used for debugging and
 *     error reporting purposes, and not for programmatic checks.
 */
PRISM_EXPORTED_FUNCTION const char * pm_diagnostic_type(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

/**
 * Get the location of the given diagnostic.
 *
 * @param diagnostic The diagnostic to get the location of.
 * @returns The location of the given diagnostic.
 */
PRISM_EXPORTED_FUNCTION pm_location_t pm_diagnostic_location(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

/**
 * Get the message of the given diagnostic.
 *
 * @param diagnostic The diagnostic to get the message of.
 * @returns The message of the given diagnostic.
 */
PRISM_EXPORTED_FUNCTION const char * pm_diagnostic_message(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

/**
 * Get the error level associated with the given diagnostic.
 *
 * @param diagnostic The diagnostic to get the error level of.
 * @returns The error level of the given diagnostic. If the diagnostic was a
 *     warning, or is in any way not an error, then the return value is
 *     undefined and should not be relied upon.
 */
PRISM_EXPORTED_FUNCTION pm_error_level_t pm_diagnostic_error_level(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

/**
 * Get the warning level associated with the given diagnostic.
 *
 * @param diagnostic The diagnostic to get the warning level of.
 * @returns The warning level of the given diagnostic. If the diagnostic was an
 *     error, or is in any way not a warning, then the return value is
 *     undefined and should not be relied upon.
 */
PRISM_EXPORTED_FUNCTION pm_warning_level_t pm_diagnostic_warning_level(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

/**
 * Get the diagnostic that follows the given diagnostic among the errors or the
 * warnings of the parser that produced it.
 *
 * @param diagnostic The diagnostic to get the successor of.
 * @returns The next diagnostic of the same kind, or NULL if the given
 *     diagnostic is the last one.
 */
PRISM_EXPORTED_FUNCTION const pm_diagnostic_t * pm_diagnostic_next(const pm_diagnostic_t *diagnostic) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/errors_format.h (inlined) ======== */
/**
 * @file errors_format.h
 *
 * A function for formatting the errors in a parser into a buffer.
 */
#define PRISM_ERRORS_FORMAT_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/buffer.h" - in amalgam
// #include "prism/diagnostic.h" - in amalgam

/* ======== prism/parser.h (inlined) ======== */
/**
 * @file parser.h
 *
 * The parser used to parse Ruby source.
 */
#define PRISM_PARSER_H

// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam

/* ======== prism/comments.h (inlined) ======== */
/**
 * @file comments.h
 *
 * Types and functions related to comments found during parsing.
 */
#define PRISM_COMMENTS_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** This is the type of a comment that we've found while parsing. */
typedef enum {
    PM_COMMENT_INLINE,
    PM_COMMENT_EMBDOC
} pm_comment_type_t;

/** An opaque pointer to a comment found while parsing. */
typedef struct pm_comment_t pm_comment_t;

/**
 * The comments owned by a node, as a slice of the comment attachments of the
 * parser that produced it.
 */
typedef struct {
    /** The index of the first attachment owned by the node. */
    uint32_t index;

    /** The number of attachments owned by the node. */
    uint32_t length;
} pm_comment_range_t;

/**
 * Returns the location associated with the given comment.
 *
 * @param comment the comment whose location we want to get
 * @returns the location associated with the given comment
 */
PRISM_EXPORTED_FUNCTION pm_location_t pm_comment_location(const pm_comment_t *comment) PRISM_NONNULL(1);

/**
 * Returns the type associated with the given comment.
 *
 * @param comment the comment whose type we want to get
 * @returns the type associated with the given comment. This can either be
 *     PM_COMMENT_INLINE or PM_COMMENT_EMBDOC.
 */
PRISM_EXPORTED_FUNCTION pm_comment_type_t pm_comment_type(const pm_comment_t *comment) PRISM_NONNULL(1);

/**
 * Returns the comment that follows the given comment among the comments
 * associated with the parser that found it.
 *
 * @param comment the comment whose successor we want to get
 * @returns the next comment, or NULL if the given comment is the last one
 */
PRISM_EXPORTED_FUNCTION const pm_comment_t * pm_comment_next(const pm_comment_t *comment) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif


// #include "prism/diagnostic.h" - in amalgam

/* ======== prism/line_offset_list.h (inlined) ======== */
/**
 * @file line_offset_list.h
 *
 * A list of byte offsets of newlines in a string.
 *
 * When compiling the syntax tree, it's necessary to know the line and column
 * of many nodes. This is necessary to support things like error messages,
 * tracepoints, etc.
 *
 * It's possible that we could store the start line, start column, end line, and
 * end column on every node in addition to the offsets that we already store,
 * but that would be quite a lot of memory overhead.
 */
#define PRISM_LINE_OFFSET_LIST_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A list of offsets of the start of lines in a string. The offsets are assumed
 * to be sorted/inserted in ascending order.
 */
typedef struct {
    /** The number of offsets in the list. */
    size_t size;

    /** The capacity of the list that has been allocated. */
    size_t capacity;

    /** The list of offsets. */
    uint32_t *offsets;
} pm_line_offset_list_t;

/**
 * A line and column in a string.
 */
typedef struct {
    /** The line number. */
    int32_t line;

    /** The column in bytes. */
    uint32_t column;
} pm_line_column_t;

/**
 * Returns the line and column of the given offset. If the offset is not in the
 * list, the line and column of the closest offset less than the given offset
 * are returned.
 *
 * @param list The list to search.
 * @param cursor The offset to search for.
 * @param start_line The line to start counting from.
 * @returns The line and column of the given offset.
 */
PRISM_EXPORTED_FUNCTION pm_line_column_t pm_line_offset_list_line_column(const pm_line_offset_list_t *list, uint32_t cursor, int32_t start_line) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/magic_comments.h (inlined) ======== */
/**
 * @file magic_comments.h
 *
 * Types and functions related to magic comments found during parsing.
 */
#define PRISM_MAGIC_COMMENTS_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** An opaque pointer to a magic comment found while parsing. */
typedef struct pm_magic_comment_t pm_magic_comment_t;

/**
 * Returns the location of the key associated with the given magic comment.
 *
 * @param magic_comment the magic comment whose key location we want to get
 * @returns the location of the key associated with the given magic comment
 */
PRISM_EXPORTED_FUNCTION pm_location_t pm_magic_comment_key(const pm_magic_comment_t *magic_comment) PRISM_NONNULL(1);

/**
 * Returns the location of the value associated with the given magic comment.
 *
 * @param magic_comment the magic comment whose value location we want to get
 * @returns the location of the value associated with the given magic comment
 */
PRISM_EXPORTED_FUNCTION pm_location_t pm_magic_comment_value(const pm_magic_comment_t *magic_comment) PRISM_NONNULL(1);

/**
 * Returns the magic comment that follows the given magic comment among the
 * magic comments associated with the parser that found it.
 *
 * @param magic_comment the magic comment whose successor we want to get
 * @returns the next magic comment, or NULL if the given magic comment is the
 *     last one
 */
PRISM_EXPORTED_FUNCTION const pm_magic_comment_t * pm_magic_comment_next(const pm_magic_comment_t *magic_comment) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/options.h (inlined) ======== */
/**
 * @file options.h
 *
 * The options that can be passed to parsing.
 */
#define PRISM_OPTIONS_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/stringy.h" - in amalgam

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * A scope of locals surrounding the code that is being parsed.
 */
typedef struct pm_options_scope_t pm_options_scope_t;

/**
 * The options that can be passed to the parser.
 */
typedef struct pm_options_t pm_options_t;

/**
 * String literals should not be frozen.
 */
#define PM_OPTIONS_FROZEN_STRING_LITERAL_DISABLED   ((int8_t) -1)

/**
 * String literals may be frozen or mutable depending on the implementation
 * default.
 */
#define PM_OPTIONS_FROZEN_STRING_LITERAL_UNSET      ((int8_t)  0)

/**
 * String literals should be made frozen.
 */
#define PM_OPTIONS_FROZEN_STRING_LITERAL_ENABLED    ((int8_t)  1)

/** The default value for parameters. */
static const uint8_t PM_OPTIONS_SCOPE_FORWARDING_NONE = 0x0;

/** When the scope is forwarding with the * parameter. */
static const uint8_t PM_OPTIONS_SCOPE_FORWARDING_POSITIONALS = 0x1;

/** When the scope is forwarding with the ** parameter. */
static const uint8_t PM_OPTIONS_SCOPE_FORWARDING_KEYWORDS = 0x2;

/** When the scope is forwarding with the & parameter. */
static const uint8_t PM_OPTIONS_SCOPE_FORWARDING_BLOCK = 0x4;

/** When the scope is forwarding with the ... parameter. */
static const uint8_t PM_OPTIONS_SCOPE_FORWARDING_ALL = 0x8;

/**
 * The callback called when additional switches are found in a shebang comment
 * that need to be processed by the runtime.
 *
 * @param options The options struct that may be updated by this callback.
 *   Certain fields will be checked for changes, specifically encoding,
 *   command_line, and frozen_string_literal.
 * @param source The source of the shebang comment.
 * @param length The length of the source.
 * @param shebang_callback_data Any additional data that should be passed along
 *   to the callback.
 */
typedef void (*pm_options_shebang_callback_t)(pm_options_t *options, const uint8_t *source, size_t length, void *shebang_callback_data);

/**
 * A bit representing whether or not the command line -a option was set. -a
 * splits the input line $_ into $F.
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_A = 0x1;

/**
 * A bit representing whether or not the command line -e option was set. -e
 * allow the user to specify a script to be executed. This is necessary for
 * prism to know because certain warnings are not generated when -e is used.
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_E = 0x2;

/**
 * A bit representing whether or not the command line -l option was set. -l
 * chomps the input line by default.
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_L = 0x4;

/**
 * A bit representing whether or not the command line -n option was set. -n
 * wraps the script in a while gets loop.
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_N = 0x8;

/**
 * A bit representing whether or not the command line -p option was set. -p
 * prints the value of $_ at the end of each loop.
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_P = 0x10;

/**
 * A bit representing whether or not the command line -x option was set. -x
 * searches the input file for a shebang that includes "ruby".
 */
static const uint8_t PM_OPTIONS_COMMAND_LINE_X = 0x20;

/**
 * Allocate a new options struct. If the options struct cannot be allocated,
 * this function aborts the process.
 *
 * @returns A new options struct with default values. It is the responsibility
 *     of the caller to free this struct using pm_options_free().
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_options_t * pm_options_new(void);

/**
 * Free both the held memory of the given options struct and the struct itself.
 *
 * @param options The options struct to free.
 */
PRISM_EXPORTED_FUNCTION void pm_options_free(pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the shebang callback option on the given options struct.
 *
 * @param options The options struct to set the shebang callback on.
 * @param shebang_callback The shebang callback to set.
 * @param shebang_callback_data Any additional data that should be passed along
 *   to the callback.
 */
PRISM_EXPORTED_FUNCTION void pm_options_shebang_callback_set(pm_options_t *options, pm_options_shebang_callback_t shebang_callback, void *shebang_callback_data) PRISM_NONNULL(1);

/**
 * Get the filepath option on the given options struct.
 *
 * @param options The options struct to get the filepath from.
 * @returns The filepath.
 */
PRISM_EXPORTED_FUNCTION const pm_string_t * pm_options_filepath(const pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the filepath option on the given options struct.
 *
 * @param options The options struct to set the filepath on.
 * @param filepath The filepath to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_filepath_set(pm_options_t *options, const char *filepath) PRISM_NONNULL(1);

/**
 * Set the line option on the given options struct.
 *
 * @param options The options struct to set the line on.
 * @param line The line to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_line_set(pm_options_t *options, int32_t line) PRISM_NONNULL(1);

/**
 * Set the encoding option on the given options struct.
 *
 * @param options The options struct to set the encoding on.
 * @param encoding The encoding to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_encoding_set(pm_options_t *options, const char *encoding) PRISM_NONNULL(1);

/**
 * Set the encoding_locked option on the given options struct.
 *
 * @param options The options struct to set the encoding_locked value on.
 * @param encoding_locked The encoding_locked value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_encoding_locked_set(pm_options_t *options, bool encoding_locked) PRISM_NONNULL(1);

/**
 * Set the frozen string literal option on the given options struct.
 *
 * @param options The options struct to set the frozen string literal value on.
 * @param frozen_string_literal The frozen string literal value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_frozen_string_literal_set(pm_options_t *options, bool frozen_string_literal) PRISM_NONNULL(1);

/**
 * Sets the command line option on the given options struct.
 *
 * @param options The options struct to set the command line option on.
 * @param command_line The command_line value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_command_line_set(pm_options_t *options, uint8_t command_line) PRISM_NONNULL(1);

/**
 * Set the version option on the given options struct by parsing the given
 * string. If the string contains an invalid option, this returns false.
 * Otherwise, it returns true.
 *
 * @param options The options struct to set the version on.
 * @param version The version to set.
 * @param length The length of the version string.
 * @returns Whether or not the version was parsed successfully.
 */
PRISM_EXPORTED_FUNCTION bool pm_options_version_set(pm_options_t *options, const char *version, size_t length) PRISM_NONNULL(1);

/**
 * Set the version option on the given options struct to the lowest version of
 * Ruby that prism supports.
 *
 * @param options The options struct to set the version on.
 */
PRISM_EXPORTED_FUNCTION void pm_options_version_set_lowest(pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the version option on the given options struct to the highest version of
 * Ruby that prism supports.
 *
 * @param options The options struct to set the version on.
 */
PRISM_EXPORTED_FUNCTION void pm_options_version_set_highest(pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the main script option on the given options struct.
 *
 * @param options The options struct to set the main script value on.
 * @param main_script The main script value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_main_script_set(pm_options_t *options, bool main_script) PRISM_NONNULL(1);

/**
 * Set the partial script option on the given options struct.
 *
 * @param options The options struct to set the partial script value on.
 * @param partial_script The partial script value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_partial_script_set(pm_options_t *options, bool partial_script) PRISM_NONNULL(1);

/**
 * Get the freeze option on the given options struct.
 *
 * @param options The options struct to get the freeze value from.
 * @returns The freeze value.
 */
PRISM_EXPORTED_FUNCTION bool pm_options_freeze(const pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the freeze option on the given options struct.
 *
 * @param options The options struct to set the freeze value on.
 * @param freeze The freeze value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_freeze_set(pm_options_t *options, bool freeze) PRISM_NONNULL(1);

/**
 * Get the attach_comments option on the given options struct.
 *
 * @param options The options struct to get the attach_comments value from.
 * @returns The attach_comments value.
 */
PRISM_EXPORTED_FUNCTION bool pm_options_attach_comments(const pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the attach_comments option on the given options struct. When this is
 * set, the parser's comment list is sorted by start offset after parsing and
 * every comment is assigned an owning node. Without it, comments are left in
 * the order they were lexed and no nodes own any comments.
 *
 * @param options The options struct to set the attach_comments value on.
 * @param attach_comments The attach_comments value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_attach_comments_set(pm_options_t *options, bool attach_comments) PRISM_NONNULL(1);

/**
 * Get the raise_error option on the given options struct.
 *
 * @param options The options struct to get the raise_error value from.
 * @returns The raise_error value.
 */
PRISM_EXPORTED_FUNCTION uint8_t pm_options_raise_error(const pm_options_t *options) PRISM_NONNULL(1);

/**
 * Set the raise_error option on the given options struct.
 *
 * @param options The options struct to set the raise_error value on.
 * @param raise_error The raise_error value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_raise_error_set(pm_options_t *options, uint8_t raise_error) PRISM_NONNULL(1);

/**
 * Allocate and zero out the scopes array on the given options struct.
 *
 * @param options The options struct to initialize the scopes array on.
 * @param scopes_count The number of scopes to allocate.
 * @returns Whether or not the scopes array was initialized successfully.
 */
PRISM_EXPORTED_FUNCTION bool pm_options_scopes_init(pm_options_t *options, size_t scopes_count) PRISM_NONNULL(1);

/**
 * Return a constant pointer to the scope at the given index within the given
 * options.
 *
 * @param options The options struct to get the scope from.
 * @param index The index of the scope to get.
 * @returns A constant pointer to the scope at the given index.
 */
PRISM_EXPORTED_FUNCTION const pm_options_scope_t * pm_options_scope(const pm_options_t *options, size_t index) PRISM_NONNULL(1);

/**
 * Return a mutable pointer to the scope at the given index within the given
 * options.
 *
 * @param options The options struct to get the scope from.
 * @param index The index of the scope to get.
 * @returns A mutable pointer to the scope at the given index.
 */
PRISM_EXPORTED_FUNCTION pm_options_scope_t * pm_options_scope_mut(pm_options_t *options, size_t index) PRISM_NONNULL(1);

/**
 * Create a new options scope struct. This will hold a set of locals that are in
 * scope surrounding the code that is being parsed. If the scope was unable to
 * allocate its locals, this function will abort the process.
 *
 * @param scope The scope struct to initialize.
 * @param locals_count The number of locals to allocate.
 */
PRISM_EXPORTED_FUNCTION void pm_options_scope_init(pm_options_scope_t *scope, size_t locals_count) PRISM_NONNULL(1);

/**
 * Return a constant pointer to the local at the given index within the given
 * scope.
 *
 * @param scope The scope struct to get the local from.
 * @param index The index of the local to get.
 * @returns A constant pointer to the local at the given index.
 */
PRISM_EXPORTED_FUNCTION const pm_string_t * pm_options_scope_local(const pm_options_scope_t *scope, size_t index) PRISM_NONNULL(1);

/**
 * Return a mutable pointer to the local at the given index within the given
 * scope, for setting the local's name with pm_string_init. The parser copies
 * the name when it is created, so its bytes must remain valid until then.
 *
 * @param scope The scope struct to get the local from.
 * @param index The index of the local to get.
 * @returns A mutable pointer to the local at the given index.
 */
PRISM_EXPORTED_FUNCTION pm_string_t * pm_options_scope_local_mut(pm_options_scope_t *scope, size_t index) PRISM_NONNULL(1);

/**
 * Set the forwarding option on the given scope struct.
 *
 * @param scope The scope struct to set the forwarding on.
 * @param forwarding The forwarding value to set.
 */
PRISM_EXPORTED_FUNCTION void pm_options_scope_forwarding_set(pm_options_scope_t *scope, uint8_t forwarding) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



#ifdef __cplusplus
extern "C" {
#endif

/**
 * The parser used to parse Ruby source.
 */
typedef struct pm_parser_t pm_parser_t;

/**
 * Allocate and initialize a parser with the given start and end pointers.
 *
 * @param arena The arena to use for all AST-lifetime allocations. It is caller-
 *     owned and must outlive the parser.
 * @param source The source to parse.
 * @param size The size of the source.
 * @param options The optional options to use when parsing. These options must
 *     live for the whole lifetime of this parser.
 * @returns The initialized parser. It is the responsibility of the caller to
 *     free the parser with `pm_parser_free()`.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_parser_t * pm_parser_new(pm_arena_t *arena, const uint8_t *source, size_t size, const pm_options_t *options) PRISM_NONNULL(1);

/**
 * Free both the memory held by the given parser and the parser itself.
 *
 * @param parser The parser to free.
 */
PRISM_EXPORTED_FUNCTION void pm_parser_free(pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * When the encoding that is being used to parse the source is changed by prism,
 * we provide the ability here to call out to a user-defined function.
 */
typedef void (*pm_encoding_changed_callback_t)(pm_parser_t *parser);

/**
 * This is the callback that is called when a token is lexed. It is passed
 * the opaque data pointer, the parser, and the token that was lexed.
 */
typedef void (*pm_lex_callback_t)(pm_parser_t *parser, pm_token_t *token, void *data);

/**
 * Register a callback that will be called whenever prism changes the encoding
 * it is using to parse based on the magic comment.
 *
 * @param parser The parser to register the callback with.
 * @param callback The callback to register.
 */
PRISM_EXPORTED_FUNCTION void pm_parser_encoding_changed_callback_set(pm_parser_t *parser, pm_encoding_changed_callback_t callback) PRISM_NONNULL(1);

/**
 * Register a callback that will be called whenever a token is lexed.
 *
 * @param parser The parser to register the callback with.
 * @param data The opaque data to pass to the callback when it is called.
 * @param callback The callback to register.
 */
PRISM_EXPORTED_FUNCTION void pm_parser_lex_callback_set(pm_parser_t *parser, pm_lex_callback_t callback, void *data) PRISM_NONNULL(1);

/**
 * Returns the opaque data that is passed to the lex callback when it is called.
 *
 * @param parser The parser whose lex callback data we want to get.
 * @returns The opaque data that is passed to the lex callback when it is called.
 */
PRISM_EXPORTED_FUNCTION void * pm_parser_lex_callback_data(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the raw pointer to the start of the source that is being parsed.
 *
 * @param parser the parser whose start pointer we want to get
 * @returns the raw pointer to the start of the source that is being parsed
 */
PRISM_EXPORTED_FUNCTION const uint8_t * pm_parser_start(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the raw pointer to the end of the source that is being parsed.
 *
 * @param parser the parser whose end pointer we want to get
 * @returns the raw pointer to the end of the source that is being parsed
 */
PRISM_EXPORTED_FUNCTION const uint8_t * pm_parser_end(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the line that the parser was considered to have started on.
 *
 * @param parser the parser whose start line we want to get
 * @returns the line that the parser was considered to have started on
 */
PRISM_EXPORTED_FUNCTION int32_t pm_parser_start_line(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the name of the encoding that is being used to parse the source.
 *
 * @param parser the parser whose encoding name we want to get
 * @returns the name of the encoding that is being used to parse the source
 */
PRISM_EXPORTED_FUNCTION const char * pm_parser_encoding_name(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the width of the character at the given pointer in the encoding that
 * is being used to parse the source.
 *
 * @param parser the parser whose encoding we want to use
 * @param start a pointer to the start of the character
 * @param remaining the number of bytes remaining in the source
 * @returns the width of the character in bytes
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_encoding_char_width(const pm_parser_t *parser, const uint8_t *start, ptrdiff_t remaining) PRISM_NONNULL(1, 2);

/**
 * Returns whether or not the parser is using the US-ASCII encoding.
 *
 * @param parser the parser to check
 * @returns true if the parser is using US-ASCII encoding, false otherwise
 */
PRISM_EXPORTED_FUNCTION bool pm_parser_encoding_us_ascii(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the filepath that is being used to parse the source.
 *
 * @param parser the parser whose filepath we want to get
 * @returns a pointer to the filepath string
 */
PRISM_EXPORTED_FUNCTION const pm_string_t * pm_parser_filepath(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Find a constant in the parser's constant pool. Returns the id of the
 * constant, or 0 if the constant is not found.
 *
 * @param parser the parser whose constant pool we want to search
 * @param start a pointer to the start of the string to search for
 * @param length the length of the string to search for
 * @returns the id of the constant, or 0 if the constant is not found
 */
PRISM_EXPORTED_FUNCTION pm_constant_id_t pm_parser_constant_find(const pm_parser_t *parser, const uint8_t *start, size_t length) PRISM_NONNULL(1, 2);

/**
 * Add a constant to the parser's constant pool, for naming a node that was not
 * parsed from the source. If the constant is already in the pool, its existing
 * id is returned. Otherwise the parser copies the bytes, so they only need to
 * remain valid for the duration of the call.
 *
 * Adding a constant makes the pool larger, so a cache with one entry per
 * constant built beforehand from pm_parser_constants_size and
 * pm_parser_constant_at does not cover it. Build such caches after adding any
 * constants.
 *
 * @param parser the parser whose constant pool we want to add to
 * @param start a pointer to the start of the string to add
 * @param length the length of the string to add
 * @returns the id of the constant
 */
PRISM_EXPORTED_FUNCTION pm_constant_id_t pm_parser_constant_insert(pm_parser_t *parser, const uint8_t *start, size_t length) PRISM_NONNULL(1, 2);

/**
 * Returns the frozen string literal value of the parser, as determined by the
 * frozen_string_literal magic comment or the option set on the parser.
 *
 * @param parser the parser whose frozen string literal value we want to get
 * @returns -1 if disabled, 0 if unset, 1 if enabled
 */
PRISM_EXPORTED_FUNCTION int8_t pm_parser_frozen_string_literal(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the line offsets that are associated with the given parser.
 *
 * @param parser the parser whose line offsets we want to get
 * @returns the line offsets that are associated with the given parser
 */
PRISM_EXPORTED_FUNCTION const pm_line_offset_list_t * pm_parser_line_offsets(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the location of the __DATA__ section that is associated with the
 * given parser.
 *
 * @param parser the parser whose data location we want to get
 * @returns the location of the __DATA__ section that is associated with the
 *     given parser. If it is unset, then the length will be set to 0.
 */
PRISM_EXPORTED_FUNCTION const pm_location_t * pm_parser_data_loc(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the checksum of the source code that was parsed. The data section
 * after an __END__ marker is not code, so the hash covers the source only up to
 * and including the newline that ends the __END__ line. The __END__ marker is
 * only found by parsing, so this must be called after pm_parse.
 *
 * The hash is computed from the source on each call rather than during
 * parsing, so that parses that never ask for it do not pay for it. This
 * requires the source to still be alive, and callers that need the value more
 * than once should keep it.
 *
 * The hash is currently the 64-bit variant of XXH3 with a seed of 0. It is not
 * cryptographic, and the algorithm may change between versions of prism, so
 * hashes should only be compared against other hashes computed by the same
 * version of prism.
 *
 * @param parser the parser whose checksum we want to get
 * @returns the checksum of the source code that was parsed
 */
PRISM_EXPORTED_FUNCTION uint64_t pm_parser_checksum(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns whether the given parser is continuable, meaning that it could become
 * valid if more input were appended, as opposed to being definitively invalid.
 *
 * @param parser the parser whose continuable status we want to get
 * @returns whether the given parser is continuable
 */
PRISM_EXPORTED_FUNCTION bool pm_parser_continuable(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the lex state of the parser. Note that this is an internal detail,
 * and we are purposefully not returning an instance of the internal enum that
 * we use to track this. This is only exposed because we need it for some very
 * niche use cases. Most consumers should avoid this function.
 *
 * @param parser the parser whose lex state we want to get
 * @returns the lex state of the parser
 */
PRISM_EXPORTED_FUNCTION int pm_parser_lex_state(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the number of comments associated with the given parser.
 *
 * @param parser the parser whose comments we want to get the size of
 * @returns the number of comments associated with the given parser
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_comments_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the first comment associated with the given parser. Iterate over the
 * rest with pm_comment_next, as in:
 *
 * ```c
 * for (const pm_comment_t *comment = pm_parser_comments_first(parser); comment != NULL; comment = pm_comment_next(comment)) {
 *     pm_location_t location = pm_comment_location(comment);
 * }
 * ```
 *
 * @param parser the parser whose comments we want to iterate over
 * @returns the first comment, or NULL if there are no comments
 */
PRISM_EXPORTED_FUNCTION const pm_comment_t * pm_parser_comments_first(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the number of comments owned by the given node. This is 0 if the
 * node owns no comments or if the attach_comments option was not set.
 *
 * @param parser the parser that produced the node
 * @param node the node whose comments we want to count
 * @returns the number of comments owned by the given node
 */
PRISM_EXPORTED_FUNCTION uint32_t pm_node_comments_size(const pm_parser_t *parser, const pm_node_t *node) PRISM_NONNULL(1, 2);

/**
 * Returns the comment at the given index among the comments owned by the given
 * node, which are ordered by start offset.
 *
 * @param parser the parser that produced the node
 * @param node the node whose comment we want to get
 * @param index the index of the comment among those owned by the node
 * @returns the comment at the given index, or NULL if the index is out of range
 */
PRISM_EXPORTED_FUNCTION const pm_comment_t * pm_node_comment(const pm_parser_t *parser, const pm_node_t *node, uint32_t index) PRISM_NONNULL(1, 2);

/**
 * Returns the index, among the comments associated with the given parser, of
 * the comment at the given index among the comment attachments. The attachments
 * are every comment, grouped by owning node in order of node id and ordered by
 * start offset within each node, so there are as many attachments as there are
 * comments when the attach_comments option is set.
 *
 * @param parser the parser whose comment attachments we want to read
 * @param index the index of the attachment
 * @returns the index of the comment, or UINT32_MAX if the index is out of range
 *     or the attach_comments option was not set
 */
PRISM_EXPORTED_FUNCTION uint32_t pm_parser_comment_attachment(const pm_parser_t *parser, uint32_t index) PRISM_NONNULL(1);

/**
 * Returns the number of node ids that have a comment range, which is one more
 * than the largest id of a node that owns a comment, or 0 if the
 * attach_comments option was not set or there are no comments.
 *
 * @param parser the parser whose comment ranges we want to count
 * @returns the number of comment ranges
 */
PRISM_EXPORTED_FUNCTION uint32_t pm_parser_comment_ranges_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the range of comment attachments owned by the node with the given id.
 *
 * @param parser the parser that produced the node
 * @param node_id the id of the node
 * @returns the range of attachments owned by the node, whose length is 0 if the
 *     node owns no comments, the node id is out of range, or the
 *     attach_comments option was not set
 */
PRISM_EXPORTED_FUNCTION pm_comment_range_t pm_parser_comment_range(const pm_parser_t *parser, uint32_t node_id) PRISM_NONNULL(1);

/**
 * Returns the number of magic comments associated with the given parser.
 *
 * @param parser the parser whose magic comments we want to get the size of
 * @returns the number of magic comments associated with the given parser
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_magic_comments_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the first magic comment associated with the given parser. Iterate
 * over the rest with pm_magic_comment_next.
 *
 * @param parser the parser whose magic comments we want to iterate over
 * @returns the first magic comment, or NULL if there are no magic comments
 */
PRISM_EXPORTED_FUNCTION const pm_magic_comment_t * pm_parser_magic_comments_first(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the number of errors associated with the given parser.
 *
 * @param parser the parser whose errors we want to get the size of
 * @returns the number of errors associated with the given parser
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_errors_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the number of warnings associated with the given parser.
 *
 * @param parser the parser whose warnings we want to get the size of
 * @returns the number of warnings associated with the given parser
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_warnings_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the first error associated with the given parser. Iterate over the
 * rest with pm_diagnostic_next.
 *
 * @param parser the parser whose errors we want to iterate over
 * @returns the first error, or NULL if there are no errors
 */
PRISM_EXPORTED_FUNCTION const pm_diagnostic_t * pm_parser_errors_first(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the first warning associated with the given parser. Iterate over the
 * rest with pm_diagnostic_next.
 *
 * @param parser the parser whose warnings we want to iterate over
 * @returns the first warning, or NULL if there are no warnings
 */
PRISM_EXPORTED_FUNCTION const pm_diagnostic_t * pm_parser_warnings_first(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the number of constants in the constant pool associated with the
 * given parser.
 *
 * @param parser the parser whose constant pool constants we want to get the
 *     size of
 * @returns the number of constants in the constant pool associated with the
 *     given parser
 */
PRISM_EXPORTED_FUNCTION size_t pm_parser_constants_size(const pm_parser_t *parser) PRISM_NONNULL(1);

/**
 * Returns the constant at the given index in the constant pool associated with
 * the given parser. Together with pm_constant_id_index, this lets a caller
 * build a cache with one entry per constant and then find the entry for any
 * constant id, as in:
 *
 * ```c
 * size_t size = pm_parser_constants_size(parser);
 * for (size_t index = 0; index < size; index++) {
 *     cache[index] = convert(pm_parser_constant_at(parser, index));
 * }
 *
 * value = cache[pm_constant_id_index(constant_id)];
 * ```
 *
 * For any constant id, pm_parser_constant_at(parser,
 * pm_constant_id_index(constant_id)) is pm_parser_constant(parser,
 * constant_id).
 *
 * @param parser the parser whose constant pool we want to look up from
 * @param index the index of the constant, which must be less than
 *     pm_parser_constants_size(parser)
 * @returns a pointer to the constant at the given index
 */
PRISM_EXPORTED_FUNCTION const pm_constant_t * pm_parser_constant_at(const pm_parser_t *parser, size_t index) PRISM_NONNULL(1);

/**
 * Returns a pointer to the constant at the given id in the constant pool
 * associated with the given parser.
 *
 * @param parser the parser whose constant pool we want to look up from
 * @param constant_id the id of the constant to look up. Optional constant
 *     fields on nodes hold 0 when they are absent, which is not a valid id.
 * @returns a pointer to the constant at the given id
 */
PRISM_EXPORTED_FUNCTION const pm_constant_t * pm_parser_constant(const pm_parser_t *parser, pm_constant_id_t constant_id) PRISM_NONNULL(1);

/**
 * Initiate the parser with the given parser.
 *
 * @param parser The parser to use.
 * @returns The AST representing the source.
 */
PRISM_EXPORTED_FUNCTION pm_node_t * pm_parse(pm_parser_t *parser) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



#ifdef __cplusplus
extern "C" {
#endif

/** The type of formatting to use when formatting errors. */
typedef enum {
    /** Format errors in a plain format with no colors or styles. Typically
     * used when outputting to a file or when the output is not a terminal.
     */
    PM_ERRORS_FORMAT_PLAIN = 1,

    /** Format errors in a style format with bold only. Typically used when
     * outputting to a terminal where you do not want colors.
     */
    PM_ERRORS_FORMAT_STYLE = 2,

    /** Format errors in a color format with bold and colors. The default case
     * when outputting on the terminal.
     */
    PM_ERRORS_FORMAT_COLOR = 3
} pm_errors_format_type_t;

/**
 * Format the errors in a parser into a buffer. After return, the buffer will
 * contain the formatted errors and any relevant source snippets if available
 * and possible.
 *
 * @param parser The parser containing the errors to format. Note that the
 *   parser does not need to be fully initialized, but it will need to have
 *   start, end, start_line, encoding, line_offsets, filepath, and error_list
 *   initialized.
 * @param buffer The buffer to format the errors into.
 * @param format_type The type of formatting to use when formatting the errors.
 * @returns The error level of the error with the highest precedence that was
 *   formatted. In practice this means it will be the argument or load error
 *   level if any were found, otherwise it will be the syntax error level.
 *   Callers should raise appropriate error types based on the returned level.
 */
PRISM_EXPORTED_FUNCTION pm_error_level_t pm_errors_format(const pm_parser_t *parser, pm_buffer_t *buffer, pm_errors_format_type_t format_type) PRISM_NONNULL(1, 2);

#ifdef __cplusplus
}
#endif



/* ======== prism/json.h (inlined) ======== */
/**
 * @file json.h
 */
#define PRISM_JSON_H


/* ======== prism/excludes.h (inlined) ======== */
/**
 * @file excludes.h
 *
 * A header file that defines macros to exclude certain features of the prism
 * library. This is useful for reducing the size of the library when certain
 * features are not needed.
 */
#define PRISM_EXCLUDES_H

/**
 * If PRISM_BUILD_MINIMAL is defined, then we're going to define every possible
 * switch that will turn off certain features of prism.
 */
#ifdef PRISM_BUILD_MINIMAL
    /** Exclude the serialization API. */
    #define PRISM_EXCLUDE_SERIALIZATION

    /** Exclude the JSON serialization API. */
    #define PRISM_EXCLUDE_JSON

    /** Exclude the prettyprint API. */
    #define PRISM_EXCLUDE_PRETTYPRINT

    /** Exclude the full set of encodings, using the minimal only. */
    #define PRISM_ENCODING_EXCLUDE_FULL
#endif



/* We optionally support dumping to JSON. For systems that don't want or need
 * this functionality, it can be turned off with the PRISM_EXCLUDE_JSON define.
 */
#ifndef PRISM_EXCLUDE_JSON

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam
// #include "prism/buffer.h" - in amalgam
// #include "prism/parser.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Dump JSON to the given buffer.
 *
 * @param buffer The buffer to serialize to.
 * @param parser The parser that parsed the node.
 * @param node The node to serialize.
 */
PRISM_EXPORTED_FUNCTION void pm_dump_json(pm_buffer_t *buffer, const pm_parser_t *parser, const pm_node_t *node) PRISM_NONNULL(1, 2, 3);

#ifdef __cplusplus
}
#endif

#endif



/* ======== prism/node.h (inlined) ======== */
/**
 * @file node.h
 *
 * Functions related to nodes in the AST.
 */
#define PRISM_NODE_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Loop through each node in the node list, writing each node to the given
 * pm_node_t pointer.
 */
#define PM_NODE_LIST_FOREACH(list, index, node) \
    for (size_t index = 0; index < (list)->size && ((node) = (list)->nodes[index]); index++)

/**
 * Append a node to the end of a node list. If the list is full, its storage is
 * grown by allocating from the given arena, so the arena must live as long as
 * the list does. For a list in a parsed tree, that is the arena that was passed
 * to pm_parser_new.
 *
 * @param arena The arena to allocate the list's storage from.
 * @param list The list to append to.
 * @param node The node to append.
 */
PRISM_EXPORTED_FUNCTION void pm_node_list_append(pm_arena_t *arena, pm_node_list_t *list, pm_node_t *node) PRISM_NONNULL(1, 2, 3);

/**
 * Returns a string representation of the given node type.
 *
 * @param node_type The node type to convert to a string.
 * @returns A string representation of the given node type.
 */
PRISM_EXPORTED_FUNCTION const char * pm_node_type(pm_node_type_t node_type);

/**
 * The value returned by a visitor callback, which determines where the walk
 * goes next.
 */
typedef enum {
    /** Continue the walk without visiting this node's children. */
    PM_VISIT_SKIP,

    /** Continue the walk by visiting this node's children. */
    PM_VISIT_DESCEND,

    /** End the walk without visiting any more nodes. */
    PM_VISIT_STOP
} pm_visit_result_t;

/**
 * A callback that is called for each node visited by pm_visit_node and
 * pm_visit_child_nodes. The data parameter is the opaque pointer that was
 * passed to the function that started the walk.
 */
typedef pm_visit_result_t (*pm_visit_callback_t)(const pm_node_t *node, void *data);

/**
 * Visit each of the nodes in this subtree using the given visitor callback. The
 * callback function will be called for each node in the subtree, and its
 * return value determines whether the walk visits that node's children, skips
 * them, or stops entirely. The data parameter is treated as an opaque pointer
 * and is passed to the visitor callback for consumers to use as they see fit.
 *
 * As an example:
 *
 * ```c
 * #include "prism.h"
 *
 * pm_visit_result_t visit(const pm_node_t *node, void *data) {
 *     size_t *indent = (size_t *) data;
 *     for (size_t i = 0; i < *indent * 2; i++) putc(' ', stdout);
 *     printf("%s\n", pm_node_type(node->type));
 *
 *     size_t next_indent = *indent + 1;
 *     size_t *next_data = &next_indent;
 *     pm_visit_child_nodes(node, visit, next_data);
 *
 *     return PM_VISIT_SKIP;
 * }
 *
 * int main(void) {
 *     const char *source = "1 + 2; 3 + 4";
 *     size_t size = strlen(source);
 *
 *     pm_arena_t *arena = pm_arena_new();
 *     pm_options_t *options = pm_options_new();
 *
 *     pm_parser_t *parser = pm_parser_new(arena, (const uint8_t *) source, size, options);
 *
 *     size_t indent = 0;
 *     pm_node_t *node = pm_parse(parser);
 *
 *     size_t *data = &indent;
 *     pm_visit_node(node, visit, data);
 *
 *     pm_parser_free(parser);
 *     pm_options_free(options);
 *     pm_arena_free(arena);
 *
 *     return EXIT_SUCCESS;
 * }
 * ```
 *
 * @param node The root node to start visiting from.
 * @param visitor The callback to call for each node in the subtree.
 * @param data An opaque pointer that is passed to the visitor callback.
 * @returns false if the visitor stopped the walk by returning PM_VISIT_STOP,
 *     true otherwise.
 */
PRISM_EXPORTED_FUNCTION bool pm_visit_node(const pm_node_t *node, pm_visit_callback_t visitor, void *data) PRISM_NONNULL(1);

/**
 * Visit the children of the given node with the given callback. This is the
 * default behavior for walking the tree that is called from pm_visit_node if
 * the callback returns PM_VISIT_DESCEND.
 *
 * @param node The node to visit the children of.
 * @param visitor The callback to call for each child node.
 * @param data An opaque pointer that is passed to the visitor callback.
 * @returns false if the visitor stopped the walk by returning PM_VISIT_STOP,
 *     true otherwise.
 */
PRISM_EXPORTED_FUNCTION bool pm_visit_child_nodes(const pm_node_t *node, pm_visit_callback_t visitor, void *data) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif


// #include "prism/options.h" - in amalgam
// #include "prism/parser.h" - in amalgam

/* ======== prism/prettyprint.h (inlined) ======== */
/**
 * @file prettyprint.h
 *
 * An AST node pretty-printer.
 */
#define PRISM_PRETTYPRINT_H

// #include "prism/excludes.h" - in amalgam

#ifndef PRISM_EXCLUDE_PRETTYPRINT

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/ast.h" - in amalgam
// #include "prism/buffer.h" - in amalgam
// #include "prism/parser.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Pretty-prints the AST represented by the given node to the given buffer.
 *
 * @param output_buffer The buffer to write the pretty-printed AST to.
 * @param parser The parser that parsed the AST.
 * @param node The root node of the AST to pretty-print.
 */
PRISM_EXPORTED_FUNCTION void pm_prettyprint(pm_buffer_t *output_buffer, const pm_parser_t *parser, const pm_node_t *node) PRISM_NONNULL(1, 2, 3);

#ifdef __cplusplus
}
#endif

#endif



/* ======== prism/serialize.h (inlined) ======== */
/**
 * @file serialize.h
 *
 * The functions related to serializing the AST to a binary format.
 */
#define PRISM_SERIALIZE_H

// #include "prism/excludes.h" - in amalgam

/* We optionally support serializing to a binary string. For systems that do not
 * want or need this functionality, it can be turned off with the
 * PRISM_EXCLUDE_SERIALIZATION define. */
#ifndef PRISM_EXCLUDE_SERIALIZATION

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/buffer.h" - in amalgam
// #include "prism/errors_format.h" - in amalgam
// #include "prism/parser.h" - in amalgam

/* ======== prism/source.h (inlined) ======== */
/**
 * @file source.h
 *
 * An opaque type representing the source code being parsed, regardless of
 * origin (constant memory, file, memory-mapped file, or stream).
 */
#define PRISM_SOURCE_H

// #include "prism/compiler/exported.h" - in amalgam

/* ======== prism/compiler/filesystem.h (inlined) ======== */
/**
 * @file compiler/filesystem.h
 *
 * Platform detection for mmap and filesystem support.
 */
#define PRISM_COMPILER_FILESYSTEM_H

/**
 * In general, libc for embedded systems does not support memory-mapped files.
 * If the target platform is POSIX or Windows, we can map a file in memory and
 * read it in a more efficient manner.
 */
#ifdef _WIN32
#   define PRISM_HAS_MMAP
#else
#   include <unistd.h>
#   ifdef _POSIX_MAPPED_FILES
#       define PRISM_HAS_MMAP
#   endif
#endif

/**
 * If PRISM_HAS_NO_FILESYSTEM is defined, then we want to exclude all filesystem
 * related code from the library. All filesystem related code should be guarded
 * by PRISM_HAS_FILESYSTEM.
 */
#ifndef PRISM_HAS_NO_FILESYSTEM
#   define PRISM_HAS_FILESYSTEM
#endif


// #include "prism/compiler/nodiscard.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * An opaque type representing source code being parsed.
 */
typedef struct pm_source_t pm_source_t;

/**
 * This function is used to retrieve a line of input from a stream. It closely
 * mirrors that of fgets so that fgets can be used as the default
 * implementation.
 *
 * As with fgets, implementations MUST write at most `size` bytes into
 * `string`, including the terminating NUL byte (i.e. at most `size - 1` bytes
 * of data followed by a '\0'). The caller relies on this bound for memory
 * safety, so an implementation that reads from a source which may return more
 * data than requested (for example a multi-byte-aware `gets`) is responsible
 * for clamping the amount it copies. Returns `string`, or NULL on EOF.
 */
typedef char * (pm_source_stream_fgets_t)(char *string, int size, void *stream);

/**
 * This function is used to check whether a stream is at EOF. It closely mirrors
 * that of feof so that feof can be used as the default implementation.
 */
typedef int (pm_source_stream_feof_t)(void *stream);

/**
 * Represents the result of initializing a source from a file.
 */
typedef enum {
    /** Indicates that the source was successfully initialized. */
    PM_SOURCE_INIT_SUCCESS = 0,

    /**
     * Indicates a generic error from a source init function, where the type
     * of error should be read from `errno` or `GetLastError()`.
     */
    PM_SOURCE_INIT_ERROR_GENERIC = 1,

    /**
     * Indicates that the file that was attempted to be opened was a directory.
     */
    PM_SOURCE_INIT_ERROR_DIRECTORY = 2,

    /**
     * Indicates that the file is not a regular file (e.g. a pipe or character
     * device) and the caller should handle reading it.
     */
    PM_SOURCE_INIT_ERROR_NON_REGULAR = 3
} pm_source_init_result_t;

/**
 * Create a new source that wraps existing constant memory. The memory is not
 * owned and will not be freed.
 *
 * @param data The pointer to the source data.
 * @param length The length of the source data in bytes.
 * @returns A new source. Aborts on allocation failure.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_constant_new(const uint8_t *data, size_t length);

/**
 * Create a new source that wraps existing shared memory. The memory is not
 * owned and will not be freed. Semantically a "slice" of another source.
 *
 * @param data The pointer to the source data.
 * @param length The length of the source data in bytes.
 * @returns A new source. Aborts on allocation failure.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_shared_new(const uint8_t *data, size_t length);

/**
 * Create a new source that owns its memory. The memory will be freed with
 * xfree when the source is freed.
 *
 * @param data The pointer to the heap-allocated source data.
 * @param length The length of the source data in bytes.
 * @returns A new source. Aborts on allocation failure.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_owned_new(uint8_t *data, size_t length);

/**
 * Create a new source by reading a file into a heap-allocated buffer.
 *
 * @param filepath The path to the file to read.
 * @param result Out parameter for the result of the initialization.
 * @returns A new source, or NULL on error (with result written to out param).
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_file_new(const char *filepath, pm_source_init_result_t *result) PRISM_NONNULL(1, 2);

/**
 * Create a new source by memory-mapping a file. Falls back to file reading on
 * platforms without mmap support.
 *
 * If the file is a non-regular file (e.g. a pipe or character device),
 * PM_SOURCE_INIT_ERROR_NON_REGULAR is returned, allowing the caller to handle
 * it appropriately (e.g. by reading it through their own I/O layer).
 *
 * @param filepath The path to the file to read.
 * @param open_flags Additional flags to pass to open(2) (e.g. O_NONBLOCK).
 * @param result Out parameter for the result of the initialization.
 * @returns A new source, or NULL on error (with result written to out param).
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_mapped_new(const char *filepath, int open_flags, pm_source_init_result_t *result) PRISM_NONNULL(1, 3);

/**
 * Create a new source by reading from a stream using the provided callbacks.
 *
 * @param stream The stream to read from.
 * @param fgets The function to use to read from the stream.
 * @param feof The function to use to check if the stream is at EOF.
 * @returns A new source. Aborts on allocation failure.
 */
PRISM_NODISCARD PRISM_EXPORTED_FUNCTION pm_source_t * pm_source_stream_new(void *stream, pm_source_stream_fgets_t *fgets, pm_source_stream_feof_t *feof);

/**
 * Free the given source and any memory it owns.
 *
 * @param source The source to free.
 */
PRISM_EXPORTED_FUNCTION void pm_source_free(pm_source_t *source) PRISM_NONNULL(1);

/**
 * Returns the length of the source data in bytes.
 *
 * @param source The source to get the length of.
 * @returns The length of the source data.
 */
PRISM_EXPORTED_FUNCTION size_t pm_source_length(const pm_source_t *source) PRISM_NONNULL(1);

/**
 * Returns a pointer to the source data.
 *
 * @param source The source to get the data of.
 * @returns A pointer to the source data.
 */
PRISM_EXPORTED_FUNCTION const uint8_t * pm_source_source(const pm_source_t *source) PRISM_NONNULL(1);

#ifdef __cplusplus
}
#endif



/* ======== prism/stream.h (inlined) ======== */
/**
 * @file stream.h
 *
 * Functions for parsing streams.
 */
#define PRISM_STREAM_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

// #include "prism/arena.h" - in amalgam
// #include "prism/options.h" - in amalgam
// #include "prism/parser.h" - in amalgam
// #include "prism/source.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Parse a stream of Ruby source and return the tree.
 *
 * @param parser The out parameter to write the parser to.
 * @param arena The arena to use for all AST-lifetime allocations.
 * @param source The source to use, created via pm_source_stream_new.
 * @param options The optional options to use when parsing.
 * @returns The AST representing the source.
 */
PRISM_EXPORTED_FUNCTION pm_node_t * pm_parse_stream(pm_parser_t **parser, pm_arena_t *arena, pm_source_t *source, const pm_options_t *options) PRISM_NONNULL(1, 2, 3);

#ifdef __cplusplus
}
#endif



#ifdef __cplusplus
extern "C" {
#endif

/**
 * Serialize the AST represented by the given node to the given buffer.
 *
 * @param parser The parser to serialize.
 * @param node The node to serialize.
 * @param buffer The buffer to serialize to.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize(pm_parser_t *parser, pm_node_t *node, pm_buffer_t *buffer) PRISM_NONNULL(1, 2, 3);

/**
 * Parse the given source to the AST and dump the AST to the given buffer.
 *
 * @param buffer The buffer to serialize to.
 * @param source The source to parse.
 * @param size The size of the source.
 * @param data The optional data to pass to the parser.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize_parse(pm_buffer_t *buffer, const uint8_t *source, size_t size, const char *data) PRISM_NONNULL(1, 2);

/**
 * Parse and serialize the AST represented by the given source into the given
 * buffer.
 *
 * @param buffer The buffer to serialize to.
 * @param source The source to parse.
 * @param data The optional data to pass to the parser.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize_parse_stream(pm_buffer_t *buffer, pm_source_t *source, const char *data) PRISM_NONNULL(1, 2);

/**
 * Parse and serialize the comments in the given source to the given buffer.
 *
 * @param buffer The buffer to serialize to.
 * @param source The source to parse.
 * @param size The size of the source.
 * @param data The optional data to pass to the parser.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize_parse_comments(pm_buffer_t *buffer, const uint8_t *source, size_t size, const char *data) PRISM_NONNULL(1, 2);

/**
 * Lex the given source and serialize to the given buffer.
 *
 * @param source The source to lex.
 * @param size The size of the source.
 * @param buffer The buffer to serialize to.
 * @param data The optional data to pass to the lexer.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize_lex(pm_buffer_t *buffer, const uint8_t *source, size_t size, const char *data) PRISM_NONNULL(1, 2);

/**
 * Parse and serialize both the AST and the tokens represented by the given
 * source to the given buffer.
 *
 * @param buffer The buffer to serialize to.
 * @param source The source to parse.
 * @param size The size of the source.
 * @param data The optional data to pass to the parser.
 */
PRISM_EXPORTED_FUNCTION void pm_serialize_parse_lex(pm_buffer_t *buffer, const uint8_t *source, size_t size, const char *data) PRISM_NONNULL(1, 2);

/**
 * Parse the source and return true if it parses without errors or warnings.
 *
 * @param source The source to parse.
 * @param size The size of the source.
 * @param data The optional data to pass to the parser.
 * @returns True if the source parses without errors or warnings.
 */
PRISM_EXPORTED_FUNCTION bool pm_serialize_parse_success_p(const uint8_t *source, size_t size, const char *data) PRISM_NONNULL(1);

/**
 * Parse the given source and format any errors that are encountered into the
 * given buffer using the given format type. If the source parses without any
 * errors, then -1 is returned and the buffer is left empty. Otherwise, the
 * name of the encoding of the source is written to the buffer, followed by a
 * null byte, followed by the formatted errors, and the error level of the
 * error with the highest precedence is returned.
 *
 * @param buffer The buffer to write the encoding name and formatted errors to.
 * @param source The source to parse.
 * @param size The size of the source.
 * @param data The optional data to pass to the parser.
 * @param format_type The type of formatting to use when formatting the errors.
 * @returns The error level of the error with the highest precedence, or -1 if
 *   the source parsed without errors.
 */
PRISM_EXPORTED_FUNCTION int8_t pm_serialize_parse_errors_format(pm_buffer_t *buffer, const uint8_t *source, size_t size, const char *data, pm_errors_format_type_t format_type) PRISM_NONNULL(1, 2);

#ifdef __cplusplus
}
#endif

#endif


// #include "prism/source.h" - in amalgam
// #include "prism/stream.h" - in amalgam

/* ======== prism/string_query.h (inlined) ======== */
/**
 * @file string_query.h
 *
 * Functions for querying properties of strings, such as whether they are valid
 * local variable names, constant names, or method names.
 */
#define PRISM_STRING_QUERY_H

// #include "prism/compiler/exported.h" - in amalgam
// #include "prism/compiler/nonnull.h" - in amalgam

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Represents the results of a slice query.
 */
typedef enum {
    /** Returned if the encoding given to a slice query was invalid. */
    PM_STRING_QUERY_ERROR = -1,

    /** Returned if the result of the slice query is false. */
    PM_STRING_QUERY_FALSE,

    /** Returned if the result of the slice query is true. */
    PM_STRING_QUERY_TRUE
} pm_string_query_t;

/**
 * Check that the slice is a valid local variable name.
 *
 * @param source The source to check.
 * @param length The length of the source.
 * @param encoding_name The name of the encoding of the source.
 * @returns PM_STRING_QUERY_TRUE if the query is true, PM_STRING_QUERY_FALSE if
 *   the query is false, and PM_STRING_QUERY_ERROR if the encoding was invalid.
 */
PRISM_EXPORTED_FUNCTION pm_string_query_t pm_string_query_local(const uint8_t *source, size_t length, const char *encoding_name) PRISM_NONNULL(1, 3);

/**
 * Check that the slice is a valid constant name.
 *
 * @param source The source to check.
 * @param length The length of the source.
 * @param encoding_name The name of the encoding of the source.
 * @returns PM_STRING_QUERY_TRUE if the query is true, PM_STRING_QUERY_FALSE if
 *   the query is false, and PM_STRING_QUERY_ERROR if the encoding was invalid.
 */
PRISM_EXPORTED_FUNCTION pm_string_query_t pm_string_query_constant(const uint8_t *source, size_t length, const char *encoding_name) PRISM_NONNULL(1, 3);

/**
 * Check that the slice is a valid method name.
 *
 * @param source The source to check.
 * @param length The length of the source.
 * @param encoding_name The name of the encoding of the source.
 * @returns PM_STRING_QUERY_TRUE if the query is true, PM_STRING_QUERY_FALSE if
 *   the query is false, and PM_STRING_QUERY_ERROR if the encoding was invalid.
 */
PRISM_EXPORTED_FUNCTION pm_string_query_t pm_string_query_method_name(const uint8_t *source, size_t length, const char *encoding_name) PRISM_NONNULL(1, 3);

/**
 * Check that the slice is a keyword.
 *
 * @param source The source to check.
 * @param length The length of the source.
 * @param encoding_name The name of the encoding of the source.
 * @returns PM_STRING_QUERY_TRUE if the query is true, PM_STRING_QUERY_FALSE if
 *   the query is false, and PM_STRING_QUERY_ERROR if the encoding was invalid.
 */
PRISM_EXPORTED_FUNCTION pm_string_query_t pm_string_query_keyword(const uint8_t *source, size_t length, const char *encoding_name) PRISM_NONNULL(1, 3);

#ifdef __cplusplus
}
#endif



/* ======== prism/version.h (inlined) ======== */
/**
 * @file version.h
 *
 * The version of the Prism library.
 */
#define PRISM_VERSION_H

// #include "prism/compiler/exported.h" - in amalgam

#ifdef __cplusplus
extern "C" {
#endif

/**
 * The major version of the Prism library as an int.
 */
#define PRISM_VERSION_MAJOR 2

/**
 * The minor version of the Prism library as an int.
 */
#define PRISM_VERSION_MINOR 1

/**
 * The patch version of the Prism library as an int.
 */
#define PRISM_VERSION_PATCH 0

/**
 * The version of the Prism library as a constant string.
 */
#define PRISM_VERSION "2.1.0"

/**
 * The prism version and the serialization format.
 *
 * @returns The prism version as a constant string.
 */
PRISM_EXPORTED_FUNCTION const char * pm_version(void);

#ifdef __cplusplus
}
#endif



/**
 * @mainpage
 *
 * Prism is a parser for the Ruby programming language. It is designed to be
 * portable, error tolerant, and maintainable. It is written in C99 and has no
 * dependencies. It is currently being integrated into
 * [CRuby](https://github.com/ruby/ruby),
 * [JRuby](https://github.com/jruby/jruby),
 * [TruffleRuby](https://github.com/truffleruby/truffleruby),
 * [Sorbet](https://github.com/sorbet/sorbet), and
 * [Syntax Tree](https://github.com/ruby-syntax-tree/syntax_tree).
 *
 * @section getting-started Getting started
 *
 * If you're vendoring this project and compiling it statically then as long as
 * you have a C99 compiler you will be fine. If you're linking against it as
 * shared library, then you should compile with `-fvisibility=hidden` and
 * `-DPRISM_EXPORT_SYMBOLS` to tell prism to make only its public interface
 * visible.
 *
 * @section parsing Parsing
 *
 * In order to parse Ruby code, the functions that you are going to want to use
 * and be aware of are:
 *
 * * `pm_arena_new()` - create a new arena to hold all AST-lifetime allocations
 * * `pm_parser_new()` - allocate and initialize a new parser
 * * `pm_parse()` - parse and return the root node
 * * `pm_parser_free()` - free the parser and its internal memory
 * * `pm_arena_free()` - free all AST-lifetime memory
 *
 * Putting all of this together would look something like:
 *
 * ```c
 * void parse(const uint8_t *source, size_t length) {
 *     pm_arena_t *arena = pm_arena_new();
 *     pm_parser_t *parser = pm_parser_new(arena, source, length, NULL);
 *
 *     pm_node_t *root = pm_parse(parser);
 *     printf("PARSED!\n");
 *
 *     pm_parser_free(parser);
 *     pm_arena_free(arena);
 * }
 * ```
 *
 * All of the nodes "inherit" from `pm_node_t` by embedding those structures
 * as their first member. This means you can downcast and upcast any node in the
 * tree to a `pm_node_t`.
 *
 * @section serializing Serializing
 *
 * Prism provides the ability to serialize the AST and its related metadata into
 * a binary format. This format is designed to be portable to different
 * languages and runtimes so that you only need to make one FFI call in order to
 * parse Ruby code. The functions that you are going to want to use and be
 * aware of are:
 *
 * * `pm_buffer_new()` - create a new buffer
 * * `pm_buffer_free()` - free the buffer and its internal memory
 * * `pm_serialize_parse()` - parse and serialize the AST into a buffer
 *
 * Putting all of this together would look something like:
 *
 * ```c
 * void serialize(const uint8_t *source, size_t length) {
 *     pm_buffer_t *buffer = pm_buffer_new();
 *
 *     pm_serialize_parse(buffer, source, length, NULL);
 *     printf("SERIALIZED!\n");
 *
 *     pm_buffer_free(buffer);
 * }
 * ```
 *
 * @section inspecting Inspecting
 *
 * Prism provides the ability to inspect the AST by pretty-printing nodes. You
 * can do this with the `pm_prettyprint()` function, which you would use like:
 *
 * ```c
 * void prettyprint(const uint8_t *source, size_t length) {
 *     pm_arena_t *arena = pm_arena_new();
 *     pm_parser_t *parser = pm_parser_new(arena, source, length, NULL);
 *
 *     pm_node_t *root = pm_parse(parser);
 *     pm_buffer_t *buffer = pm_buffer_new();
 *
 *     pm_prettyprint(buffer, parser, root);
 *     printf("%*.s\n", (int) pm_buffer_length(buffer), pm_buffer_value(buffer));
 *
 *     pm_buffer_free(buffer);
 *     pm_parser_free(parser);
 *     pm_arena_free(arena);
 * }
 * ```
 */



/* ======== prism/internal/allocator.h (inlined) ======== */
#define PRISM_INTERNAL_ALLOCATOR_H

/* If you build Prism with a custom allocator, configure it with
 * "-D PRISM_XALLOCATOR" to use your own allocator that defines xmalloc,
 * xrealloc, xcalloc, and xfree.
 *
 * For example, your `prism_xallocator.h` file could look like this:
 *
 * ```
 * #ifndef PRISM_XALLOCATOR_H
 * #define PRISM_XALLOCATOR_H
 * #define xmalloc          my_malloc
 * #define xrealloc         my_realloc
 * #define xcalloc          my_calloc
 * #define xfree            my_free
 * #define xrealloc_sized   my_realloc_sized // (optional)
 * #define xfree_sized      my_free_sized    // (optional)
 * #endif
 * ```
 */
#ifdef PRISM_XALLOCATOR
    
/* ======== prism_xallocator.h (inlined) ======== */
#define PRISM_CUSTOM_ALLOCATOR_H

/* The libc branches below name malloc() and friends, and Prism 2 no longer
   pulls <stdlib.h> in before this header. */
#include <stdlib.h>

#if defined(MRC_TARGET_MRUBY)
  // #include "mruby.h" - in amalgam
  #include <string.h>

  #if defined(MRC_ALLOC_LIBC)
    #define xmalloc(size)             malloc(size)
    #define xcalloc(nmemb,size)       calloc(nmemb, size)
    #define xrealloc(nmemb,size)      realloc(nmemb, size)
    #define xfree(ptr)                free(ptr)

    #define mrc_malloc(c,size)        malloc(size)
    #define mrc_calloc(c,nmemb,size)  calloc(nmemb, size)
    #define mrc_realloc(c,ptr,size)   realloc(ptr, size)
    #define mrc_free(c,ptr)           free(ptr)
  #else
    extern MRC_THREAD_LOCAL mrb_state *global_mrb;

    /* Prism 2 builds the tree in the arena the compiler context owns
       (node_arena) and the parser's own state in a second one, and gives each
       back in one piece with pm_arena_cleanup(): a tree of any depth is freed
       by a walk over its blocks, not over its nodes, so the glue keeps no
       arena of its own.  Prism's blocks come from the state's allocator at
       the size Prism asks for.  mrb_malloc() raises when it fails; where Prism
       is compiled as C beside a C++ core that throw would pass through Prism's
       frames, so the blocks come from libc there (MRC_PRISM_LIBC, set by the
       gem's mrbgem.rake). */
  #if defined(MRC_PRISM_LIBC)
    #define xmalloc(size)             malloc(size)
    #define xcalloc(nmemb,size)       calloc(nmemb, size)
    #define xrealloc(ptr,size)        realloc(ptr, size)
    #define xfree(ptr)                free(ptr)
  #else
    /* mrb_malloc()/mrb_calloc() answer a size of zero with NULL, where
       malloc() and calloc() answer with a pointer.  Prism is written against
       the latter: it hands what it gets straight to memcpy() and stores it in
       the constant pool without a NULL check, so a zero-length allocation
       arrives at memcpy() and later at memcmp() as a null pointer, which is
       undefined even for a length of zero.  A byte is asked for instead.
       xrealloc() needs no such thing, since realloc(p, 0) frees and answers
       NULL in C too. */
    static inline void*
    mrc_prism_malloc(size_t size)
    {
      return mrb_malloc(global_mrb, size ? size : 1);
    }

    static inline void*
    mrc_prism_calloc(size_t nmemb, size_t size)
    {
      if (nmemb == 0 || size == 0) { nmemb = 1; size = 1; }
      return mrb_calloc(global_mrb, nmemb, size);
    }

    #define xmalloc(size)             mrc_prism_malloc(size)
    #define xcalloc(nmemb,size)       mrc_prism_calloc(nmemb, size)
    #define xrealloc(ptr,size)        mrb_realloc(global_mrb, ptr, size)
    #define xfree(ptr)                mrb_free(global_mrb, ptr)
  #endif

    #define mrc_malloc(c,size)        mrb_malloc(c->mrb, size)
    #define mrc_calloc(c,nmemb,size)  mrb_calloc(c->mrb, nmemb, size)
    #define mrc_realloc(c,ptr,size)   mrb_realloc(c->mrb, ptr, size)
    #define mrc_free(c,ptr)           mrb_free(c->mrb, ptr)
  #endif
#elif defined(MRC_TARGET_MRUBYC)
  #include "mrubyc.h"
  #if defined(MRBC_ALLOC_LIBC)
    #define xmalloc(size)             malloc(size)
    #define xcalloc(nmemb,size)       calloc(nmemb, size)
    #define xrealloc(nmemb,size)      realloc(nmemb, size)
    #define xfree(ptr)                free(ptr)

    #define mrc_malloc(c,size)        malloc(size)
    #define mrc_calloc(c,nmemb,size)  calloc(nmemb, size)
    #define mrc_realloc(c,ptr,size)   realloc(ptr, size)
    #define mrc_free(c,ptr)           free(ptr)
  #else
    #define xmalloc(size)             mrbc_raw_alloc(size)
    #define xcalloc(nmemb,size)       mrbc_raw_calloc(nmemb, size)
    #define xrealloc(nmemb,size)      mrc_raw_realloc(nmemb, size)
    #define xfree(ptr)                mrc_raw_free(ptr)

    #define mrc_malloc(c,size)        mrbc_raw_alloc(size)
    #define mrc_calloc(c,nmemb,size)  mrbc_raw_calloc(nmemb, size)
    #define mrc_realloc(c,ptr,size)   mrc_raw_realloc(ptr, size)
    #define mrc_free(c,ptr)           mrc_raw_free(ptr)

    static inline void mrc_raw_free(void *ptr)
    {
      /* mrbc_raw_free() warns when ptr=NULL but it should be allowed in C99 */
      if (ptr == NULL) return;
      mrbc_raw_free(ptr);
    }

    static inline void*
    mrc_raw_realloc(void *ptr, unsigned int size)
    {
      /* mrbc_raw_realloc() fails when ptr=NULL but it should be allowed in C99 */
      if (ptr == NULL) {
        return mrbc_raw_alloc(size);
      } else {
        return mrbc_raw_realloc(ptr, size);
      }
    }
  #endif
#else

  // for standalone mrbc in PicoRuby
  #define mrc_malloc(c,size)        malloc(size)
  #define mrc_calloc(c,nmemb,size)  calloc(nmemb, size)
  #define mrc_realloc(c,ptr,size)   realloc(ptr, size)
  #define mrc_free(c,ptr)           free(ptr)
  #define xmalloc(size)             malloc(size)
  #define xcalloc(nmemb,size)       calloc(nmemb, size)
  #define xrealloc(ptr,size)        realloc(ptr, size)
  #define xfree(ptr)                free(ptr)

#endif


#else
    #ifndef xmalloc
        /* The malloc function that should be used. This can be overridden with
         * the PRISM_XALLOCATOR define. */
        #define xmalloc malloc
    #endif

    #ifndef xrealloc
        /* The realloc function that should be used. This can be overridden with
         * the PRISM_XALLOCATOR define. */
        #define xrealloc realloc
    #endif

    #ifndef xcalloc
        /* The calloc function that should be used. This can be overridden with
         * the PRISM_XALLOCATOR define. */
        #define xcalloc calloc
    #endif

    #ifndef xfree
        /* The free function that should be used. This can be overridden with
         * the PRISM_XALLOCATOR define. */
        #define xfree free
    #endif
#endif

#ifndef xfree_sized
    /* The free_sized function that should be used. This can be overridden with
     * the PRISM_XALLOCATOR define. If not defined, defaults to calling xfree.
     */
    #define xfree_sized(p, s) xfree(((void)(s), (p)))
#endif

#ifndef xrealloc_sized
    /* The xrealloc_sized function that should be used. This can be overridden
     * with the PRISM_XALLOCATOR define. If not defined, defaults to calling
     * xrealloc. */
    #define xrealloc_sized(p, ns, os) xrealloc((p), ((void)(os), (ns)))
#endif

#ifdef PRISM_BUILD_DEBUG
    
/* ======== prism/internal/allocator_debug.h (inlined) ======== */
#define PRISM_INTERNAL_ALLOCATOR_DEBUG_H

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static inline void *
pm_allocator_debug_malloc(size_t size) {
    size_t *memory = xmalloc(size + sizeof(size_t));
    memory[0] = size;
    return memory + 1;
}

static inline void *
pm_allocator_debug_calloc(size_t nmemb, size_t size) {
    size_t total_size = nmemb * size;
    void *ptr = pm_allocator_debug_malloc(total_size);
    memset(ptr, 0, total_size);
    return ptr;
}

static inline void *
pm_allocator_debug_realloc(void *ptr, size_t size) {
    if (ptr == NULL) {
        return pm_allocator_debug_malloc(size);
    }

    size_t *memory = (size_t *)ptr;
    void *raw_memory = memory - 1;
    memory = (size_t *)xrealloc(raw_memory, size + sizeof(size_t));
    memory[0] = size;
    return memory + 1;
}

static inline void
pm_allocator_debug_free(void *ptr) {
    if (ptr != NULL) {
        size_t *memory = (size_t *)ptr;
        xfree(memory - 1);
    }
}

static inline void
pm_allocator_debug_free_sized(void *ptr, size_t old_size) {
    if (ptr != NULL) {
        size_t *memory = (size_t *)ptr;
        if (old_size != memory[-1]) {
            fprintf(stderr, "[BUG] buffer %p was allocated with size %lu but freed with size %lu\n", ptr, memory[-1], old_size);
            abort();
        }
        xfree_sized(memory - 1, old_size + sizeof(size_t));
    }
}

static inline void *
pm_allocator_debug_realloc_sized(void *ptr, size_t size, size_t old_size) {
    if (ptr == NULL) {
        if (old_size != 0) {
            fprintf(stderr, "[BUG] realloc_sized called with NULL pointer and old size %lu\n", old_size);
            abort();
        }
        return pm_allocator_debug_malloc(size);
    }

    size_t *memory = (size_t *)ptr;
    if (old_size != memory[-1]) {
        fprintf(stderr, "[BUG] buffer %p was allocated with size %lu but realloced with size %lu\n", ptr, memory[-1], old_size);
        abort();
    }
    return pm_allocator_debug_realloc(ptr, size);
}

#undef xmalloc
#undef xrealloc
#undef xcalloc
#undef xfree
#undef xrealloc_sized
#undef xfree_sized

#define xmalloc          pm_allocator_debug_malloc
#define xrealloc         pm_allocator_debug_realloc
#define xcalloc          pm_allocator_debug_calloc
#define xfree            pm_allocator_debug_free
#define xrealloc_sized   pm_allocator_debug_realloc_sized
#define xfree_sized      pm_allocator_debug_free_sized


#endif



/* ======== prism/internal/arena.h (inlined) ======== */
#define PRISM_INTERNAL_ARENA_H

// #include "prism/compiler/exported.h" - in amalgam

/* ======== prism/compiler/flex_array.h (inlined) ======== */
/**
 * @file compiler/flex_array.h
 */
#define PRISM_COMPILER_FLEX_ARRAY_H

/**
 * A macro for helper define a flexible array member. C99 supports `data[]`, GCC
 * supports `data[0]` as an extension, and older compilers require `data[1]`.
 */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
    #define PM_FLEX_ARRAY_LENGTH   /* data[] */
#elif defined(__GNUC__) && !defined(__STRICT_ANSI__)
    #define PM_FLEX_ARRAY_LENGTH 0 /* data[0] */
#else
    #define PM_FLEX_ARRAY_LENGTH 1 /* data[1] */
#endif



/* ======== prism/compiler/force_inline.h (inlined) ======== */
/**
 * @file compiler/force_inline.h
 */
#define PRISM_COMPILER_FORCE_INLINE_H

// #include "prism/compiler/inline.h" - in amalgam

/**
 * Force a function to be inlined at every call site. Use sparingly — only for
 * small, hot functions where the compiler's heuristics fail to inline.
 */
#if defined(_MSC_VER)
#   define PRISM_FORCE_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#   define PRISM_FORCE_INLINE PRISM_INLINE __attribute__((always_inline))
#else
#   define PRISM_FORCE_INLINE PRISM_INLINE
#endif


// #include "prism/compiler/inline.h" - in amalgam

// #include "prism/arena.h" - in amalgam

#include <stddef.h>
#include <string.h>

/*
 * A single block of memory in the arena. Blocks are linked via prev pointers so
 * they can be freed by walking the chain.
 */
typedef struct pm_arena_block {
    /* The previous block in the chain (for freeing). */
    struct pm_arena_block *prev;

    /* The total usable bytes in data[]. */
    size_t capacity;

    /* The number of bytes consumed so far. */
    size_t used;

    /* The block's data. */
    char data[PM_FLEX_ARRAY_LENGTH];
} pm_arena_block_t;

/*
 * A bump allocator. Allocations are made by bumping a pointer within the
 * current block. When a block is full, a new block is allocated and linked to
 * the previous one. All blocks are freed at once by walking the chain.
 */
struct pm_arena_t {
    /* The active block (allocate from here). */
    pm_arena_block_t *current;

    /* The number of blocks allocated. */
    size_t block_count;
};

/*
 * Free all blocks in the arena. After this call, all pointers returned by
 * pm_arena_alloc and pm_arena_zalloc are invalid.
 */
void pm_arena_cleanup(pm_arena_t *arena);

/*
 * Ensure the arena has at least `capacity` bytes available in its current
 * block, allocating a new block if necessary. This allows callers to
 * pre-size the arena to avoid repeated small block allocations.
 */
void pm_arena_reserve(pm_arena_t *arena, size_t capacity);

/*
 * Slow path for pm_arena_alloc: allocate a new block and return a pointer to
 * the first `size` bytes. Do not call directly — use pm_arena_alloc instead.
 */
void * pm_arena_alloc_slow(pm_arena_t *arena, size_t size);

/*
 * Allocate memory from the arena. The returned memory is NOT zeroed. This
 * function is infallible — it aborts on allocation failure.
 *
 * The fast path (bump pointer within the current block) is inlined at each
 * call site. The slow path (new block allocation) is out-of-line.
 */
static PRISM_FORCE_INLINE void *
pm_arena_alloc(pm_arena_t *arena, size_t size, size_t alignment) {
    if (arena->current != NULL) {
        size_t used_aligned = (arena->current->used + alignment - 1) & ~(alignment - 1);
        size_t needed = used_aligned + size;

        if (used_aligned >= arena->current->used && needed >= used_aligned && needed <= arena->current->capacity) {
            arena->current->used = needed;
            return arena->current->data + used_aligned;
        }
    }

    return pm_arena_alloc_slow(arena, size);
}

/*
 * Allocate zero-initialized memory from the arena. This function is infallible
 * — it aborts on allocation failure.
 */
static PRISM_INLINE void *
pm_arena_zalloc(pm_arena_t *arena, size_t size, size_t alignment) {
    void *ptr = pm_arena_alloc(arena, size, alignment);
    memset(ptr, 0, size);
    return ptr;
}

/*
 * Allocate memory from the arena and copy the given data into it. This is a
 * convenience wrapper around pm_arena_alloc + memcpy.
 */
static PRISM_INLINE void *
pm_arena_memdup(pm_arena_t *arena, const void *src, size_t size, size_t alignment) {
    void *dst = pm_arena_alloc(arena, size, alignment);
    memcpy(dst, src, size);
    return dst;
}



/* ======== prism/internal/buffer.h (inlined) ======== */
#define PRISM_INTERNAL_BUFFER_H


/* ======== prism/compiler/format.h (inlined) ======== */
/**
 * @file compiler/format.h
 */
#define PRISM_COMPILER_FORMAT_H

#include <stdio.h>

/**
 * Certain compilers support specifying that a function accepts variadic
 * parameters that look like printf format strings to provide a better developer
 * experience when someone is using the function. This macro does that in a
 * compiler-agnostic way.
 */
#if defined(__GNUC__)
#   if defined(__MINGW_PRINTF_FORMAT)
#       define PRISM_ATTRIBUTE_FORMAT(fmt_idx_, arg_idx_) __attribute__((format(__MINGW_PRINTF_FORMAT, fmt_idx_, arg_idx_)))
#   else
#       define PRISM_ATTRIBUTE_FORMAT(fmt_idx_, arg_idx_) __attribute__((format(printf, fmt_idx_, arg_idx_)))
#   endif
#elif defined(__clang__)
#   define PRISM_ATTRIBUTE_FORMAT(fmt_idx_, arg_idx_) __attribute__((__format__(__printf__, fmt_idx_, arg_idx_)))
#else
#   define PRISM_ATTRIBUTE_FORMAT(fmt_idx_, arg_idx_)
#endif



// #include "prism/buffer.h" - in amalgam

#include <stdbool.h>
#include <stdint.h>

/*
 * A simple memory buffer that stores data in a contiguous block of memory.
 */
struct pm_buffer_t {
    /* The length of the buffer in bytes. */
    size_t length;

    /* The capacity of the buffer in bytes that has been allocated. */
    size_t capacity;

    /* A pointer to the start of the buffer. */
    char *value;
};

/* Initialize a pm_buffer_t with the given capacity. */
void pm_buffer_init(pm_buffer_t *buffer, size_t capacity);

/* Free the memory held by the buffer. */
void pm_buffer_cleanup(pm_buffer_t *buffer);

/* Append the given amount of space as zeroes to the buffer. */
void pm_buffer_append_zeroes(pm_buffer_t *buffer, size_t length);

/* Append a formatted string to the buffer. */
void pm_buffer_append_format(pm_buffer_t *buffer, const char *format, ...) PRISM_ATTRIBUTE_FORMAT(2, 3);

/* Append a string to the buffer. */
void pm_buffer_append_string(pm_buffer_t *buffer, const char *value, size_t length);

/* Append a list of bytes to the buffer. */
void pm_buffer_append_bytes(pm_buffer_t *buffer, const uint8_t *value, size_t length);

/* Append a single byte to the buffer. */
void pm_buffer_append_byte(pm_buffer_t *buffer, uint8_t value);

/* Append a 32-bit unsigned integer to the buffer as a variable-length integer. */
void pm_buffer_append_varuint(pm_buffer_t *buffer, uint32_t value);

/* Append a 32-bit signed integer to the buffer as a variable-length integer. */
void pm_buffer_append_varsint(pm_buffer_t *buffer, int32_t value);

/* Append a double to the buffer. */
void pm_buffer_append_double(pm_buffer_t *buffer, double value);

/* Append a 64-bit unsigned integer to the buffer in native endian order. */
void pm_buffer_append_uint64(pm_buffer_t *buffer, uint64_t value);

/* Append a unicode codepoint to the buffer. */
bool pm_buffer_append_unicode_codepoint(pm_buffer_t *buffer, uint32_t value);

/*
 * The different types of escaping that can be performed by the buffer when
 * appending a slice of Ruby source code.
 */
typedef enum {
    PM_BUFFER_ESCAPING_RUBY,
    PM_BUFFER_ESCAPING_JSON
} pm_buffer_escaping_t;

/* Append a slice of source code to the buffer. */
void pm_buffer_append_source(pm_buffer_t *buffer, const uint8_t *source, size_t length, pm_buffer_escaping_t escaping);

/* Prepend the given string to the buffer. */
void pm_buffer_prepend_string(pm_buffer_t *buffer, const char *value, size_t length);

/* Concatenate one buffer onto another. */
void pm_buffer_concat(pm_buffer_t *destination, const pm_buffer_t *source);

/*
 * Clear the buffer by reducing its size to 0. This does not free the allocated
 * memory, but it does allow the buffer to be reused.
 */
void pm_buffer_clear(pm_buffer_t *buffer);

/* Strip the whitespace from the end of the buffer. */
void pm_buffer_rstrip(pm_buffer_t *buffer);

/* Checks if the buffer includes the given value. */
size_t pm_buffer_index(const pm_buffer_t *buffer, char value);

/* Insert the given string into the buffer at the given index. */
void pm_buffer_insert(pm_buffer_t *buffer, size_t index, const char *value, size_t length);



/* ======== prism/internal/constant_pool.h (inlined) ======== */
#define PRISM_INTERNAL_CONSTANT_POOL_H

// #include "prism/constant_pool.h" - in amalgam

// #include "prism/arena.h" - in amalgam
// #include "prism/compiler/inline.h" - in amalgam

#include <stdbool.h>

/* A constant in the pool which effectively stores a string. */
struct pm_constant_t {
    /* A pointer to the start of the string. */
    const uint8_t *start;

    /* The length of the string. */
    size_t length;
};

/*
 * The type of bucket in the constant pool hash map. This determines how the
 * bucket should be freed.
 */
typedef unsigned int pm_constant_pool_bucket_type_t;

/* By default, each constant is a slice of the source. */
static const pm_constant_pool_bucket_type_t PM_CONSTANT_POOL_BUCKET_DEFAULT = 0;

/* An owned constant is one for which memory has been allocated. */
static const pm_constant_pool_bucket_type_t PM_CONSTANT_POOL_BUCKET_OWNED = 1;

/* A constant constant is known at compile time. */
static const pm_constant_pool_bucket_type_t PM_CONSTANT_POOL_BUCKET_CONSTANT = 2;

/* A bucket in the hash map. */
typedef struct {
    /* The incremental ID used for indexing back into the pool. */
    unsigned int id: 30;

    /* The type of the bucket, which determines how to free it. */
    pm_constant_pool_bucket_type_t type: 2;

    /* The hash of the bucket. */
    uint32_t hash;

    /*
     * A pointer to the start of the string, stored directly in the bucket to
     * avoid a pointer chase to the constants array during probing.
     */
    const uint8_t *start;

    /* The length of the string. */
    size_t length;
} pm_constant_pool_bucket_t;

/* The overall constant pool, which stores constants found while parsing. */
struct pm_constant_pool_t {
    /* The buckets in the hash map. */
    pm_constant_pool_bucket_t *buckets;

    /* The constants that are stored in the buckets. */
    pm_constant_t *constants;

    /* The number of buckets in the hash map. */
    uint32_t size;

    /* The number of buckets that have been allocated in the hash map. */
    uint32_t capacity;
};

/*
 * When we allocate constants into the pool, we reserve 0 to mean that the slot
 * is not yet filled. This constant is reused in other places to indicate the
 * lack of a constant id.
 */
#define PM_CONSTANT_ID_UNSET 0

/* Initialize a list of constant ids with a given capacity. */
void pm_constant_id_list_init_capacity(pm_arena_t *arena, pm_constant_id_list_t *list, size_t capacity);

/* Insert a constant id into a list of constant ids at the specified index. */
void pm_constant_id_list_insert(pm_constant_id_list_t *list, size_t index, pm_constant_id_t id);

/*
 * Mix the bits of a constant id so that ids which are close together, as
 * sequentially assigned ids are, land in unrelated slots of a hash table.
 */
static PRISM_INLINE uint32_t
pm_constant_id_hash(pm_constant_id_t id) {
    id = ((id >> 16) ^ id) * 0x45d9f3b;
    id = ((id >> 16) ^ id) * 0x45d9f3b;
    id = (id >> 16) ^ id;
    return id;
}

/*
 * A set of constant ids, for where the parser only needs to know whether it has
 * already seen a name, as with the variables a pattern captures or the named
 * capture groups of a regular expression.
 */
typedef struct {
    /* The number of ids in the set. */
    size_t size;

    /* The number of slots in `ids`, either zero or a power of two. */
    size_t capacity;

    /*
     * An open-addressed table of the ids in the set, where PM_CONSTANT_ID_UNSET
     * marks an empty slot. It is NULL until the first id is added.
     */
    pm_constant_id_t *ids;
} pm_constant_id_set_t;

/*
 * Add a constant id, which must not be PM_CONSTANT_ID_UNSET, to the set.
 * Returns whether the set did not already contain it.
 */
bool pm_constant_id_set_insert(pm_arena_t *arena, pm_constant_id_set_t *set, pm_constant_id_t id);

/* Initialize a new constant pool with a given capacity. */
void pm_constant_pool_init(pm_arena_t *arena, pm_constant_pool_t *pool, uint32_t capacity);

/* Return a pointer to the constant indicated by the given constant id. */
pm_constant_t * pm_constant_pool_id_to_constant(const pm_constant_pool_t *pool, pm_constant_id_t constant_id);

/*
 * Find a constant in a constant pool. Returns the id of the constant, or 0 if
 * the constant is not found.
 */
pm_constant_id_t pm_constant_pool_find(const pm_constant_pool_t *pool, const uint8_t *start, size_t length);

/*
 * Insert a constant into a constant pool that is a slice of a source string.
 * Returns the id of the constant, or 0 if any potential calls to resize fail.
 */
pm_constant_id_t pm_constant_pool_insert_shared(pm_arena_t *arena, pm_constant_pool_t *pool, const uint8_t *start, size_t length);

/*
 * Insert a constant into a constant pool from memory that is now owned by the
 * constant pool. Returns the id of the constant, or 0 if any potential calls to
 * resize fail.
 */
pm_constant_id_t pm_constant_pool_insert_owned(pm_arena_t *arena, pm_constant_pool_t *pool, uint8_t *start, size_t length);

/*
 * Insert a constant into a constant pool from memory that is constant. Returns
 * the id of the constant, or 0 if any potential calls to resize fail.
 */
pm_constant_id_t pm_constant_pool_insert_constant(pm_arena_t *arena, pm_constant_pool_t *pool, const uint8_t *start, size_t length);



/* ======== prism/internal/integer.h (inlined) ======== */
/*
 * This module provides functions for working with arbitrary-sized integers.
 */
#define PRISM_INTERNAL_INTEGER_H

// #include "prism/buffer.h" - in amalgam
// #include "prism/integer.h" - in amalgam

#include <stdint.h>

/*
 * An enum controlling the base of an integer. It is expected that the base is
 * already known before parsing the integer, even though it could be derived
 * from the string itself.
 */
typedef enum {
    /* The default decimal base, with no prefix. Leading 0s will be ignored. */
    PM_INTEGER_BASE_DEFAULT,

    /* The binary base, indicated by a 0b or 0B prefix. */
    PM_INTEGER_BASE_BINARY,

    /* The octal base, indicated by a 0, 0o, or 0O prefix. */
    PM_INTEGER_BASE_OCTAL,

    /* The decimal base, indicated by a 0d, 0D, or empty prefix. */
    PM_INTEGER_BASE_DECIMAL,

    /* The hexadecimal base, indicated by a 0x or 0X prefix. */
    PM_INTEGER_BASE_HEXADECIMAL,

    /*
     * An unknown base, in which case pm_integer_parse will derive it based on
     * the content of the string. This is less efficient and does more
     * comparisons, so if callers know the base ahead of time, they should use
     * that instead.
     */
    PM_INTEGER_BASE_UNKNOWN
} pm_integer_base_t;

/*
 * Parse an integer from a string. This assumes that the format of the integer
 * has already been validated, as internal validation checks are not performed
 * here.
 */
void pm_integer_parse(pm_integer_t *integer, pm_integer_base_t base, const uint8_t *start, const uint8_t *end);

/*
 * Compare two integers. This function returns -1 if the left integer is less
 * than the right integer, 0 if they are equal, and 1 if the left integer is
 * greater than the right integer.
 */
int pm_integer_compare(const pm_integer_t *left, const pm_integer_t *right);

/*
 * Reduce a ratio of integers to its simplest form.
 *
 * If either the numerator or denominator do not fit into a 32-bit integer, then
 * this function is a no-op. In the future, we may consider reducing even the
 * larger numbers, but for now we're going to keep it simple.
 */
void pm_integers_reduce(pm_integer_t *numerator, pm_integer_t *denominator);

/* Convert an integer to a decimal string. */
void pm_integer_string(pm_buffer_t *buffer, const pm_integer_t *integer);



/* ======== prism/internal/line_offset_list.h (inlined) ======== */
#define PRISM_INTERNAL_LINE_OFFSET_LIST_H

// #include "prism/compiler/force_inline.h" - in amalgam

// #include "prism/arena.h" - in amalgam
// #include "prism/line_offset_list.h" - in amalgam

/* Initialize a new line offset list with the given capacity. */
void pm_line_offset_list_init(pm_arena_t *arena, pm_line_offset_list_t *list, size_t capacity);

/* Clear out the offsets that have been appended to the list. */
void pm_line_offset_list_clear(pm_line_offset_list_t *list);

/* Append a new offset to the list (slow path with resize). */
void pm_line_offset_list_append_slow(pm_arena_t *arena, pm_line_offset_list_t *list, uint32_t cursor);

/* Append a new offset to the list. */
static PRISM_FORCE_INLINE void
pm_line_offset_list_append(pm_arena_t *arena, pm_line_offset_list_t *list, uint32_t cursor) {
    if (list->size < list->capacity) {
        list->offsets[list->size++] = cursor;
    } else {
        pm_line_offset_list_append_slow(arena, list, cursor);
    }
}

/*
 * Returns the line of the given offset. If the offset is not in the list, the
 * line of the closest offset less than the given offset is returned.
 */
int32_t pm_line_offset_list_line(const pm_line_offset_list_t *list, uint32_t cursor, int32_t start_line);



/* ======== prism/internal/options.h (inlined) ======== */
#define PRISM_INTERNAL_OPTIONS_H

// #include "prism/options.h" - in amalgam

/* A scope of locals surrounding the code that is being parsed. */
struct pm_options_scope_t {
    /* The number of locals in the scope. */
    size_t locals_count;

    /* The names of the locals in the scope. */
    pm_string_t *locals;

    /* Flags for the set of forwarding parameters in this scope. */
    uint8_t forwarding;
};

/*
 * The version of Ruby syntax that we should be parsing with. This is used to
 * allow consumers to specify which behavior they want in case they need to
 * parse in the same way as a specific version of CRuby would have.
 */
typedef enum {
    /*
     * If an explicit version is not provided, the current version of prism will
     * be used.
     */
    PM_OPTIONS_VERSION_UNSET = 0,

    /* The vendored version of prism in CRuby 3.3.x. */
    PM_OPTIONS_VERSION_CRUBY_3_3 = 1,

    /* The vendored version of prism in CRuby 3.4.x. */
    PM_OPTIONS_VERSION_CRUBY_3_4 = 2,

    /* The vendored version of prism in CRuby 4.0.x. */
    PM_OPTIONS_VERSION_CRUBY_3_5 = 3,

    /* The vendored version of prism in CRuby 4.0.x. */
    PM_OPTIONS_VERSION_CRUBY_4_0 = 3,

    /* The vendored version of prism in CRuby 4.1.x. */
    PM_OPTIONS_VERSION_CRUBY_4_1 = 4,

    /* The current version of prism. */
    PM_OPTIONS_VERSION_LATEST = PM_OPTIONS_VERSION_CRUBY_4_1
} pm_options_version_t;

/* The options that can be passed to the parser. */
struct pm_options_t {
    /*
     * The callback to call when additional switches are found in a shebang
     * comment.
     */
    pm_options_shebang_callback_t shebang_callback;

    /*
     * Any additional data that should be passed along to the shebang callback
     * if one was set.
     */
    void *shebang_callback_data;

    /* The name of the file that is currently being parsed. */
    pm_string_t filepath;

    /*
     * The line within the file that the parse starts on. This value is
     * 1-indexed.
     */
    int32_t line;

    /*
     * The name of the encoding that the source file is in. Note that this must
     * correspond to a name that can be found with Encoding.find in Ruby.
     */
    pm_string_t encoding;

    /* The number of scopes surrounding the code that is being parsed. */
    size_t scopes_count;

    /*
     * The scopes surrounding the code that is being parsed. For most parses
     * this will be NULL, but for evals it will be the locals that are in scope
     * surrounding the eval. Scopes are ordered from the outermost scope to the
     * innermost one.
     */
    pm_options_scope_t *scopes;

    /*
     * The version of prism that we should be parsing with. This is used to
     * allow consumers to specify which behavior they want in case they need to
     * parse exactly as a specific version of CRuby.
     */
    pm_options_version_t version;

    /* A bitset of the various options that were set on the command line. */
    uint8_t command_line;

    /*
    * Whether or not the frozen string literal option has been set.
    * May be:
    *  - PM_OPTIONS_FROZEN_STRING_LITERAL_DISABLED
    *  - PM_OPTIONS_FROZEN_STRING_LITERAL_ENABLED
    *  - PM_OPTIONS_FROZEN_STRING_LITERAL_UNSET
    */
    int8_t frozen_string_literal;

    /*
     * Whether or not the parser should raise an error when it encounters an
     * error. By default this is off, but can be turned on in the case that you
     * want nicely formatted syntax errors. The values that this can be set to
     * are:
     *  - 0 - do not raise an error, just return the errors in the result
     *  - PM_ERRORS_FORMAT_PLAIN - raise a plain error with no formatting
     *  - PM_ERRORS_FORMAT_STYLE - raise an error with bold formatting
     *  - PM_ERRORS_FORMAT_COLOR - raise an error with color formatting
     */
    uint8_t raise_error;

    /*
     * Whether or not the encoding magic comments should be respected. This is a
     * niche use-case where you want to parse a file with a specific encoding
     * but ignore any encoding magic comments at the top of the file.
     */
    bool encoding_locked;

    /*
     * When the file being parsed is the main script, the shebang will be
     * considered for command-line flags (or for implicit -x). The caller needs
     * to pass this information to the parser so that it can behave correctly.
     */
    bool main_script;

    /*
     * When the file being parsed is considered a "partial" script, jumps will
     * not be marked as errors if they are not contained within loops/blocks.
     * This is used in the case that you're parsing a script that you know will
     * be embedded inside another script later, but you do not have that context
     * yet. For example, when parsing an ERB template that will be evaluated
     * inside another script.
     */
    bool partial_script;

    /*
     * Whether or not the parser should freeze the nodes that it creates. This
     * makes it possible to have a deeply frozen AST that is safe to share
     * between concurrency primitives.
     */
    bool freeze;

    /*
     * Whether or not the parser should attach comments to the nodes that own
     * them after parsing. When this is set, the parser's comment list is
     * sorted by start offset and every comment is assigned an owning node.
     */
    bool attach_comments;
};

/* Free the internal memory associated with the options. */
void pm_options_cleanup(pm_options_t *options);

/*
 * Deserialize an options struct from the given binary string. This is used to
 * pass options to the parser from an FFI call so that consumers of the library
 * from an FFI perspective don't have to worry about the structure of our
 * options structs. Since the source of these calls will be from Ruby
 * implementation internals we assume it is from a trusted source.
 *
 * `data` is assumed to be a valid pointer pointing to well-formed data. The
 * layout of this data should be the same every time, and is described below:
 *
 * | # bytes | field                      |
 * | ------- | -------------------------- |
 * | `4`     | the length of the filepath |
 * | ...     | the filepath bytes         |
 * | `4`     | the line number            |
 * | `4`     | the length the encoding    |
 * | ...     | the encoding bytes         |
 * | `1`     | frozen string literal      |
 * | `1`     | -p command line option     |
 * | `1`     | -n command line option     |
 * | `1`     | -l command line option     |
 * | `1`     | -a command line option     |
 * | `1`     | the version                |
 * | `1`     | encoding locked            |
 * | `1`     | main script                |
 * | `1`     | partial script             |
 * | `1`     | freeze                     |
 * | `1`     | attach comments            |
 * | `4`     | the number of scopes       |
 * | ...     | the scopes                 |
 *
 * The version field is an enum, so it should be one of the following values:
 *
 * | value | version                   |
 * | ----- | ------------------------- |
 * | `0`   | use the latest version of prism |
 * | `1`   | use the version of prism that is vendored in CRuby 3.3.0 |
 * | `2`   | use the version of prism that is vendored in CRuby 3.4.0 |
 * | `3`   | use the version of prism that is vendored in CRuby 4.0.0 |
 * | `4`   | use the version of prism that is vendored in CRuby 4.1.0 |
 *
 * Each scope is laid out as follows:
 *
 * | # bytes | field                      |
 * | ------- | -------------------------- |
 * | `4`     | the number of locals       |
 * | `1`     | the forwarding flags       |
 * | ...     | the locals                 |
 *
 * Each local is laid out as follows:
 *
 * | # bytes | field                      |
 * | ------- | -------------------------- |
 * | `4`     | the length of the local    |
 * | ...     | the local bytes            |
 *
 * Some additional things to note about this layout:
 *
 * * The filepath can have a length of 0, in which case we'll consider it an
 *   empty string.
 * * The line number should be 0-indexed.
 * * The encoding can have a length of 0, in which case we'll use the default
 *   encoding (UTF-8). If it's not 0, it should correspond to a name of an
 *   encoding that can be passed to `Encoding.find` in Ruby.
 * * The frozen string literal, encoding locked, main script, and partial script
 *   fields are booleans, so their values should be either 0 or 1.
 * * The number of scopes can be 0.
 */
void pm_options_read(pm_options_t *options, const char *data);



/* ======== prism/internal/parser.h (inlined) ======== */
#define PRISM_INTERNAL_PARSER_H


/* ======== prism/compiler/accel.h (inlined) ======== */
/**
 * @file compiler/accel.h
 */
#define PRISM_COMPILER_ACCEL_H


/* ======== prism/compiler/endianness.h (inlined) ======== */
/**
 * @file compiler/endianness.h
 */
#define PRISM_COMPILER_ENDIANNESS_H

/**
 * Detect endianness at compile-time through the use of predefined macros.
 */
#if defined(_WIN32) || defined(__LITTLE_ENDIAN__) || (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define PRISM_LITTLE_ENDIAN_COMPTIME
#endif

/**
 * Determine endianness at runtime, either through predefined macros or through
 * a runtime check that is usually folded.
 */
#if defined(PRISM_LITTLE_ENDIAN_COMPTIME)
#define PRISM_LITTLE_ENDIAN_RUNTIME 1
#elif defined(__BIG_ENDIAN__) || (defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define PRISM_LITTLE_ENDIAN_RUNTIME 0
#else
#include <stdint.h>

static inline int
pm_little_endian(void) {
    const union { uint32_t u; uint8_t c[4]; } one = { 1 };
    return one.c[0];
}

#define PRISM_LITTLE_ENDIAN_RUNTIME pm_little_endian()
#endif



/**
 * Platform detection for SIMD/fast-path implementations. At most one of these
 * macros is defined, selecting the best available vectorization strategy.
 *
 * Selection is made at compile time with no runtime CPU detection, and
 * precompiled binaries run on machines other than the one that built them. So
 * each strategy relies only on instructions that the architecture baseline
 * guarantees: NEON is mandatory on AArch64 and SSE2 is mandatory on x86-64.
 */
#if (defined(__aarch64__) && defined(__ARM_NEON)) || (defined(_MSC_VER) && defined(_M_ARM64))
#   define PRISM_HAS_NEON
#elif (defined(__x86_64__) && defined(__SSE2__)) || (defined(_MSC_VER) && defined(_M_X64))
#   define PRISM_HAS_SSE2
#elif defined(PRISM_LITTLE_ENDIAN_COMPTIME)
#   define PRISM_HAS_SWAR
#endif



// #include "prism/internal/arena.h" - in amalgam

/* ======== prism/internal/comments.h (inlined) ======== */
#define PRISM_INTERNAL_COMMENTS_H

// #include "prism/comments.h" - in amalgam
// #include "prism/parser.h" - in amalgam


/* ======== prism/internal/list.h (inlined) ======== */
#define PRISM_INTERNAL_LIST_H

#include <stddef.h>

/*
 * This struct represents an abstract linked list that provides common
 * functionality. It is meant to be used any time a linked list is necessary to
 * store data.
 *
 * The linked list itself operates off a set of pointers. Because the pointers
 * are not necessarily sequential, they can be of any size. We use this fact to
 * allow the consumer of this linked list to extend the node struct to include
 * any data they want. This is done by using the pm_list_node_t as the first
 * member of the struct.
 *
 * For example, if we want to store a list of integers, we can do the following:
 *
 * ```c
 * typedef struct {
 *     pm_list_node_t node;
 *     int value;
 * } pm_int_node_t;
 *
 * pm_list_t list = { 0 };
 * pm_int_node_t *node = xmalloc(sizeof(pm_int_node_t));
 * node->value = 5;
 *
 * pm_list_append(&list, &node->node);
 * ```
 *
 * The pm_list_t struct is used to represent the overall linked list. It
 * contains a pointer to the head and tail of the list. This allows for easy
 * iteration and appending of new nodes.
 */
typedef struct pm_list_node {
    /* A pointer to the next node in the list. */
    struct pm_list_node *next;
} pm_list_node_t;

/*
 * This represents the overall linked list. It keeps a pointer to the head and
 * tail so that iteration is easy and pushing new nodes is easy.
 */
typedef struct {
    /* The size of the list. */
    size_t size;

    /* A pointer to the head of the list. */
    pm_list_node_t *head;

    /* A pointer to the tail of the list. */
    pm_list_node_t *tail;
} pm_list_t;

/* Returns the size of the list. */
size_t pm_list_size(pm_list_t *list);

/* Append a node to the given list. */
void pm_list_append(pm_list_t *list, pm_list_node_t *node);



#include <stdint.h>

/* A comment found while parsing. */
struct pm_comment_t {
    /* The embedded base node. */
    pm_list_node_t node;

    /* The location of the comment in the source. */
    pm_location_t location;

    /* The type of the comment. */
    pm_comment_type_t type;
};

/*
 * The result of attaching comments to the nodes that own them. All of the
 * arrays are allocated in the parser's metadata arena.
 */
typedef struct {
    /* The comments found while parsing, sorted by start offset. */
    const pm_comment_t **comments;

    /*
     * Indices into comments, grouped by owning node in order of node id and
     * sorted by start offset within each group. A node's comments are not
     * necessarily contiguous in comments, because a child can own a comment
     * that falls between two comments owned by its parent.
     */
    uint32_t *attachments;

    /* The slice of attachments for each node, indexed by node id. */
    pm_comment_range_t *ranges;

    /* The number of entries in ranges. */
    uint32_t ranges_size;
} pm_comment_attachments_t;

/*
 * Sort the parser's comment list in place by start offset, then assign every
 * comment to the node that owns it. This is called after parsing when the
 * attach_comments option is set, before the parser's scratch arena is released,
 * because the walk allocates from it.
 */
void pm_comments_attach(pm_parser_t *parser, const pm_node_t *root);


// #include "prism/internal/constant_pool.h" - in amalgam

/* ======== prism/internal/encoding.h (inlined) ======== */
#define PRISM_INTERNAL_ENCODING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * This struct defines the functions necessary to implement the encoding
 * interface so we can determine how many bytes the subsequent character takes.
 * Each callback should return the number of bytes, or 0 if the next bytes are
 * invalid for the encoding and type.
 */
typedef struct {
    /*
     * Return the number of bytes that the next character takes if it is valid
     * in the encoding. Does not read more than n bytes. It is assumed that n is
     * at least 1.
     */
    size_t (*char_width)(const uint8_t *b, ptrdiff_t n);

    /*
     * Return the number of bytes that the next character takes if it is valid
     * in the encoding and is alphabetical. Does not read more than n bytes. It
     * is assumed that n is at least 1.
     */
    size_t (*alpha_char)(const uint8_t *b, ptrdiff_t n);

    /*
     * Return the number of bytes that the next character takes if it is valid
     * in the encoding and is alphanumeric. Does not read more than n bytes. It
     * is assumed that n is at least 1.
     */
    size_t (*alnum_char)(const uint8_t *b, ptrdiff_t n);

    /*
     * Return true if the next character is valid in the encoding and is an
     * uppercase character. Does not read more than n bytes. It is assumed that
     * n is at least 1.
     */
    bool (*isupper_char)(const uint8_t *b, ptrdiff_t n);

    /*
     * The name of the encoding. This should correspond to a value that can be
     * passed to Encoding.find in Ruby.
     */
    const char *name;

    /* Return true if the encoding is a multibyte encoding. */
    bool multibyte;
} pm_encoding_t;

/*
 * All of the lookup tables use the first bit of each embedded byte to indicate
 * whether the codepoint is alphabetical.
 */
#define PRISM_ENCODING_ALPHABETIC_BIT 1 << 0

/*
 * All of the lookup tables use the second bit of each embedded byte to indicate
 * whether the codepoint is alphanumeric.
 */
#define PRISM_ENCODING_ALPHANUMERIC_BIT 1 << 1

/*
 * All of the lookup tables use the third bit of each embedded byte to indicate
 * whether the codepoint is uppercase.
 */
#define PRISM_ENCODING_UPPERCASE_BIT 1 << 2

/* Return the size of the next character in the UTF-8 encoding. */
size_t pm_encoding_utf_8_char_width(const uint8_t *b, ptrdiff_t n);

/*
 * Return the size of the next character in the UTF-8 encoding if it is an
 * alphabetical character.
 */
size_t pm_encoding_utf_8_alpha_char(const uint8_t *b, ptrdiff_t n);

/*
 * Return the size of the next character in the UTF-8 encoding if it is an
 * alphanumeric character.
 */
size_t pm_encoding_utf_8_alnum_char(const uint8_t *b, ptrdiff_t n);

/*
 * Return true if the next character in the UTF-8 encoding if it is an uppercase
 * character.
 */
bool pm_encoding_utf_8_isupper_char(const uint8_t *b, ptrdiff_t n);

/*
 * This lookup table is referenced in both the UTF-8 encoding file and the
 * parser directly in order to speed up the default encoding processing. It is
 * used to indicate whether a character is alphabetical, alphanumeric, or
 * uppercase in unicode mappings.
 */
extern const uint8_t pm_encoding_unicode_table[256];

/* These are all of the encodings that prism supports. */
typedef enum {
    PM_ENCODING_UTF_8 = 0,
    PM_ENCODING_US_ASCII,
    PM_ENCODING_ASCII_8BIT,
    PM_ENCODING_EUC_JP,
    PM_ENCODING_WINDOWS_31J,

/* We optionally support excluding the full set of encodings to only support the
 * minimum necessary to process Ruby code without encoding comments. */
#ifndef PRISM_ENCODING_EXCLUDE_FULL
    PM_ENCODING_BIG5,
    PM_ENCODING_BIG5_HKSCS,
    PM_ENCODING_BIG5_UAO,
    PM_ENCODING_CESU_8,
    PM_ENCODING_CP51932,
    PM_ENCODING_CP850,
    PM_ENCODING_CP852,
    PM_ENCODING_CP855,
    PM_ENCODING_CP949,
    PM_ENCODING_CP950,
    PM_ENCODING_CP951,
    PM_ENCODING_EMACS_MULE,
    PM_ENCODING_EUC_JP_MS,
    PM_ENCODING_EUC_JIS_2004,
    PM_ENCODING_EUC_KR,
    PM_ENCODING_EUC_TW,
    PM_ENCODING_GB12345,
    PM_ENCODING_GB18030,
    PM_ENCODING_GB1988,
    PM_ENCODING_GB2312,
    PM_ENCODING_GBK,
    PM_ENCODING_IBM437,
    PM_ENCODING_IBM720,
    PM_ENCODING_IBM737,
    PM_ENCODING_IBM775,
    PM_ENCODING_IBM852,
    PM_ENCODING_IBM855,
    PM_ENCODING_IBM857,
    PM_ENCODING_IBM860,
    PM_ENCODING_IBM861,
    PM_ENCODING_IBM862,
    PM_ENCODING_IBM863,
    PM_ENCODING_IBM864,
    PM_ENCODING_IBM865,
    PM_ENCODING_IBM866,
    PM_ENCODING_IBM869,
    PM_ENCODING_ISO_8859_1,
    PM_ENCODING_ISO_8859_2,
    PM_ENCODING_ISO_8859_3,
    PM_ENCODING_ISO_8859_4,
    PM_ENCODING_ISO_8859_5,
    PM_ENCODING_ISO_8859_6,
    PM_ENCODING_ISO_8859_7,
    PM_ENCODING_ISO_8859_8,
    PM_ENCODING_ISO_8859_9,
    PM_ENCODING_ISO_8859_10,
    PM_ENCODING_ISO_8859_11,
    PM_ENCODING_ISO_8859_13,
    PM_ENCODING_ISO_8859_14,
    PM_ENCODING_ISO_8859_15,
    PM_ENCODING_ISO_8859_16,
    PM_ENCODING_KOI8_R,
    PM_ENCODING_KOI8_U,
    PM_ENCODING_MAC_CENT_EURO,
    PM_ENCODING_MAC_CROATIAN,
    PM_ENCODING_MAC_CYRILLIC,
    PM_ENCODING_MAC_GREEK,
    PM_ENCODING_MAC_ICELAND,
    PM_ENCODING_MAC_JAPANESE,
    PM_ENCODING_MAC_ROMAN,
    PM_ENCODING_MAC_ROMANIA,
    PM_ENCODING_MAC_THAI,
    PM_ENCODING_MAC_TURKISH,
    PM_ENCODING_MAC_UKRAINE,
    PM_ENCODING_SHIFT_JIS,
    PM_ENCODING_SJIS_DOCOMO,
    PM_ENCODING_SJIS_KDDI,
    PM_ENCODING_SJIS_SOFTBANK,
    PM_ENCODING_STATELESS_ISO_2022_JP,
    PM_ENCODING_STATELESS_ISO_2022_JP_KDDI,
    PM_ENCODING_TIS_620,
    PM_ENCODING_UTF8_MAC,
    PM_ENCODING_UTF8_DOCOMO,
    PM_ENCODING_UTF8_KDDI,
    PM_ENCODING_UTF8_SOFTBANK,
    PM_ENCODING_WINDOWS_1250,
    PM_ENCODING_WINDOWS_1251,
    PM_ENCODING_WINDOWS_1252,
    PM_ENCODING_WINDOWS_1253,
    PM_ENCODING_WINDOWS_1254,
    PM_ENCODING_WINDOWS_1255,
    PM_ENCODING_WINDOWS_1256,
    PM_ENCODING_WINDOWS_1257,
    PM_ENCODING_WINDOWS_1258,
    PM_ENCODING_WINDOWS_874,
#endif

    PM_ENCODING_MAXIMUM
} pm_encoding_type_t;

/* This is the table of all of the encodings that prism supports. */
extern const pm_encoding_t pm_encodings[PM_ENCODING_MAXIMUM];

/*
 * This is the default UTF-8 encoding. We need a reference to it to quickly
 * create parsers.
 */
#define PM_ENCODING_UTF_8_ENTRY (&pm_encodings[PM_ENCODING_UTF_8])

/*
 * This is the US-ASCII encoding. We need a reference to it to be able to
 * compare against it when a string is being created because it could possibly
 * need to fall back to ASCII-8BIT.
 */
#define PM_ENCODING_US_ASCII_ENTRY (&pm_encodings[PM_ENCODING_US_ASCII])

/*
 * This is the ASCII-8BIT encoding. We need a reference to it so that pm_strpbrk
 * can compare against it because invalid multibyte characters are not a thing
 * in this encoding. It is also needed for handling Regexp encoding flags.
 */
#define PM_ENCODING_ASCII_8BIT_ENTRY (&pm_encodings[PM_ENCODING_ASCII_8BIT])

/*
 * This is the EUC-JP encoding. We need a reference to it to quickly process
 * regular expression modifiers.
 */
#define PM_ENCODING_EUC_JP_ENTRY (&pm_encodings[PM_ENCODING_EUC_JP])

/*
 * This is the Windows-31J encoding. We need a reference to it to quickly
 * process regular expression modifiers.
 */
#define PM_ENCODING_WINDOWS_31J_ENTRY (&pm_encodings[PM_ENCODING_WINDOWS_31J])

/*
 * Parse the given name of an encoding and return a pointer to the corresponding
 * encoding struct if one can be found, otherwise return NULL.
 */
const pm_encoding_t * pm_encoding_find(const uint8_t *start, const uint8_t *end);


// #include "prism/internal/list.h" - in amalgam
// #include "prism/internal/options.h" - in amalgam

/* ======== prism/internal/static_literals.h (inlined) ======== */
#define PRISM_INTERNAL_STATIC_LITERALS_H

// #include "prism/ast.h" - in amalgam
// #include "prism/buffer.h" - in amalgam
// #include "prism/parser.h" - in amalgam

/*
 * Certain sets of nodes (hash keys and when clauses) check for duplicate nodes
 * to alert the user of potential issues. To do this, we keep a set of the nodes
 * that have been seen so far, and compare whenever we find a new node.
 */
typedef struct {
    /* The node stored in this slot, or NULL if the slot is empty. */
    pm_node_t *node;

    /* The hash of the node, kept so that it is never recomputed. */
    uint64_t hash;
} pm_static_literals_entry_t;

/*
 * The number of nodes a set holds directly before it moves them into a hash
 * table. Most sets are this small, so they are searched linearly without
 * hashing their nodes or allocating any memory.
 */
#define PM_STATIC_LITERALS_INLINE_CAPACITY 4

typedef struct {
    /*
     * The nodes in the set while it has no hash table. Once the set outgrows
     * this array, its nodes move into the hash table and this is unused.
     */
    pm_node_t *nodes[PM_STATIC_LITERALS_INLINE_CAPACITY];

    /* The array of entries in the hash table, or NULL if there is none. */
    pm_static_literals_entry_t *entries;

    /* The number of nodes in the set. */
    uint32_t size;

    /* The number of entries allocated in the hash table, or 0 if there is none. */
    uint32_t capacity;
} pm_static_literals_t;

/*
 * Add a node to the set of static literals.
 */
pm_node_t * pm_static_literals_add(const pm_parser_t *parser, pm_static_literals_t *literals, pm_node_t *node, bool replace);

/*
 * Free the internal memory associated with the given static literals set.
 */
void pm_static_literals_free(pm_static_literals_t *literals);

/*
 * Create a string-based representation of the given static literal.
 */
void pm_static_literal_inspect(pm_buffer_t *buffer, const pm_parser_t *parser, const pm_node_t *node);



/* ======== prism/internal/strpbrk.h (inlined) ======== */
#define PRISM_INTERNAL_STRPBRK_H

// #include "prism/parser.h" - in amalgam

/* The maximum number of bytes in a strpbrk charset. */
#define PM_STRPBRK_CACHE_SIZE 16

#include <stddef.h>
#include <stdint.h>

/*
 * Here we have rolled our own version of strpbrk. The standard library strpbrk
 * has undefined behavior when the source string is not null-terminated. We want
 * to support strings that are not null-terminated because pm_parse does not
 * have the contract that the string is null-terminated. (This is desirable
 * because it means the extension can call pm_parse with the result of a call to
 * mmap).
 *
 * The standard library strpbrk also does not support passing a maximum length
 * to search. We want to support this for the reason mentioned above, but we
 * also don't want it to stop on null bytes. Ruby actually allows null bytes
 * within strings, comments, regular expressions, etc. So we need to be able to
 * skip past them.
 *
 * Finally, we want to support encodings wherein the charset could contain
 * characters that are trailing bytes of multi-byte characters. For example, in
 * Shift-JIS, the backslash character can be a trailing byte. In that case we
 * need to take a slower path and iterate one multi-byte character at a time.
 */
const uint8_t * pm_strpbrk(pm_parser_t *parser, const uint8_t *source, const uint8_t *charset, ptrdiff_t length, bool validate);



// #include "prism/ast.h" - in amalgam
// #include "prism/line_offset_list.h" - in amalgam
// #include "prism/parser.h" - in amalgam

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * This enum provides various bits that represent different kinds of states that
 * the lexer can track. This is used to determine which kind of token to return
 * based on the context of the parser.
 */
typedef enum {
    PM_LEX_STATE_BIT_BEG,
    PM_LEX_STATE_BIT_END,
    PM_LEX_STATE_BIT_ENDARG,
    PM_LEX_STATE_BIT_ENDFN,
    PM_LEX_STATE_BIT_ARG,
    PM_LEX_STATE_BIT_CMDARG,
    PM_LEX_STATE_BIT_MID,
    PM_LEX_STATE_BIT_FNAME,
    PM_LEX_STATE_BIT_DOT,
    PM_LEX_STATE_BIT_CLASS,
    PM_LEX_STATE_BIT_LABEL,
    PM_LEX_STATE_BIT_LABELED,
    PM_LEX_STATE_BIT_FITEM
} pm_lex_state_bit_t;

/*
 * This enum combines the various bits from the above enum into individual
 * values that represent the various states of the lexer.
 */
typedef enum {
    PM_LEX_STATE_NONE = 0,
    PM_LEX_STATE_BEG = (1 << PM_LEX_STATE_BIT_BEG),
    PM_LEX_STATE_END = (1 << PM_LEX_STATE_BIT_END),
    PM_LEX_STATE_ENDARG = (1 << PM_LEX_STATE_BIT_ENDARG),
    PM_LEX_STATE_ENDFN = (1 << PM_LEX_STATE_BIT_ENDFN),
    PM_LEX_STATE_ARG = (1 << PM_LEX_STATE_BIT_ARG),
    PM_LEX_STATE_CMDARG = (1 << PM_LEX_STATE_BIT_CMDARG),
    PM_LEX_STATE_MID = (1 << PM_LEX_STATE_BIT_MID),
    PM_LEX_STATE_FNAME = (1 << PM_LEX_STATE_BIT_FNAME),
    PM_LEX_STATE_DOT = (1 << PM_LEX_STATE_BIT_DOT),
    PM_LEX_STATE_CLASS = (1 << PM_LEX_STATE_BIT_CLASS),
    PM_LEX_STATE_LABEL = (1 << PM_LEX_STATE_BIT_LABEL),
    PM_LEX_STATE_LABELED = (1 << PM_LEX_STATE_BIT_LABELED),
    PM_LEX_STATE_FITEM = (1 << PM_LEX_STATE_BIT_FITEM),
    PM_LEX_STATE_BEG_ANY = PM_LEX_STATE_BEG | PM_LEX_STATE_MID | PM_LEX_STATE_CLASS,
    PM_LEX_STATE_ARG_ANY = PM_LEX_STATE_ARG | PM_LEX_STATE_CMDARG,
    PM_LEX_STATE_END_ANY = PM_LEX_STATE_END | PM_LEX_STATE_ENDARG | PM_LEX_STATE_ENDFN
} pm_lex_state_t;

/*
 * The type of quote that a heredoc uses.
 */
typedef enum {
    PM_HEREDOC_QUOTE_NONE,
    PM_HEREDOC_QUOTE_SINGLE = '\'',
    PM_HEREDOC_QUOTE_DOUBLE = '"',
    PM_HEREDOC_QUOTE_BACKTICK = '`',
} pm_heredoc_quote_t;

/*
 * The type of indentation that a heredoc uses.
 */
typedef enum {
    PM_HEREDOC_INDENT_NONE,
    PM_HEREDOC_INDENT_DASH,
    PM_HEREDOC_INDENT_TILDE,
} pm_heredoc_indent_t;

/*
 * All of the information necessary to store to lexing a heredoc.
 */
typedef struct {
    /* A pointer to the start of the heredoc identifier. */
    const uint8_t *ident_start;

    /* The length of the heredoc identifier. */
    size_t ident_length;

    /* The type of quote that the heredoc uses. */
    pm_heredoc_quote_t quote;

    /* The type of indentation that the heredoc uses. */
    pm_heredoc_indent_t indent;
} pm_heredoc_lex_mode_t;

/*
 * When lexing Ruby source, the lexer has a small amount of state to tell which
 * kind of token it is currently lexing. For example, when we find the start of
 * a string, the first token that we return is a TOKEN_STRING_BEGIN token. After
 * that the lexer is now in the PM_LEX_STRING mode, and will return tokens that
 * are found as part of a string.
 */
typedef struct pm_lex_mode {
    /* The type of this lex mode. */
    enum {
        /* This state is used when any given token is being lexed. */
        PM_LEX_DEFAULT,

        /*
         * This state is used when we're lexing as normal but inside an embedded
         * expression of a string.
         */
        PM_LEX_EMBEXPR,

        /*
         * This state is used when we're lexing a variable that is embedded
         * directly inside of a string with the # shorthand.
         */
        PM_LEX_EMBVAR,

        /* This state is used when you are inside the content of a heredoc. */
        PM_LEX_HEREDOC,

        /*
         * This state is used when we are lexing a list of tokens, as in a %w
         * word list literal or a %i symbol list literal.
         */
        PM_LEX_LIST,

        /*
         * This state is used when a regular expression has been begun and we
         * are looking for the terminator.
         */
        PM_LEX_REGEXP,

        /*
         * This state is used when we are lexing a string or a string-like
         * token, as in string content with either quote or an xstring.
         */
        PM_LEX_STRING
    } mode;

    /* The data associated with this type of lex mode. */
    union {
        struct {
            /* This keeps track of the nesting level of the list. */
            size_t nesting;

            /* Whether or not interpolation is allowed in this list. */
            bool interpolation;

            /*
             * Whether any token has been emitted from this list. A word
             * separator delimits the opener from the first word, so one
             * without source characters is emitted when the list does not
             * start with whitespace.
             */
            bool started;

            /*
             * Whether the previously emitted token was a word separator. A
             * word separator delimits the last word from the terminator, so
             * one without source characters is emitted when the list does
             * not end with whitespace.
             */
            bool separated;

            /*
             * When lexing a list, it takes into account balancing the
             * terminator if the terminator is one of (), [], {}, or <>.
             */
            uint8_t incrementor;

            /* This is the terminator of the list literal. */
            uint8_t terminator;

            /*
             * This is the character set that should be used to delimit the
             * tokens within the list.
             */
            uint8_t breakpoints[PM_STRPBRK_CACHE_SIZE];
        } list;

        struct {
            /*
             * This keeps track of the nesting level of the regular expression.
             */
            size_t nesting;

            /*
             * When lexing a regular expression, it takes into account balancing
             * the terminator if the terminator is one of (), [], {}, or <>.
             */
            uint8_t incrementor;

            /* This is the terminator of the regular expression. */
            uint8_t terminator;

            /*
             * This is the character set that should be used to delimit the
             * tokens within the regular expression.
             */
            uint8_t breakpoints[PM_STRPBRK_CACHE_SIZE];
        } regexp;

        struct {
            /* This keeps track of the nesting level of the string. */
            size_t nesting;

            /* Whether or not interpolation is allowed in this string. */
            bool interpolation;

            /*
             * Whether or not at the end of the string we should allow a :,
             * which would indicate this was a dynamic symbol instead of a
             * string.
             */
            bool label_allowed;

            /*
             * When lexing a string, it takes into account balancing the
             * terminator if the terminator is one of (), [], {}, or <>.
             */
            uint8_t incrementor;

            /*
             * This is the terminator of the string. It is typically either a
             * single or double quote.
             */
            uint8_t terminator;

            /*
             * This is the character set that should be used to delimit the
             * tokens within the string.
             */
            uint8_t breakpoints[PM_STRPBRK_CACHE_SIZE];
        } string;

        struct {
            /*
             * All of the data necessary to lex a heredoc.
             */
            pm_heredoc_lex_mode_t base;

            /*
             * This is the pointer to the character where lexing should resume
             * once the heredoc has been completely processed.
             */
            const uint8_t *next_start;

            /*
             * This is used to track the amount of common whitespace on each
             * line so that we know how much to dedent each line in the case of
             * a tilde heredoc.
             */
            size_t *common_whitespace;

            /* True if the previous token ended with a line continuation. */
            bool line_continuation;
        } heredoc;
    } as;

    /* The previous lex state so that it knows how to pop. */
    struct pm_lex_mode *prev;
} pm_lex_mode_t;

/*
 * While parsing, we keep track of a stack of contexts. This is helpful for
 * error recovery so that we can pop back to a previous context when we hit a
 * token that is understood by a parent context but not by the current context.
 */
typedef enum {
    /* a null context, used for returning a value from a function */
    PM_CONTEXT_NONE = 0,

    /* a begin statement */
    PM_CONTEXT_BEGIN,

    /* an ensure statement with an explicit begin */
    PM_CONTEXT_BEGIN_ENSURE,

    /* a rescue else statement with an explicit begin */
    PM_CONTEXT_BEGIN_ELSE,

    /* a rescue statement with an explicit begin */
    PM_CONTEXT_BEGIN_RESCUE,

    /* expressions in block arguments using braces */
    PM_CONTEXT_BLOCK_BRACES,

    /* expressions in block arguments using do..end */
    PM_CONTEXT_BLOCK_KEYWORDS,

    /* an ensure statement within a do..end block */
    PM_CONTEXT_BLOCK_ENSURE,

    /* a rescue else statement within a do..end block */
    PM_CONTEXT_BLOCK_ELSE,

    /* expressions in block parameters `foo do |...| end ` */
    PM_CONTEXT_BLOCK_PARAMETERS,

    /* a rescue statement within a do..end block */
    PM_CONTEXT_BLOCK_RESCUE,

    /* a case when statements */
    PM_CONTEXT_CASE_WHEN,

    /* a case in statements */
    PM_CONTEXT_CASE_IN,

    /* a class declaration */
    PM_CONTEXT_CLASS,

    /* an ensure statement within a class statement */
    PM_CONTEXT_CLASS_ENSURE,

    /* a rescue else statement within a class statement */
    PM_CONTEXT_CLASS_ELSE,

    /* a rescue statement within a class statement */
    PM_CONTEXT_CLASS_RESCUE,

    /* a method definition */
    PM_CONTEXT_DEF,

    /* an ensure statement within a method definition */
    PM_CONTEXT_DEF_ENSURE,

    /* a rescue else statement within a method definition */
    PM_CONTEXT_DEF_ELSE,

    /* a rescue statement within a method definition */
    PM_CONTEXT_DEF_RESCUE,

    /* a method definition's parameters */
    PM_CONTEXT_DEF_PARAMS,

    /* a defined? expression */
    PM_CONTEXT_DEFINED,

    /* a method definition's default parameter */
    PM_CONTEXT_DEFAULT_PARAMS,

    /* an else clause */
    PM_CONTEXT_ELSE,

    /* an elsif clause */
    PM_CONTEXT_ELSIF,

    /* an interpolated expression */
    PM_CONTEXT_EMBEXPR,

    /* a for loop */
    PM_CONTEXT_FOR,

    /* a for loop's index */
    PM_CONTEXT_FOR_INDEX,

    /* an if statement */
    PM_CONTEXT_IF,

    /* a lambda expression with braces */
    PM_CONTEXT_LAMBDA_BRACES,

    /* a lambda expression with do..end */
    PM_CONTEXT_LAMBDA_DO_END,

    /* an ensure statement within a lambda expression */
    PM_CONTEXT_LAMBDA_ENSURE,

    /* a rescue else statement within a lambda expression */
    PM_CONTEXT_LAMBDA_ELSE,

    /* a rescue statement within a lambda expression */
    PM_CONTEXT_LAMBDA_RESCUE,

    /* the predicate clause of a loop statement */
    PM_CONTEXT_LOOP_PREDICATE,

    /* the top level context */
    PM_CONTEXT_MAIN,

    /* a module declaration */
    PM_CONTEXT_MODULE,

    /* an ensure statement within a module statement */
    PM_CONTEXT_MODULE_ENSURE,

    /* a rescue else statement within a module statement */
    PM_CONTEXT_MODULE_ELSE,

    /* a rescue statement within a module statement */
    PM_CONTEXT_MODULE_RESCUE,

    /* a multiple target expression */
    PM_CONTEXT_MULTI_TARGET,

    /* a parenthesized expression */
    PM_CONTEXT_PARENS,

    /* an END block */
    PM_CONTEXT_POSTEXE,

    /* a predicate inside an if/elsif/unless statement */
    PM_CONTEXT_PREDICATE,

    /* a BEGIN block */
    PM_CONTEXT_PREEXE,

    /* a modifier rescue clause */
    PM_CONTEXT_RESCUE_MODIFIER,

    /* a singleton class definition */
    PM_CONTEXT_SCLASS,

    /* an ensure statement with a singleton class */
    PM_CONTEXT_SCLASS_ENSURE,

    /* a rescue else statement with a singleton class */
    PM_CONTEXT_SCLASS_ELSE,

    /* a rescue statement with a singleton class */
    PM_CONTEXT_SCLASS_RESCUE,

    /* a ternary expression */
    PM_CONTEXT_TERNARY,

    /* an unless statement */
    PM_CONTEXT_UNLESS,

    /* an until statement */
    PM_CONTEXT_UNTIL,

    /* a while statement */
    PM_CONTEXT_WHILE,

    /* the number of contexts, which is not itself a context */
    PM_CONTEXT_MAXIMUM,
} pm_context_t;

/* This is a node in a linked list of contexts. */
typedef struct pm_context_node {
    /* The context that this node represents. */
    pm_context_t context;

    /* A pointer to the previous context in the linked list. */
    struct pm_context_node *prev;

    /* One bit set per context in this list, including one for this node. */
    uint64_t mask;
} pm_context_node_t;

/* The type of shareable constant value that can be set. */
typedef uint8_t pm_shareable_constant_value_t;
static const pm_shareable_constant_value_t PM_SCOPE_SHAREABLE_CONSTANT_NONE = 0x0;
static const pm_shareable_constant_value_t PM_SCOPE_SHAREABLE_CONSTANT_LITERAL = PM_SHAREABLE_CONSTANT_NODE_FLAGS_LITERAL;
static const pm_shareable_constant_value_t PM_SCOPE_SHAREABLE_CONSTANT_EXPERIMENTAL_EVERYTHING = PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_EVERYTHING;
static const pm_shareable_constant_value_t PM_SCOPE_SHAREABLE_CONSTANT_EXPERIMENTAL_COPY = PM_SHAREABLE_CONSTANT_NODE_FLAGS_EXPERIMENTAL_COPY;

/*
 * This tracks an individual local variable in a certain lexical context, as
 * well as the number of times is it read.
 */
typedef struct {
    /* The name of the local variable. */
    pm_constant_id_t name;

    /* The location of the local variable in the source. */
    pm_location_t location;

    /* The index of the local variable in the local table. */
    uint32_t index;

    /* The number of times the local variable is read. */
    uint32_t reads;

    /* The hash of the local variable. */
    uint32_t hash;
} pm_local_t;

/*
 * This is a set of local variables in a certain lexical context (method, class,
 * module, etc.). We need to track how many times these variables are read in
 * order to warn if they only get written.
 */
typedef struct pm_locals {
    /* The number of local variables in the set. */
    uint32_t size;

    /* The capacity of the local variables set. */
    uint32_t capacity;

    /*
     * A bloom filter over constant IDs stored in this set. Used to quickly
     * reject lookups for names that are definitely not present, avoiding the
     * cost of a linear scan or hash probe.
     */
    uint32_t bloom;

    /* The nullable allocated memory for the local variables in the set. */
    pm_local_t *locals;
} pm_locals_t;

/* The flags about scope parameters that can be set. */
typedef uint8_t pm_scope_parameters_t;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_NONE = 0x0;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_FORWARDING_POSITIONALS = 0x1;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_FORWARDING_KEYWORDS = 0x2;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_FORWARDING_BLOCK = 0x4;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_FORWARDING_ALL = 0x8;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_IMPLICIT_DISALLOWED = 0x10;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_NUMBERED_INNER = 0x20;
static const pm_scope_parameters_t PM_SCOPE_PARAMETERS_NUMBERED_FOUND = 0x40;

/*
 * This struct represents a node in a linked list of scopes. Some scopes can see
 * into their parent scopes, while others cannot.
 */
typedef struct pm_scope {
    /* A pointer to the previous scope in the linked list. */
    struct pm_scope *previous;

    /* The IDs of the locals in the given scope. */
    pm_locals_t locals;

    /*
     * This is a list of the implicit parameters contained within the block.
     * These will be processed after the block is parsed to determine the kind
     * of parameters node that should be used and to check if any errors need to
     * be added.
     */
    pm_node_list_t implicit_parameters;

    /*
     * This is a bitfield that indicates the parameters that are being used in
     * this scope. It is a combination of the PM_SCOPE_PARAMETERS_* constants.
     * There are three different kinds of parameters that can be used in a
     * scope:
     *
     * - Ordinary parameters (e.g., def foo(bar); end)
     * - Numbered parameters (e.g., def foo; _1; end)
     * - The it parameter (e.g., def foo; it; end)
     *
     * If ordinary parameters are being used, then certain parameters can be
     * forwarded to another method/structure. Those are indicated by four
     * additional bits in the params field. For example, some combinations of:
     *
     * - def foo(*); end
     * - def foo(**); end
     * - def foo(&); end
     * - def foo(...); end
     */
    pm_scope_parameters_t parameters;

    /*
     * The current state of constant shareability for this scope. This is
     * changed by magic shareable_constant_value comments.
     */
    pm_shareable_constant_value_t shareable_constant;

    /*
     * A boolean indicating whether or not this scope can see into its parent.
     * If closed is true, then the scope cannot see into its parent.
     */
    bool closed;
} pm_scope_t;

/*
 * A struct that represents a stack of boolean values.
 */
typedef uint32_t pm_state_stack_t;

/*
 * This struct represents the overall parser. It contains a reference to the
 * source file, as well as pointers that indicate where in the source it's
 * currently parsing. It also contains the most recent and current token that
 * it's considering.
 */
struct pm_parser_t {
    /* The arena used for all AST-lifetime allocations. Caller-owned. */
    pm_arena_t *arena;

    /*
     * The arena used for parser metadata (comments, diagnostics, etc.), which
     * lives as long as the parser.
     */
    pm_arena_t metadata_arena;

    /*
     * The arena used for state that is only needed while parsing, such as
     * scopes, locals, and contexts. It is released when pm_parse returns, so
     * nothing allocated in it can be reachable from the tree or from the
     * parser's metadata.
     */
    pm_arena_t scratch_arena;

    /*
     * The next node identifier that will be assigned. This is a unique
     * identifier used to track nodes such that the syntax tree can be dropped
     * but the node can be found through another parse.
     */
    uint32_t node_id;

    /*
     * A single-entry cache for pm_parser_constant_id_raw. Avoids redundant
     * constant pool lookups when the same token is resolved multiple times
     * (e.g., once during lexing for local variable detection, and again
     * during parsing for node creation).
     */
    struct {
        const uint8_t *start;
        const uint8_t *end;
        pm_constant_id_t id;
    } constant_cache;

    /* The current state of the lexer. */
    pm_lex_state_t lex_state;

    /* Tracks the current nesting of (), [], and {}. */
    int enclosure_nesting;

    /*
     * Used to temporarily track the nesting of enclosures to determine if a {
     * is the beginning of a lambda following the parameters of a lambda.
     */
    int lambda_enclosure_nesting;

    /*
     * Used to track the nesting of braces to ensure we get the correct value
     * when we are interpolating blocks with braces.
     */
    int brace_nesting;

    /*
     * The stack used to determine if a do keyword belongs to the predicate of a
     * while, until, or for loop.
     */
    pm_state_stack_t do_loop_stack;

    /*
     * The stack used to determine if a do keyword belongs to the beginning of a
     * block.
     */
    pm_state_stack_t accepts_block_stack;

    /* A stack of lex modes, linked through their prev pointers. */
    struct {
        /* The current mode of the lexer. */
        pm_lex_mode_t *current;

        /*
         * The mode at the bottom of the stack, which is never popped. Every
         * other mode is allocated from the scratch arena.
         */
        pm_lex_mode_t base;

        /*
         * Lex modes that have been popped, kept for reuse by the next push.
         * They are allocated from the scratch arena, so they are never freed
         * individually.
         */
        pm_lex_mode_t *free;
    } lex_modes;

    /* The pointer to the start of the source. */
    const uint8_t *start;

    /* The pointer to the end of the source. */
    const uint8_t *end;

    /* The previous token we were considering. */
    pm_token_t previous;

    /* The current token we're considering. */
    pm_token_t current;

    /*
     * This is a special field set on the parser when we need the parser to jump
     * to a specific location when lexing the next token, as opposed to just
     * using the end of the previous token. Normally this is NULL.
     */
    const uint8_t *next_start;

    /*
     * This field indicates the end of a heredoc whose identifier was found on
     * the current line. If another heredoc is found on the same line, then this
     * will be moved forward to the end of that heredoc. If no heredocs are
     * found on a line then this is NULL.
     */
    const uint8_t *heredoc_end;

    /* The list of comments that have been found while parsing. */
    pm_list_t comment_list;

    /*
     * The attachments of comments to the nodes that own them, populated after
     * parsing when the attach_comments option is set.
     */
    pm_comment_attachments_t comment_attachments;

    /* The list of magic comments that have been found while parsing. */
    pm_list_t magic_comment_list;

    /*
     * An optional location that represents the location of the __END__ marker
     * and the rest of the content of the file. This content is loaded into the
     * DATA constant when the file being parsed is the main file being executed.
     */
    pm_location_t data_loc;

    /* The list of warnings that have been found while parsing. */
    pm_list_t warning_list;

    /* The list of errors that have been found while parsing. */
    pm_list_t error_list;

    /* The current local scope. */
    pm_scope_t *current_scope;

    /*
     * Scopes that have been popped, kept for reuse by the next push. Scopes
     * are allocated from the scratch arena, so they are never freed
     * individually.
     */
    pm_scope_t *free_scopes;

    /* The current parsing context. */
    pm_context_node_t *current_context;

    /*
     * Context nodes that have been popped, kept for reuse by the next push.
     * Context nodes are allocated from the scratch arena, so they are never
     * freed individually.
     */
    pm_context_node_t *free_contexts;

    /*
     * The encoding functions for the current file is attached to the parser as
     * it's parsing so that it can change with a magic comment.
     */
    const pm_encoding_t *encoding;

    /*
     * When the encoding that is being used to parse the source is changed by
     * prism, we provide the ability here to call out to a user-defined
     * function.
     */
    pm_encoding_changed_callback_t encoding_changed_callback;

    /*
     * This pointer indicates where a comment must start if it is to be
     * considered an encoding comment.
     */
    const uint8_t *encoding_comment_start;

    /*
     * When you are lexing through a file, the lexer needs all of the information
     * that the parser additionally provides (for example, the local table). So if
     * you want to properly lex Ruby, you need to actually lex it in the context of
     * the parser. In order to provide this functionality, we optionally allow a
     * struct to be attached to the parser that calls back out to a user-provided
     * callback when each token is lexed.
     */
    struct {
        /*
         * This is the callback that is called when a token is lexed. It is
         * passed the opaque data pointer, the parser, and the token that was
         * lexed.
         */
        pm_lex_callback_t callback;

        /*
         * This opaque pointer is used to provide whatever information the user
         * deemed necessary to the callback. In our case we use it to pass the
         * array that the tokens get appended into.
         */
        void *data;
    } lex_callback;

    /*
     * This is the path of the file being parsed. We use the filepath when
     * constructing SourceFileNodes.
     */
    pm_string_t filepath;

    /*
     * This constant pool keeps all of the constants defined throughout the file
     * so that we can reference them later.
     */
    pm_constant_pool_t constant_pool;

    /* This is the list of line offsets in the source file. */
    pm_line_offset_list_t line_offsets;

    /*
     * State communicated from the lexer to the parser for integer tokens.
     */
    struct {
        /*
         * A flag indicating the base of the integer (binary, octal, decimal,
         * hexadecimal). Set during lexing and read during node creation.
         */
        pm_node_flags_t base;

        /*
         * When lexing a decimal integer that fits in a uint32_t, we compute
         * the value during lexing to avoid re-scanning the digits during
         * parsing. If lexed is true, this holds the result and
         * pm_integer_parse can be skipped.
         */
        uint32_t value;

        /* Whether value holds a valid pre-computed integer. */
        bool lexed;
    } integer;

    /*
     * This string is used to pass information from the lexer to the parser. It
     * is particularly necessary because of escape sequences.
     */
    pm_string_t current_string;

    /*
     * The line number at the start of the parse. This will be used to offset
     * the line numbers of all of the locations.
     */
    int32_t start_line;

    /*
     * When a string-like expression is being lexed, any byte or escape sequence
     * that resolves to a value whose top bit is set (i.e., >= 0x80) will
     * explicitly set the encoding to the same encoding as the source.
     * Alternatively, if a unicode escape sequence is used (e.g., \\u{80}) that
     * resolves to a value whose top bit is set, then the encoding will be
     * explicitly set to UTF-8.
     *
     * The _next_ time this happens, if the encoding that is about to become the
     * explicitly set encoding does not match the previously set explicit
     * encoding, a mixed encoding error will be emitted.
     *
     * When the expression is finished being lexed, the explicit encoding
     * controls the encoding of the expression. For the most part this means
     * that the expression will either be encoded in the source encoding or
     * UTF-8. This holds for all encodings except US-ASCII. If the source is
     * US-ASCII and an explicit encoding was set that was _not_ UTF-8, then the
     * expression will be encoded as ASCII-8BIT.
     *
     * Note that if the expression is a list, different elements within the same
     * list can have different encodings, so this will get reset between each
     * element. Furthermore all of this only applies to lists that support
     * interpolation, because otherwise escapes that could change the encoding
     * are ignored.
     *
     * At first glance, it may make more sense for this to live on the lexer
     * mode, but we need it here to communicate back to the parser for character
     * literals that do not push a new lexer mode.
     */
    const pm_encoding_t *explicit_encoding;

    /*
     * When parsing block exits (e.g., break, next, redo), we need to validate
     * that they are in correct contexts. For the most part we can do this by
     * looking at our parent contexts. However, modifier while and until
     * expressions can change that context to make block exits valid. In these
     * cases, we need to keep track of the block exits and then validate them
     * after the expression has been parsed.
     *
     * We use a pointer here because we don't want to keep a whole list attached
     * since this will only be used in the context of begin/end expressions.
     */
    pm_node_list_t *current_block_exits;

    /* The version of prism that we should use to parse. */
    pm_options_version_t version;

    /* The command line flags given from the options. */
    uint8_t command_line;

    /*
     * Whether or not we have found a frozen_string_literal magic comment with
     * a true or false value.
     * May be:
     *  - PM_OPTIONS_FROZEN_STRING_LITERAL_DISABLED
     *  - PM_OPTIONS_FROZEN_STRING_LITERAL_ENABLED
     *  - PM_OPTIONS_FROZEN_STRING_LITERAL_UNSET
     */
    int8_t frozen_string_literal;

    /*
     * Whether or not we are parsing an eval string. This impacts whether or not
     * we should evaluate if block exits/yields are valid.
     */
    bool parsing_eval;

    /*
     * Whether or not we are parsing a "partial" script, which is a script that
     * will be evaluated in the context of another script, so we should not
     * check jumps (next/break/etc.) for validity.
     */
    bool partial_script;

    /*
     * Whether or not comments should be attached to their owning nodes once
     * parsing has finished.
     */
    bool attach_comments;

    /* Whether or not we're at the beginning of a command. */
    bool command_start;

    /*
     * Whether or not we're currently parsing the body of an endless method
     * definition. In this context, PM_TOKEN_KEYWORD_DO_BLOCK should not be
     * consumed by commands (it should bubble up to the outer context).
     */
    bool in_endless_def_body;

    /* Whether or not we're currently recovering from a syntax error. */
    bool recovering;

    /*
     * Whether or not the source being parsed could become valid if more input
     * were appended. This is set to false when the parser encounters a token
     * that is definitively wrong (e.g., a stray `end` or `]`) as opposed to
     * merely incomplete.
     */
    bool continuable;

    /*
     * This is very specialized behavior for when you want to parse in a context
     * that does not respect encoding comments. Its main use case is translating
     * into the whitequark/parser AST which re-encodes source files in UTF-8
     * before they are parsed and ignores encoding comments.
     */
    bool encoding_locked;

    /*
     * Whether or not the encoding has been changed by a magic comment. We use
     * this to provide a fast path for the lexer instead of going through the
     * function pointer.
     */
    bool encoding_changed;

    /*
     * This flag indicates that we are currently parsing a pattern matching
     * expression and impacts that calculation of newlines.
     */
    bool pattern_matching_newlines;

    /* This flag indicates that we are currently parsing a keyword argument. */
    bool in_keyword_arg;

    /*
     * Whether or not the parser has seen a token that has semantic meaning
     * (i.e., a token that is not a comment or whitespace).
     */
    bool semantic_token_seen;

    /*
     * By default, Ruby always warns about mismatched indentation. This can be
     * toggled with a magic comment.
     */
    bool warn_mismatched_indentation;

#if defined(PRISM_HAS_NEON) || defined(PRISM_HAS_SSE2) || defined(PRISM_HAS_SWAR)
    /*
     * Cached lookup tables for pm_strpbrk's SIMD fast path. Avoids rebuilding
     * the nibble-based tables on every call when the charset hasn't changed
     * (which is the common case during string/regex/list lexing).
     */
    struct {
        /* The cached charset (null-terminated, max 11 chars + NUL). */
        uint8_t charset[12];

        /* Nibble-based low lookup table for SIMD matching. */
        uint8_t low_lut[16];

        /* Nibble-based high lookup table for SIMD matching. */
        uint8_t high_lut[16];

        /* Scalar fallback table (4 x 64-bit bitmasks covering all ASCII). */
        uint64_t table[4];
    } strpbrk_cache;
#endif
};

/*
 * Initialize a parser with the given start and end pointers.
 */
void pm_parser_init(pm_arena_t *arena, pm_parser_t *parser, const uint8_t *source, size_t size, const pm_options_t *options);

/*
 * Free the memory held by the given parser.
 *
 * This does not free the `pm_options_t` object that was used to initialize the
 * parser.
 */
void pm_parser_cleanup(pm_parser_t *parser);

/*
 * Returns true if the bytes between start and end spell a keyword, using the
 * same lookup that the lexer does.
 */
bool pm_keyword_p(const uint8_t *start, const uint8_t *end);


#ifdef __cplusplus
}
#endif

#ifndef MRC_COMMIT_TIMESTAMP
  #define MRC_COMMIT_TIMESTAMP "unknown"
#endif
#ifndef MRC_COMMIT_BRANCH
  #define MRC_COMMIT_BRANCH "unknown"
#endif
#ifndef MRC_COMMIT_HASH
  #define MRC_COMMIT_HASH "unknown"
#endif
#define MRC_BUILD_INFO MRC_COMMIT_TIMESTAMP " " MRC_COMMIT_BRANCH " " MRC_COMMIT_HASH

#ifdef MRB_USE_CXX_ABI
#define MRC_USE_CXX_ABI
#endif

#ifdef __cplusplus
  #ifdef MRC_USE_CXX_ABI
    #define MRC_BEGIN_DECL
    #define MRC_END_DECL
  #else
    #define MRC_BEGIN_DECL extern "C" {
    #define MRC_END_DECL }
  #endif
#else
  /** Start declarations in C mode */
  # define MRC_BEGIN_DECL
  /** End declarations in C mode */
  # define MRC_END_DECL
#endif

/** Declare a public mruby API function. */
#ifndef MRC_API
#if defined(MRC_BUILD_AS_DLL)
#if defined(MRC_CORE) || defined(MRC_LIB)
# define MRC_API __declspec(dllexport)
#else
# define MRC_API __declspec(dllimport)
#endif
#else
# define MRC_API extern
#endif
#endif

#if defined(__cplusplus) || (defined(__bool_true_false_are_defined) && __bool_true_false_are_defined)
typedef bool mrc_bool;

# ifndef FALSE
#  define FALSE false
# endif
# ifndef TRUE
#  define TRUE true
# endif
#else
# if __STDC_VERSION__ >= 199901L
typedef _Bool mrc_bool;
# else
typedef uint8_t mrc_bool;
# endif

# ifndef FALSE
#  define FALSE 0
# endif
# ifndef TRUE
#  define TRUE 1
# endif
#endif

/* mrc_int must be as wide as the VM's mrb_int and no wider: the pool literals
   and the constant folding below are dumped for a target whose loader rejects
   an IREP_TT_INT64 entry unless it was built with MRB_INT64 (src/load.c). */
#if defined(MRB_INT32) && !defined(MRC_INT32)
#define MRC_INT32 1
#endif

#if !defined(MRC_INT32)
#define MRC_INT64 1
#endif
#if !defined(MRC_32BIT)
#define MRC_64BIT 1
#endif

#if defined(MRC_INT64)
  typedef int64_t mrc_int;
  typedef uint64_t mrc_uint;
  #define MRC_INT_BIT 64
  #define MRC_INT_MIN INT64_MIN
  #define MRC_INT_MAX INT64_MAX
  #define MRC_PRIo PRIo64
  #define MRC_PRId PRId64
  #define MRC_PRIx PRIx64
#else
  typedef int32_t mrc_int;
  typedef uint32_t mrc_uint;
  #define MRC_INT_BIT 32
  #define MRC_INT_MIN INT32_MIN
  #define MRC_INT_MAX INT32_MAX
  #define MRC_PRIo PRIo32
  #define MRC_PRId PRId32
  #define MRC_PRIx PRIx32
#endif

#ifdef MRB_NO_FLOAT
#define MRC_NO_FLOAT
#endif
#ifdef MRB_USE_FLOAT32
#define MRC_USE_FLOAT32
#endif

#ifndef MRC_NO_FLOAT
#ifdef MRC_USE_FLOAT32
  typedef float mrc_float;
#else
  typedef double mrc_float;
#endif
#endif

typedef uint32_t mrc_sym;
typedef uint8_t mrc_code;

/**
 * \class mrb_aspec
 *
 * Specifies the number of arguments a function takes
 *
 * Example: `MRB_ARGS_REQ(2) | MRB_ARGS_OPT(1)` for a method that expects 2..3 arguments
 */
typedef uint32_t mrc_aspec;

#ifdef MRC_DEBUG
  #include <assert.h>
  #define mrc_assert(p) assert(p)
  #define mrc_assert_int_fit(t1,n,t2,max) assert((n)>=0 && ((sizeof(n)<=sizeof(t2))||(n<=(t1)(max))))
#else
  #define mrc_assert(p) ((void)0)
  #define mrc_assert_int_fit(t1,n,t2,max) ((void)0)
#endif


/* ======== mruby-compiler: mrc_diagnostic.h ======== */
#define MRC_DIAGNOSTIC_H


/* ======== mrc_ccontext.h (inlined) ======== */
#define MRC_CCONTEXT_H

// #include "mrc_common.h" - in amalgam
/* mrc_diagnostic.h - already included */

/* ======== mrc_throw.h (inlined) ======== */
/**
** @file mruby/throw.h - mruby exception throwing handler
**
** See Copyright Notice in mruby.h
*/

#define MRC_THROW_H

#if defined(MRC_USE_CXX_ABI) && !defined(__cplusplus)
#  error Trying to use C++ exception handling in C code
#endif

#if defined(MRC_USE_CXX_EXCEPTION)

# if defined(__cplusplus)

#define MRC_TRY(buf) try {
#define MRC_CATCH(buf) } catch(mrc_jmpbuf *e) { if (e != (buf)) { throw e; }
#define MRC_END_EXC(buf)  }

#define MRC_THROW(buf) throw(buf)
typedef void *mrc_jmpbuf_impl;

# else
# error "need to be compiled with C++ compiler"
# endif  /* __cplusplus */

#else

#include <setjmp.h>

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__)
#define MRC_SETJMP _setjmp
#define MRC_LONGJMP _longjmp
#elif defined(__MINGW64__) && !defined(_M_ARM64) && !defined(__clang__) && defined(__GNUC__) && __GNUC__ >= 4
#define MRC_SETJMP __builtin_setjmp
#define MRC_LONGJMP __builtin_longjmp
#else
#define MRC_SETJMP setjmp
#define MRC_LONGJMP longjmp
#endif

#define MRC_TRY(buf) if (MRC_SETJMP((buf)->impl) == 0) {
#define MRC_CATCH(buf) } else {
#define MRC_END_EXC(buf) }

#define MRC_THROW(buf) MRC_LONGJMP((buf)->impl, 1);
#define mrc_jmpbuf_impl jmp_buf

#endif

struct mrc_jmpbuf {
  mrc_jmpbuf_impl impl;
};



/* ======== mrc_pool.h (inlined) ======== */
#define MRC_POOL_H

#include <stddef.h>
// #include "mrc_ccontext.h" - in amalgam

MRC_BEGIN_DECL

typedef struct mrc_pool {
  struct mrc_ccontext *c;
  struct mrc_pool_page *pages;
} mrc_pool;


MRC_API mrc_pool *mrc_pool_open(struct mrc_ccontext *c);
MRC_API void mrc_pool_close(mrc_pool *pool);
MRC_API void *mrc_pool_alloc(mrc_pool *pool, size_t len);
MRC_API void *mrc_pool_realloc(mrc_pool *pool, void *p, size_t oldlen, size_t newlen);

MRC_END_DECL


#include <stddef.h>

MRC_BEGIN_DECL

typedef pm_node_t mrc_node;
typedef pm_parser_t mrc_parser_state;
typedef pm_constant_id_list_t mrc_constant_id_list;
typedef struct {
  pm_parser_t parser;
  pm_options_t options;
  pm_string_t input;
  bool parsed;
} pm_parse_result_t;

struct mrc_diagnostic_list;

typedef struct mrc_filename_table {
  const char *filename;
  uint32_t start;
} mrc_filename_table;

typedef struct mrc_ccontext {
  mrb_state *mrb;
  struct mrc_jmpbuf *jmp;
  mrc_parser_state *p;
  pm_options_t *options; // instead of mrb_sym *syms
  int slen;
  char *filename;
  uint16_t lineno;
  struct RClass *target_class;
  mrc_bool capture_errors:1;   /* output: an error was recorded */
  mrc_bool quiet_errors:1;     /* input: caller reports them itself (eval) */
  mrc_bool dump_ast:1;
  mrc_bool dump_result:1;
  mrc_bool no_exec:1;
  mrc_bool keep_lv:1;
  mrc_bool no_optimize:1;
  mrc_bool no_ext_ops:1;
#if defined(MRC_TARGET_MRUBY)
  const struct RProc *upper;
#endif

  // TODO
  //size_t parser_nerr;
  struct mrc_diagnostic_list *diagnostic_list;
  /* diagnostic.c alone keeps the four below; see mrc_diagnostic_list_append().
     The last entry of diagnostic_list, so an append does not walk the list. */
  struct mrc_diagnostic_list *diagnostic_tail;
  /* Where each line of the parsed source begins, built only once a source
     has had more lines looked up than a scan per lookup can afford. */
  uint32_t *diagnostic_line_starts;
  uint32_t diagnostic_line_count;
  uint16_t diagnostic_lookups;

  // For PICOIRB
  uint16_t scope_sp;

  /* Where in the joined source each of the files given to this context
     begins, so that a position can be told which file it came from. The
     codegen and the diagnostics both read it, whether or not stdio is in. */
  mrc_filename_table *filename_table;
  uint16_t filename_table_length;
  uint16_t current_filename_index;

#ifndef MRC_NO_STDIO
  mrc_pool *pool; // for codedump
#endif

  /* The arena Prism builds the tree of a parse in. Prism 2 takes it from the
     caller and gives the parser's own state a separate one, so the tree goes
     back with this arena rather than node by node. Its blocks come from
     Prism's allocator; see prism_xallocator.h. */
  pm_arena_t node_arena;

  /* How deep the brackets stand where the lexer is, so that a nesting Prism
     would recurse through is refused instead. See src/compile.c. */
  uint32_t nesting;
} mrc_ccontext;                 /* compiler context */

#ifdef MRC_TARGET_MRUBY
static inline int mrc_gc_arena_save(mrc_ccontext *c)
{
  if (!c->mrb) return 0;
  return mrb_gc_arena_save(c->mrb);
}
static inline void mrc_gc_arena_restore(mrc_ccontext *c, int ai)
{
  if (!c->mrb) return;
  mrb_gc_arena_restore(c->mrb, ai);
}
#else
# define mrc_gc_arena_save(c)        0;(void)ai
# define mrc_gc_arena_restore(c,ai)
#endif

mrc_ccontext *mrc_ccontext_new(mrb_state *mrb);
void mrc_ccontext_cleanup_local_variables(mrc_ccontext *c);
const char *mrc_ccontext_filename(mrc_ccontext *c, const char *s);
void mrc_ccontext_free(mrc_ccontext *c);

MRC_END_DECL



MRC_BEGIN_DECL

typedef enum {
  MRC_PARSER_WARNING = 0,
  MRC_PARSER_ERROR = 1,
  MRC_GENERATOR_WARNING = 2,
  MRC_GENERATOR_ERROR = 3,
} mrc_diagnostic_code;

typedef struct mrc_diagnostic_list {
  mrc_diagnostic_code code;
  char *message;
  const char *filename;
  uint32_t line;
  uint32_t column;
  struct mrc_diagnostic_list *next;
} mrc_diagnostic_list;

struct mrc_ccontext;

void mrc_diagnostic_list_append(struct mrc_ccontext *c, const uint8_t *location_start, const char *message, mrc_diagnostic_code code);
void mrc_diagnostic_list_free(struct mrc_ccontext *c);
void mrc_diagnostic_source_reset(struct mrc_ccontext *c);

MRC_END_DECL

/* mruby-compiler: mrc_pool.h - already included */
/* mruby-compiler: mrc_throw.h - already included */
/* mruby-compiler: mrc_ccontext.h - already included */

/* ======== mruby-compiler: mrc_irep.h ======== */
/**
** @file mruby/irep.h - mrc_irep structure
**
** See Copyright Notice in mruby.h
*/

#define MRC_IREP_H

// #include "mrc_ccontext.h" - in amalgam

/**
 * Compiled mruby scripts.
 */
MRC_BEGIN_DECL

#define IREP_TT_NFLAG 1       /* number (non string) flag */
#define IREP_TT_SFLAG 2       /* static string flag */

typedef struct mrc_pool_value {
  uint32_t tt;     /* packed type and length (for string) */
  union {
    const char *str;
    int32_t i32;
    int64_t i64;
#ifndef MRC_NO_FLOAT
    mrc_float f;
#endif
  } u;
} mrc_pool_value;

enum mrc_catch_type {
  MRC_CATCH_RESCUE = 0,
  MRC_CATCH_ENSURE = 1,
};

struct mrc_irep_catch_handler {
  uint8_t type;         /* enum mrc_catch_type */
  uint8_t begin[4];     /* The starting address to match the handler. Includes this. */
  uint8_t end[4];       /* The endpoint address that matches the handler. Not Includes this. */
  uint8_t target[4];    /* The address to jump to if a match is made. */
};

/* Program data array struct */
typedef struct mrc_irep {
  uint16_t nlocals;        /* Number of local variables */
  uint16_t nregs;          /* Number of register variables */
  uint16_t clen;           /* Number of catch handlers */
  uint8_t flags;

  const mrc_code *iseq;
  /*
   * A catch handler table is placed after the iseq entity.
   * The reason it doesn't add fields to the structure is to keep the mrc_irep structure from bloating.
   * The catch handler table can be obtained with `mrc_irep_catch_handler_table(irep)`.
   */
  const mrc_pool_value *pool;
  const mrc_sym *syms;
  const struct mrc_irep * const *reps;

  mrc_sym *lv;  // Remove const for mrc_resolve_intern
  /* debug info */
  struct mrc_irep_debug_info* debug_info;

  uint32_t ilen;
  uint16_t plen, slen;
  uint16_t rlen;
  uint16_t refcnt;
} mrc_irep;

#define MRC_ISEQ_NO_FREE 1
#define MRC_IREP_NO_FREE 2

struct mrc_insn_data {
  uint8_t insn;
  uint32_t a;
  uint16_t b;
  uint16_t cc;
  const mrc_code *addr;
};

#define mrc_irep_catch_handler_pack(n, v)   mrc_uint32_to_bin(n, v)
#define mrc_irep_catch_handler_unpack(v)    mrc_bin_to_uint32(v)

void mrc_irep_remove_lv(mrc_ccontext *c, mrc_irep *irep);
void mrc_irep_free(mrc_ccontext *c, mrc_irep *irep);

#define MRC_ASPEC_REQ(a)          (((a) >> 18) & 0x1f)
#define MRC_ASPEC_OPT(a)          (((a) >> 13) & 0x1f)
#define MRC_ASPEC_REST(a)         (((a) >> 12) & 0x1)
#define MRC_ASPEC_POST(a)         (((a) >> 7) & 0x1f)
#define MRC_ASPEC_KEY(a)          (((a) >> 2) & 0x1f)
#define MRC_ASPEC_KDICT(a)        (((a) >> 1) & 0x1)
#define MRC_ASPEC_BLOCK(a)        ((a) & 1)
#define MRC_ASPEC_NOBLOCK(a)      (((a) >> 23) & 0x1)

MRC_END_DECL


/* ======== mruby-compiler: mrc_cdump.h ======== */
#define MRC_CDUMP_H

// #include "mrc_ccontext.h" - in amalgam
// #include "mrc_irep.h" - in amalgam

MRC_BEGIN_DECL

MRC_END_DECL

int mrc_dump_irep_cstruct(mrc_ccontext *c, const mrc_irep *irep, uint8_t flags, FILE *fp, const char *initname);


/* ======== mruby-compiler: mrc_codedump.h ======== */
#define MRC_CODEDUMP_H

// #include "mrc_ccontext.h" - in amalgam

MRC_BEGIN_DECL

#ifndef MRC_NO_STDIO
void mrc_codedump_all_file(mrc_ccontext *c, mrc_irep *irep, FILE *out);
#endif

void mrc_codedump_all(mrc_ccontext *c, mrc_irep *irep);

MRC_END_DECL


/* ======== mruby-compiler: mrc_codegen.h ======== */
#define MRC_CODEGEN_H

// #include "mrc_common.h" - in amalgam
// #include "mrc_ccontext.h" - in amalgam
// #include "mrc_irep.h" - in amalgam

MRC_BEGIN_DECL

mrc_irep *mrc_generate_code(mrc_ccontext *c, mrc_node *node);

MRC_END_DECL


/* ======== mruby-compiler: mrc_compile.h ======== */
#define MRC_COMPILE_H

// #include "mrc_ccontext.h" - in amalgam
// #include "mrc_irep.h" - in amalgam

MRC_BEGIN_DECL

mrc_irep *mrc_load_file_cxt(mrc_ccontext *c, const char **filenames, uint8_t **source);
mrc_irep *mrc_load_string_cxt(mrc_ccontext *c, const uint8_t **source, size_t length);

MRC_END_DECL


/* ======== mruby-compiler: mrc_debug.h ======== */
/**
** @file mruby/debug.h - mruby debug info
**
** See Copyright Notice in mruby.h
*/

#define MRC_DEBUG_H

// #include "mrc_ccontext.h" - in amalgam
// #include "mrc_irep.h" - in amalgam

/**
 * mruby Debugging.
 */
MRC_BEGIN_DECL

typedef enum mrc_debug_line_type {
  mrc_debug_line_ary = 0,
  mrc_debug_line_flat_map,
  mrc_debug_line_packed_map
} mrc_debug_line_type;

typedef struct mrc_irep_debug_info_line {
  uint32_t start_pos;
  uint16_t line;
} mrc_irep_debug_info_line;

typedef struct mrc_irep_debug_info_file {
  uint32_t start_pos;
  mrc_sym filename_sym;
  uint32_t line_entry_count;
  mrc_debug_line_type line_type;
  union {
    const char *s;
    void *ptr;
    const uint16_t *ary;
    const mrc_irep_debug_info_line *flat_map;
    const uint8_t *packed_map;
  } lines;
} mrc_irep_debug_info_file;

typedef struct mrc_irep_debug_info {
  uint32_t pc_count;
  uint16_t flen;
  mrc_irep_debug_info_file **files;
} mrc_irep_debug_info;

/*
 * get filename from irep's debug info and program counter
 * @return returns NULL if not found
 */
const char *mrc_debug_get_filename(mrc_ccontext *c, const mrc_irep *irep, uint32_t pc);

/*
 * get line from irep's debug info and program counter
 * @return returns -1 if not found
 */
int32_t mrc_debug_get_line(mrc_ccontext *c, const mrc_irep *irep, uint32_t pc);

/*
 * get line and filename from irep's debug info and program counter
 * @return returns FALSE if not found
 */
mrc_bool mrc_debug_get_position(mrc_ccontext *c, const mrc_irep *irep, uint32_t pc, int32_t *lp, const char **fp);

const char *mrc_debug_get_filename(mrc_ccontext *c, const mrc_irep *irep, uint32_t pc);
mrc_irep_debug_info *mrc_debug_info_alloc(mrc_ccontext *c, mrc_irep *irep);
mrc_irep_debug_info_file *mrc_debug_info_append_file(
    mrc_ccontext *c, mrc_irep_debug_info *info,
    const char *filename, uint16_t *lines,
    uint32_t start_pos, uint32_t end_pos);
void mrc_debug_info_free(mrc_ccontext *c, mrc_irep_debug_info *d);

MRC_END_DECL


/* ======== mruby-compiler: mrc_dump.h ======== */
#define MRC_DUMP_H

// #include "mrc_irep.h" - in amalgam
// #include "mrc_ccontext.h" - in amalgam

MRC_BEGIN_DECL

#define MRC_DUMP_DEBUG_INFO 1
#define MRC_DUMP_STATIC 2

int mrc_dump_irep(mrc_ccontext *c, const mrc_irep *irep, uint8_t flags, uint8_t **bin, size_t *bin_size);

#ifndef MRC_NO_STDIO
int mrc_dump_irep_cfunc(mrc_ccontext *c, const mrc_irep *irep, uint8_t flags, FILE *fp, const char *initname);
int mrc_dump_irep_binary(mrc_ccontext *c, const mrc_irep *irep, uint8_t flags, FILE* fp);
#endif

/* dump/load error code
 *
 * NOTE: MRC_DUMP_GENERAL_FAILURE is caused by
 * unspecified issues like malloc failed.
 */
#define MRC_DUMP_OK                     0
#define MRC_DUMP_GENERAL_FAILURE      (-1)
#define MRC_DUMP_WRITE_FAULT          (-2)
#define MRC_DUMP_READ_FAULT           (-3)
#define MRC_DUMP_INVALID_FILE_HEADER  (-4)
#define MRC_DUMP_INVALID_IREP         (-5)
#define MRC_DUMP_INVALID_ARGUMENT     (-6)

/* null symbol length */
#define MRC_DUMP_NULL_SYM_LEN         0xFFFF

/* Rite Binary File header */
#define RITE_BINARY_IDENT              "RITE"
/* Binary Format Version Major:Minor */
/*   Major: Incompatible to prior versions */
/*   Minor: Upper-compatible to prior versions */
#define RITE_BINARY_MAJOR_VER          "04"
#define RITE_BINARY_MINOR_VER          "00"
#define RITE_BINARY_FORMAT_VER         RITE_BINARY_MAJOR_VER RITE_BINARY_MINOR_VER
#if defined(RITE_COMPILER_NAME)
#undef RITE_COMPILER_NAME
#endif
#define RITE_COMPILER_NAME             "HSMK"
#define RITE_PARSER_NAME               "Prism"
#define RITE_COMPILER_VERSION          "0000"

#define RITE_VM_VER                    "0400"

#define RITE_BINARY_EOF                "END\0"
#define RITE_SECTION_IREP_IDENT        "IREP"
#define RITE_SECTION_DEBUG_IDENT       "DBG\0"
#define RITE_SECTION_LV_IDENT          "LVAR"

#define MRC_DUMP_DEFAULT_STR_LEN      128
#define MRC_DUMP_ALIGNMENT            sizeof(uint32_t)

/* The RITE structs below are identical to the ones in mruby's
   <mruby/dump.h>. Guard them so both headers can coexist in one
   translation unit (e.g. the amalgamated build). */
#ifndef MRUBY_DUMP_H

/* binary header */
struct rite_binary_header {
  uint8_t binary_ident[4];    /* Binary Identifier */
  uint8_t major_version[2];   /* Binary Format Major Version */
  uint8_t minor_version[2];   /* Binary Format Minor Version */
  uint8_t binary_size[4];     /* Binary Size */
  uint8_t compiler_name[4];   /* Compiler name */
  uint8_t compiler_version[4];
};

/* section header */
#define RITE_SECTION_HEADER \
  uint8_t section_ident[4]; \
  uint8_t section_size[4]

struct rite_section_header {
  RITE_SECTION_HEADER;
};

struct rite_section_irep_header {
  RITE_SECTION_HEADER;

  uint8_t rite_version[4];    /* Rite Instruction Specification Version */
};

struct rite_section_debug_header {
  RITE_SECTION_HEADER;
};

struct rite_section_lv_header {
  RITE_SECTION_HEADER;
};

#define RITE_LV_NULL_MARK              UINT16_MAX

struct rite_binary_footer {
  RITE_SECTION_HEADER;
};

#endif /* !MRUBY_DUMP_H */

static inline size_t
mrc_uint8_to_bin(uint8_t s, uint8_t *bin)
{
  *bin = s;
  return sizeof(uint8_t);
}

static inline size_t
mrc_uint16_to_bin(uint16_t s, uint8_t *bin)
{
  *bin++ = (s >> 8) & 0xff;
  *bin   = s & 0xff;
  return sizeof(uint16_t);
}

static inline size_t
mrc_uint32_to_bin(uint32_t l, uint8_t *bin)
{
  *bin++ = (l >> 24) & 0xff;
  *bin++ = (l >> 16) & 0xff;
  *bin++ = (l >> 8) & 0xff;
  *bin   = l & 0xff;
  return sizeof(uint32_t);
}

static inline uint32_t
mrc_bin_to_uint32(const uint8_t *bin)
{
  return (uint32_t)bin[0] << 24 |
         (uint32_t)bin[1] << 16 |
         (uint32_t)bin[2] << 8  |
         (uint32_t)bin[3];
}

static inline uint16_t
mrc_bin_to_uint16(const uint8_t *bin)
{
  return (uint16_t)bin[0] << 8 |
         (uint16_t)bin[1];
}

static inline uint8_t
mrc_bin_to_uint8(const uint8_t *bin)
{
  return (uint8_t)bin[0];
}

static inline const char*
mrc_description(void)
{
  return "RITE" RITE_BINARY_FORMAT_VER " (" MRC_BUILD_INFO ") Parser: " RITE_PARSER_NAME "-" PRISM_VERSION;
}

MRC_END_DECL


/* ======== mruby-compiler: mrc_endian.h ======== */
/**
** @file mruby/endian.h - detect endian-ness
**
** See Copyright Notice in mruby.h
*/

#define MRC_ENDIAN_H

#include <limits.h>

MRC_BEGIN_DECL

#if !defined(BYTE_ORDER) && defined(__BYTE_ORDER__)
# define BYTE_ORDER __BYTE_ORDER__
#endif
#if !defined(BIG_ENDIAN) && defined(__ORDER_BIG_ENDIAN__)
# define BIG_ENDIAN __ORDER_BIG_ENDIAN__
#endif
#if !defined(LITTLE_ENDIAN) && defined(__ORDER_LITTLE_ENDIAN__)
# define LITTLE_ENDIAN __ORDER_LITTLE_ENDIAN__
#endif

#ifdef BYTE_ORDER
# if BYTE_ORDER == BIG_ENDIAN
#  define littleendian 0
# elif BYTE_ORDER == LITTLE_ENDIAN
#  define littleendian 1
# endif
#endif
#ifndef littleendian
/* can't distinguish endian in compile time */
static inline int
check_little_endian(void)
{
  unsigned int n = 1;
  return (*(unsigned char*)&n == 1);
}
#  define littleendian check_little_endian()
#endif

MRC_END_DECL


/* ======== mruby-compiler: mrc_irep_pool_type.h ======== */
#define MRB_IREP_POOL_TYPE_H

MRC_BEGIN_DECL

/* This enum is identical to the one in mruby's <mruby/irep.h>. Guard it
   so both headers can coexist in one translation unit (e.g. the
   amalgamated build). */
#ifndef MRUBY_IREP_H
enum irep_pool_type {
  IREP_TT_STR   = 0,          /* string (need free) */
  IREP_TT_SSTR  = 2,          /* string (static) */
  IREP_TT_INT32 = 1,          /* 32bit integer */
  IREP_TT_INT64 = 3,          /* 64bit integer */
  IREP_TT_BIGINT = 7,         /* big integer (not yet supported) */
  IREP_TT_FLOAT = 5,          /* float (double/float) */
};
#endif /* !MRUBY_IREP_H */

MRC_END_DECL


/* ======== mruby-compiler: mrc_opcode.h ======== */
/**
** @file mruby/opcode.h - RiteVM operation codes
**
** See Copyright Notice in mruby.h
*/

#define MRUBY_OPCODE_H

enum mrb_insn {
#define OPCODE(x,_) OP_ ## x,
/* Inlined X-macro: mrc_ops.h */
/* operand types:
   + Z: no operand
   + B: 8bit
   + BB: 8+8bit
   + BBB: 8+8+8bit
   + BS: 8+16bit
   + BSS: 8+16+16bit
   + S: 16bit
   + W: 24bit
*/

/*-----------------------------------------------------------------------
operation code    operands      semantics
------------------------------------------------------------------------*/
OPCODE(NOP,        Z)        /* no operation */
OPCODE(MOVE,       BB)       /* R[a] = R[b] */
OPCODE(LOADL,      BB)       /* R[a] = Pool[b] */
OPCODE(LOADI8,     BB)       /* R[a] = mrb_int(b) */
OPCODE(LOADINEG,   BB)       /* R[a] = mrb_int(-b) */
OPCODE(LOADI__1,   B)        /* R[a] = mrb_int(-1) */
OPCODE(LOADI_0,    B)        /* R[a] = mrb_int(0) */
OPCODE(LOADI_1,    B)        /* R[a] = mrb_int(1) */
OPCODE(LOADI_2,    B)        /* R[a] = mrb_int(2) */
OPCODE(LOADI_3,    B)        /* R[a] = mrb_int(3) */
OPCODE(LOADI_4,    B)        /* R[a] = mrb_int(4) */
OPCODE(LOADI_5,    B)        /* R[a] = mrb_int(5) */
OPCODE(LOADI_6,    B)        /* R[a] = mrb_int(6) */
OPCODE(LOADI_7,    B)        /* R[a] = mrb_int(7) */
OPCODE(LOADI16,    BS)       /* R[a] = mrb_int(b) */
OPCODE(LOADI32,    BSS)      /* R[a] = mrb_int((b<<16)+c) */
OPCODE(LOADSYM,    BB)       /* R[a] = Syms[b] */
OPCODE(LOADNIL,    B)        /* R[a] = nil */
OPCODE(LOADSELF,   B)        /* R[a] = self */
OPCODE(LOADTRUE,   B)        /* R[a] = true */
OPCODE(LOADFALSE,  B)        /* R[a] = false */
OPCODE(GETGV,      BB)       /* R[a] = getglobal(Syms[b]) */
OPCODE(SETGV,      BB)       /* setglobal(Syms[b], R[a]) */
OPCODE(GETSV,      BB)       /* R[a] = Special[Syms[b]] */
OPCODE(SETSV,      BB)       /* Special[Syms[b]] = R[a] */
OPCODE(GETIV,      BB)       /* R[a] = ivget(Syms[b]) */
OPCODE(SETIV,      BB)       /* ivset(Syms[b],R[a]) */
OPCODE(GETCV,      BB)       /* R[a] = cvget(Syms[b]) */
OPCODE(SETCV,      BB)       /* cvset(Syms[b],R[a]) */
OPCODE(GETCONST,   BB)       /* R[a] = constget(Syms[b]) */
OPCODE(SETCONST,   BB)       /* constset(Syms[b],R[a]) */
OPCODE(GETMCNST,   BB)       /* R[a] = R[a]::Syms[b] */
OPCODE(SETMCNST,   BB)       /* R[a+1]::Syms[b] = R[a] */
OPCODE(GETUPVAR,   BBB)      /* R[a] = uvget(b,c) */
OPCODE(SETUPVAR,   BBB)      /* uvset(b,c,R[a]) */
OPCODE(GETIDX,     B)        /* R[a] = R[a][R[a+1]] */
OPCODE(GETIDX0,    BB)       /* R[a] = R[b][0]; a+1 for method call */
OPCODE(SETIDX,     B)        /* R[a][R[a+1]] = R[a+2] */
OPCODE(JMP,        S)        /* pc+=a */
OPCODE(JMPIF,      BS)       /* if R[a] pc+=b */
OPCODE(JMPNOT,     BS)       /* if !R[a] pc+=b */
OPCODE(JMPNIL,     BS)       /* if R[a]==nil pc+=b */
OPCODE(JMPUW,      S)        /* unwind_and_jump_to(a) */
OPCODE(EXCEPT,     B)        /* R[a] = exc */
OPCODE(RESCUE,     BB)       /* R[b] = R[a].isa?(R[b]) */
OPCODE(RAISEIF,    B)        /* raise(R[a]) if R[a] */
OPCODE(MATCHERR,   B)        /* raise NoMatchingPatternError unless R[a] */
OPCODE(SSEND,      BBB)      /* R[a] = self.send(Syms[b],R[a+1]..,R[a+n+1]:R[a+n+2]..) (c=n|k<<4) */
OPCODE(SSEND0,     BB)       /* R[a] = self.send(Syms[b]) (no args) */
OPCODE(SSENDB,     BBB)      /* R[a] = self.send(Syms[b],R[a+1]..,R[a+n+1]:R[a+n+2]..,&R[a+n+2k+1]) */
OPCODE(SEND,       BBB)      /* R[a] = R[a].send(Syms[b],R[a+1]..,R[a+n+1]:R[a+n+2]..) (c=n|k<<4) */
OPCODE(SEND0,      BB)       /* R[a] = R[a].send(Syms[b]) (no args) */
OPCODE(SENDB,      BBB)      /* R[a] = R[a].send(Syms[b],R[a+1]..,R[a+n+1]:R[a+n+2]..,&R[a+n+2k+1]) */
OPCODE(CALL,       Z)        /* self.call(*, **, &) (But overlay the current call frame; tailcall) */
OPCODE(BLKCALL,    BB)       /* R[a] = R[a].call(R[a+1],... ,R[a+b]); direct block call */
OPCODE(SUPER,      BB)       /* R[a] = super(R[a+1],... ,R[a+b+1]) */
OPCODE(ARGARY,     BS)       /* R[a] = argument array (16=m5:r1:m5:d1:lv4) */
OPCODE(ENTER,      W)        /* arg setup according to flags (24=n1:m5:o5:r1:m5:k5:d1:b1) */
OPCODE(KEY_P,      BB)       /* R[a] = kdict.key?(Syms[b]) */
OPCODE(KEYEND,     Z)        /* raise unless kdict.empty? */
OPCODE(KARG,       BB)       /* R[a] = kdict[Syms[b]]; kdict.delete(Syms[b]) */
OPCODE(RETURN,     B)        /* return R[a] (normal) */
OPCODE(RETURN_BLK, B)        /* return R[a] (in-block return) */
OPCODE(RETSELF,    Z)        /* return self */
OPCODE(RETNIL,     Z)        /* return nil */
OPCODE(RETTRUE,    Z)        /* return true */
OPCODE(RETFALSE,   Z)        /* return false */
OPCODE(BREAK,      B)        /* break R[a] */
OPCODE(BLKPUSH,    BS)       /* R[a] = block (16=m5:r1:m5:d1:lv4) */
OPCODE(ADD,        B)        /* R[a] = R[a]+R[a+1] */
OPCODE(ADDI,       BB)       /* R[a] = R[a]+mrb_int(b) */
OPCODE(SUB,        B)        /* R[a] = R[a]-R[a+1] */
OPCODE(SUBI,       BB)       /* R[a] = R[a]-mrb_int(b) */
OPCODE(ADDILV,     BBB)      /* R[a] = R[a]+mrb_int(c); R[b],R[b+1] for method call */
OPCODE(SUBILV,     BBB)      /* R[a] = R[a]-mrb_int(c); R[b],R[b+1] for method call */
OPCODE(MUL,        B)        /* R[a] = R[a]*R[a+1] */
OPCODE(DIV,        B)        /* R[a] = R[a]/R[a+1] */
OPCODE(EQ,         B)        /* R[a] = R[a]==R[a+1] */
OPCODE(LT,         B)        /* R[a] = R[a]<R[a+1] */
OPCODE(LE,         B)        /* R[a] = R[a]<=R[a+1] */
OPCODE(GT,         B)        /* R[a] = R[a]>R[a+1] */
OPCODE(GE,         B)        /* R[a] = R[a]>=R[a+1] */
OPCODE(ARRAY,      BB)       /* R[a] = ary_new(R[a],R[a+1]..R[a+b]) */
OPCODE(ARRAY2,     BBB)      /* R[a] = ary_new(R[b],R[b+1]..R[b+c]) */
OPCODE(ARYCAT,     B)        /* ary_cat(R[a],R[a+1]) */
OPCODE(ARYPUSH,    BB)       /* ary_push(R[a],R[a+1]..R[a+b]) */
OPCODE(ARYSPLAT,   B)        /* R[a] = ary_splat(R[a]) */
OPCODE(AREF,       BBB)      /* R[a] = R[b][c] */
OPCODE(ASET,       BBB)      /* R[b][c] = R[a] */
OPCODE(APOST,      BBB)      /* *R[a],R[a+1]..R[a+c] = R[a][b..] */
OPCODE(INTERN,     B)        /* R[a] = intern(R[a]) */
OPCODE(SYMBOL,     BB)       /* R[a] = intern(Pool[b]) */
OPCODE(STRING,     BB)       /* R[a] = str_dup(Pool[b]) */
OPCODE(STRCAT,     B)        /* str_cat(R[a],R[a+1]) */
OPCODE(HASH,       BB)       /* R[a] = hash_new(R[a],R[a+1]..R[a+b*2-1]) */
OPCODE(HASHADD,    BB)       /* hash_push(R[a],R[a+1]..R[a+b*2]) */
OPCODE(HASHCAT,    B)        /* R[a] = hash_cat(R[a],R[a+1]) */
OPCODE(LAMBDA,     BB)       /* R[a] = lambda(Irep[b],L_LAMBDA) */
OPCODE(BLOCK,      BB)       /* R[a] = lambda(Irep[b],L_BLOCK) */
OPCODE(METHOD,     BB)       /* R[a] = lambda(Irep[b],L_METHOD) */
OPCODE(RANGE_INC,  B)        /* R[a] = range_new(R[a],R[a+1],FALSE) */
OPCODE(RANGE_EXC,  B)        /* R[a] = range_new(R[a],R[a+1],TRUE) */
OPCODE(OCLASS,     B)        /* R[a] = ::Object */
OPCODE(CLASS,      BB)       /* R[a] = newclass(R[a],Syms[b],R[a+1]) */
OPCODE(MODULE,     BB)       /* R[a] = newmodule(R[a],Syms[b]) */
OPCODE(EXEC,       BB)       /* R[a] = blockexec(R[a],Irep[b]) */
OPCODE(DEF,        BB)       /* R[a].newmethod(Syms[b],R[a+1]); R[a] = Syms[b] */
OPCODE(TDEF,       BBB)      /* target_class.newmethod(Syms[b],Irep[c]); R[a] = Syms[b] */
OPCODE(SDEF,       BBB)      /* R[a].singleton_class.newmethod(Syms[b],Irep[c]); R[a] = Syms[b] */
OPCODE(ALIAS,      BB)       /* alias_method(target_class,Syms[a],Syms[b]) */
OPCODE(UNDEF,      B)        /* undef_method(target_class,Syms[a]) */
OPCODE(SCLASS,     B)        /* R[a] = R[a].singleton_class */
OPCODE(TCLASS,     B)        /* R[a] = target_class */
OPCODE(DEBUG,      BBB)      /* print a,b,c */
OPCODE(ERR,        B)        /* raise(LocalJumpError, Pool[a]) */
OPCODE(EXT1,       Z)        /* make 1st operand (a) 16bit */
OPCODE(EXT2,       Z)        /* make 2nd operand (b) 16bit */
OPCODE(EXT3,       Z)        /* make 1st and 2nd operands 16bit */
OPCODE(STOP,       Z)        /* stop VM */

#undef OPCODE
};

/* backward compatibility aliases */
#define OP_LOADI OP_LOADI8
#define OP_LOADT OP_LOADTRUE
#define OP_LOADF OP_LOADFALSE

#define OP_L_STRICT  1
#define OP_L_CAPTURE 2
#define OP_L_METHOD  OP_L_STRICT
#define OP_L_LAMBDA  (OP_L_STRICT|OP_L_CAPTURE)
#define OP_L_BLOCK   OP_L_CAPTURE

#define PEEK_B(pc) (*(pc))
#define PEEK_S(pc) ((pc)[0]<<8|(pc)[1])
#define PEEK_W(pc) ((pc)[0]<<16|(pc)[1]<<8|(pc)[2])

#define READ_B() PEEK_B(pc++)
#define READ_S() (pc+=2, PEEK_S(pc-2))
#define READ_W() (pc+=3, PEEK_W(pc-3))

#define FETCH_Z() /* nothing */
#define FETCH_B() do {a=READ_B();} while (0)
#define FETCH_BB() do {a=READ_B(); b=READ_B();} while (0)
#define FETCH_BBB() do {a=READ_B(); b=READ_B(); cc=READ_B();} while (0)
#define FETCH_BS() do {a=READ_B(); b=READ_S();} while (0)
#define FETCH_BSS() do {a=READ_B(); b=READ_S(); cc=READ_S();} while (0)
#define FETCH_S() do {a=READ_S();} while (0)
#define FETCH_W() do {a=READ_W();} while (0)

/* with OP_EXT1 (1st 16bit) */
#define FETCH_Z_1() FETCH_Z()
#define FETCH_B_1() FETCH_S()
#define FETCH_BB_1() do {a=READ_S(); b=READ_B();} while (0)
#define FETCH_BBB_1() do {a=READ_S(); b=READ_B(); cc=READ_B();} while (0)
#define FETCH_BS_1() do {a=READ_S(); b=READ_S();} while (0)
#define FETCH_BSS_1() do {a=READ_S(); b=READ_S();cc=READ_S();} while (0)
#define FETCH_S_1() FETCH_S()
#define FETCH_W_1() FETCH_W()

/* with OP_EXT2 (2nd 16bit) */
#define FETCH_Z_2() FETCH_Z()
#define FETCH_B_2() FETCH_B()
#define FETCH_BB_2() do {a=READ_B(); b=READ_S();} while (0)
#define FETCH_BBB_2() do {a=READ_B(); b=READ_S(); cc=READ_B();} while (0)
#define FETCH_BS_2() FETCH_BS()
#define FETCH_BSS_2() FETCH_BSS()
#define FETCH_S_2() FETCH_S()
#define FETCH_W_2() FETCH_W()

/* with OP_EXT3 (1st & 2nd 16bit) */
#define FETCH_Z_3() FETCH_Z()
#define FETCH_B_3() FETCH_B()
#define FETCH_BB_3() do {a=READ_S(); b=READ_S();} while (0)
#define FETCH_BBB_3() do {a=READ_S(); b=READ_S(); cc=READ_B();} while (0)
#define FETCH_BS_3() do {a=READ_S(); b=READ_S();} while (0)
#define FETCH_BSS_3() FETCH_BSS_1()
#define FETCH_S_3() FETCH_S()
#define FETCH_W_3() FETCH_W()


/* ======== mruby-compiler: mrc_parser_util.h ======== */
#define MRC_PARSER_UTIL_H

// #include "mrc_ccontext.h" - in amalgam

MRC_BEGIN_DECL

const char* mrc_sym_name_len(mrc_ccontext *c, mrc_sym sym, mrc_int *lenp);

MRC_END_DECL


/* ======== mruby-compiler: mrc_presym.h ======== */
#define MRC_PRESYM_H

MRC_BEGIN_DECL

enum mrc_opsym {
#define MRC_OPSYM_2(name, lit, num) MRC_OPSYM_2__##name = num,
#define MRC_SYM_1(name, num)        MRC_SYM_1__##name = num,
#define MRC_SYM_2(name, lit, num)   MRC_SYM_2__##name = num,
/* Inlined X-macro: mrc_presym.inc */

MRC_OPSYM_2(aref,   [],   1)
MRC_OPSYM_2(lshift, <<,   2)
MRC_OPSYM_2(rshift, >>,   3)
MRC_OPSYM_2(mod,    %,    4)
MRC_OPSYM_2(and,    &,    5)
MRC_OPSYM_2(or,     |,    6)
MRC_OPSYM_2(xor,    ^,    7)
MRC_OPSYM_2(neg,    ~,    8)
MRC_OPSYM_2(pow,    **,   9)
MRC_OPSYM_2(add,    +,   10)
MRC_OPSYM_2(sub,    -,   11)
MRC_OPSYM_2(mul,    *,   12)
MRC_OPSYM_2(div,    /,   13)
MRC_OPSYM_2(lt,     <,   14)
MRC_OPSYM_2(le,     <=,  15)
MRC_OPSYM_2(gt,     >,   16)
MRC_OPSYM_2(ge,     >=,  17)
MRC_OPSYM_2(eq,     ==,  18)
MRC_OPSYM_2(aset,   []=, 19)
MRC_OPSYM_2(eqq,    ===, 20)
MRC_OPSYM_2(tick,   `,   21)
MRC_SYM_1(each,          22)
MRC_SYM_1(__case_eqq,    23)
MRC_SYM_1(StandardError, 24)
MRC_SYM_1(call,          25)
MRC_SYM_1(Kernel,        26)
MRC_SYM_1(Regexp,        27)
MRC_SYM_1(compile,       28)
MRC_SYM_1(__ENCODING__,  29)
MRC_SYM_2(nil_p,    nil?,30)
MRC_SYM_2(back_ref, $+,  31)
MRC_SYM_2(defined_p, defined?, 32)
MRC_SYM_1(deconstruct,       33)
MRC_SYM_1(deconstruct_keys,  34)
MRC_SYM_1(size,              35)
MRC_SYM_2(has_key_p, has_key?, 36)
MRC_SYM_1(__pat_values,        37)
MRC_SYM_1(__except,            38)
MRC_SYM_1(dup,                 39)
MRC_SYM_2(defined_const_q,  __defined_const?,  40)
MRC_SYM_2(defined_method_q, __defined_method?, 41)
MRC_SYM_2(defined_ivar_q,   __defined_ivar?,   42)
MRC_SYM_2(defined_yield_q,  __defined_yield?,  43)
MRC_SYM_2(defined_gvar_q,   __defined_gvar?,   44)
MRC_SYM_2(defined_cvar_q,   __defined_cvar?,   45)
MRC_SYM_2(defined_super_q,  __defined_super?,  46)
MRC_SYM_2(defined_const_path_q, __defined_const_path?, 47)
MRC_SYM_2(defined_method_on_q, __defined_method_on?, 48)
MRC_SYM_2(last_match, $~, 49)
MRC_SYM_1(__pre_match,  50)
MRC_SYM_1(__post_match, 51)
MRC_SYM_1(__last_group, 52)
MRC_SYM_1(__group,      53)
MRC_SYM_2(errinfo,      $!, 54)
MRC_SYM_1(freeze,       55)
MRC_SYM_2(respond_to_p, respond_to?, 56)
MRC_SYM_1(Exception,    57)

#undef MRC_OPSYM_2
#undef MRC_SYM_1
#undef MRC_SYM_2
};

#define MRC_OPSYM_2(name) mrc_presym_id(MRC_OPSYM_2__##name)
#define MRC_SYM_1(name)   mrc_presym_id(MRC_SYM_1__##name)
#define MRC_SYM_2(name)   mrc_presym_id(MRC_SYM_2__##name)

void mrc_init_presym(pm_arena_t *arena, pm_constant_pool_t *pool);
mrc_sym mrc_presym_id(mrc_sym sym);

MRC_END_DECL


/* ======== mruby-compiler: mrc_proc.h ======== */
#define MRC_PROC_H

MRC_BEGIN_DECL

#define MRC_OBJECT_HEADER \
  struct RClass *c;       \
  enum mrb_vtype tt:8;    \
  unsigned int gc_color:3; \
  unsigned int frozen:1;  \
  uint32_t flags:20

/* This struct mirrors RProc in mruby's <mruby/proc.h> (mrc_irep is
   layout-compatible with mrb_irep there). Guard it so both headers can
   coexist in one translation unit (e.g. the amalgamated build). */
#ifndef MRUBY_PROC_H
struct RProc {
  MRC_OBJECT_HEADER;
  union {
    const mrc_irep *irep;
    mrb_func_t func;
    mrb_sym mid;
  } body;
  const struct RProc *upper;
  union {
    struct RClass *target_class;
    struct REnv *env;
  } e;
};
#endif /* !MRUBY_PROC_H */

/* The flags of that struct, mirrored the same way. */
#define MRC_PROC_CFUNC_FL 128
#define MRC_PROC_CFUNC_P(p) (((p)->flags & MRC_PROC_CFUNC_FL) != 0)
#define MRC_PROC_ENVSET 1024
#define MRC_PROC_ENV_P(p) (((p)->flags & MRC_PROC_ENVSET) != 0)
#define MRC_PROC_SCOPE 2048
#define MRC_PROC_SCOPE_P(p) (((p)->flags & MRC_PROC_SCOPE) != 0)
/* MRB_PROC_LVAR_BOUNDARY_P() in mruby/proc.h */
#define MRC_PROC_LVAR_BOUNDARY_P(p) (MRC_PROC_SCOPE_P(p) && !MRC_PROC_ENV_P(p))

MRC_END_DECL


/* ======== mruby-compiler: mruby_compiler.h ======== */
#define MRUBY_COMPILER_H

// #include "mrc_ccontext.h" - in amalgam
// #include "mrc_irep.h" - in amalgam
// #include "mrc_compile.h" - in amalgam
// #include "mrc_dump.h" - in amalgam

/* mruby-compiler: prism_xallocator.h - already included */

#endif /* MRUBY_AMALGAM_H */

#if !defined(BASE_CONTEXT_H)

/*
 *   Process Compiler Flags
 */

#if defined(DEBUG_BUILD)
#define ASSERTS_ON 1
#else
#define ASSERTS_ON 0
#endif

#if defined(__clang__)

#define COMPILER_CLANG 1

#if defined(_WIN32)
#define OS_WINDOWS 1
#elif defined(__gnu_linux__) || defined(__linux__)
#define OS_LINUX 1
#elif defined(__APPLE__) && defined(__MACH__)
#define OS_MAC 1
#else
#error Compiler/OS combination not supported
#endif

#if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) ||           \
    defined(__x86_64)
#define ARCH_X64 1
#elif defined(__i386__) || defined(__i386) || defined(i386)
#define ARCH_X86 1
#elif defined(__arm__)
#define ARCH_ARM32 1
#elif defined(__aarch64__)
#define ARCH_ARM64 1
#else
#error Architecture not supported
#endif

//~ qvs: MSVC

#elif defined(_MSC_VER)
#define COMPILER_MSVC 1

#if defined(_WIN32)
#define OS_WINDOWS 1
#else
#error Compiler/OS combination not supported
#endif

#if defined(_M_AMD64)
#define ARCH_X64 1
#elif defined(_M_I86)
#define ARCH_X86 1
#elif defined(_M_ARM)
#define ARCH_ARM32 1
#elif defined(_M_ARM64)
#define ARCH_ARM64 1
#else
#error Architecture not supported
#endif

//~ qvs: GCC
//
#elif defined(__GNUC__) || defined(__GNUG__)
#define COMPILER_GCC 1

#if defined(__gnu_linux__) || defined(__linux__)
#define OS_LINUX 1
#else
#error Compiler/OS combination not supported
#endif

#if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) ||           \
    defined(__x86_64)
#define ARCH_X64 1
#elif defined(__i386__) || defined(__i386) || defined(i386)
#define ARCH_X86 1
#elif defined(__arm__)
#define ARCH_ARM32 1
#elif defined(__aarch64__)
#define ARCH_ARM64 1
#else
#error Architecture not supported
#endif

#else
#error Compiler not supported
#endif

#if !defined(COMPILER_MSVC)
#define COMPILER_MSVC 0
#endif

#if !defined(COMPILER_CLANG)
#define COMPILER_CLANG 0
#endif

#if !defined(COMPILER_GCC)
#define COMPILER_GCC 0
#endif

#if !defined(OS_WINDOWS)
#define OS_WINDOWS 0
#endif

#if !defined(OS_LINUX)
#define OS_LINUX 0
#endif

#if !defined(OS_MAC)
#define OS_MAC 0
#endif

#if !defined(ARCH_X64)
#define ARCH_X64 0
#endif

#if !defined(ARCH_X86)
#define ARCH_X86 0
#endif

#if !defined(ARCH_ARM32)
#define ARCH_ARM32 0
#endif

#if !defined(ARCH_ARM64)
#define ARCH_ARM64 0
#endif

//~ qvs: Setup Pointer Size
#if ARCH_X64 || ARCH_ARM64
#define ARCH_64BIT 1
#define ARCH_32BIT 0
#else
#define ARCH_64BIT 0
#define ARCH_32BIT 1
#endif

/*
  Compiler Capabilities
 */

//~ qvs: Language

#if defined(__cplusplus)
#define LANG_CPP 1
#else
#define LANG_CPP 0
#endif

//~ qvs: Determine Intrinsics Mode
#if OS_WINDOWS
#if COMPILER_MSVC || COMPILER_CLANG
#define INTRINSICS_MICROSOFT 1
#endif
#endif

#if !defined(INTRINSICS_MICROSOFT)
#define INTRINSICS_MICROSOFT 0
#endif

#if LANG_CPP
#define c_linkage extern "C"
#else
#define c_linkage extern
#endif

#if COMPILER_MSVC
#define threadvar __declspec(thread)
#elif COMPILER_CLANG || COMPILER_GCC
#define threadvar __thread
#else
#error threadvar not defined for this compiler.
#endif

#if COMPILER_MSVC
#define force_inline __forceinline
#elif COMPILER_CLANG || COMPILER_GCC
#define force_inline __attribute__((always_inline))
#else
#error force_inline not defined for this compiler.
#endif

#if COMPILER_MSVC
#define no_inline __declspec(noinline)
#elif COMPILER_CLANG || COMPILER_GCC
#define no_inline __attribute__((noinline))
#else
#error no_inline not defined for this compiler.
#endif

#if COMPILER_MSVC
#define shared_export __declspec(dllexport)
#elif COMPILER_CLANG
#define shared_export __declspec(dllexport)
#elif COMPILER_GCC
#define shared_export __attribute__((visibility("default")))
#else
#error shared_export not defined for this compiler
#endif

#if (COMPILER_CLANG || COMPILER_GCC) && !defined(__cplusplus)
#define static_assert _Static_assert
// #else
// #define StaticAssert static_assert
#endif

/*
  Optimization Settings
 */

#if COMPILER_MSVC
#define OPTIMIZE_BEGIN _Pragma("optimize(\"\", on)")
#define OPTIMIZE_END _Pragma("optimize(\"\", off)")

#elif COMPILER_CLANG
#define OPTIMIZE_BEGIN _Pragma("clang optimize on)")
#define OPTIMIZE_END _Pragma("clang optimize off)")

#elif COMPILER_GCC
#define OPTIMIZE_BEGIN                                                         \
    _Pragma("GCC push_options") _Pragma("GCC optimize(\"O2\")")
#define OPTIMIZE_END _Pragma("GCC pop_options")
#else
#define OPTIMIZE_BEGIN
#define OPTIMIZE_END
    #endif

#define BASE_CONTEXT_H
#endif

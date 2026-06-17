/*
 * Copyright (c) 2012 Sander van der Burg
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

/*
 * iff_compat.h - small cross-toolchain compatibility shim.
 *
 * The MSVC build of libiff uses the bounds-checked fopen_s(); on MSVC that is
 * provided by the CRT, and we silence the secure-CRT deprecation warnings for
 * the classic CRT calls elsewhere. On every other toolchain (GCC/Clang/MinGW,
 * the autotools and Nix builds) fopen_s does not exist, so we provide a minimal
 * fallback implemented on top of fopen() — keeping the MSVC-oriented sources
 * building everywhere. Include this first in each translation unit (so the MSVC
 * macros take effect before any CRT header is pulled in).
 */

#ifndef __IFF_COMPAT_H
#define __IFF_COMPAT_H

#if defined(_MSC_VER)

/* MSVC: fopen_s is part of the CRT. Quiet the "use fopen_s" / secure-CRT
   warnings for any classic CRT calls in the sources. */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif

#else /* non-MSVC: provide a portable fopen_s fallback */

#include <stdio.h>
#include <errno.h>

/* errno_t is an MSVC typedef; define it where it is absent. */
#ifndef _ERRNO_T_DEFINED
#define _ERRNO_T_DEFINED
typedef int errno_t;
#endif

/* Macro form (rather than a static function) so translation units that include
   this header without calling fopen_s do not emit an "unused function"
   warning. Each argument is evaluated exactly once. */
#define fopen_s(pFile, filename, mode) \
    ((*(pFile) = fopen((filename), (mode))) != NULL ? 0 : (errno != 0 ? errno : -1))

#endif /* _MSC_VER */

#endif /* __IFF_COMPAT_H */

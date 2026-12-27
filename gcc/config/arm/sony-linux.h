/* Configuration for SONY ARM GNU/Linux EABI target.
   Copyright (C) 2010
   Free Software Foundation, Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 3, or (at your option)
any later version.

GCC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GCC; see the file COPYING3.  If not see
<http://www.gnu.org/licenses/>.  */

/* Select dialect defaults before the configured CPU, float ABI and FPU.
   ARM always supplies a CPU default.  Let the regular ARM specs canonicalize
   the resulting options for cc1, the assembler and multilib selection.  */
#undef OPTION_DEFAULT_SPECS
#define OPTION_DEFAULT_SPECS                                            \
  { "cpu",                                                              \
    "%{tarmv7a:%{tthumb2|tthumb2nfp:%econflicting Sony target options}}" \
    " %{tthumb2:%{tthumb2nfp:%econflicting Sony target options}}"       \
    " %{tarmv7a|tthumb2|tthumb2nfp:%{!march=*:%{!mcpu=*:-march=armv7-a}}}" \
    " %{tthumb2|tthumb2nfp:%{!marm:%{!mthumb:-mthumb}}}"                \
    " %{tarmv7a|tthumb2:%{!mfloat-abi=*:-mfloat-abi=softfp}"            \
    " %{!mfpu=*:-mfpu=vfpv3-d16}}"                                     \
    " %{tthumb2nfp:%{!mfloat-abi=*:-mfloat-abi=soft}}" },               \
  ARM_OPTION_DEFAULT_SPECS

/* Libraries live below the dialect root.  Headers use its tool subtree.  */
#define SYSROOT_SUFFIX_SPEC \
  "%{tarmv7a:/armv7a;tthumb2:/thumb2;tthumb2nfp:/thumb2nfp;:/arm}"
#define SYSROOT_HEADERS_SUFFIX_SPEC SYSROOT_SUFFIX_SPEC "/tool"

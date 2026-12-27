/* Configuration for SONY ARM GNU/Linux EABI target.
   Copyright (C) 2010, 2026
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

extern const char *arm_sony_default (int, const char **);

#undef EXTRA_SPEC_FUNCTIONS
#define EXTRA_SPEC_FUNCTIONS \
  ARM_EXTRA_SPEC_FUNCTIONS \
  { "sony_default", arm_sony_default },

/* As in TARGET_MODE_SPECS, an explicit architecture takes precedence.  */
#define SONY_ARCH_OR_CPU "%{march=*:arch %*;mcpu=*:cpu %*}"

/* ARM always supplies a configured CPU.  Process unset in a separate
   self-spec so the removed switches are gone before testing for defaults.
   Leave canonicalization and multilib selection to the ARM driver.  */
#undef OPTION_DEFAULT_SPECS
#define OPTION_DEFAULT_SPECS                                            \
  { "cpu", ARCH_CPU_CLEANUP_SPECS },                                   \
  { "cpu",                                                             \
    "%{tarmv7a:%{tthumb2|tthumb2nfp:%econflicting Sony target options}}" \
    " %{tthumb2:%{tthumb2nfp:%econflicting Sony target options}}"       \
    " %{tarmv7a|tthumb2|tthumb2nfp:%{!march=*:%{!mcpu=*:-march=armv7-a}}}" \
    " %{tarmv7a:%{!marm:%{!mthumb:"                                   \
    "  %:sony_default(mode " SONY_ARCH_OR_CPU ")}}}"                   \
    " %{tthumb2|tthumb2nfp:%{!marm:%{!mthumb:-mthumb}}}"               \
    " %{tarmv7a|tthumb2:%{!mfloat-abi=*:-mfloat-abi=softfp}"           \
    " %{!mfpu=*:%:sony_default(fpu " SONY_ARCH_OR_CPU ")}}"            \
    " %{tthumb2nfp:%{!mfloat-abi=*:-mfloat-abi=soft}}" },              \
  ARM_OPTION_DEFAULT_SPECS

/* Libraries live below the dialect root.  Headers use its tool subtree.  */
#define SYSROOT_SUFFIX_SPEC \
  "%{tarmv7a:/armv7a;tthumb2:/thumb2;tthumb2nfp:/thumb2nfp;:/arm}"
#define SYSROOT_HEADERS_SUFFIX_SPEC SYSROOT_SUFFIX_SPEC "/tool"

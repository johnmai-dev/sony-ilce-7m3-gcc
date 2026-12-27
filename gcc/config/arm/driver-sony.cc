/* Driver defaults for Sony ARM GNU/Linux.
   Copyright (C) 2026 Free Software Foundation, Inc.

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

#define IN_TARGET_CODE 1

#include "config.h"
#include "system.h"
#include "coretypes.h"
#include "tm.h"
#include "memmodel.h"
#include "tm_p.h"
#include "sbitmap.h"

/* The Sony softfp dialects default to VFPv3-D16 even for a bare -mcpu.
   An explicit FP or SIMD extension, including a removal such as +nofp,
   must instead be interpreted by the regular ARM option machinery.
   Inspect the extension masks, not the final ISA: +nofp can be a no-op
   on an architecture with no implicit FPU.  */
static bool
specifies_fpu (const cpu_arch_option *target, const char *name)
{
  const char *opt = strchr (name, '+');
  if (!opt || !target->extensions)
    return false;

  static const isa_feature fp[] = { ISA_ALL_FP, isa_nobit };
  auto_sbitmap fp_bits (isa_num_bits);
  arm_initialize_isa (fp_bits, fp);

  while (opt)
    {
      const char *end = strchr (++opt, '+');
      size_t len = end ? end - opt : strlen (opt);
      for (const cpu_arch_extension *ext = target->extensions; ext->name; ++ext)
	if (strlen (ext->name) == len && !strncmp (opt, ext->name, len))
	  {
	    for (const isa_feature *bit = ext->isa_bits; *bit != isa_nobit; ++bit)
	      if (bitmap_bit_p (fp_bits, *bit))
		return true;
	    break;
	  }
      opt = end;
    }
  return false;
}

/* Supply only missing defaults.  As in arm_target_mode, leave diagnostics
   for invalid CPUs, architectures and extensions to the ARM driver.  */
const char *
arm_sony_default (int argc, const char **argv)
{
  gcc_assert (argc >= 1 && (argc & 1));
  const cpu_arch_option *target = nullptr;
  const char *name = argv[argc - 1];
  if (argc > 1 && !strcmp (argv[argc - 2], "arch"))
    {
      const arch_option *arch
	= arm_parse_arch_option_name (all_architectures, "-march", name, false);
      if (arch)
	target = &arch->common;
    }
  else if (argc > 1)
    {
      const cpu_option *cpu
	= arm_parse_cpu_option_name (all_cores, "-mcpu", name, false);
      if (cpu)
	target = &cpu->common;
    }

  if (!strcmp (argv[0], "mode"))
    {
      /* -tarmv7a takes precedence over --with-mode=thumb, but must
	 still allow a Thumb-only processor to select its required mode.  */
      if (target)
	for (const isa_feature *bit = target->isa_bits; *bit != isa_nobit; ++bit)
	  if (*bit == isa_bit_notm)
	    return "-marm";
      return target ? "" : "-marm";
    }

  return target && specifies_fpu (target, name)
    ? "-mfpu=auto" : "-mfpu=vfpv3-d16";
}

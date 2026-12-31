#
#   This file is part of the Free Pascal run time library.
#   Copyright (c) 2024-2026 by the Free Pascal development team
#
#   See the file COPYING.FPC, included in this distribution,
#   for details about the copyright.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
#
#**********************************************************************}
#
# Program startup code for Free Pascal, OpenHarmony (ohos) target.
#
# The C runtime calls main (which is an alias of PASCALMAIN on this target).
# FPC program setup (argc/argv/environment) runs from .init_array.
#

/* --------------------------------------------------------- */
.data
/* Define a symbol for the first piece of initialized data.  */
  .globl __data_start
__data_start:
  .long 0
  .weak data_start
  data_start = __data_start

/* --------------------------------------------------------- */
  .section .init_array, "aw"
  .balign 8

  .quad FPC_PROG_START_OHOS

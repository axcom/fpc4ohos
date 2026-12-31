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
# Shared library startup code for Free Pascal, OpenHarmony (ohos) target.
#
# The OHOS loader runs constructors registered in .init_array when a shared
# library is loaded.  This is the only FPC startup entry for libraries; the
# linker command line must not pass -init FPC_LIB_START_OHOS as well.
#

/* --------------------------------------------------------- */
  .section .init_array, "aw"
  .balign 8

  .quad FPC_LIB_START_OHOS

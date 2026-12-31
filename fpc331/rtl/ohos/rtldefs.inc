{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2024-2026 by the Free Pascal development team

    This file contains platform-specific defines that are used in
    multiple RTL units.

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{ OpenHarmony uses a single-byte (UTF-8) OS API }
{$define FPCRTL_FILESYSTEM_SINGLE_BYTE_API}

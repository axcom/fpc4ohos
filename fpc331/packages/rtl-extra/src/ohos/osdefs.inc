{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2024 by the Free Pascal development team

    Target dependent defines used when compiling rtl-extra Unix units
    for OpenHarmony (ohos).

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{$ifndef FPC_USE_LIBC}
  {$error OpenHarmony requires FPC_USE_LIBC}
{$endif}

{$define usegetcwd}

{$ifdef cpux86_64}
  {$define WAIT4}
{$endif cpux86_64}

{$ifdef cpuaarch64}
  {$define WAIT4}
  {$define userenameat}
{$endif cpuaarch64}

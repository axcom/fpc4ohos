{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2024 by the Free Pascal development team

    Target dependent defines used when compiling the baseunix unit

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{ OpenHarmony uses musl libc through FPC_USE_LIBC. }
{$if not defined(FPC_USE_LIBC)}
  {$error OpenHarmony requires FPC_USE_LIBC}
{$endif}

{$define oldreaddir}            // Keep using readdir system call instead
                                // of userland getdents stuff.
{$define usedomain}             // Allow uname with "domain" entry.
                                // (which is a GNU extension)

{$define usegetcwd}
{$ifdef cpuaarch64}
  {$linklib m}
{$endif cpuaarch64}

{$ifdef cpux86_64}
  {$define WAIT4}
{$endif cpux86_64}

{$ifdef cpuaarch64}
  {$define generic_linux_syscalls}
  {$define WAIT4}
  {$define userenameat}
{$endif cpuaarch64}

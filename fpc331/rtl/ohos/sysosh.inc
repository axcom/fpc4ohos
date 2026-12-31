{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2024-2026 by the Free Pascal development team

    This file implements the base types and limits required for the
    OpenHarmony (ohos) System unit.

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{Platform specific information}
type
  { fd is int in C also for 64-bit targets }
  THandle = Longint;

  { pthread_t is pointer-sized in the C ABI on 64-bit OHOS }
  TThreadID = PtrUInt;

  TOSTimestamp = Int64;

  PRTLCriticalSection = ^TRTLCriticalSection;
{$macro on}
{$define MUTEXTYPENAME := TRTLCriticalSection}
{$i pmutext.inc}
{$undef MUTEXTYPENAME}
{$macro off}

  {$define HAS_ENTRYINFORMATION_OS}
  TEntryInformationOS = record
    argc: longint;
    argv: PPAnsiChar;
    envp: PPAnsiChar;
    stkptr: pointer;
    stklen: sizeuint;
    haltproc: procedure(e:longint);cdecl;
  end;

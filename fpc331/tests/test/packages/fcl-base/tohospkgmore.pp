{ %target=ohos }
{ OHOS package link/run smoke test for fpreport, fpindexer, fppkg,
  system.threading, fcl-passrc. }
program tohospkgmore;

{$mode objfpc}{$H+}

uses
  cthreads,
  SysUtils,
  Classes,
  fpreport,
  fpindexer,
  pkgfppkg,
  system.threading,
  pparser,
  pastree,
  pscanner;

begin
  Writeln('TOHOS_PACKAGES_MORE_OK');
end.

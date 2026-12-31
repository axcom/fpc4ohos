{ %target=ohos }
{ OHOS FreeVision package link/run smoke test. }
program tohosfv;

{$mode objfpc}{$H+}

uses
  cthreads,
  SysUtils,
  App,
  Drivers,
  Views,
  Menus,
  Dialogs,
  MsgBox;

begin
  Writeln('TOHOS_FV_OK');
end.

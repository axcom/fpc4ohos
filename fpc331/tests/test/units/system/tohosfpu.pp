{ %target=ohos }
{ %cpu=x86_64 }
{ OHOS x86_64 floating point control word and MXCSR test. }
program tohosfpu;

{$mode objfpc}{$H+}

uses
  SysUtils, Math;

var
  CW, CW2: Word;
  MX, MX2: DWord;
  S: Single;
  D, D2: Double;
  E: Extended;
  OK: Boolean;

procedure Check(aCondition: Boolean; aCode: Integer; const aName: string);
begin
  if not aCondition then
    begin
    Writeln('FAIL: ', aName);
    Halt(aCode);
    end;
end;

begin
  CW := Get8087CW;
  MX := GetMXCSR;
  Writeln('init CW=$', IntToHex(CW, 4), ' MX=$', IntToHex(MX, 8),
    ' DefCW=$', IntToHex(Default8087CW, 4),
    ' DefMX=$', IntToHex(DefaultMXCSR, 8));

  Set8087CW($027F);
  CW2 := Get8087CW;
  Check(CW2 = $027F, 1, 'Set8087CW($027F)');
  Set8087CW($037F);
  CW2 := Get8087CW;
  Check(CW2 = $037F, 2, 'Set8087CW($037F)');

  SetMXCSR($1F80);
  MX2 := GetMXCSR;
  Check(MX2 = $1F80, 3, 'SetMXCSR($1F80)');
  SetMXCSR($7F80);
  MX2 := GetMXCSR;
  Check(MX2 = $7F80, 4, 'SetMXCSR($7F80)');

  S := 1.0 / 3.0;
  D := 1.0 / 3.0;
  D2 := Double(1.0) / Double(3.0);
  E := Double(1.0) / Double(3.0);

  OK := (SizeOf(S) = 4) and (SizeOf(D) = 8) and (SizeOf(E) = 8) and
    (Abs(S - 1.0 / 3.0) < 1e-6) and
    (Abs(D - 1.0 / 3.0) < 1e-6) and
    (Abs(D - S) < 1e-12) and
    (Abs(D2 * 3.0 - 1.0) < 1e-12) and
    (Abs(E - D2) < 1e-15) and
    (Abs(Sqr(Sqrt(Double(2.0))) - 2.0) < 1e-12);
  Writeln('single=', S:0:15, ' double=', D:0:15, ' double2=', D2:0:15,
    ' extended=', E:0:15);
  Check(OK, 5, 'floating point constants and arithmetic');

  Writeln('TOHOS_FPU_OK');
end.

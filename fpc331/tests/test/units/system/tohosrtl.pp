{ %target=ohos }
{ OHOS RTL smoke test: startup, files/directories, command line, environment,
  threads/TLS, exceptions/signals, wide strings, math, errno and domain name. }
program tohosrtl;

{$mode objfpc}{$H+}

uses
  cthreads, BaseUnix, Unix, SysUtils, Classes, Math, cwstring;

type
  TMyThread = class(TThread)
  protected
    procedure Execute; override;
  end;

var
  ThreadDone: LongInt;
  TlsValue: LongInt;
  GotSignal: LongInt;

threadvar
  ThreadLocalValue: LongInt;

procedure TMyThread.Execute;
begin
  ThreadLocalValue := 77;
  InterLockedIncrement(ThreadDone);
end;

procedure HandleSignal(Signum: LongInt); cdecl;
begin
  GotSignal := Signum;
end;

procedure Check(aCondition: Boolean; aCode: Integer; const aName: string);
begin
  if not aCondition then
    begin
    Writeln('FAIL: ', aName);
    Halt(aCode);
    end;
end;

function TestFloatingTypes: Boolean;
var
  E: Extended;
  C: Comp;
  Cur: Currency;
begin
  E := Double(1.0) / Double(3.0);
  C := 1;
  C := C shl 40;
  Cur := 123.45;
  Result := (SizeOf(E) = 8) and (SizeOf(C) = 8) and (SizeOf(Cur) = 8) and
    (Abs(E - 0.3333333333) < 1e-9) and (Int64(C) = Int64(1) shl 40) and
    (Abs(Cur - 123.45) < 0.001);
  Writeln('Extended=', SizeOf(E), ' Comp=', SizeOf(C),
    ' Currency=', SizeOf(Cur), ' ok=', Result);
end;

function TestFileAndDirectory: Boolean;
var
  FileName, DirName: RawByteString;
  Stream: TFileStream;
  St: Stat;
  FD: cint;
  Buf: array[0..9] of AnsiChar;
  N: ssize_t;
begin
  Result := False;
  FileName := RawByteString(IncludeTrailingPathDelimiter(GetTempDir) +
    'fpc_ohos_rtl_' + IntToHex(fpGetPid, 8) + '.tmp');
  DirName := RawByteString(IncludeTrailingPathDelimiter(GetTempDir) +
    'fpc_ohos_rtl_dir_' + IntToHex(fpGetPid, 8));

  Stream := TFileStream.Create(string(FileName), fmCreate);
  try
    Stream.WriteBuffer('hello12345', 10);
  finally
    Stream.Free;
  end;

  FillChar(St, SizeOf(St), 0);
  if fpStat(PAnsiChar(FileName), St) <> 0 then
    begin
    Writeln('fpStat failed errno=', fpGetErrno);
    fpUnlink(PAnsiChar(FileName));
    Exit;
    end;
  Writeln('stat mode=', OctStr(St.st_mode, 6), ' size=', St.st_size,
    ' nlink=', St.st_nlink, ' statsize=', SizeOf(St));
  if St.st_size <> 10 then
    begin
    fpUnlink(PAnsiChar(FileName));
    Exit;
    end;

  FD := fpOpen(PAnsiChar(FileName), O_RDONLY);
  if FD < 0 then
    begin
    fpUnlink(PAnsiChar(FileName));
    Exit;
    end;
  try
    N := fpRead(FD, Buf, 10);
    Result := (N = 10) and (Buf[0] = 'h');
  finally
    fpClose(FD);
  end;
  fpUnlink(PAnsiChar(FileName));

  if fpMkdir(PAnsiChar(DirName), &700) <> 0 then
    begin
    Writeln('fpMkdir failed errno=', fpGetErrno);
    Exit;
    end;
  if fpStat(PAnsiChar(DirName), St) = 0 then
    Result := Result and ((St.st_mode and S_IFMT) = S_IFDIR);
  if fpRmdir(PAnsiChar(DirName)) <> 0 then
    begin
    Writeln('fpRmdir failed errno=', fpGetErrno);
    Result := False;
    end;
end;

function TestThreads: Boolean;
var
  T1, T2: TMyThread;
begin
  ThreadDone := 0;
  ThreadLocalValue := 42;
  T1 := TMyThread.Create(False);
  T2 := TMyThread.Create(False);
  T1.WaitFor;
  T2.WaitFor;
  Writeln('threads done count=', ThreadDone, ' tls=', ThreadLocalValue);
  Result := (ThreadDone = 2) and (ThreadLocalValue = 42);
end;

function TestArgsAndEnvironment: Boolean;
begin
  Result := (ParamStr(0) <> '') and (ExtractFileName(ParamStr(0)) <> '') and
    (ParamCount >= 0) and (GetEnvironmentVariableCount > 0) and
    (GetEnvironmentVariable('PATH') <> '');
  Writeln('args PARAMCOUNT=', ParamCount, ' PARAMSTR0=', ParamStr(0),
    ' envcount=', GetEnvironmentVariableCount, ' ok=', Result);
end;

function TestExceptions: Boolean;
begin
  Result := False;
  try
    raise Exception.Create('ohos-exception');
  except
    on E: Exception do
      Result := E.Message = 'ohos-exception';
  end;
end;

function TestSignals: Boolean;
var
  OldHandler: signalhandler;
begin
  GotSignal := 0;
  OldHandler := fpSignal(SIGUSR1, @HandleSignal);
  try
    if fpKill(fpGetPid, SIGUSR1) <> 0 then
      begin
      Writeln('fpKill failed errno=', fpGetErrno);
      Exit(False);
      end;
    Result := GotSignal = SIGUSR1;
  finally
    fpSignal(SIGUSR1, OldHandler);
  end;
end;

function TestWideStrings: Boolean;
var
  WS: WideString;
begin
  WS := 'Hello ' + UnicodeString(#$4E16#$754C);
  Result := (Length(WS) = 8) and (Length(UTF8Encode(WS)) = 12);
  Writeln('wide len=', Length(WS), ' utf8len=', Length(UTF8Encode(WS)),
    ' ok=', Result);
end;

function TestMath: Boolean;
begin
  Result := (Abs(Sin(0.0)) < 1e-12) and
    (Abs(Sqrt(2.0) - 1.41421356237) < 1e-9);
end;

function TestErrno: Boolean;
var
  Missing: RawByteString;
begin
  Missing := RawByteString(IncludeTrailingPathDelimiter(GetTempDir) +
    'fpc_ohos_missing_' + IntToHex(fpGetPid, 8));
  Result := (fpOpen(PAnsiChar(Missing), O_RDONLY) < 0) and
    (fpGetErrno = ESysENOENT);
  Writeln('errno ok=', Result, ' errno=', fpGetErrno);
end;

function TestDomainName: Boolean;
begin
  Result := GetDomainName <> '';
  Writeln('domain ok=', Result, ' domain=', GetDomainName);
end;

begin
  Check(TestFloatingTypes, 1, 'floating types');
  Check(TestFileAndDirectory, 2, 'file/directory');
  Check(TestThreads, 3, 'threads/TLS');
  Check(TestArgsAndEnvironment, 4, 'args/environment');
  Check(TestExceptions, 5, 'exceptions');
  Check(TestSignals, 6, 'signals');
  Check(TestWideStrings, 7, 'wide strings');
  Check(TestMath, 8, 'math');
  Check(TestErrno, 9, 'errno');
  Check(TestDomainName, 10, 'domain name');
  Writeln('TOHOS_RTL_OK');
end.

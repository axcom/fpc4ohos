{ %target=ohos }
{ OHOS package smoke test: threads, base64, containers, XML/JSON, netdb,
  process, memds, PNG/FPImage, HTTP defs and syslog. }
program tohospkgcore;

{$mode objfpc}{$H+}

uses
  cthreads, SysUtils,
  Classes,
  Contnrs,
  syncobjs,
  base64,
  process,
  dom,
  XMLRead,
  XMLWrite,
  fpjson,
  jsonparser,
  Sockets,
  netdb,
  types,
  DB,
  memds,
  FPImage,
  FPWritePNG,
  FPReadPNG,
  httpdefs,
  systemlog;

var
  Count: LongInt;
  Done: LongInt;
  CS: TCriticalSection;
  Ev: TEvent;

type
  TWorker = class(TThread)
  protected
    procedure Execute; override;
  end;

procedure TWorker.Execute;
var
  i: Integer;
begin
  for i := 1 to 500 do
    begin
    CS.Enter;
    Inc(Count);
    CS.Leave;
    end;
  InterLockedIncrement(Done);
  Ev.SetEvent;
end;

function TestThreads: Boolean;
var
  W: TWorker;
  R: TWaitResult;
begin
  Count := 0;
  Done := 0;
  CS := TCriticalSection.Create;
  Ev := TEvent.Create(nil, True, False, '');
  try
    W := TWorker.Create(False);
    R := Ev.WaitFor(5000);
    W.WaitFor;
    Result := (Count = 500) and (Done = 1) and (R = wrSignaled);
    Writeln('threads count=', Count, ' done=', Done, ' ok=', Result);
  finally
    Ev.Free;
    CS.Free;
  end;
end;

function TestBase64AndContainers: Boolean;
var
  Enc, Dec: AnsiString;
  List: TObjectList;
  SL: TStringList;
begin
  Enc := EncodeStringBase64('OpenHarmony');
  Dec := DecodeStringBase64(Enc);
  List := TObjectList.Create(True);
  SL := TStringList.Create;
  try
    SL.Add('phase3');
    List.Add(SL);
    Result := (Enc = 'T3Blbkhhcm1vbnk=') and (Dec = 'OpenHarmony') and
      (List.Count = 1) and (TStringList(List[0]).Text = 'phase3' + LineEnding);
    Writeln('base64 enc=', Enc, ' dec=', Dec, ' ok=', Result);
  finally
    List.Free;
  end;
end;

function TestXmlJson: Boolean;
var
  Doc: TXMLDocument;
  Root, Node: TDOMNode;
  SS: TStringStream;
  J: TJSONData;
  JS: TJSONObject;
begin
  SS := TStringStream.Create('<root><item>42</item></root>');
  try
    ReadXMLFile(Doc, SS);
    try
      Root := Doc.DocumentElement;
      Node := Root.FindNode('item');
      Result := Assigned(Node) and (Node.TextContent = '42');
      Writeln('xml root=', Root.NodeName, ' item=', Node.TextContent,
        ' ok=', Result);
    finally
      Doc.Free;
    end;
  finally
    SS.Free;
  end;
  J := GetJSON('{"name":"ohos","value":42}');
  try
    JS := J as TJSONObject;
    Result := Result and (JS.Get('name', '') = 'ohos') and
      (JS.Get('value', 0) = 42);
    Writeln('json name=', JS.Get('name', ''), ' value=', JS.Get('value', 0));
  finally
    J.Free;
  end;
end;

function TestNetdb: Boolean;
var
  H: THostEntry;
begin
  Result := ResolveHostByName('localhost', H);
  if Result then
    Writeln('netdb localhost=', H.Name, ' addr=', NetAddrToStr(H.Addr))
  else
    Writeln('netdb ResolveHostByName(localhost) failed');
end;

function TestProcess: Boolean;
var
  P: TProcess;
begin
  P := TProcess.Create(nil);
  try
    P.Executable := '/bin/sh';
    P.Parameters.Add('-c');
    P.Parameters.Add('exit 7');
    P.Options := [poWaitOnExit];
    P.Execute;
    Result := P.ExitCode = 7;
    Writeln('process exit=', P.ExitCode, ' ok=', Result);
  finally
    P.Free;
  end;
end;

function TestMemDataset: Boolean;
var
  DS: TMemDataset;
begin
  DS := TMemDataset.Create(nil);
  try
    DS.FieldDefs.Add('id', ftInteger);
    DS.FieldDefs.Add('name', ftString, 16);
    DS.CreateTable;
    DS.Open;
    DS.Append;
    DS.FieldByName('id').AsInteger := 42;
    DS.FieldByName('name').AsString := 'ohos';
    DS.Post;
    Result := (DS.RecordCount = 1) and
      (DS.FieldByName('id').AsInteger = 42) and
      (DS.FieldByName('name').AsString = 'ohos');
    Writeln('memds recordcount=', DS.RecordCount,
      ' id=', DS.FieldByName('id').AsInteger,
      ' name=', DS.FieldByName('name').AsString, ' ok=', Result);
    DS.Close;
  finally
    DS.Free;
  end;
end;

function TestPng: Boolean;
var
  Img, Img2: TFPMemoryImage;
  Writer: TFPWriterPNG;
  Reader: TFPReaderPNG;
  Col: TFPColor;
  Fn: string;
begin
  Fn := IncludeTrailingPathDelimiter(GetTempDir) + 'tohospkgcore.png';
  Img := TFPMemoryImage.Create(3, 2);
  try
    Col.Red := $ffff;
    Col.Green := 0;
    Col.Blue := 0;
    Col.Alpha := $ffff;
    Img.Colors[0, 0] := Col;
    Writer := TFPWriterPNG.Create;
    try
      Img.SaveToFile(Fn, Writer);
    finally
      Writer.Free;
    end;
  finally
    Img.Free;
  end;
  Img2 := TFPMemoryImage.Create(1, 1);
  try
    Reader := TFPReaderPNG.Create;
    try
      Img2.LoadFromFile(Fn, Reader);
    finally
      Reader.Free;
    end;
    Col := Img2.Colors[0, 0];
    Result := (Img2.Width = 3) and (Img2.Height = 2) and
      (Col.Red = $ffff) and (Col.Green = 0) and (Col.Blue = 0);
    Writeln('png size=', Img2.Width, 'x', Img2.Height,
      ' red=', Col.Red, ' ok=', Result);
  finally
    Img2.Free;
  end;
  DeleteFile(Fn);
end;

function TestWebAndSyslog: Boolean;
var
  Decoded: string;
begin
  Decoded := httpdefs.HTTPDecode('Open%20Harmony');
  openlog('tohospkgcore', LOG_PID, LOG_USER);
  syslog(LOG_INFO, 'ohos %s %d', ['syslog', 42]);
  closelog;
  Result := Decoded = 'Open Harmony';
  Writeln('httpdecode=', Decoded, ' syslog=ok ok=', Result);
end;

var
  OK: Boolean = True;
begin
  OK := TestThreads and OK;
  OK := TestBase64AndContainers and OK;
  OK := TestXmlJson and OK;
  OK := TestNetdb and OK;
  OK := TestProcess and OK;
  OK := TestMemDataset and OK;
  OK := TestPng and OK;
  OK := TestWebAndSyslog and OK;
  if OK then
    Writeln('TOHOS_PACKAGES_CORE_OK')
  else
    begin
    Writeln('TOHOS_PACKAGES_CORE_FAIL');
    Halt(1);
    end;
end.

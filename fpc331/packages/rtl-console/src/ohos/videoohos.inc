{ OpenHarmony specific legacy video -> enhanced conversion.

  The Free Vision based IDE is a byte oriented application, but source
  files and the terminal use UTF-8.  Decode valid UTF-8 sequences (of
  double width characters) as a whole, while converting single bytes
  with CP437 so that the Free Vision box drawing characters keep working. }

function OHOSLegacyUtf8SeqLen(const Buf: PVideoBuf; Index, MaxAvail: SizeInt): SizeInt;
var
  b: Byte;
  Need, I: SizeInt;
begin
  Result := 0;
  if MaxAvail < 2 then
    Exit;
  b := Byte(Buf^[Index]);
  if (b >= $C2) and (b <= $DF) then
    Need := 2
  else if (b >= $E0) and (b <= $EF) then
    Need := 3
  else if (b >= $F0) and (b <= $F4) then
    Need := 4
  else
    Exit;
  if Need > MaxAvail then
    Exit;
  for I := 1 to Need - 1 do
    if (Byte(Buf^[Index + I]) and $C0) <> $80 then
      Exit;
  Result := Need;
end;

procedure OHOSLegacyBuf2Enhanced(const Src: PVideoBuf; var Dst: TEnhancedVideoBuf);
var
  SrcPos, DstPos, RowStart, RowEnd, Guard, Row, N, K, Width: SizeInt;
  TailAttr: Byte;
  HasWide: Boolean;
  Seq: RawByteString;
  U: UnicodeString;
begin
  for Row := 0 to ScreenHeight - 1 do
    begin
      RowStart := Row * ScreenWidth;
      if RowStart >= Length(Dst) then
        Break;
      RowEnd := RowStart + ScreenWidth;
      if RowEnd > Length(Dst) then
        RowEnd := Length(Dst);
      Guard := RowEnd;
      if Guard - RowStart > 1 then
        Guard := RowEnd - 1;
      SrcPos := RowStart;
      DstPos := RowStart;
      HasWide := False;
      TailAttr := Byte(Src^[RowEnd - 1] shr 8);
      while SrcPos < Guard do
        begin
          N := OHOSLegacyUtf8SeqLen(Src, SrcPos, RowEnd - SrcPos);
          if (N > 1) and (SrcPos + N > Guard) then
            begin
              SrcPos := Guard;
              Break;
            end;
          if N > 1 then
            begin
              SetLength(Seq, N);
              for K := 0 to N - 1 do
                Seq[K + 1] := AnsiChar(Byte(Src^[SrcPos + K]));
              U := System.UTF8Decode(Seq);
              Width := ExtendedGraphemeClusterDisplayWidth(U);
              { Only compact double-width characters.  This avoids treating
                CP437 box-drawing byte pairs as UTF-8 by accident. }
              if Width = 2 then
                begin
                  HasWide := True;
                  if DstPos < Guard then
                    begin
                      Dst[DstPos].Attribute := Byte(Src^[SrcPos] shr 8);
                      Dst[DstPos].ExtendedGraphemeCluster := U;
                      Inc(DstPos);
                      if DstPos < Guard then
                        begin
                          Dst[DstPos].Attribute := Byte(Src^[SrcPos] shr 8);
                          Dst[DstPos].ExtendedGraphemeCluster := '';
                          Inc(DstPos);
                        end;
                    end;
                  Inc(SrcPos, N);
                  Continue;
                end;
            end;
          if DstPos < Guard then
            begin
              Dst[DstPos].Attribute := Byte(Src^[SrcPos] shr 8);
              Dst[DstPos].ExtendedGraphemeCluster :=
                LegacyChar2ExtendedGraphemeCluster(AnsiChar(Byte(Src^[SrcPos])));
              Inc(DstPos);
              Inc(SrcPos);
            end
          else
            Inc(SrcPos);
        end;
      while DstPos < Guard do
        begin
          Dst[DstPos].Attribute := TailAttr;
          Dst[DstPos].ExtendedGraphemeCluster := ' ';
          Inc(DstPos);
        end;
      for K := Guard to RowEnd - 1 do
        begin
          Dst[K].Attribute := Byte(Src^[K] shr 8);
          Dst[K].ExtendedGraphemeCluster :=
            LegacyChar2ExtendedGraphemeCluster(AnsiChar(Byte(Src^[K])));
        end;
      if HasWide and (RowEnd - 2 >= RowStart) and (Byte(Src^[RowEnd - 2]) <> 32) then
        begin
          Dst[RowEnd - 2].Attribute := Byte(Src^[RowEnd - 2] shr 8);
          Dst[RowEnd - 2].ExtendedGraphemeCluster := ' ';
        end;
    end;
end;
procedure Legacy2EnhancedOHOS;
var
  OldCP: TSystemCodePage;
begin
  OldCP := CurrentLegacy2EnhancedTranslationCodePage;
  CurrentLegacy2EnhancedTranslationCodePage := 437;
  try
    OHOSLegacyBuf2Enhanced(VideoBuf, EnhancedVideoBuf);
    OHOSLegacyBuf2Enhanced(OldVideoBuf, OldEnhancedVideoBuf);
  finally
    CurrentLegacy2EnhancedTranslationCodePage := OldCP;
  end;
end;

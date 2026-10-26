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
  SrcPos, RowStart, RowEnd, Row, N, K, Width: SizeInt;
  Seq: RawByteString;
  U: UnicodeString;
  Attr: Byte;
begin
  for Row := 0 to ScreenHeight - 1 do
    begin
      RowStart := Row * ScreenWidth;
      if RowStart >= Length(Dst) then
        Break;
      RowEnd := RowStart + ScreenWidth;
      if RowEnd > Length(Dst) then
        RowEnd := Length(Dst);
      SrcPos := RowStart;
      while SrcPos < RowEnd do
        begin
          N := OHOSLegacyUtf8SeqLen(Src, SrcPos, RowEnd - SrcPos);
          if (N > 1) and (SrcPos + N <= RowEnd) then
            begin
              SetLength(Seq, N);
              for K := 0 to N - 1 do
                Seq[K + 1] := AnsiChar(Byte(Src^[SrcPos + K]));
              U := System.UTF8Decode(Seq);
              Width := ExtendedGraphemeClusterDisplayWidth(U);
              { Keep one legacy cell per terminal column.  The Free Vision
                IDE is byte oriented, so a double width character must consume
                the same number of columns as its UTF-8 byte sequence.  Emit
                the wide glyph, a zero width placeholder cell that the screen
                driver skips, and real spaces for the remaining bytes.  This
                keeps byte based coordinates (menus, dialogs, cursor) in sync
                with what the terminal displays. }
              if Width = 2 then
                begin
                  Attr := Byte(Src^[SrcPos] shr 8);
                  for K := 0 to N - 1 do
                    begin
                      Dst[SrcPos + K].Attribute := Attr;
                      case K of
                        0: Dst[SrcPos + K].ExtendedGraphemeCluster := U;
                        1: Dst[SrcPos + K].ExtendedGraphemeCluster := '';
                      else
                        Dst[SrcPos + K].ExtendedGraphemeCluster := ' ';
                      end;
                    end;
                  Inc(SrcPos, N);
                  Continue;
                end;
            end;
          Dst[SrcPos].Attribute := Byte(Src^[SrcPos] shr 8);
          Dst[SrcPos].ExtendedGraphemeCluster :=
            LegacyChar2ExtendedGraphemeCluster(AnsiChar(Byte(Src^[SrcPos])));
          Inc(SrcPos);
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

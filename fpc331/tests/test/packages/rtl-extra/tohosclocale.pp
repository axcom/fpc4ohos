{ %target=ohos }
{ OHOS clocale unit smoke test: initialization and locale format settings. }
program tohosclocale;

{$mode objfpc}{$H+}

uses
  cthreads, SysUtils, clocale;

var
  FS: TFormatSettings;

procedure Check(aCondition: Boolean; aCode: Integer; const aName: string);
begin
  if not aCondition then
    begin
    Writeln('FAIL: ', aName);
    Halt(aCode);
    end;
end;

begin
  Check(DefaultFormatSettings.DecimalSeparator <> #0, 1,
    'DefaultFormatSettings.DecimalSeparator');
  Check(DefaultFormatSettings.ShortDateFormat <> '', 2,
    'DefaultFormatSettings.ShortDateFormat');
  Check(DefaultFormatSettings.LongMonthNames[1] <> '', 3,
    'DefaultFormatSettings.LongMonthNames[1]');

  FS := TFormatSettings.Create('en-US');
  Check(FS.DecimalSeparator = '.', 4, 'en-US DecimalSeparator');

  try
    FS := TFormatSettings.Create('C');
  except
    on E: Exception do
      begin
      Writeln('TFormatSettings.Create(C) failed: ', E.ClassName, ': ', E.Message);
      Halt(5);
      end;
  end;
  Check(FS.DecimalSeparator = '.', 6, 'C DecimalSeparator');
  Check(FS.CurrencyDecimals = 2, 7, 'C CurrencyDecimals');

  Writeln('TOHOS_CLOCALE_OK decimal=', DefaultFormatSettings.DecimalSeparator,
    ' thousand=', Ord(DefaultFormatSettings.ThousandSeparator),
    ' currency=', DefaultFormatSettings.CurrencyString,
    ' decimals=', DefaultFormatSettings.CurrencyDecimals);
end.

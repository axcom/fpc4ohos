{
    This file is part of the Free Pascal run time library.
    Copyright (c) 2026 by the Free Pascal development team

    OpenHarmony locale definitions for the clocale unit.

    See the file COPYING.FPC, included in this distribution,
    for details about the copyright.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

 **********************************************************************}

{$IFDEF FPC}
{$PACKRECORDS C}
{$ENDIF}

  __LC_CTYPE    = 0;
  __LC_NUMERIC  = 1;
  __LC_TIME     = 2;
  __LC_COLLATE  = 3;
  __LC_MONETARY = 4;
  __LC_MESSAGES = 5;
  __LC_ALL      = 12;

  ABDAY_1 = $20000;
  DAY_1 = ABDAY_1+7;
  ABMON_1 = ABDAY_1+14;
  MON_1 = ABDAY_1+26;
  AM_STR = ABDAY_1+38;
  PM_STR = ABDAY_1+39;
  D_T_FMT = ABDAY_1+40;
  D_FMT = ABDAY_1+41;
  T_FMT = ABDAY_1+42;
  T_FMT_AMPM = ABDAY_1+43;

  RADIXCHAR = $10000;
  THOUSEP = $10001;

Type
  lconv = record
    decimal_point     : PAnsiChar;
    thousands_sep     : PAnsiChar;
    grouping          : PAnsiChar;
    int_curr_symbol   : PAnsiChar;
    currency_symbol   : PAnsiChar;
    mon_decimal_point : PAnsiChar;
    mon_thousands_sep : PAnsiChar;
    mon_grouping      : PAnsiChar;
    positive_sign     : PAnsiChar;
    negative_sign     : PAnsiChar;
    int_frac_digits   : AnsiChar;
    frac_digits       : AnsiChar;
    p_cs_precedes     : AnsiChar;
    p_sep_by_space    : AnsiChar;
    n_cs_precedes     : AnsiChar;
    n_sep_by_space    : AnsiChar;
    p_sign_posn       : AnsiChar;
    n_sign_posn       : AnsiChar;
    int_p_cs_precedes : AnsiChar;
    int_p_sep_by_space: AnsiChar;
    int_n_cs_precedes : AnsiChar;
    int_n_sep_by_space: AnsiChar;
    int_p_sign_posn   : AnsiChar;
    int_n_sign_posn   : AnsiChar;
  end;
  Tlconv = lconv;
  plconv = ^lconv;

function localeconv: plconv; cdecl; external clib name 'localeconv';

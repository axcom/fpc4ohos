{
    This file is part of the Free Pascal run time library.
    Copyright (c) 1999-2000 by Florian Klaempfl
    member of the Free Pascal development team

    OpenHarmony specific parts of the Unix KVM support.

    OpenHarmony terminal emulators use UTF-8 as their native encoding, so
    keyboard input is decoded as UTF-8 even when LANG/LC_ALL are not set.
}
{$IFNDEF FPC_DOTTEDUNITS}
unit UnixKvmBase;
{$ENDIF FPC_DOTTEDUNITS}

{*****************************************************************************}
                                   interface
{*****************************************************************************}

function UTF8Enabled: Boolean;

{*****************************************************************************}
                                implementation
{*****************************************************************************}

{$IFDEF FPC_DOTTEDUNITS}
uses
  UnixApi.Base;
{$ELSE FPC_DOTTEDUNITS}
uses
  baseunix;
{$ENDIF FPC_DOTTEDUNITS}

function UTF8Enabled: Boolean;
begin
  UTF8Enabled := True;
end;

end.

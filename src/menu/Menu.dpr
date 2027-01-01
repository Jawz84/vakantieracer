// The program: it checks how it was started, sets the screen to 800 x 600 and opens the main window.
// The names of the routines are ours.
program Menu;

uses
  Windows, SysUtils, Forms, Dialogs, CoolBug, MenuStrings, MenuData, MainForm, FormPlayerName,
  GameMenuExceptionLogger;

// FUNCTION: MENU 0x00492f10
function SetDisplayMode(Width, Height, BitsPerPixel: Word): Boolean;
var
  I: Integer;
  Mode: TDevMode;
begin
  Result := False;
  I := 0;
  while not Result and EnumDisplaySettings(nil, I, Mode) do
  begin
    if (Width = Mode.dmPelsWidth) and (Height = Mode.dmPelsHeight) and
      (BitsPerPixel = Mode.dmBitsPerPel) then
    begin
      Mode.dmFields := DM_PELSWIDTH or DM_PELSHEIGHT or DM_BITSPERPEL;
      Result := ChangeDisplaySettings(Mode, 0) = DISP_CHANGE_SUCCESSFUL;
    end;
    if not Result then
      Inc(I);
  end;
end;

// FUNCTION: MENU 0x00492fa4
function RestoreDisplayMode: Boolean;
begin
  Result := ChangeDisplaySettings(TDevMode(nil^), 0) = DISP_CHANGE_SUCCESSFUL;
end;

// VRacer.exe starts the menu with one of these. Without them, the menu shows a message and stops.
// FUNCTION: MENU 0x00492fc0
function StartedByGame: Boolean;
var
  IsDefault, IsFirstTime: Boolean;
  I: Integer;
begin
  IsDefault := False;
  IsFirstTime := False;
  for I := 1 to ParamCount do
  begin
    if UpperCase(ParamStr(I)) = '/DEFAULT' then
      IsDefault := True;
    if UpperCase(ParamStr(I)) = '/FIRSTTIME' then
      IsFirstTime := True;
  end;
  if not IsDefault and not IsFirstTime then
    Result := False
  else
    Result := True;
end;

// FUNCTION: MENU 0x004930b8
procedure InitExceptionLogger;
var
  Product, Version, Country: string;
begin
  Language := laDutch;
  Product := 'Vakantie Racer';
  Version := '1';
  Country := 'NL';
  TExceptionLogger.Init(Product, Version, Country);
end;

// FUNCTION: MENU 0x004935a0
begin
  Application.Initialize;
  DebugFileName := 'MenuTrace.log';
  InitExceptionLogger;
  Application.Title := 'Vakantie Racer Menu';
  if not StartedByGame then
  begin
    ShowMessage(Strings[21]);
    Application.Terminate;
  end
  else if not SetDisplayMode(800, 600, 16) and (GetDeviceCaps(GetDC(0), BITSPIXEL) < 16) then
    ShowMessage(Strings[1])
  else
    try
      Application.OnException := TExceptionLogger.HandleException;
      Application.CreateForm(TData, Data);
      Application.CreateForm(TfrmMain, frmMain);
      Application.CreateForm(TfrmPlayerName, frmPlayerName);
      frmMain.Visible := True;
      Application.Run;
    finally
      RestoreDisplayMode;
      TExceptionLogger.Done;
    end;
end.

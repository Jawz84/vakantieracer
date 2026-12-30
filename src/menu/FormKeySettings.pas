// The keys to drive with. The names of the unit, the classes and the published members are in Menu.exe;
// the others are ours.
unit FormKeySettings;

interface

uses
  Messages, Classes, Controls, StdCtrls, Contnrs, FormGameMenuPopup, DaviGraphicButton, DaviGraphicDefinition,
  DataSettings;

type
  TGameKey = class
  private
    FCode: Integer;
    FName: string;
  public
    property Code: Integer read FCode write FCode;
    property Name: string read FName write FName;
  end;

  TfrmKeySettings = class(TGameMenuPopup)
    btnDefaults: TDaviGraphicButton;
    txtKey: TEdit;
    defKey: TDaviGraphicDef;
    btnGas: TDaviGraphicButton;
    btnBreak: TDaviGraphicButton;
    btnLeft: TDaviGraphicButton;
    btnRight: TDaviGraphicButton;
    btnParkingBrake: TDaviGraphicButton;
    btnTurbo: TDaviGraphicButton;
    btnHorn: TDaviGraphicButton;
    procedure btnClick(Sender: TObject);
    procedure FormKeyDown(Sender: TObject; var Key: Word; Shift: TShiftState);
    procedure txtKeyExit(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure btnDefaultsClick(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FWaitForKey: Boolean;
    FButton: TWinControl;
    FKeys: TObjectList;
    FControls: TControls;
    procedure SetWaitForKey(Value: Boolean);
    procedure WMGetDlgCode(var Message: TWMGetDlgCode); message WM_GETDLGCODE;
    function GetKeyName(Code: Integer): string;
    procedure ShowSettings;
    procedure SaveSettings;
    function FindDoubleKey: Integer;
  public
    // Has to be set before the form is shown
    property Controls: TControls read FControls write FControls;
  end;

implementation

uses
  Windows, SysUtils, Forms, IniFiles, FormDialog, MenuData, MenuStrings;

// Shows or hides the box over the button that gets a new key.
// FUNCTION: MENU 0x0047e158
// KEEP: TfrmKeySettings.Create(nil);
procedure TfrmKeySettings.SetWaitForKey(Value: Boolean);
begin
  FWaitForKey := Value;
  if FWaitForKey = True then
  begin
    txtKey.Left := FButton.Left + (FButton.Width - txtKey.Width) div 2;
    txtKey.Top := FButton.Top + (FButton.Height - txtKey.Height) div 2;
    txtKey.Text := '';
    txtKey.Visible := True;
    txtKey.BringToFront;
    ActiveControl := txtKey;
    FButton.Enabled := False;
  end
  else if FWaitForKey = False then
  begin
    FButton.Enabled := True;
    ActiveControl := FButton;
    FButton := nil;
    txtKey.Visible := False;
  end;
end;

// FUNCTION: MENU 0x0047e2ac
// KEEP: TfrmKeySettings.Create(nil);
procedure TfrmKeySettings.WMGetDlgCode(var Message: TWMGetDlgCode);
begin
  Message.Result := Message.Result or DLGC_WANTALLKEYS;
end;

// FUNCTION: MENU 0x0047e2c4
procedure TfrmKeySettings.btnClick(Sender: TObject);
begin
  FButton := ActiveControl;
  SetWaitForKey(True);
end;

// FUNCTION: MENU 0x0047e2f0
// KEEP: TfrmKeySettings.Create(nil);
function TfrmKeySettings.GetKeyName(Code: Integer): string;
var
  I: Integer;
  Key: TGameKey;
begin
  Result := '';
  for I := 0 to FKeys.Count - 1 do
  begin
    Key := FKeys[I] as TGameKey;
    if Key.FCode = Code then
    begin
      Result := Key.FName;
      Break;
    end;
  end;
end;

// FUNCTION: MENU 0x0047e3dc
procedure TfrmKeySettings.FormKeyDown(Sender: TObject; var Key: Word; Shift: TShiftState);

  // FUNCTION: MENU 0x0047e374
  // KEEP: TfrmKeySettings.Create(nil);
  procedure SetKey(Button: TDaviGraphicButton; Code: Integer);
  begin
    Button.Tag := Code;
    Button.Caption := GetKeyName(Code);
  end;

begin
  if FWaitForKey = True then
    if GetKeyName(Key) = '' then
    begin
      Beep;
      SetWaitForKey(False);
    end
    else
    begin
      SetKey(FButton as TDaviGraphicButton, Key);
      SetWaitForKey(False);
    end;
end;

// FUNCTION: MENU 0x0047e484
procedure TfrmKeySettings.txtKeyExit(Sender: TObject);
begin
  if FWaitForKey = True then
    SetWaitForKey(False);
end;

// FUNCTION: MENU 0x0047e4ac
procedure TfrmKeySettings.FormShow(Sender: TObject);
begin
  inherited;
  ShowSettings;
  btnOk.SetFocus;
end;

// Bug in the original: this saves before it checks, so a key that is used twice stays after Cancel.
// FUNCTION: MENU 0x0047e4e0
procedure TfrmKeySettings.btnOkClick(Sender: TObject);
begin
  SaveSettings;
  if FindDoubleKey <> 0 then
    ShowMenuDialog(Format(Strings[6], [GetKeyName(FindDoubleKey)]), '', OkButton, [])
  else
    Close;
end;

// Reads the keys that can be chosen from MENU.INI: a code and a name on each line.
// Nothing frees FKeys.
// FUNCTION: MENU 0x0047e7e4
procedure TfrmKeySettings.FormCreate(Sender: TObject);

  // FUNCTION: MENU 0x0047e59c
  // KEEP: TfrmKeySettings.Create(nil);
  function ReadLines: TStringList;
  var
    Ini: TIniFile;
    I, Count: Integer;
  begin
    Ini := TIniFile.Create(Data.Path + 'menu.ini');
    try
      Result := TStringList.Create;
      Count := Ini.ReadInteger('CONTROLKEYS', 'count', 0);
      for I := 0 to Count - 1 do
        Result.Add(Ini.ReadString('CONTROLKEYS', IntToStr(I), ''));
    finally
      FreeAndNil(Ini);
    end;
  end;

  // FUNCTION: MENU 0x0047e6ec
  // KEEP: TfrmKeySettings.Create(nil);
  procedure Split(Line: string; Fields: TStringList);
  var
    Position: Integer;
    Rest: string;
  begin
    Rest := Line;
    Fields.Clear;
    Position := Pos(',', Rest);
    while Position <> 0 do
    begin
      Fields.Add(Copy(Rest, 0, Position - 1));
      Rest := Copy(Rest, Position + 1, Length(Rest));
      Position := Pos(',', Rest);
    end;
    Fields.Add(Rest);
  end;

var
  Lines: TStringList;
  I: Integer;
  Key: TGameKey;
  Fields: TStringList;
begin
  Data.LoadPicture(imgBackGround, 'pop_keys');
  FKeys := TObjectList.Create(True);
  Lines := nil;
  try
    Lines := ReadLines;
    for I := 0 to Lines.Count - 1 do
    begin
      Fields := TStringList.Create;
      try
        Split(Lines[I], Fields);
        Key := TGameKey.Create;
        Key.FCode := StrToInt(Fields[0]);
        Key.FName := Fields[1];
        FKeys.Add(Key);
      finally
        FreeAndNil(Fields);
      end;
    end;
  finally
    Lines.Free;
  end;
end;

// FUNCTION: MENU 0x0047ea7c
// KEEP: TfrmKeySettings.Create(nil);
procedure TfrmKeySettings.ShowSettings;

  // The same as the method GetKeyName
  // FUNCTION: MENU 0x0047e990
  // KEEP: TfrmKeySettings.Create(nil);
  function KeyToText(Code: Integer): string;
  var
    I: Integer;
    Key: TGameKey;
  begin
    Result := '';
    for I := 0 to FKeys.Count - 1 do
    begin
      Key := FKeys[I] as TGameKey;
      if Key.FCode = Code then
      begin
        Result := Key.FName;
        Break;
      end;
    end;
  end;

  // FUNCTION: MENU 0x0047ea18
  // KEEP: TfrmKeySettings.Create(nil);
  procedure ShowKey(Button: TDaviGraphicButton; Code: Integer);
  begin
    Button.Tag := Code;
    Button.Caption := KeyToText(Code);
  end;

begin
  ShowKey(btnGas, FControls.Up);
  ShowKey(btnBreak, FControls.Down);
  ShowKey(btnLeft, FControls.Left);
  ShowKey(btnRight, FControls.Right);
  ShowKey(btnParkingBrake, FControls.Extra2);
  ShowKey(btnTurbo, FControls.Extra1);
  ShowKey(btnHorn, FControls.Extra3);
end;

// FUNCTION: MENU 0x0047eb68
// KEEP: TfrmKeySettings.Create(nil);
procedure TfrmKeySettings.SaveSettings;

  // FUNCTION: MENU 0x0047eb4c
  // KEEP: TfrmKeySettings.Create(nil);
  function GetKey(Button: TDaviGraphicButton): Integer;
  begin
    Result := Button.Tag;
  end;

begin
  FControls.Up := GetKey(btnGas);
  FControls.Down := GetKey(btnBreak);
  FControls.Left := GetKey(btnLeft);
  FControls.Right := GetKey(btnRight);
  FControls.Extra2 := GetKey(btnParkingBrake);
  FControls.Extra1 := GetKey(btnTurbo);
  FControls.Extra3 := GetKey(btnHorn);
end;

// The code of a key that is used twice, or 0
// FUNCTION: MENU 0x0047ec38
// KEEP: TfrmKeySettings.Create(nil);
function TfrmKeySettings.FindDoubleKey: Integer;
var
  I, J: Integer;
begin
  Result := 0;
  for I := 0 to 5 do
    for J := I + 1 to 6 do
      if FControls.GetKeySettingByIndex(J) = FControls.GetKeySettingByIndex(I) then
      begin
        Result := FControls.GetKeySettingByIndex(I);
        Break;
      end;
end;

// Changes the settings at once: Cancel does not undo it.
// FUNCTION: MENU 0x0047ecbc
procedure TfrmKeySettings.btnDefaultsClick(Sender: TObject);
begin
  FControls.Assign(Data.Static.Settings.Controls);
  ShowSettings;
end;

// FUNCTION: MENU 0x0047ecf8
procedure TfrmKeySettings.btnHelpClick(Sender: TObject);
begin
  Application.HelpContext(16);
end;

end.

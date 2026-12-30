// The window with the keys before a race. The names of the unit, the class and its published members are in
// Menu.exe; the others are ours.
unit FormStartInfo;

interface

uses
  Classes, StdCtrls, Contnrs, DaviGraphicDefinition, DaviGraphicCheckBox, FormGameMenuPopup;

type
  TfrmStartInfo = class(TGameMenuPopup)
    defKey: TDaviGraphicDef;
    lblSetGas: TLabel;
    lblSetRight: TLabel;
    lblSetLeft: TLabel;
    lblSetBrake: TLabel;
    lblSetTurbo: TLabel;
    lblSetHorn: TLabel;
    lblSetParkingBrake: TLabel;
    chkStartInfo: TDaviGraphicCheckBox;
    procedure FormShow(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FKeys: TObjectList;
    procedure ShowKeys;
  end;

implementation

uses
  SysUtils, Controls, Forms, IniFiles, FormKeySettings, MenuData;

// The names of the keys are in MENU.INI. Nothing frees FKeys.
// FUNCTION: MENU 0x0047f208
procedure TfrmStartInfo.FormCreate(Sender: TObject);

  // FUNCTION: MENU 0x0047efc0
  // KEEP: TfrmStartInfo(nil).FormCreate(nil);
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

  // FUNCTION: MENU 0x0047f110
  // KEEP: TfrmStartInfo(nil).FormCreate(nil);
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
        Key.Code := StrToInt(Fields[0]);
        Key.Name := Fields[1];
        FKeys.Add(Key);
      finally
        FreeAndNil(Fields);
      end;
    end;
  finally
    Lines.Free;
  end;
end;

// FUNCTION: MENU 0x0047f388
procedure TfrmStartInfo.FormShow(Sender: TObject);
begin
  inherited;
  Data.LoadPicture(imgBackGround, 'POP_STRT');
  ShowKeys;
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x0047f474
// KEEP: TfrmStartInfo(nil).FormShow(nil);
procedure TfrmStartInfo.ShowKeys;

  // FUNCTION: MENU 0x0047f3ec
  // KEEP: TfrmStartInfo(nil).FormShow(nil);
  function GetKeyName(Code: Integer): string;
  var
    I: Integer;
    Key: TGameKey;
  begin
    Result := '';
    for I := 0 to FKeys.Count - 1 do
    begin
      Key := FKeys[I] as TGameKey;
      if Key.Code = Code then
      begin
        Result := Key.Name;
        Break;
      end;
    end;
  end;

begin
  lblSetGas.Caption := GetKeyName(Data.Player.Settings.Controls.Up);
  lblSetBrake.Caption := GetKeyName(Data.Player.Settings.Controls.Down);
  lblSetLeft.Caption := GetKeyName(Data.Player.Settings.Controls.Left);
  lblSetRight.Caption := GetKeyName(Data.Player.Settings.Controls.Right);
  lblSetParkingBrake.Caption := GetKeyName(Data.Player.Settings.Controls.Extra2);
  lblSetTurbo.Caption := GetKeyName(Data.Player.Settings.Controls.Extra1);
  lblSetHorn.Caption := GetKeyName(Data.Player.Settings.Controls.Extra3);
end;

// FUNCTION: MENU 0x0047f610
procedure TfrmStartInfo.btnOkClick(Sender: TObject);
begin
  Data.Player.Settings.ShowStartInfo := chkStartInfo.Checked;
  ModalResult := mrOk;
end;

// FUNCTION: MENU 0x0047f654
procedure TfrmStartInfo.btnHelpClick(Sender: TObject);
begin
  Application.HelpContext(1);
end;

end.

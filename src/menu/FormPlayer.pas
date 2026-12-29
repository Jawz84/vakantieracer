// The screen where you choose, add or delete a player. While it is open there are copies of the saved games
// (bSaveGame<n>.rcr), so that Cancel can put everything back. The original looks for the files in Data.Path,
// but opens, copies, renames and deletes what it found by name only: that needs Data.Path as the current folder.
// The names of the unit, the class, its published fields and the event handlers are in Menu.exe, and so are
// BuildFileList, AddNewPlayer, BackupFiles, ReplaceFiles, DeleteOldBackUps and UpdateScreen. The others are
// ours. The assertion stores its line number, so blank lines stand for lines of the original that we do not
// know.
unit FormPlayer;

interface

uses
  Windows, Classes, StdCtrls, BaseForm, DaviGraphicButton, DaviGraphicDefinition,
  DataGameCharacter, DataPlayer;

type
  TfrmPlayer = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    btnDeletePlayer: TDaviGraphicButton;
    def4: TDaviGraphicDef;
    def3: TDaviGraphicDef;
    def1: TDaviGraphicDef;
    def2: TDaviGraphicDef;
    def0: TDaviGraphicDef;
    btn4: TDaviGraphicButton;
    btn3: TDaviGraphicButton;
    btn2: TDaviGraphicButton;
    btn1: TDaviGraphicButton;
    btn0: TDaviGraphicButton;
    defEmpty: TDaviGraphicDef;
    lblTextBlock: TLabel;
    lblTitle: TLabel;
    procedure btnCancelClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnDeletePlayerClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure btn1Click(Sender: TObject);
    function def0GetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    procedure btnHelpClick(Sender: TObject);
    procedure def0ButtonStateChange(aSender: TObject; aButton: TButtonControl;
      aOldState, aNewState: TDaviGraphicState);
  private
    FOldPlayer: Integer;
    FFiles: TStringList;
    procedure BuildFileList;
    procedure ClearFileList;
    procedure AddNewPlayer;
    procedure BackupFiles;
    procedure ReplaceFiles;
    procedure DeleteOldBackUps;
    procedure UpdateScreen;
    function GetHeader(Index: Integer): TSaveGameHeader;
    function GetDefinition(Character: TCharacterIndex): TDaviGraphicDef;
  end;

implementation

uses
  SysUtils, Controls, Forms, CoolBug, DataSettings, FormDialog, MainForm, MenuData, MenuSoundUtils, MenuStrings;

// FUNCTION: MENU 0x00483dcc
procedure TfrmPlayer.btnCancelClick(Sender: TObject);
begin
  ReplaceFiles;
  Data.LoadPlayer(FOldPlayer);
  GoBack;
end;

// All players but the current one.
// FUNCTION: MENU 0x00483e04
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
procedure TfrmPlayer.BuildFileList;
var
  Error: Integer;
  Header: TSaveGameHeader;
  SearchRec: TSearchRec;
begin
  Debug.InProc(ClassName + '.' + 'BuildFileList', []);
  ClearFileList;
  Error := FindFirst(Data.Path + 'save*.rcr', faAnyFile, SearchRec);
  while Error = 0 do
  begin
    Header := TSaveGameHeader.Create;
    Header.LoadFromFile(SearchRec.Name);
    Debug.WriteString(Header.DumpToString);
    if Data.MenuIni.CurrentPlayer <> Header.FileNr then
    begin
      Debug.WriteString('adding');
      FFiles.AddObject(SearchRec.Name, Header);
    end;
    Error := FindNext(SearchRec);
  end;
  FindClose(SearchRec);
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x0048402c
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
procedure TfrmPlayer.ClearFileList;
var
  I: Integer;
begin
  for I := 0 to FFiles.Count - 1 do
    FFiles.Objects[I].Free;
  FFiles.Clear;
end;

// FUNCTION: MENU 0x0048408c
procedure TfrmPlayer.FormCreate(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormCreate', [dfResetIndent, dfNoIndent]);
  inherited;
  FFiles := TStringList.Create;
end;

// The headers in FFiles are not freed.
// FUNCTION: MENU 0x00484168
procedure TfrmPlayer.FormDestroy(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormDestroy', [dfResetIndent, dfNoIndent]);
  inherited;
  FFiles.Free;
end;

// FUNCTION: MENU 0x00484240
procedure TfrmPlayer.FormShow(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent]);
  inherited;
  Data.SavePlayer;
  FOldPlayer := Data.MenuIni.CurrentPlayer;
  DeleteOldBackUps;
  BackupFiles;
  BuildFileList;
  UpdateScreen;
  btnOk.SetFocus;
  Debug.ExitProc;
end;

// The new player starts with the settings of the current one.
// FUNCTION: MENU 0x00484368
// KEEP: TfrmPlayer.Create(nil).btn1Click(nil);
procedure TfrmPlayer.AddNewPlayer;
var
  Settings: TSettings;
begin
  Debug.InProc(ClassName + '.' + 'AddNewPlayer', []);
  Settings := TSettings.Create;
  Settings.Assign(Data.Player.Settings);
  frmMain.AskForNewPlayer;
  Data.Player.Settings.Assign(Settings);
  Settings.Free;
  Data.SavePlayer;
  BuildFileList;
  UpdateScreen;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004844a0
procedure TfrmPlayer.btnDeletePlayerClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnDeletePlayerClick', [dfResetIndent]);
  if ShowMenuDialog(Format(Strings[4], [Data.Player.Name]), '', YesNoButtons, []) = mrYes then
  begin
    Data.DeletePlayer(Data.MenuIni.CurrentPlayer);
    btn1.Click;
    BuildFileList;
    UpdateScreen;
  end;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00484630
procedure TfrmPlayer.btnOkClick(Sender: TObject);
begin
  GoBack;
end;

// FUNCTION: MENU 0x0048464c
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
procedure TfrmPlayer.BackupFiles;
var
  Error: Integer;
  SearchRec: TSearchRec;
begin
  Debug.InProc(ClassName + '.' + 'BackupFiles', []);
  Error := FindFirst(Data.Path + 'save*.rcr', faAnyFile, SearchRec);
  while Error = 0 do
  begin
    CopyFile(PChar(SearchRec.Name), PChar(Data.Path + 'b' + SearchRec.Name), True);
    Error := FindNext(SearchRec);
  end;
  FindClose(SearchRec);
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00484824
// KEEP: TfrmPlayer.Create(nil).btnCancelClick(nil);
procedure TfrmPlayer.ReplaceFiles;
var
  Error: Integer;
  SearchRec: TSearchRec;
begin
  Debug.InProc(ClassName + '.' + 'ReplaceFiles', []);
  Error := FindFirst(Data.Path + 'save*.rcr', faAnyFile, SearchRec);
  while Error = 0 do
  begin
    DeleteFile(SearchRec.Name);
    Error := FindNext(SearchRec);
  end;
  FindClose(SearchRec);
  Error := FindFirst(Data.Path + 'bsave*.rcr', faAnyFile, SearchRec);
  while Error = 0 do
  begin
    RenameFile(SearchRec.Name, Data.Path + Copy(SearchRec.Name, 2, Length(SearchRec.Name) - 1));
    Error := FindNext(SearchRec);
  end;
  FindClose(SearchRec);
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00484a9c
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
procedure TfrmPlayer.DeleteOldBackUps;
var
  Error: Integer;
  SearchRec: TSearchRec;
begin
  Debug.InProc(ClassName + '.' + 'DeleteOldBackUps', []);
  Error := FindFirst(Data.Path + 'bsave*.rcr', faAnyFile, SearchRec);
  while Error = 0 do
  begin
    DeleteFile(SearchRec.Name);
    Error := FindNext(SearchRec);
  end;
  FindClose(SearchRec);
  Debug.ExitProc;
end;

// The left button is the current player, the four next to it are the others.
// FUNCTION: MENU 0x00484c2c
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
procedure TfrmPlayer.UpdateScreen;
var
  I: Integer;
  Button: TDaviGraphicButton;
begin
  Debug.InProc(ClassName + '.' + 'UpdateScreen', []);
  Debug.WriteString('Data.MenuStuff.CurrentPlayer : ' + IntToStr(Data.MenuIni.CurrentPlayer));
  btn0.Definition := GetDefinition(Data.Player.CurrentCharacter);
  btn0.Caption := Data.Player.Name;
  Debug.WriteString('flcount : ' + IntToStr(FFiles.Count));
  for I := 0 to 3 do
  begin
    Debug.WriteString(IntToStr(I) + ' : ');
    Button := TDaviGraphicButton(FindComponent('btn' + IntToStr(I + 1)));
    if FFiles.Count > I then
    begin
      Debug.WriteString('SHOW' + IntToStr(I) + ' : ' + GetHeader(I).Name);
      Button.Definition := GetDefinition(GetHeader(I).CurrentCharacter);
      Button.Caption := GetHeader(I).Name;
      Button.Tag := I;
      Button.Show;
    end
    else
    begin
      Button.Definition := defEmpty;
      Button.Caption := Strings[17];
      Button.Tag := -1;
    end;
  end;
  btnDeletePlayer.Enabled := FFiles.Count > 0;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00485000
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
function TfrmPlayer.GetHeader(Index: Integer): TSaveGameHeader;
begin
  Result := TSaveGameHeader(FFiles.Objects[Index]);
end;

// FUNCTION: MENU 0x00485028
// KEEP: TfrmPlayer.Create(nil).FormShow(nil);
function TfrmPlayer.GetDefinition(Character: TCharacterIndex): TDaviGraphicDef;
begin
  Result := TDaviGraphicDef(FindComponent('def' + IntToStr(Character)));
end;

// FUNCTION: MENU 0x004850ac
procedure TfrmPlayer.btn1Click(Sender: TObject);
var
  Index: Integer;
begin
  Index := TDaviGraphicButton(Sender).Tag;
  if Index = -1 then
    AddNewPlayer
  else
  begin
    Data.Player.Free;
    Data.Player := TSaveGame.Create;
    Data.LoadPlayer(GetHeader(Index).FileNr);
  end;
  BuildFileList;
  UpdateScreen;
end;

// FUNCTION: MENU 0x0048512c
function TfrmPlayer.def0GetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin


































































  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 85, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x004851f0
procedure TfrmPlayer.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(19);
end;

// FUNCTION: MENU 0x0048521c
procedure TfrmPlayer.def0ButtonStateChange(aSender: TObject; aButton: TButtonControl;
  aOldState, aNewState: TDaviGraphicState);
begin
  if aNewState = gsDown then
    if Data.Player <> nil then
      PlayWave(Data.wavBtnDown, False, False, Data.Player.Settings.EffectsVolume)
    else
      PlayWave(Data.wavBtnDown, False, False, 60);
end;

end.

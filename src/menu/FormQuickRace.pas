// The screen for a quick race: the player chooses a track and a character. The names of the unit, the class,
// its published members and SetCurrentTrackIndex are in Menu.exe; the others are ours.
unit FormQuickRace;

interface

uses
  Classes, StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton;

type
  TfrmQuickRace = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    btnMain: TDaviGraphicButton;
    btnPrevChar: TDaviGraphicButton;
    btnNextChar: TDaviGraphicButton;
    btnPrevTrack: TDaviGraphicButton;
    btnNextTrack: TDaviGraphicButton;
    imgTrack: TImage;
    imgChar: TImage;
    lblTrackName: TLabel;
    lblType: TLabel;
    lblTime: TLabel;
    lblRecName: TLabel;
    lblLength: TLabel;
    imgBars: TImage;
    lblLocked: TLabel;
    procedure btnMainClick(Sender: TObject);
    procedure btnCancelClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnNextTrackClick(Sender: TObject);
    procedure btnPrevTrackClick(Sender: TObject);
    procedure btnNextCharClick(Sender: TObject);
    procedure btnPrevCharClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FLastCharacter: Integer;
    // 0 to 4, or 5 for the extra car
    FCharacter: Integer;
    procedure SetCurrentTrackIndex(Value: Integer);
    function GetCurrentTrackIndex: Integer;
    procedure TrackChanged;
    function CharacterBitmap: string;
    procedure ShowFerrari;
    procedure EnterScreen(Sender: TObject);
    procedure ClearBars;
    procedure DrawBars;
    procedure SetCharacter(Value: Integer);
    function IsExtraCar: Boolean;
  end;

implementation

uses
  SysUtils, Controls, Forms, CoolBug, MenuData, MenuStrings, MenuUtils, DataGameCharacter, FormFerrari2,
  FormStartInfo, FormDifficulty, FormMainScreen;

// FUNCTION: MENU 0x0047fa14
procedure TfrmQuickRace.btnMainClick(Sender: TObject);
begin
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x0047fa38
procedure TfrmQuickRace.btnCancelClick(Sender: TObject);
begin
  ShowScreen(TfrmDifficulty);
end;

// FUNCTION: MENU 0x0047fa5c
procedure TfrmQuickRace.btnOkClick(Sender: TObject);
var
  Form: TfrmStartInfo;
begin
  Data.Player.QRState.Character := TCharacterIndex(FCharacter);
  Data.Player.QRState.ExtraCar := IsExtraCar;
  if Data.Player.Settings.ShowStartInfo and (Data.Player.Settings.Controls.ControlType = 1) then
  begin
    Form := TfrmStartInfo.Create(nil);
    Form.ShowModal;
    if Form.ModalResult <> mrCancel then
      Data.Exit;
    Form.Free;
  end
  else
    Data.Exit;
end;

// FUNCTION: MENU 0x0047fb20
procedure TfrmQuickRace.FormShow(Sender: TObject);
begin
  inherited;
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent]);
  SetCurrentTrackIndex(Data.Player.TrackToDrive);
  FLastCharacter := 5;
  if Data.Player.HasWonAll then
    SetCharacter(FLastCharacter)
  else
    SetCharacter(Data.Player.QRState.Character);
  TrackChanged;
  btnOk.SetFocus;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x0047fc78
procedure TfrmQuickRace.btnPrevTrackClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnPrevTrackClick', [dfResetIndent, dfNoIndent]);
  if GetCurrentTrackIndex = 0 then
    SetCurrentTrackIndex(Data.Static.TrackCount - 1)
  else
    SetCurrentTrackIndex(GetCurrentTrackIndex - 1);
  TrackChanged;
end;

// FUNCTION: MENU 0x0047fd94
procedure TfrmQuickRace.btnNextTrackClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnNextTrackClick', [dfResetIndent, dfNoIndent]);
  if GetCurrentTrackIndex = Data.Static.TrackCount - 1 then
    SetCurrentTrackIndex(0)
  else
    SetCurrentTrackIndex(GetCurrentTrackIndex + 1);
  TrackChanged;
end;

// FUNCTION: MENU 0x0047feb4
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
procedure TfrmQuickRace.SetCurrentTrackIndex(Value: Integer);
var
  Picture, Place: string;
begin
  Debug.InProc(ClassName + '.' + 'SetCurrentTrackIndex', [dfResetIndent, dfNoIndent], [Value]);
  Data.Player.TrackToDrive := Value;
  lblTrackName.Caption := Data.Static.Tracks[Value].Name;
  Picture := 'qr_trc' + IntToStr(Value);
  Data.LoadPicture(imgTrack, Picture);
  Place := OrdinalNumbers[Data.Static.Tracks[GetCurrentTrackIndex].QualifyPositions[
    Data.Player.Settings.Difficulty] + 1];
  lblTrackName.Caption := Data.Static.Tracks[GetCurrentTrackIndex].Name;
  lblTime.Caption := FormatRaceTime(Data.MenuIni.HighScores[GetCurrentTrackIndex].Score);
  lblRecName.Caption := Data.MenuIni.HighScores[GetCurrentTrackIndex].Name;
  lblLength.Caption := Format(Strings[14], [Place]);
  lblType.Caption := Data.Static.Tracks[GetCurrentTrackIndex].TrackType;
end;

// FUNCTION: MENU 0x004801cc
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
function TfrmQuickRace.GetCurrentTrackIndex: Integer;
begin
  Result := Data.Player.TrackToDrive;
end;

// Empty in the original too
// FUNCTION: MENU 0x004801f0
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
procedure TfrmQuickRace.TrackChanged;
begin
end;

// FUNCTION: MENU 0x004801fc
procedure TfrmQuickRace.btnNextCharClick(Sender: TObject);
begin
  if FCharacter = FLastCharacter then
    SetCharacter(0)
  else
    SetCharacter(FCharacter + 1);
end;

// FUNCTION: MENU 0x00480248
procedure TfrmQuickRace.btnPrevCharClick(Sender: TObject);
begin
  if FCharacter = 0 then
    SetCharacter(FLastCharacter)
  else
    SetCharacter(FCharacter - 1);
end;

// FUNCTION: MENU 0x00480294
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
function TfrmQuickRace.CharacterBitmap: string;
begin
  if FCharacter > 4 then
    Result := 'qr_pre'
  else
    Result := Data.Static.Characters[TCharacterIndex(FCharacter)].QRBmp;
end;

// FUNCTION: MENU 0x004802f8
// KEEP: TfrmQuickRace.Create(nil).FormCreate(nil);
procedure TfrmQuickRace.ShowFerrari;
var
  Form: TfrmFerrari2;
begin
  Form := TfrmFerrari2.Create(nil);
  Form.ShowModal;
  Form.Free;
end;

// FUNCTION: MENU 0x0048032c
procedure TfrmQuickRace.FormCreate(Sender: TObject);
begin
  inherited;
  OnEnterScreen := EnterScreen;
end;

// FUNCTION: MENU 0x00480360
// KEEP: TfrmQuickRace.Create(nil).FormCreate(nil);
procedure TfrmQuickRace.EnterScreen(Sender: TObject);
begin
  if RR_WINALL in Data.RaceResults then
    ShowFerrari;
end;

// Puts back the background behind the bars
// FUNCTION: MENU 0x00480388
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
procedure TfrmQuickRace.ClearBars;
begin
  imgBars.Canvas.CopyRect(Rect(0, 0, imgBars.Width, imgBars.Height), imgBackGround.Canvas,
    Rect(imgBars.Left, imgBars.Top, imgBars.Left + imgBars.Width, imgBars.Top + imgBars.Height));
end;

// FUNCTION: MENU 0x00480448
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
procedure TfrmQuickRace.DrawBars;
begin
  ClearBars;
  if IsExtraCar then
  begin
    DrawPoints(imgBars.Canvas, 5, 33, 5, 0);
    DrawPoints(imgBars.Canvas, 5, 5, 5, 0);
    DrawPoints(imgBars.Canvas, 5, 61, 5, 0);
    DrawPoints(imgBars.Canvas, 5, 89, 5, 0);
  end
  else
  begin
    DrawPoints(imgBars.Canvas, 5, 5, Data.Static.Characters[TCharacterIndex(FCharacter)].Speed, 0);
    DrawPoints(imgBars.Canvas, 5, 33, Data.Static.Characters[TCharacterIndex(FCharacter)].Accell, 0);
    DrawPoints(imgBars.Canvas, 5, 61, Data.Static.Characters[TCharacterIndex(FCharacter)].Handling, 0);
    DrawPoints(imgBars.Canvas, 5, 89, Data.Static.Characters[TCharacterIndex(FCharacter)].Brakes, 0);
  end;
end;

// FUNCTION: MENU 0x004805ec
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
procedure TfrmQuickRace.SetCharacter(Value: Integer);
begin
  FCharacter := Value;
  if IsExtraCar and not Data.Player.HasWonAll then
  begin
    lblLocked.Show;
    btnOk.Enabled := False;
  end
  else
  begin
    lblLocked.Hide;
    btnOk.Enabled := True;
  end;
  Data.LoadPicture(imgChar, CharacterBitmap);
  DrawBars;
end;

// FUNCTION: MENU 0x004806c4
// KEEP: TfrmQuickRace.Create(nil).FormShow(nil);
function TfrmQuickRace.IsExtraCar: Boolean;
begin
  Result := FCharacter = 5;
end;

// FUNCTION: MENU 0x004806e4
procedure TfrmQuickRace.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(6);
end;

end.

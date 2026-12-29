// The screen where the player chooses a character. The names of the unit, the class and its published
// members are in Menu.exe; the others are ours.
unit FormCharacter;

interface

uses
  Classes, StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton, DaviImage, DataGameCharacter;

type
  TfrmCharacter = class(TGameMenuScreen)
    btnMain: TDaviGraphicButton;
    btnOk: TDaviGraphicButton;
    btnBack: TDaviGraphicButton;
    btnNextChar: TDaviGraphicButton;
    btnPrevChar: TDaviGraphicButton;
    imgBars: TImage;
    imgCar: TDaviImage;
    imgCharacter: TImage;
    lblTextBlock: TLabel;
    tmrSound: TTimer;
    imgSun4: TImage;
    imgSun5: TImage;
    imgSun3: TImage;
    imgSun2: TImage;
    imgSun1: TImage;
    imgSun0: TImage;
    lblTitle: TLabel;
    procedure btnMainClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure btnPrevCharClick(Sender: TObject);
    procedure btnNextCharClick(Sender: TObject);
    procedure btnBackClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure tmrSoundTimer(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    function GetCharacter: TCharacterIndex;
    procedure SetCharacter(Value: TCharacterIndex);
    procedure ShowTexts;
    procedure ClearBars;
    procedure DrawBars;
    procedure ShowSuns;
  end;

implementation

uses
  SysUtils, Forms, CoolBug, MenuData, MenuUtils, MenuSoundUtils, FormTrack, FormMainScreen;

// FUNCTION: MENU 0x00482b74
procedure TfrmCharacter.btnMainClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnMainClick', [dfResetIndent, dfNoIndent]);
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x00482c48
procedure TfrmCharacter.btnOkClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnOkClick', [dfResetIndent, dfNoIndent]);
  PlayRandomWave(Data.Static.Characters[GetCharacter].ChosenWav, False, True, 3);
  ShowScreen(TfrmTrack);
end;

// FUNCTION: MENU 0x00482d40
procedure TfrmCharacter.btnPrevCharClick(Sender: TObject);
var
  Character: TCharacterIndex;
begin
  Character := GetCharacter;
  if Character = 0 then
    Character := 4
  else
    Dec(Character);
  SetCharacter(Character);
  ShowTexts;
end;

// FUNCTION: MENU 0x00482d98
procedure TfrmCharacter.btnNextCharClick(Sender: TObject);
var
  Character: TCharacterIndex;
begin
  Character := GetCharacter;
  if Character = 4 then
    Character := 0
  else
    Inc(Character);
  SetCharacter(Character);
  ShowTexts;
end;

// FUNCTION: MENU 0x00482df0
// KEEP: TfrmCharacter.Create(nil).btnOkClick(nil);
function TfrmCharacter.GetCharacter: TCharacterIndex;
begin
  Result := Data.Player.CurrentCharacter;
end;

// FUNCTION: MENU 0x00482e18
// KEEP: TfrmCharacter.Create(nil).FormShow(nil);
procedure TfrmCharacter.SetCharacter(Value: TCharacterIndex);
begin
  Data.Player.CurrentCharacter := Value;
  StopCurrentWave;
  tmrSound.Enabled := True;
  DrawBars;
  ShowSuns;
  Data.LoadPicture(imgCharacter, Data.Static.Characters[GetCharacter].Bitmap);
  Data.LoadDaviImage(imgCar, Data.Static.Characters[GetCharacter].CarBitmap);
  ShowTexts;
end;

// FUNCTION: MENU 0x00482f10
// KEEP: TfrmCharacter.Create(nil).FormShow(nil);
procedure TfrmCharacter.ShowTexts;
begin
  lblTitle.Caption := Data.Static.Characters[Data.Player.CurrentCharacter].Name;
  lblTextBlock.Caption := Data.Static.Characters[Data.Player.CurrentCharacter].Story;
end;

// FUNCTION: MENU 0x00482f88
procedure TfrmCharacter.btnBackClick(Sender: TObject);
begin
  GoBack;
end;

// FUNCTION: MENU 0x00482fa4
procedure TfrmCharacter.FormShow(Sender: TObject);
begin
  inherited;
  SetCharacter(Data.Player.CurrentCharacter);
  DrawBars;
  ShowTexts;
  btnOk.SetFocus;
end;

// Puts back the background behind the bars
// FUNCTION: MENU 0x00482ffc
// KEEP: TfrmCharacter.Create(nil).FormShow(nil);
procedure TfrmCharacter.ClearBars;
begin
  imgBars.Canvas.CopyRect(Rect(0, 0, imgBars.Width, imgBars.Height), imgBackGround.Canvas,
    Rect(imgBars.Left, imgBars.Top, imgBars.Left + imgBars.Width, imgBars.Top + imgBars.Height));
end;

// FUNCTION: MENU 0x004830bc
procedure TfrmCharacter.FormCreate(Sender: TObject);
begin
  inherited;
end;

// FUNCTION: MENU 0x004830d8
// KEEP: TfrmCharacter.Create(nil).FormShow(nil);
procedure TfrmCharacter.DrawBars;
begin
  ClearBars;
  DrawPoints(imgBars.Canvas, 10, 38, Data.Static.Characters[GetCharacter].Accell, 0);
  DrawPoints(imgBars.Canvas, 10, 10, Data.Static.Characters[GetCharacter].Speed, 0);
  DrawPoints(imgBars.Canvas, 10, 66, Data.Static.Characters[GetCharacter].Handling, 0);
  DrawPoints(imgBars.Canvas, 10, 94, Data.Static.Characters[GetCharacter].Brakes, 0);
end;

// FUNCTION: MENU 0x004831e8
procedure TfrmCharacter.tmrSoundTimer(Sender: TObject);
begin
  PlayWaveFromFile(Data.Static.Characters[GetCharacter].IntroWav, True, True, DefaultVolume);
  tmrSound.Enabled := False;
end;

// A sun for every track that the player has qualified on with this character
// FUNCTION: MENU 0x00483234
// KEEP: TfrmCharacter.Create(nil).FormShow(nil);
procedure TfrmCharacter.ShowSuns;
var
  I: Integer;
  Sun: TImage;
begin
  for I := 0 to Data.Static.TrackCount - 1 do
  begin
    Sun := TImage(FindComponent('imgSun' + IntToStr(I)));
    Sun.Visible := (Data.Player.CurrentResult.NextUndrivenTrack > I) or Data.Player.CurrentResult.HasWon;
  end;
end;

// FUNCTION: MENU 0x00483328
procedure TfrmCharacter.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(4);
end;

end.

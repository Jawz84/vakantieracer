// The wheel of fortune after a race: it gives the player points, a part for the car, a full turbo or nothing.
// The names of the unit, the class, its published fields and the event handlers are in Menu.exe; the
// others are ours. Blank lines stand for lines of the original that we do not know: assertions store
// their line numbers.
unit FormWheelOfFortune;

interface

uses
  Windows, StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton, DaviGraphicDefinition, DaviImage,
  DaviWavPlayer;

type
  TWheelState = (wsNone, wsWaiting, wsTurning, wsStopped);

  TfrmWheelOfFortune = class(TGameMenuScreen)
    defLight: TDaviGraphicDef;
    wavWheel: TDaviWavPlayer;
    wavWheelStarted: TDaviWavPlayer;
    lblTextBlock: TLabel;
    lblTrack: TLabel;
    lblPoints: TLabel;
    LightOn: TImage;
    LightOff: TImage;
    btnStartWheel: TDaviGraphicButton;
    btnStopWheel: TDaviGraphicButton;
    btnOk: TDaviGraphicButton;
    imgPrize: TDaviImage;
    imgCharacter: TImage;
    lblTitle: TLabel;
    procedure FormShow(Sender: TObject);
    procedure btnStartWheelClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure FormHide(Sender: TObject);
    procedure btnStopWheelClick(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FLight: Integer;
    FTimer: TTimer;
    FSlowDown: Double;
    FState: TWheelState;
    FLights: array of TImage;
    procedure WaitForStart;
    procedure StartWheel;
    procedure StopWheel;
    procedure SetLight(Index: Integer);
    procedure SetState(State: TWheelState);
    procedure TimerTimer(Sender: TObject);
    procedure GivePrize;
    procedure ShowTexts;
    function IsAtPrize: Boolean;
  end;

implementation

uses
  SysUtils, Forms, MenuData, MenuStrings, MenuSoundUtils, DataStatic, DataTuneUp, FormTrackIntro;

const
  LightCount = 20;

  LightPositions: array[0..LightCount - 1] of TPoint = (
    (X: 333; Y: 147), (X: 365; Y: 164), (X: 389; Y: 189), (X: 404; Y: 220), (X: 409; Y: 255),
    (X: 404; Y: 289), (X: 389; Y: 318), (X: 364; Y: 343), (X: 334; Y: 359), (X: 299; Y: 365),
    (X: 265; Y: 359), (X: 233; Y: 343), (X: 209; Y: 321), (X: 193; Y: 288), (X: 187; Y: 255),
    (X: 192; Y: 220), (X: 208; Y: 188), (X: 231; Y: 164), (X: 262; Y: 148), (X: 298; Y: 142));


























































// FUNCTION: MENU 0x0048be18
procedure TfrmWheelOfFortune.FormShow(Sender: TObject);
var
  WaveName: string;

  // FUNCTION: MENU 0x0048bcc0
  // KEEP: TfrmWheelOfFortune.Create(nil).Free;
  procedure CreateLights;
  var
    I: Integer;
    Light: TImage;
  begin
    SetLength(FLights, LightCount);
    for I := 0 to LightCount - 1 do
    begin
      Light := TImage.Create(Self);
      Light.Parent := Self;
      Light.Name := 'Light' + IntToStr(I);
      Light.Transparent := True;
      Light.Left := LightPositions[I].X;
      Light.Top := LightPositions[I].Y;
      Light.Picture.Assign(LightOff.Picture);
      Light.Visible := True;
      FLights[I] := Light;
    end;
  end;

begin
  inherited;
  Randomize;
  CreateLights;
  Data.LoadPicture(imgCharacter, Data.Static.Characters[Data.Player.CurrentCharacter].WOFBmp);
  ShowTexts;
  WaveName := 'prf1tr' + IntToStr(Data.Player.TrackToDrive);
  PlayWaveFromFile(WaveName, True, True, DefaultVolume);
  FLight := 0;
  FTimer := TTimer.Create(Self);
  FTimer.OnTimer := TimerTimer;
  WaitForStart;
  btnStartWheel.SetFocus;
end;

// FUNCTION: MENU 0x0048bf58
procedure TfrmWheelOfFortune.FormHide(Sender: TObject);
begin
  StopWheel;
  FLights := nil;
end;

// FUNCTION: MENU 0x0048bf84
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.WaitForStart;
begin
  SetState(wsWaiting);
  FTimer.Interval := 250;
  FSlowDown := 1;
  FTimer.Enabled := True;
end;

// FUNCTION: MENU 0x0048bfd0
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.StartWheel;
begin
  SetState(wsTurning);
  SetLight(Random(LightCount));
  FTimer.Interval := 50;
  FSlowDown := 1.15;
  FTimer.Enabled := True;
end;

// FUNCTION: MENU 0x0048c034
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.StopWheel;
begin
  if FState <> wsStopped then
  begin
    SetState(wsStopped);
    FTimer.Enabled := False;
    GivePrize;
  end;
end;

// FUNCTION: MENU 0x0048c06c
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.SetLight(Index: Integer);
begin
  Assert(Index in [0..LightCount]);
  if Index <> FLight then
  begin
    FLights[FLight].Picture.Assign(LightOff.Picture);
    FLight := Index;
    if FLight >= LightCount then
      FLight := 0;
    FLights[FLight].Picture.Assign(LightOn.Picture);
    if FState = wsTurning then
      wavWheel.Play;
  end;
end;














// FUNCTION: MENU 0x0048c1a8
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.SetState(State: TWheelState);
begin
  if State <> FState then
  begin
    FState := State;
    btnOk.Enabled := FState = wsStopped;
    btnStartWheel.Enabled := FState = wsWaiting;
    btnStopWheel.Enabled := FState = wsTurning;
  end;
end;

// FUNCTION: MENU 0x0048c224
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.TimerTimer(Sender: TObject);
begin
  if (FState = wsTurning) and (FTimer.Interval > 1000) and IsAtPrize then
    StopWheel
  else
  begin
    if IsAtPrize then
      FTimer.Interval := Round(FTimer.Interval * FSlowDown);
    case FState of
      wsTurning:
        SetLight(FLight + 1);
      wsWaiting:
        SetLight(Random(LightCount));
    else
      Assert(False, 'Unhandled case');
    end;
  end;
end;

// FUNCTION: MENU 0x0048c358
procedure TfrmWheelOfFortune.btnStartWheelClick(Sender: TObject);
begin
  btnStartWheel.Enabled := False;
  PlayWaveFromFile('startrad', False, False, DefaultVolume);
  wavWheelStarted.Play;
  StartWheel;
end;

// FUNCTION: MENU 0x0048c3b4
procedure TfrmWheelOfFortune.btnOkClick(Sender: TObject);
begin
  ShowScreen(TfrmTrackIntro);
end;

// FUNCTION: MENU 0x0048c3d8
procedure TfrmWheelOfFortune.btnStopWheelClick(Sender: TObject);
begin
  btnStopWheel.Enabled := False;
  PlayWaveFromFile('stoprad', False, False, DefaultVolume);
  if FState = wsTurning then
    FSlowDown := 1.5;
end;

// FUNCTION: MENU 0x0048c43c
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.GivePrize;
var
  Value: Integer;
  Prize: TWheelPrize;
begin
  Prize := Data.Static.WheelPrizes[FLight div 2];
  Value := Prize.Value;
  if FileExists(Prize.ImageFile) then
    imgPrize.LinkedDIB.DIB.LoadFromFile(Prize.ImageFile);
  if Prize.IsTuneUp then
  begin
    Data.Player.CurrentResult.AddTuneUp(TTuneUpIndex(Value));
    PlayRandomWave(Data.Static.Characters[Data.Player.CurrentCharacter].RndWinPrizeWav, True, True, 3);
  end
  else
  begin
    if Value = 0 then
      PlayRandomWave(Data.Static.Characters[Data.Player.CurrentCharacter].RndWinNothingWav, True, True, 4)
    else if Value = -1 then
    begin
      PlayRandomWave(Data.Static.Characters[Data.Player.CurrentCharacter].RndWinPrizeWav, True, True, 4);
      Data.Player.CurrentResult.Turbo := 100;
      Value := 0;
    end
    else
      PlayRandomWave(Data.Static.Characters[Data.Player.CurrentCharacter].RndWinPrizeWav, True, True, 3);
    Inc(Data.Player.CurrentResult.Points, Value);
  end;
  ShowTexts;
end;

// FUNCTION: MENU 0x0048c5f8
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
procedure TfrmWheelOfFortune.ShowTexts;
var
  S: string;
begin
  S := Format(Strings[26], [Data.Static.Characters[Data.Player.CurrentCharacter].Name]);
  lblTitle.Caption := S;
  lblTextBlock.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].WinText;
  lblTrack.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].Name;
  lblPoints.Caption := IntToStr(Data.Player.CurrentResult.Points);
end;

// FUNCTION: MENU 0x0048c740
// KEEP: TfrmWheelOfFortune.Create(nil).Free;
function TfrmWheelOfFortune.IsAtPrize: Boolean;
begin
  Result := FLight mod 2 = 0;
end;

// FUNCTION: MENU 0x0048c76c
procedure TfrmWheelOfFortune.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(10);
end;

end.

// The screen where the player chooses the next track. The names of the unit, the class, the published
// members and the methods with a debug text are in Menu.exe; the others are ours.
unit FormTrack;

interface

uses
  StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton;

type
  TfrmTrack = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    btnMain: TDaviGraphicButton;
    btnPrevTrack: TDaviGraphicButton;
    btnNextTrack: TDaviGraphicButton;
    imgTrack2: TImage;
    lblStaticTime: TLabel;
    lblTime: TLabel;
    lblType: TLabel;
    lblName: TLabel;
    lblStaticName: TLabel;
    lblStaticRecord: TLabel;
    lblStaticType: TLabel;
    lblRecName: TLabel;
    imgTrack1: TImage;
    timCycler: TTimer;
    lblStaticLength: TLabel;
    lblLength: TLabel;
    lblTextBlock: TLabel;
    tmrSound: TTimer;
    lblTitle: TLabel;
    procedure btnOkClick(Sender: TObject);
    procedure btnMainClick(Sender: TObject);
    procedure btnPrevTrackClick(Sender: TObject);
    procedure btnNextTrackClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure timCyclerTimer(Sender: TObject);
    procedure tmrSoundTimer(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    procedure SetTrack(Value: Integer);
    function GetTrack: Integer;
    procedure UpdateScreen;
    procedure ShowFirstPicture;
    procedure ShowNextPicture;
    function LastTrack: Integer;
    property Track: Integer read GetTrack write SetTrack;
  end;

implementation

uses
  SysUtils, Forms, CoolBug, MenuSoundUtils, MenuUtils, MenuData, MenuStrings, FormGarage, FormMainScreen;

var
  Picture: Integer;
  LoadInImage2: Boolean;

// FUNCTION: MENU 0x00481f70
procedure TfrmTrack.btnOkClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnOkClick', [dfResetIndent]);
  Data.Player.TrackToDrive := Track;
  Debug.WriteString('setting tr to drive to ' + IntToStr(Data.Player.TrackToDrive));
  ShowScreen(TfrmGarage);
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004820e0
procedure TfrmTrack.btnMainClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnMainClick', [dfResetIndent, dfNoIndent]);
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x004821b4
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
procedure TfrmTrack.SetTrack(Value: Integer);
begin
  Data.Player.TrackToDrive := Value;
  tmrSound.Enabled := True;
  ShowFirstPicture;
end;

// FUNCTION: MENU 0x004821f0
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
function TfrmTrack.GetTrack: Integer;
begin
  Result := Data.Player.TrackToDrive;
end;

// FUNCTION: MENU 0x00482214
procedure TfrmTrack.btnPrevTrackClick(Sender: TObject);
begin
  Track := Track - 1;
  UpdateScreen;
end;

// FUNCTION: MENU 0x00482248
procedure TfrmTrack.btnNextTrackClick(Sender: TObject);
begin
  Track := Track + 1;
  UpdateScreen;
end;

// lblLength does not show a length, but the place that is needed to qualify.
// FUNCTION: MENU 0x0048227c
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
procedure TfrmTrack.UpdateScreen;
var
  Position: string;
begin
  Position := OrdinalNumbers[Data.Static.Tracks[Track].QualifyPositions[Data.Player.Settings.Difficulty] + 1];
  lblName.Caption := Data.Static.Tracks[Track].Name;
  lblTime.Caption := FormatRaceTime(Data.MenuIni.HighScores[Track].Score);
  lblRecName.Caption := Data.MenuIni.HighScores[Track].Name;
  lblLength.Caption := Format(Strings[14], [Position]);
  lblType.Caption := Data.Static.Tracks[Track].TrackType;
  lblTitle.Caption := Data.Static.Tracks[Track].Name;
  lblTextBlock.Caption := Format(Data.Static.Tracks[Track].Story, [Position]);
  btnNextTrack.Enabled := Track < LastTrack;
  btnPrevTrack.Enabled := Track > 0;
end;

// FUNCTION: MENU 0x004824ec
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
procedure TfrmTrack.ShowFirstPicture;
begin
  Picture := 3;
  LoadInImage2 := False;
  imgTrack1.Visible := False;
  imgTrack2.Visible := True;
  ShowNextPicture;
end;

// FUNCTION: MENU 0x00482530
procedure TfrmTrack.FormShow(Sender: TObject);
begin
  inherited;
  Track := Data.Player.CurrentResult.NextUndrivenTrack;
  ShowFirstPicture;
  UpdateScreen;
  btnOk.SetFocus;
end;

// Shows the next of the four pictures of the track. The two images take turns.
// FUNCTION: MENU 0x0048258c
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
procedure TfrmTrack.ShowNextPicture;
var
  Name: string;
begin
  if Picture = 3 then
    Picture := 0
  else
    Inc(Picture);
  Name := 'track' + IntToStr(Track) + '_' + IntToStr(Picture);
  if LoadInImage2 then
    Data.LoadPicture(imgTrack2, Name)
  else
    Data.LoadPicture(imgTrack1, Name);
  LoadInImage2 := not LoadInImage2;
  imgTrack1.Visible := not imgTrack1.Visible;
  imgTrack2.Visible := not imgTrack2.Visible;
end;

// FUNCTION: MENU 0x004826c4
procedure TfrmTrack.FormCreate(Sender: TObject);
begin
  inherited;
end;

// FUNCTION: MENU 0x004826e0
procedure TfrmTrack.FormDestroy(Sender: TObject);
begin
  inherited;
end;

// FUNCTION: MENU 0x004826fc
procedure TfrmTrack.timCyclerTimer(Sender: TObject);
begin
  ShowNextPicture;
end;

// FUNCTION: MENU 0x00482714
// KEEP: TfrmTrack.Create(nil).FormShow(nil);
function TfrmTrack.LastTrack: Integer;
begin
  if Data.Player.CurrentResult.HasWon then
    Result := Data.Static.TrackCount - 1
  else
    Result := Data.Player.CurrentResult.NextUndrivenTrack;
end;

// FUNCTION: MENU 0x00482778
procedure TfrmTrack.tmrSoundTimer(Sender: TObject);
begin
  PlayWaveFromFile(Data.Static.Tracks[Track].IntroWav, True, True, DefaultVolume);
  tmrSound.Enabled := False;
end;

// FUNCTION: MENU 0x004827c4
procedure TfrmTrack.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(5);
end;

end.

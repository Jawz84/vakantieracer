// The screen for who won the track.
// The names of the unit, the class, its components and the event handlers are in Menu.exe.
unit FormTrackWinner;

interface

uses
  StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton;

type
  TfrmTrackWinner = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    lblTextBlock: TLabel;
    imgCharacter: TImage;
    lblTrackName: TLabel;
    lblTitle: TLabel;
    procedure btnOkClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  end;

implementation

uses
  SysUtils, Forms, MenuData, MenuStrings, MenuSoundUtils, FormTrackIntro, FormTrack;

// FUNCTION: MENU 0x0048a2e8
procedure TfrmTrackWinner.btnOkClick(Sender: TObject);
begin
  if RR_QUALIFY in Data.RaceResults then
    ShowScreen(TfrmTrackIntro)
  else
    ShowScreen(TfrmTrack);
end;

// FUNCTION: MENU 0x0048a32c
procedure TfrmTrackWinner.FormShow(Sender: TObject);
var
  WaveName: string;
begin
  inherited;
  lblTitle.Caption := Format(Strings[27], [Data.Static.Characters[Data.RankResults[0].Character].Name]);
  lblTrackName.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].Name;
  lblTextBlock.Caption := Data.Static.Characters[Data.RankResults[0].Character].WinText;
  Data.LoadPicture(imgCharacter, Data.Static.Characters[Data.RankResults[0].Character].HostWinBmp);
  WaveName := 'rac' + IntToStr(Data.RankResults[0].Character) + 'f';
  PlayRandomWave(WaveName, True, True, 5);
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x0048a500
procedure TfrmTrackWinner.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(26);
end;

end.

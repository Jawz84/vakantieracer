// The player won the last track: this shows the character's text and film.
// The names of the unit, the class, its components and the event handlers are in Menu.exe.
unit FormWinRace;

interface

uses
  StdCtrls, ExtCtrls, MPlayer, BaseForm, DaviGraphicButton;

type
  TfrmWinRace = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    medWinner: TMediaPlayer;
    lblTextBlock: TLabel;
    pnlMovie: TPanel;
    lblTitle: TLabel;
    procedure btnOkClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure medWinnerNotify(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  end;

implementation

uses
  Windows, Messages, SysUtils, Forms, CoolBug, MenuData, MenuStrings, MenuSoundUtils, FormQuickRace, FormCharacter;

// Bug of the original: nothing handles the message that is posted when the film does not play. In FormIntro
// the same message closes the screen.
// FUNCTION: MENU 0x00489b6c
procedure TfrmWinRace.FormShow(Sender: TObject);
var
  FileName: string;
begin
  Debug.InProc(ClassName + '.' + 'FormShow', [dfNoIndent]);
  inherited;
  lblTitle.Caption := Format(Strings[28], [Data.Static.Characters[Data.RankResults[0].Character].Name]);
  lblTextBlock.Caption := Data.Static.Characters[Data.RankResults[0].Character].WinRaceText;
  PlayWaveFromFile(Data.Static.Characters[Data.RankResults[0].Character].OutroWav, True, True, DefaultVolume);
  FileName := Data.Path + Data.Static.Characters[Data.RankResults[0].Character].Video;
  try
    Debug.WriteString('trying to play : ' + FileName);
    medWinner.FileName := FileName;
    medWinner.Open;
    medWinner.Notify := True;
    medWinner.Play;
  except
    PostMessage(Handle, WM_USER, 0, 0);
  end;
  SetFocus;
end;

// FUNCTION: MENU 0x00489e28
procedure TfrmWinRace.medWinnerNotify(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'medWinnerNotify', [dfNoIndent]);
  if medWinner.Mode = mpStopped then
  begin
    medWinner.Rewind;
    medWinner.Play;
  end;
end;

// The original writes CloseIntro to the log file here, not the name of this method.
// FUNCTION: MENU 0x00489f18
procedure TfrmWinRace.btnOkClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'CloseIntro', [dfNoIndent]);
  if medWinner.Mode = mpPlaying then
    medWinner.Stop
  else if (medWinner.Mode = mpOpen) or (medWinner.Mode = mpStopped) then
    medWinner.Close;
  if RR_WINALL in Data.RaceResults then
    ShowScreen(TfrmQuickRace)
  else
    ShowScreen(TfrmCharacter);
end;

// FUNCTION: MENU 0x0048a05c
procedure TfrmWinRace.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(15);
end;

end.

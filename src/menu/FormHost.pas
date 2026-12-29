// The host tells the player how the race went: the place, the points and whether it was enough.
// The names of the unit, the class, its components and the event handlers are in Menu.exe.
unit FormHost;

interface

uses
  StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton;

type
  TfrmHost = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    lblTextBlock: TLabel;
    lblTrack: TLabel;
    lblPoints: TLabel;
    imgChar: TImage;
    imgPosition: TImage;
    lblTitle: TLabel;
    procedure btnOkClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  end;

implementation

uses
  SysUtils, Forms, CoolBug, MenuData, MenuSoundUtils, FormTrackWinner;

// FUNCTION: MENU 0x0048a79c
procedure TfrmHost.btnOkClick(Sender: TObject);
begin
  ShowScreen(TfrmTrackWinner);
end;

// FormShow replaces the picture in imgPosition.
// FUNCTION: MENU 0x0048a7c0
procedure TfrmHost.FormCreate(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormCreate', [dfResetIndent, dfNoIndent]);
  inherited;
  Data.LoadPicture(imgPosition, '' + IntToStr(Data.PlayerPos));
  if RR_QUALIFY in Data.RaceResults then
    Data.LoadPicture(imgChar, Data.Static.Characters[Data.Player.CurrentCharacter].HostQualBmp)
  else
    Data.LoadPicture(imgChar, Data.Static.Characters[Data.Player.CurrentCharacter].HostLoseBmp);
end;

// FUNCTION: MENU 0x0048a978
procedure TfrmHost.FormShow(Sender: TObject);
var
  Name: string;
begin
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent, dfNoIndent]);
  inherited;
  lblTrack.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].Name;
  lblPoints.Caption := IntToStr(Data.Player.CurrentResult.Points);
  Name := 'res_pos' + IntToStr(Data.PlayerPos + 1);
  Data.LoadPicture(imgPosition, Name);
  if RR_QUALIFY in Data.RaceResults then
  begin
    lblTextBlock.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].QualifyText;
    Name := 'prf2tr' + IntToStr(Data.Player.TrackToDrive);
    PlayWaveFromFile(Name, True, True, DefaultVolume);
  end
  else
  begin
    lblTextBlock.Caption := Data.Static.Tracks[Data.Player.TrackToDrive].LoseText;
    Name := 'prf3tr' + IntToStr(Data.Player.TrackToDrive);
    PlayWaveFromFile(Name, True, True, DefaultVolume);
  end;
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x0048ac68
procedure TfrmHost.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(9);
end;

end.

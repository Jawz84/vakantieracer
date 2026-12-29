// The results of the race: who came in when. A new lap record asks for the player's name first.
// The names of the unit, the class, its components and the event handlers are in Menu.exe;
// AskRecordName is ours.
unit FormResults;

interface

uses
  Windows, Graphics, ExtCtrls, BaseForm, DaviGraphicButton, DaviGraphicGrid;

type
  TfrmResults = class(TGameMenuScreen)
    grdResults: TDaviGraphicGrid;
    btnOk: TDaviGraphicButton;
    imgFocus: TImage;
    img0: TImage;
    img1: TImage;
    img4: TImage;
    img3: TImage;
    img2: TImage;
    procedure btnOkClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure grdResultsDrawCell(aCanvas: TCanvas; aRect: TRect; aSelected: Boolean; aCol, aRow: Integer);
    procedure btnHelpClick(Sender: TObject);
  private
    procedure AskRecordName(Sender: TObject);
  end;

implementation

uses
  SysUtils, Forms, CoolBug, MenuData, MenuUtils, MenuSoundUtils, FormQuickRace, FormWinRace, FormWheelOfFortune,
  FormHost, FormPlayerName;

// The original writes the name of this method to the log file twice.
// FUNCTION: MENU 0x0048ca24
procedure TfrmResults.btnOkClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnOkClickbtnOkClick', [dfResetIndent, dfNoIndent]);
  if Data.MenuIni.PrevState = 1 then
    ShowScreen(TfrmQuickRace)
  else if RR_WINRACE in Data.RaceResults then
    ShowScreen(TfrmWinRace)
  else if RR_FORTUNE in Data.RaceResults then
    ShowScreen(TfrmWheelOfFortune)
  else
    ShowScreen(TfrmHost);
end;

// FUNCTION: MENU 0x0048cb6c
procedure TfrmResults.FormCreate(Sender: TObject);
var
  I: Integer;
  Image: TImage;
begin
  inherited;
  Debug.InProc(ClassName + '.' + 'FormCreate', [dfResetIndent, dfNoIndent]);
  imgFocus.Top := Data.PlayerPos * 60 + 214;
  imgFocus.Transparent := True;
  imgFocus.Picture.Bitmap.TransparentColor := RGB(255, 0, 127);
  for I := 0 to 4 do
  begin
    Image := TImage(FindComponent('img' + IntToStr(I)));
    Image.Picture.Bitmap.TransparentColor := RGB(255, 0, 123);
    if Data.Player.QRState.ExtraCar and (Data.PlayerPos = I) then
      Data.LoadPicture(Image, 'res_pre')
    else
      Data.LoadPicture(Image, Data.Static.Characters[Data.RankResults[I].Character].ResultsBmp);
  end;
  OnEnterScreen := AskRecordName;
end;

// FUNCTION: MENU 0x0048cdd4
procedure TfrmResults.FormShow(Sender: TObject);
begin
  inherited;
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent, dfNoIndent]);
  PlayWaveFromFile('applaus', True, True, DefaultVolume);
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x0048cecc
procedure TfrmResults.grdResultsDrawCell(aCanvas: TCanvas; aRect: TRect; aSelected: Boolean; aCol, aRow: Integer);
var
  Text: string;
  HorzAlign: TDaviHorzAlign;
begin
  case aCol of
    0:
      begin
        if aRow = 0 then
          Text := FormatRaceTime(Data.RankResults[0].Time)
        else
          Text := ' + ' + FormatRaceTime(Data.RankResults[aRow].Time - Data.RankResults[0].Time);
        HorzAlign := haLeft;
        grdResults.DrawCellText(Text, aRect, HorzAlign, vaCenter);
      end;
  end;
  if Data.PlayerPos <> aRow then
    aCanvas.Font := grdResults.Font;
end;

// FUNCTION: MENU 0x0048cff0
// KEEP: TfrmResults(nil).FormCreate(nil);
procedure TfrmResults.AskRecordName(Sender: TObject);
begin
  if RR_BESTLAP in Data.RaceResults then
  begin
    frmPlayerName.btnCancel.Visible := False;
    frmPlayerName.btnOk.Left := (frmPlayerName.Width - frmPlayerName.btnOk.Width) div 2;
    frmPlayerName.txtPlayerName.Text := Data.Player.Name;
    frmPlayerName.txtPlayerName.SelectAll;
    Data.LoadPicture(frmPlayerName.imgBackGround, 'pop_rond');
    repeat
      frmPlayerName.ShowModal;
    until frmPlayerName.txtPlayerName.Text <> '';
    Data.MenuIni.HighScores[Data.Player.TrackToDrive].Name := frmPlayerName.txtPlayerName.Text;
  end;
  grdResults.Invalidate;
end;

// FUNCTION: MENU 0x0048d19c
procedure TfrmResults.btnHelpClick(Sender: TObject);
begin
  inherited;
  if Data.MenuIni.PrevState = 1 then
    Application.HelpContext(7)
  else
    Application.HelpContext(13);
end;

end.

// The garage, where the player spends points on parts, repairs and oil for the car. The names of the unit, the
// class, the published members and the methods with a debug text are in Menu.exe; the others are ours.
// Assertions store their line numbers, so blank lines stand for lines of the original that we do not know.
unit FormGarage;

interface

uses
  Windows, Classes, Controls, StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton, DaviGraphicDefinition,
  DataTuneUp, DataCharResult;

type
  TGarageChoice = (gcNone, gcTuneUp, gcRepair, gcOil);

  TfrmGarage = class(TGameMenuScreen)
    btnMain: TDaviGraphicButton;
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    btnTUTires: TDaviGraphicButton;
    btnTUMotor: TDaviGraphicButton;
    btnTUABS: TDaviGraphicButton;
    btnTUGears: TDaviGraphicButton;
    btnOil: TDaviGraphicButton;
    btnRepair: TDaviGraphicButton;
    btnBuyTuneUp: TDaviGraphicButton;
    lblTextBlock: TLabel;
    lblPoints: TLabel;
    lblTitle: TLabel;
    imgDamageOil: TImage;
    defRepairBtn: TDaviGraphicDef;
    defTurboBtn: TDaviGraphicDef;
    defMotor1Btn: TDaviGraphicDef;
    defGears1Btn: TDaviGraphicDef;
    defABS1Btn: TDaviGraphicDef;
    defTires1Btn: TDaviGraphicDef;
    lblPrice: TLabel;
    procedure btnOkClick(Sender: TObject);
    procedure btnMainClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnBuyTuneUpClick(Sender: TObject);
    procedure btnTUTiresClick(Sender: TObject);
    procedure btnTUMotorClick(Sender: TObject);
    procedure btnTUABSClick(Sender: TObject);
    procedure btnTUGearsClick(Sender: TObject);
    procedure btnRepairClick(Sender: TObject);
    procedure btnOilClick(Sender: TObject);
    procedure btnCancelClick(Sender: TObject);
    function defRepairBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    function defTurboBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    procedure btnHelpClick(Sender: TObject);
    function defMotor1BtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
  private
    FTuneUp: TTuneUpIndex;
    FChoice: TGarageChoice;
    procedure EnableButtons;
    function CurrentResult: TCharResult;
    procedure ChooseTuneUp(Index: TTuneUpIndex);
    procedure ShowChoice;
    procedure ClearDamageOil;
    procedure ShowDamageOil;
    procedure PlayWelcome;
  end;

implementation

uses
  SysUtils, Forms, CoolBug, MenuSoundUtils, MenuUtils, MenuData, MenuStrings, FormDialog, FormStartInfo,
  FormMainScreen;

// FUNCTION: MENU 0x00480b8c
procedure TfrmGarage.btnOkClick(Sender: TObject);
var
  StartInfo: TfrmStartInfo;
begin
  if Data.Player.Settings.ShowStartInfo and (Data.Player.Settings.Controls.ControlType = 1) then
  begin
    StartInfo := TfrmStartInfo.Create(nil);
    if StartInfo.ShowModal = mrOk then
      Data.Exit;
    StartInfo.Free;
  end
  else
    Data.Exit;
end;

// FUNCTION: MENU 0x00480c0c
procedure TfrmGarage.btnMainClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnMainClick', [dfResetIndent, dfNoIndent]);
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x00480ce0
procedure TfrmGarage.FormShow(Sender: TObject);
begin
  inherited;
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent, dfNoIndent]);
  EnableButtons;
  ShowDamageOil;
  ShowChoice;
  PlayWelcome;
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x00480dd8
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
procedure TfrmGarage.EnableButtons;
begin
  btnTUTires.Enabled := not CurrentResult.HasTuneUp(1);
  btnTUABS.Enabled := not CurrentResult.HasTuneUp(2);
  btnTUGears.Enabled := not CurrentResult.HasTuneUp(3);
  btnTUMotor.Enabled := not CurrentResult.HasTuneUp(0);
  btnRepair.Enabled := CurrentResult.Damage > 0;
  btnOil.Enabled := CurrentResult.Turbo < 100;
end;

// The damage stays at 0 or more, but the turbo oil can go over 100.
// FUNCTION: MENU 0x00480ea4
procedure TfrmGarage.btnBuyTuneUpClick(Sender: TObject);
const
  BUY = 'Buy';
begin
  Debug.InProc(ClassName + '.' + 'btnBuyTuneUpClick', [dfResetIndent, dfNoIndent]);
  case FChoice of
    gcNone: Exit;
    gcTuneUp:
      if not CurrentResult.HasTuneUp(FTuneUp) then
        if Data.Static.TuneUps[FTuneUp].Price <= CurrentResult.Points then
        begin
          CurrentResult.AddTuneUp(FTuneUp);
          Dec(CurrentResult.Points, Data.Static.TuneUps[FTuneUp].Price);
          PlayWaveFromFile(BUY, False, False, DefaultVolume);
          ShowChoice;
          EnableButtons;
        end
        else
          ShowMenuDialog(Strings[5], '', OkButton, []);
    gcRepair:
      if CurrentResult.Points >= Data.Static.RepairCost then
      begin
        if CurrentResult.Damage > 0 then
        begin
          Dec(CurrentResult.Points, Data.Static.RepairCost);
          Dec(CurrentResult.Damage, 10);
          PlayWaveFromFile(BUY, False, False, DefaultVolume);
          if CurrentResult.Damage < 0 then
            CurrentResult.Damage := 0;
          ShowChoice;
          EnableButtons;
          ShowDamageOil;
        end;
      end
      else
        ShowMenuDialog(Strings[5], '', OkButton, []);
    gcOil:
      if CurrentResult.Points >= Data.Static.TurboOilCost then
      begin
        if CurrentResult.Turbo < 100 then
        begin
          Inc(CurrentResult.Turbo, 10);
          Dec(CurrentResult.Points, Data.Static.TurboOilCost);
          PlayWaveFromFile(BUY, False, False, DefaultVolume);
          ShowChoice;
          EnableButtons;
          ShowDamageOil;
        end;
      end
      else
        ShowMenuDialog(Strings[5], '', OkButton, []);
  end;
end;

// FUNCTION: MENU 0x004811f8
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
function TfrmGarage.CurrentResult: TCharResult;
begin
  Result := Data.Player.CurrentResult;
end;

// FUNCTION: MENU 0x00481220
// KEEP: TfrmGarage.Create(nil).btnTUTiresClick(nil);
procedure TfrmGarage.ChooseTuneUp(Index: TTuneUpIndex);
begin
  FTuneUp := Index;
  FChoice := gcTuneUp;
  ShowChoice;
end;

// FUNCTION: MENU 0x00481250
procedure TfrmGarage.btnTUTiresClick(Sender: TObject);
begin
  ChooseTuneUp(1);
end;

// FUNCTION: MENU 0x0048126c
procedure TfrmGarage.btnTUMotorClick(Sender: TObject);
begin
  ChooseTuneUp(0);
end;

// FUNCTION: MENU 0x00481288
procedure TfrmGarage.btnTUABSClick(Sender: TObject);
begin
  ChooseTuneUp(2);
end;

// FUNCTION: MENU 0x004812a4
procedure TfrmGarage.btnTUGearsClick(Sender: TObject);
begin
  ChooseTuneUp(3);
end;

// FUNCTION: MENU 0x004812c0
procedure TfrmGarage.btnRepairClick(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'btnRepairClick', [dfResetIndent, dfNoIndent]);
  FChoice := gcRepair;
  ShowChoice;
end;

// FUNCTION: MENU 0x00481394
procedure TfrmGarage.btnOilClick(Sender: TObject);
begin
  FChoice := gcOil;
  ShowChoice;
end;

// FUNCTION: MENU 0x004813b8
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
procedure TfrmGarage.ShowChoice;
begin
  lblPoints.Caption := IntToStr(CurrentResult.Points);
  case FChoice of
    gcNone: Exit;
    gcTuneUp:
      begin
        lblTitle.Caption := Data.Static.TuneUps[FTuneUp].Name;
        lblTextBlock.Caption := Data.Static.TuneUps[FTuneUp].Text;
        lblPrice.Caption := Format(Strings[13], [IntToStr(Data.Static.TuneUps[FTuneUp].Price)]);
      end;
    gcRepair:
      begin
        lblTitle.Caption := Strings[35];
        lblTextBlock.Caption := Strings[20];
        lblPrice.Caption := Format(Strings[13], [IntToStr(Data.Static.RepairCost)]);
      end;
    gcOil:
      begin
        lblTitle.Caption := Strings[34];
        lblTextBlock.Caption := Strings[19];
        lblPrice.Caption := Format(Strings[13], [IntToStr(Data.Static.TurboOilCost)]);
      end;
  end;
end;

// FUNCTION: MENU 0x00481610
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
procedure TfrmGarage.ClearDamageOil;
begin
  imgDamageOil.Canvas.CopyRect(Rect(0, 0, imgDamageOil.Width, imgDamageOil.Height), imgBackGround.Canvas,
    Rect(imgDamageOil.Left, imgDamageOil.Top, imgDamageOil.Left + imgDamageOil.Width,
    imgDamageOil.Top + imgDamageOil.Height));
end;

// FUNCTION: MENU 0x004816d0
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
procedure TfrmGarage.ShowDamageOil;
var
  Count: Integer;
begin
  Count := Round(CurrentResult.Damage / 10);
  ClearDamageOil;
  DrawPoints(imgDamageOil.Canvas, 2, 30, Count, -Count);
  Count := Round(CurrentResult.Turbo / 10);
  DrawPoints(imgDamageOil.Canvas, 2, 2, 0, Count);
end;

// FUNCTION: MENU 0x00481788
procedure TfrmGarage.btnCancelClick(Sender: TObject);
begin
  GoBack;
end;

// FUNCTION: MENU 0x004817a4
// KEEP: TfrmGarage.Create(nil).FormShow(nil);
procedure TfrmGarage.PlayWelcome;
begin
  if Data.MenuIni.PrevState = 0 then
    PlayWaveFromFile(Data.Static.Wavs[0], True, True, DefaultVolume)
  else if CurrentResult.Damage > Data.Static.CriticalDamage then
    PlayWaveFromFile(Data.Static.Wavs[1], True, True, DefaultVolume)
  else if CurrentResult.Points < Data.Static.LowPoints then
    PlayWaveFromFile(Data.Static.Wavs[2], True, True, DefaultVolume)
  else if RR_QUALIFY in Data.RaceResults then
    PlayRandomWave(Data.Static.Wavs[3], True, True, 4)
  else
    PlayRandomWave(Data.Static.Wavs[4], True, True, 4);
end;

// FUNCTION: MENU 0x00481918
function TfrmGarage.defRepairBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin



















































































  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 36, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x004819dc
function TfrmGarage.defTurboBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin






  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 36, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x00481aa0
procedure TfrmGarage.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(12);
end;

// FUNCTION: MENU 0x00481acc
function TfrmGarage.defMotor1BtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin





  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 44, Def.Width - 10, Def.Height - 5);
end;

end.

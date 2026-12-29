// The main menu.
// The names of the unit, the class, its published fields and the event handlers are in Menu.exe. Assertions
// store their line numbers, so blank lines stand for lines of the original that we do not know.
unit FormMainScreen;

interface

uses
  Windows, Classes, StdCtrls, ExtCtrls, BaseForm, DaviGraphicButton, DaviGraphicDefinition;

type
  TfrmMainScreen = class(TGameMenuScreen)
    btnPlayer: TDaviGraphicButton;
    btnExit: TDaviGraphicButton;
    btnVacRace: TDaviGraphicButton;
    btnQuickRace: TDaviGraphicButton;
    btnOptions: TDaviGraphicButton;
    defVRBtn: TDaviGraphicDef;
    defQRBtn: TDaviGraphicDef;
    lblTitle: TLabel;
    lblTextBlock: TLabel;
    imgCar: TImage;
    procedure btnOptionsClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnExitClick(Sender: TObject);
    procedure btnQuickRaceClick(Sender: TObject);
    procedure btnVacRaceClick(Sender: TObject);
    procedure btnPlayerClick(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    function defQRBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    function defVRBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    procedure btnHelpClick(Sender: TObject);
    procedure imgCarClick(Sender: TObject);
  end;

implementation

uses
  SysUtils, Forms, CoolBug, FormDialog, FormDifficulty, FormOptions, FormPlayer, MenuData, MenuStrings;

// FUNCTION: MENU 0x00485600
procedure TfrmMainScreen.btnOptionsClick(Sender: TObject);
begin
  ShowScreen(TfrmOptions);
end;

// FUNCTION: MENU 0x00485624
procedure TfrmMainScreen.FormCreate(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormCreate', [dfResetIndent]);
  inherited;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004856f8
procedure TfrmMainScreen.FormShow(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent]);
  inherited;
  lblTitle.Caption := Format(Strings[9], [Data.Player.Name]);
  lblTextBlock.Caption := Strings[10];
  btnVacRace.SetFocus;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00485860
procedure TfrmMainScreen.btnExitClick(Sender: TObject);
begin
  Data.State := psNone;
  Data.Exit;
end;

// FUNCTION: MENU 0x0048588c
procedure TfrmMainScreen.btnQuickRaceClick(Sender: TObject);
begin
  Data.State := psQuickRace;
  ShowScreen(TfrmDifficulty);
end;

// FUNCTION: MENU 0x004858bc
procedure TfrmMainScreen.btnVacRaceClick(Sender: TObject);
begin
  Data.State := psVakantieRace;
  ShowScreen(TfrmDifficulty);
end;

// FUNCTION: MENU 0x004858ec
procedure TfrmMainScreen.btnPlayerClick(Sender: TObject);
begin
  ShowScreen(TfrmPlayer);
end;

// FUNCTION: MENU 0x00485910
procedure TfrmMainScreen.FormDestroy(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormDestroy', [dfResetIndent]);
  inherited;
end;

// FUNCTION: MENU 0x004859d8
function TfrmMainScreen.defQRBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin






























  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 145, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x00485aa0
function TfrmMainScreen.defVRBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin






  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 205, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x00485b68
procedure TfrmMainScreen.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(2);
end;

// FUNCTION: MENU 0x00485b94
procedure TfrmMainScreen.imgCarClick(Sender: TObject);
begin
  if Data.Player.Name = 'Frits' then
    ShowMenuDialog('Lang leve Michel en Hester!', 'Het Vakantie Racer Menu zegt:', OkButton, []);
end;

end.

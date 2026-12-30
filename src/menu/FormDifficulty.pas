// The screen where the player chooses how difficult the race is. The names of the unit, the class, its
// published members and Flow are in Menu.exe. An assertion stores its line number, so blank lines stand
// for lines of the original that we do not know.
unit FormDifficulty;

interface

uses
  Windows, Classes, StdCtrls, BaseForm, DaviGraphicButton, DaviGraphicDefinition;

type
  TfrmDifficulty = class(TGameMenuScreen)
    btnEasy: TDaviGraphicButton;
    btnMedium: TDaviGraphicButton;
    btnDifficult: TDaviGraphicButton;
    defEasyBtn: TDaviGraphicDef;
    btnMain: TDaviGraphicButton;
    lblTextBlock: TLabel;
    defNormalBtn: TDaviGraphicDef;
    defHardBtn: TDaviGraphicDef;
    lblTitle: TLabel;
    procedure FormShow(Sender: TObject);
    procedure btnEasyClick(Sender: TObject);
    procedure btnMediumClick(Sender: TObject);
    procedure btnDifficultClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure btnMainClick(Sender: TObject);
    function defEasyBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    procedure btnHelpClick(Sender: TObject);
  private
    procedure Flow;
  end;

implementation

uses
  Forms, CoolBug, MenuData, MenuStrings, DataSettings, FormQuickRace, FormCharacter, FormMainScreen;

// FUNCTION: MENU 0x00483660
procedure TfrmDifficulty.FormShow(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormShow', [dfResetIndent, dfNoIndent]);
  inherited;
  if Data.State = psVakantieRace then
    lblTextBlock.Caption := Strings[11]
  else
    lblTextBlock.Caption := Strings[12];
  case Data.Player.Settings.Difficulty of
    dfEasy: btnEasy.SetFocus;
    dfMedium: btnMedium.SetFocus;
    dfHard: btnDifficult.SetFocus;
  end;
end;

// Shows the next screen
// FUNCTION: MENU 0x004837c0
// KEEP: TfrmDifficulty.Create(nil).btnEasyClick(nil);
procedure TfrmDifficulty.Flow;
begin
  Debug.InProc(ClassName + '.' + 'Flow', [dfResetIndent, dfNoIndent]);
  case Data.State of
    psQuickRace: ShowScreen(TfrmQuickRace);
    psVakantieRace: ShowScreen(TfrmCharacter);
  end;
end;

// FUNCTION: MENU 0x004838b0
procedure TfrmDifficulty.btnEasyClick(Sender: TObject);
begin
  Data.Player.Settings.Difficulty := dfEasy;
  Flow;
end;

// FUNCTION: MENU 0x004838dc
procedure TfrmDifficulty.btnMediumClick(Sender: TObject);
begin
  Data.Player.Settings.Difficulty := dfMedium;
  Flow;
end;

// FUNCTION: MENU 0x00483908
procedure TfrmDifficulty.btnDifficultClick(Sender: TObject);
begin
  Data.Player.Settings.Difficulty := dfHard;
  Flow;
end;

// FUNCTION: MENU 0x00483934
procedure TfrmDifficulty.FormCreate(Sender: TObject);
begin
  inherited;
end;

// FUNCTION: MENU 0x00483950
procedure TfrmDifficulty.btnMainClick(Sender: TObject);
begin
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x00483974
function TfrmDifficulty.defEasyBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin



































  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 100, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x00483a3c
procedure TfrmDifficulty.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(3);
end;

end.

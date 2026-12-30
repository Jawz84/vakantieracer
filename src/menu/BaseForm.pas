// The base class of the menu screens: the background, the help button and the row of light bulbs. The
// names of the unit, the class and its published members are in Menu.exe; the others are ours.
unit BaseForm;

interface

uses
  Classes, Graphics, ExtCtrls, SingletonForm, DaviContextHelp, DaviGraphicButton, DaviImage,
  RacerAnimatedImage;

type
  TGameMenuScreen = class(TSingletonForm)
    imgBackGround: TImage;
    ContextHelp: TDaviContextHelp;
    btnHelp: TDaviGraphicButton;
    imgBulb: TDaviImage;
    procedure FormCreate(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure imgHelpClick(Sender: TObject);
  private
    FBulbs: TList;
    FHelpClicked: Boolean;
    FBitmap: TBitmap;
    FPreviousScreen: TSingletonFormClass;
    FOnEnterScreen: TNotifyEvent;
    function CreateBulb(ALeft, ATop: Integer): TRacerAnimatedImage;
    procedure CreateBulbs;
    procedure ResetBulbs;
    procedure FreeBulbs;
  public
    function HasBulbs: Boolean; virtual;
    procedure ShowScreen(ScreenClass: TSingletonFormClass); virtual;
    procedure GoBack; virtual;
    procedure Leave; virtual;
    procedure Enter; virtual;
    property OnEnterScreen: TNotifyEvent read FOnEnterScreen write FOnEnterScreen;
  end;

implementation

uses
  SysUtils, Controls, Forms, CoolBug, MenuData, MenuSoundUtils, MenuStrings;

// The picture of the background has the name of the class without 'Tfrm', at most 8 characters.
// FUNCTION: MENU 0x004706f0
procedure TGameMenuScreen.FormCreate(Sender: TObject);
begin
  Debug.InProc(ClassName + '.' + 'FormCreate', [dfNoIndent]);
  FPreviousScreen := nil;
  SetBounds((Screen.Width - 800) div 2, (Screen.Height - 600) div 2, 800, 600);
  imgBackGround.Align := alClient;
  FBitmap := TBitmap.Create;
  Data.LoadPicture(imgBackGround, Copy(ClassName, 5, 8));
  if HasBulbs then
  begin
    FBulbs := TList.Create;
    CreateBulbs;
    ResetBulbs;
  end;
  btnHelp.Enabled := not (Data.HelpFile = '');
end;

// FBitmap is not freed; nothing uses it either.
// FUNCTION: MENU 0x004708f4
procedure TGameMenuScreen.FormDestroy(Sender: TObject);
begin
  if HasBulbs then
  begin
    FreeBulbs;
    FreeAndNil(FBulbs);
  end;
end;

// FUNCTION: MENU 0x00470928
procedure TGameMenuScreen.FormShow(Sender: TObject);
begin
  StopCurrentWave;
  btnHelp.Caption := Strings[18];
end;

// Nothing reads FHelpClicked.
// FUNCTION: MENU 0x00470954
procedure TGameMenuScreen.btnHelpClick(Sender: TObject);
begin
  PlayRandomWave('jac_hlp', True, True, 3);
  FHelpClicked := True;
  Invalidate;
end;

// FUNCTION: MENU 0x00470998
procedure TGameMenuScreen.ShowScreen(ScreenClass: TSingletonFormClass);
var
  NewScreen: TGameMenuScreen;
begin
  NewScreen := GetSingletonForm(ScreenClass) as TGameMenuScreen;
  NewScreen.FPreviousScreen := TSingletonFormClass(ClassType);
  Leave;
  NewScreen.Enter;
  Release;
end;

// FUNCTION: MENU 0x004709f0
procedure TGameMenuScreen.GoBack;
var
  PreviousScreen: TGameMenuScreen;
begin
  if FPreviousScreen <> nil then
  begin
    PreviousScreen := GetSingletonForm(FPreviousScreen) as TGameMenuScreen;
    PreviousScreen.Enter;
    Leave;
  end;
end;

// FUNCTION: MENU 0x00470a3c
procedure TGameMenuScreen.Leave;
begin
  Visible := False;
  Parent := nil;
end;

// FUNCTION: MENU 0x00470a5c
procedure TGameMenuScreen.Enter;
begin
  Parent := Application.MainForm;
  Visible := True;
  if Assigned(FOnEnterScreen) then
    FOnEnterScreen(Self);
end;

// No form uses this handler.
// FUNCTION: MENU 0x00470aa4
procedure TGameMenuScreen.imgHelpClick(Sender: TObject);
begin
  Invalidate;
end;

// FUNCTION: MENU 0x00470abc
function TGameMenuScreen.HasBulbs: Boolean;
begin
  Result := True;
end;

// FUNCTION: MENU 0x00470ad0
// KEEP: TGameMenuScreen.Create(nil);
function TGameMenuScreen.CreateBulb(ALeft, ATop: Integer): TRacerAnimatedImage;
var
  Bulb: TRacerAnimatedImage;
begin
  Bulb := TRacerAnimatedImage.Create(Self);
  Bulb.Parent := Self;
  Bulb.Height := 10;
  Bulb.Width := 10;
  Bulb.LinkedDIB := imgBulb.LinkedDIB;
  Bulb.NumberOfFrames := 2;
  Bulb.FramesPerSecond := 5;
  Bulb.Enabled := True;
  Bulb.Top := ATop;
  Bulb.Left := ALeft;
  Result := Bulb;
end;

// FUNCTION: MENU 0x00470b7c
// KEEP: TGameMenuScreen.Create(nil);
procedure TGameMenuScreen.CreateBulbs;
var
  I: Integer;
begin
  for I := 0 to 25 do
    FBulbs.Add(CreateBulb(I * 17 + 182, 96));
end;

// Lets the bulbs flash in turn.
// FUNCTION: MENU 0x00470bcc
// KEEP: TGameMenuScreen.Create(nil);
procedure TGameMenuScreen.ResetBulbs;
var
  Odd: Boolean;
  I: Integer;
begin
  Odd := True;
  for I := 0 to FBulbs.Count - 1 do
  begin
    Odd := not Odd;
    if Odd then
      TRacerAnimatedImage(FBulbs[I]).CurrentFrame := 0
    else
      TRacerAnimatedImage(FBulbs[I]).CurrentFrame := 1;
  end;
end;

// FUNCTION: MENU 0x00470c50
// KEEP: TGameMenuScreen.Create(nil);
procedure TGameMenuScreen.FreeBulbs;
var
  I: Integer;
begin
  for I := 0 to FBulbs.Count - 1 do
    TRacerAnimatedImage(FBulbs[I]).Free;
end;

end.

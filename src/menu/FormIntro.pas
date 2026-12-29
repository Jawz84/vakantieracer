// The intro film. The names of the unit, the class, MenuIntro and the event handlers are in Menu.exe;
// the others are ours.
unit FormIntro;

interface

uses
  Windows, Messages, Classes, Controls, MPlayer, BaseForm;

type
  TfrmIntro = class(TGameMenuScreen)
    MenuIntro: TMediaPlayer;
    procedure FormShow(Sender: TObject);
    procedure FormKeyDown(Sender: TObject; var Key: Word; Shift: TShiftState);
    procedure FormMouseDown(Sender: TObject; Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
    procedure MenuIntroNotify(Sender: TObject);
  private
    procedure CloseIntro;
    procedure WMUser(var Message: TMessage); message WM_USER;
  public
    FileName: string;
    function HasBulbs: Boolean; override;
  end;

implementation

uses
  MainForm;

// FUNCTION: MENU 0x0048d424
procedure TfrmIntro.FormShow(Sender: TObject);
begin
  inherited;
  try
    MenuIntro.FileName := FileName;
    MenuIntro.Open;
    MenuIntro.Display := Self;
    MenuIntro.DisplayRect := ClientRect;
    MenuIntro.Notify := True;
    MenuIntro.Play;
  except
    PostMessage(Handle, WM_USER, 0, 0);
  end;
  SetFocus;
end;

// FUNCTION: MENU 0x0048d500
procedure TfrmIntro.FormKeyDown(Sender: TObject; var Key: Word; Shift: TShiftState);
begin
  if MenuIntro.Mode = mpPlaying then
    MenuIntro.Stop
  else
  begin
    if (MenuIntro.Mode = mpOpen) or (MenuIntro.Mode = mpStopped) then
      MenuIntro.Close;
    Leave;
    frmMain.BackFromIntro;
  end;
end;

// FUNCTION: MENU 0x0048d580
procedure TfrmIntro.FormMouseDown(Sender: TObject; Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  if MenuIntro.Mode = mpPlaying then
    MenuIntro.Stop
  else
  begin
    if (MenuIntro.Mode = mpOpen) or (MenuIntro.Mode = mpStopped) then
      MenuIntro.Close;
    Leave;
    frmMain.BackFromIntro;
  end;
end;

// FUNCTION: MENU 0x0048d600
// KEEP: TfrmIntro.Create(nil).Free;
procedure TfrmIntro.CloseIntro;
begin
  if (MenuIntro.Mode = mpOpen) or (MenuIntro.Mode = mpStopped) then
    MenuIntro.Close;
  Leave;
  frmMain.BackFromIntro;
end;

// FUNCTION: MENU 0x0048d654
procedure TfrmIntro.MenuIntroNotify(Sender: TObject);
begin
  if MenuIntro.Mode = mpStopped then
    CloseIntro;
end;

// FormShow sends this message when the film does not play.
// FUNCTION: MENU 0x0048d680
// KEEP: TfrmIntro.Create(nil).Free;
procedure TfrmIntro.WMUser(var Message: TMessage);
begin
  CloseIntro;
end;

// FUNCTION: MENU 0x0048d698
function TfrmIntro.HasBulbs: Boolean;
begin
  Result := False;
end;

end.

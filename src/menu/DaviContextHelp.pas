// Shows a hint about the control that is clicked on, with the text and the size that OnGetHelp gives.
// The names of the unit, the class, OnGetHelp, its type and the parameters of that are in Menu.exe; the
// others are ours.
unit DaviContextHelp;

interface

uses
  Windows, Messages, Classes, Controls;

type
  TOnGetHelpEvent = procedure(aControl: TControl; var aHelp: string; var aWidth, aHeight: Integer) of object;

  TDaviContextHelp = class(TWinControl)
  private
    FHintWindow: THintWindow;
    FHintVisible: Boolean;
    FOnGetHelp: TOnGetHelpEvent;
    function FindControl(Control: TControl; Position: TPoint): TControl;
    procedure ShowHelp(Help: string; Rect: TRect);
    procedure HideHelp;
    procedure CMCancelMode(var Message: TCMCancelMode); message CM_CANCELMODE;
    procedure WMKillFocus(var Message: TWMKillFocus); message WM_KILLFOCUS;
  protected
    procedure MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
    procedure MouseUp(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property OnGetHelp: TOnGetHelpEvent read FOnGetHelp write FOnGetHelp;
  end;

implementation

uses
  Forms;

// FUNCTION: MENU 0x0046f9c8
constructor TDaviContextHelp.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FHintWindow := THintWindow.Create(Self);
  Visible := True;
  Width := 0;
  Height := 0;
end;

// FUNCTION: MENU 0x0046fa48
destructor TDaviContextHelp.Destroy;
begin
  FHintWindow.Free;
  inherited Destroy;
end;

// FUNCTION: MENU 0x0046fa88
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
var
  Control: TControl;
  Position: TPoint;
  HelpWidth, HelpHeight: Integer;
  Help: string;
begin
  inherited MouseDown(Button, Shift, X, Y);
  if FHintVisible then
    HideHelp
  else if Assigned(FOnGetHelp) then
  begin
    Position := ClientToScreen(Point(X, Y));
    Control := FindControl(ValidParentForm(Self), Position);
    Help := '';
    HelpWidth := 100;
    HelpHeight := 100;
    FOnGetHelp(Control, Help, HelpWidth, HelpHeight);
    if Help <> '' then
      ShowHelp(Help, Rect(Position.X, Position.Y, Position.X + HelpWidth, Position.Y + HelpHeight));
  end;
  Screen.Cursor := crDefault;
end;

// FUNCTION: MENU 0x0046fbc4
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.MouseUp(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  inherited MouseUp(Button, Shift, X, Y);
  MouseCapture := FHintVisible;
end;

// The innermost control at a position on the screen, also when it is not visible
// FUNCTION: MENU 0x0046fc00
// KEEP: TDaviContextHelp.Create(nil).Free;
function TDaviContextHelp.FindControl(Control: TControl; Position: TPoint): TControl;
var
  I: Integer;
  ClientPosition: TPoint;
  Child: TControl;
begin
  Result := Control;
  if Control is TWinControl then
    for I := (Control as TWinControl).ControlCount - 1 downto 0 do
    begin
      Child := (Control as TWinControl).Controls[I];
      ClientPosition := Child.ScreenToClient(Position);
      if PtInRect(Child.ClientRect, ClientPosition) then
      begin
        Result := FindControl(Child, Position);
        Break;
      end;
    end;
end;

// FUNCTION: MENU 0x0046fcc0
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.ShowHelp(Help: string; Rect: TRect);
begin
  Screen.Cursor := crDefault;
  FHintWindow.ActivateHint(Rect, Help);
  FHintVisible := True;
  SetFocus;
end;

// FUNCTION: MENU 0x0046fd50
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.CMCancelMode(var Message: TCMCancelMode);
begin
  inherited;
end;

// FUNCTION: MENU 0x0046fd6c
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.HideHelp;
begin
  if FHintVisible then
  begin
    FHintWindow.ReleaseHandle;
    Screen.Cursor := crDefault;
    FHintVisible := False;
  end;
end;

// FUNCTION: MENU 0x0046fda8
// KEEP: TDaviContextHelp.Create(nil).Free;
procedure TDaviContextHelp.WMKillFocus(var Message: TWMKillFocus);
begin
  HideHelp;
  inherited;
end;

end.

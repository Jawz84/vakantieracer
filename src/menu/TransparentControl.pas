// A control that shows what is behind it. The names of the unit, the classes and the published properties are
// in Menu.exe; the others are ours.
unit TransparentControl;

interface

uses
  Windows, Messages, Classes, Controls;

type
  TCustomTransparentControl = class(TCustomControl)
  private
    FTransparent: Boolean;
    FOldParentWndProc: TWndMethod;
    procedure SetTransparent(Value: Boolean);
    function IsDesigning: Boolean;
    procedure ParentWndProc(var Message: TMessage);
    procedure WMEraseBkgnd(var Message: TWMEraseBkgnd); message WM_ERASEBKGND;
    procedure WMWindowPosChanging(var Message: TWMWindowPosChanging); message WM_WINDOWPOSCHANGING;
  protected
    procedure AlignControls(AControl: TControl; var Rect: TRect); override;
    procedure CreateParams(var Params: TCreateParams); override;
    procedure Notification(AComponent: TComponent; Operation: TOperation); override;
    procedure SetParent(AParent: TWinControl); override;
  public
    constructor Create(AOwner: TComponent); override;
    procedure Invalidate; override;
    property Transparent: Boolean read FTransparent write SetTransparent default True;
  end;

  TTransparentControl = class(TCustomTransparentControl)
  published
    property Align;
    property Color;
    property Cursor;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Height;
    property Left;
    property Name;
    property ParentColor;
    property PopupMenu;
    property Top;
    property Transparent;
    property Visible;
    property Width;
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnStartDrag;
  end;

implementation

// FUNCTION: MENU 0x00473cc8
constructor TCustomTransparentControl.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := ControlStyle + [csAcceptsControls];
  FOldParentWndProc := nil;
  FTransparent := True;
  Width := 50;
  Height := 25;
end;

// FUNCTION: MENU 0x00473d5c
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.SetTransparent(Value: Boolean);
begin
  if FTransparent <> Value then
  begin
    FTransparent := Value;
    RecreateWnd;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00473d98
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.AlignControls(AControl: TControl; var Rect: TRect);
begin
  inherited AlignControls(AControl, Rect);
  if FTransparent and (AControl <> nil) then
    Invalidate;
end;

// FUNCTION: MENU 0x00473dd4
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.CreateParams(var Params: TCreateParams);
begin
  inherited CreateParams(Params);
  if not IsDesigning and FTransparent then
  begin
    Params.ExStyle := Params.ExStyle or WS_EX_TRANSPARENT;
    Params.Style := Params.Style and not WS_CLIPCHILDREN;
  end;
end;

// FUNCTION: MENU 0x00473e18
// KEEP: TTransparentControl.Create(nil).Free;
function TCustomTransparentControl.IsDesigning: Boolean;
begin
  Result := csDesigning in ComponentState;
end;

// FUNCTION: MENU 0x00473e38
procedure TCustomTransparentControl.Invalidate;
var
  R: TRect;
begin
  if (Parent <> nil) and Parent.HandleAllocated and not IsDesigning and FTransparent then
  begin
    R := BoundsRect;
    InvalidateRect(Parent.Handle, @R, True);
  end;
  inherited Invalidate;
end;

// FUNCTION: MENU 0x00473ea0
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.Notification(AComponent: TComponent; Operation: TOperation);
begin
  inherited Notification(AComponent, Operation);
  if FTransparent and (Operation = opRemove) then
    Invalidate;
end;

// Stands in for the window procedure of the parent.
// FUNCTION: MENU 0x00473edc
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.ParentWndProc(var Message: TMessage);
begin
  if (Message.Msg = WM_WINDOWPOSCHANGED) and (Message.LParam <> 0) and FTransparent then
    Invalidate;
  if Assigned(FOldParentWndProc) then
    FOldParentWndProc(Message);
end;

// Bug of the original: only the address of the routine is compared, not the control it belongs to. Of two of
// these controls with the same parent, the second one does not get the messages of the parent.
// FUNCTION: MENU 0x00473f34
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.SetParent(AParent: TWinControl);
var
  NewWndProc: TWndMethod;
begin
  if not IsDesigning then
  begin
    if AParent <> Parent then
    begin
      if Assigned(FOldParentWndProc) and (Parent <> nil) then
      begin
        Parent.WindowProc := FOldParentWndProc;
        FOldParentWndProc := nil;
      end;
      inherited SetParent(AParent);
      if Parent <> nil then
      begin
        NewWndProc := ParentWndProc;
        if @Parent.WindowProc <> @NewWndProc then
        begin
          FOldParentWndProc := Parent.WindowProc;
          Parent.WindowProc := ParentWndProc;
        end;
      end;
    end;
  end
  else
    inherited SetParent(AParent);
end;

// FUNCTION: MENU 0x00474010
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.WMEraseBkgnd(var Message: TWMEraseBkgnd);
begin
  if IsDesigning or not FTransparent then
    inherited
  else
    Message.Result := -1;
end;

// FUNCTION: MENU 0x00474050
// KEEP: TTransparentControl.Create(nil).Free;
procedure TCustomTransparentControl.WMWindowPosChanging(var Message: TWMWindowPosChanging);
begin
  if FTransparent then
  begin
    Message.WindowPos^.flags := Message.WindowPos^.flags or SWP_NOCOPYBITS;
    Message.Result := 0;
  end
  else
  begin
    inherited;
    PostMessage(Handle, WM_NCPAINT, 0, 0);
  end;
end;

end.

// FOLDER: d:\entertainmentlib
// A button that is drawn with the pictures of a TDaviGraphicDef. The names of the class, its published
// properties and TDrawTextEvent are in Menu.exe; the others are ours.
unit DaviGraphicButton;

interface

uses
  Windows, Messages, Classes, Graphics, Controls, Forms, StdCtrls, DaviGraphicDefinition;

type
  TDrawTextEvent = procedure(aSender: TObject; aCanvas: TCanvas; aCaption: string; const aRect: TRect) of object;

  TDaviGraphicButton = class(TButton)
  protected
    FCanvas: TCanvas;
    FIsFocused: Boolean;
    FDefinition: TDaviGraphicDef;
    FDisabledFontColor: TColor;
    FMouseInside: Boolean;
    FRegion: HRGN;
    FState: TDaviGraphicState;
    FTransparent: Boolean;
    FTransparentColor: TColor;
    FOnMouseEnter: TNotifyEvent;
    FOnMouseLeave: TNotifyEvent;
    FOnDrawText: TDrawTextEvent;
    FOldShowHint: TShowHintEvent;
    FWordWrap: Boolean;
    procedure SetState(Value: TDaviGraphicState);
  private
    function GetGraphicRect: TRect;
    procedure SetDefinition(Value: TDaviGraphicDef);
    procedure SetDisabledFontColor(Value: TColor);
    procedure SetTransparentColor(Value: TColor);
    procedure SetWordWrap(Value: Boolean);
    procedure CNDrawItem(var Message: TWMDrawItem); message CN_DRAWITEM;
    procedure CMEnabledChanged(var Message: TMessage); message CM_ENABLEDCHANGED;
    procedure CMFontChanged(var Message: TMessage); message CM_FONTCHANGED;
    procedure CNMeasureItem(var Message: TWMMeasureItem); message CN_MEASUREITEM;
    procedure CMMouseEnter(var Message: TMessage); message CM_MOUSEENTER;
    procedure CMMouseLeave(var Message: TMessage); message CM_MOUSELEAVE;
    procedure WMLButtonDblClk(var Message: TWMLButtonDblClk); message WM_LBUTTONDBLCLK;
    procedure WMEraseBkgnd(var Message: TWMEraseBkgnd); message WM_ERASEBKGND;
    procedure WMDefRedraw(var Message: TMessage); message WM_DEFREDRAW;
    procedure WMDefResize(var Message: TMessage); message WM_DEFRESIZE;
    procedure WMDefRemove(var Message: TMessage); message WM_DEFREMOVE;
    procedure WMDefDestroy(var Message: TMessage); message WM_DEFDESTROY;
  protected
    procedure CreateParams(var Params: TCreateParams); override;
    procedure CreateWnd; override;
    procedure SetButtonStyle(ADefault: Boolean); override;
    procedure DrawItem(const DrawItemStruct: TDrawItemStruct); virtual;
    procedure DoShowHint(var HintStr: string; var CanShow: Boolean; var HintInfo: THintInfo); virtual;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property Align;
    property Cancel;
    property Caption;
    property Default;
    property Definition: TDaviGraphicDef read FDefinition write SetDefinition;
    property DisabledFontColor: TColor read FDisabledFontColor write SetDisabledFontColor;
    property Enabled;
    property ModalResult;
    property ParentShowHint;
    property ShowHint;
    property TabOrder;
    property TabStop;
    property Transparent: Boolean read FTransparent write FTransparent;
    property TransparentColor: TColor read FTransparentColor write SetTransparentColor default clDefault;
    property Visible;
    property WordWrap: Boolean read FWordWrap write SetWordWrap;
    property OnEnter;
    property OnExit;
    property OnMouseEnter: TNotifyEvent read FOnMouseEnter write FOnMouseEnter;
    property OnMouseLeave: TNotifyEvent read FOnMouseLeave write FOnMouseLeave;
    property OnDrawText: TDrawTextEvent read FOnDrawText write FOnDrawText;
  end;

implementation

uses
  DIB, DIBBltTransparent, DaviGraphicHint;

// FUNCTION: MENU 0x00461154
constructor TDaviGraphicButton.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := ControlStyle - [csOpaque];
  FCanvas := TCanvas.Create;
  FDefinition := nil;
  FDisabledFontColor := clSilver;
  FMouseInside := False;
  FRegion := 0;
  FState := gsUp;
  FTransparentColor := clDefault;
end;

// FUNCTION: MENU 0x0046120c
destructor TDaviGraphicButton.Destroy;
begin
  FCanvas.Free;
  SetDefinition(nil);
  FRegion := 0;
  inherited Destroy;
end;

// FUNCTION: MENU 0x00461260
// KEEP: TDaviGraphicButton(nil).Definition := nil;
procedure TDaviGraphicButton.SetDefinition(Value: TDaviGraphicDef);
begin
  if FDefinition <> nil then
    FDefinition.RemoveControl(Self);
  FDefinition := Value;
  if FDefinition <> nil then
    FDefinition.AddControl(Self);
end;

// FUNCTION: MENU 0x004612b8
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.SetState(Value: TDaviGraphicState);
begin
  if FState <> Value then
  begin
    if FDefinition <> nil then
      FDefinition.ButtonStateChange(Self, FState, Value);
    FState := Value;
  end;
end;

// FUNCTION: MENU 0x0046130c
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CNDrawItem(var Message: TWMDrawItem);
begin
  DrawItem(Message.DrawItemStruct^);
end;

// FUNCTION: MENU 0x00461330
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CMEnabledChanged(var Message: TMessage);
begin
  inherited;
  Invalidate;
end;

// FUNCTION: MENU 0x00461354
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CMFontChanged(var Message: TMessage);
begin
  inherited;
  Invalidate;
end;

// FUNCTION: MENU 0x00461378
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CNMeasureItem(var Message: TWMMeasureItem);
begin
  with Message.MeasureItemStruct^ do
  begin
    itemWidth := Width;
    itemHeight := Height;
  end;
end;

// Hints go through the button that has the mouse, so that DoShowHint can give them its picture.
// FUNCTION: MENU 0x004613bc
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CMMouseEnter(var Message: TMessage);
begin
  inherited;
  FMouseInside := True;
  FOldShowHint := Application.OnShowHint;
  Application.OnShowHint := DoShowHint;
  Invalidate;
  if Assigned(FOnMouseEnter) then
    FOnMouseEnter(Self);
end;

// FUNCTION: MENU 0x0046144c
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CMMouseLeave(var Message: TMessage);
begin
  inherited;
  FMouseInside := False;
  Application.OnShowHint := FOldShowHint;
  FOldShowHint := nil;
  Invalidate;
  if Assigned(FOnMouseLeave) then
    FOnMouseLeave(Self);
end;

// FUNCTION: MENU 0x004614d0
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMLButtonDblClk(var Message: TWMLButtonDblClk);
begin
  Perform(WM_LBUTTONDOWN, Message.Keys, Longint(Message.Pos));
end;

// FUNCTION: MENU 0x004614fc
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CreateParams(var Params: TCreateParams);
begin
  inherited CreateParams(Params);
  Params.Style := Params.Style or BS_OWNERDRAW;
  if FTransparent and ((FDefinition = nil) or (FDefinition.Region = 0)) then
  begin
    Params.ExStyle := Params.ExStyle or WS_EX_TRANSPARENT;
    SetWindowLong(Parent.Handle, GWL_STYLE,
      GetWindowLong(Parent.Handle, GWL_STYLE) and not WS_CLIPCHILDREN);
  end;
end;

// FUNCTION: MENU 0x00461578
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.CreateWnd;
begin
  inherited CreateWnd;
  FRegion := 0;
  if (FDefinition <> nil) and (FDefinition.Region <> 0) then
  begin
    FRegion := CreateRectRgn(0, 0, 1, 1);
    CombineRgn(FRegion, FDefinition.Region, 0, RGN_COPY);
  end;
  if not (csDesigning in ComponentState) then
    SetWindowRgn(Handle, FRegion, True);
end;

// FUNCTION: MENU 0x0046160c
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.DrawItem(const DrawItemStruct: TDrawItemStruct);
var
  IsDown, HasFocus: Boolean;
  Graphic: TGraphic;
  Flags: UINT;
  R, CaptionRect: TRect;
begin
  FCanvas.Handle := DrawItemStruct.hDC;
  R := ClientRect;
  if FDefinition = nil then
  begin
    DrawFrameControl(FCanvas.Handle, R, DFC_BUTTON, DFCS_BUTTONPUSH);
    Exit;
  end;
  IsDown := (DrawItemStruct.itemState and ODS_SELECTED <> 0) and FMouseInside;
  HasFocus := DrawItemStruct.itemState and ODS_FOCUS <> 0;
  if not Enabled then
  begin
    SetState(gsDisabled);
    Graphic := FDefinition.GetGraphicOrUp(Ord(gsDisabled));
  end
  else if IsDown then
  begin
    SetState(gsDown);
    Graphic := FDefinition.GetGraphicOrUp(Ord(gsDown));
  end
  else if FMouseInside then
  begin
    SetState(gsHovered);
    Graphic := FDefinition.GetGraphicOrUp(Ord(gsHovered));
  end
  else if HasFocus or FIsFocused then
  begin
    SetState(gsFocused);
    Graphic := FDefinition.GetGraphicOrUp(Ord(gsFocused));
  end
  else
  begin
    SetState(gsUp);
    Graphic := FDefinition.GetGraphicOrUp(Ord(gsUp));
  end;
  if FTransparent then
    DrawTransparentDIB(FCanvas, Graphic as TDIB, FTransparentColor, GetGraphicRect)
  else
    FCanvas.Draw(0, 0, Graphic);
  FCanvas.Font := Font;
  if FState = gsDisabled then
    FCanvas.Font.Color := FDisabledFontColor;
  FCanvas.Brush.Style := bsClear;
  CaptionRect := FDefinition.GetCaptionRect(FState);
  Flags := DT_CENTER or DT_VCENTER or DT_SINGLELINE or DT_EXTERNALLEADING;
  if FWordWrap then
  begin
    Flags := Flags and not DT_SINGLELINE;
    Flags := Flags or DT_WORDBREAK;
  end;
  if Assigned(FOnDrawText) then
    FOnDrawText(Self, FCanvas, Caption, CaptionRect)
  else
    DrawText(FCanvas.Handle, PChar(Caption), -1, CaptionRect, Flags);
  if csDesigning in ComponentState then
  begin
    FCanvas.Brush.Color := clWhite;
    FCanvas.FrameRect(ClientRect);
  end;
  FCanvas.Handle := 0;
end;

// FUNCTION: MENU 0x0046193c
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.SetButtonStyle(ADefault: Boolean);
begin
  FIsFocused := ADefault;
end;

// FUNCTION: MENU 0x00461958
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMDefRedraw(var Message: TMessage);
begin
  Invalidate;
end;

// The second test of csDesigning can never fail.
// FUNCTION: MENU 0x00461970
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMDefResize(var Message: TMessage);
begin
  if HandleAllocated and not (csDesigning in ComponentState) then
  begin
    FRegion := 0;
    if FDefinition.Region <> 0 then
    begin
      FRegion := CreateRectRgn(0, 0, 1, 1);
      CombineRgn(FRegion, FDefinition.Region, 0, RGN_COPY);
    end;
    if not (csDesigning in ComponentState) then
      SetWindowRgn(Handle, FRegion, True);
  end;
  SetBounds(Left, Top, FDefinition.Width, FDefinition.Height);
  Invalidate;
end;

// FUNCTION: MENU 0x00461a40
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMDefDestroy(var Message: TMessage);
begin
  SetDefinition(nil);
end;

// FUNCTION: MENU 0x00461a5c
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMDefRemove(var Message: TMessage);
begin
  if HandleAllocated and not (csDesigning in ComponentState) then
    SetWindowRgn(Handle, 0, True);
  FRegion := 0;
  SetBounds(Left, Top, 104, 24);
  Invalidate;
end;

// FUNCTION: MENU 0x00461ac0
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.WMEraseBkgnd(var Message: TWMEraseBkgnd);
begin
  Message.Result := -1;
end;

// FUNCTION: MENU 0x00461adc
// KEEP: TDaviGraphicButton.Create(nil).Free;
function TDaviGraphicButton.GetGraphicRect: TRect;
begin
  Result := Rect(0, 0, FDefinition.Width, FDefinition.Height);
end;

// FUNCTION: MENU 0x00461b14
// KEEP: TDaviGraphicButton(nil).DisabledFontColor := 0;
procedure TDaviGraphicButton.SetDisabledFontColor(Value: TColor);
begin
  if FDisabledFontColor <> Value then
  begin
    FDisabledFontColor := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00461b48
// KEEP: TDaviGraphicButton(nil).TransparentColor := 0;
procedure TDaviGraphicButton.SetTransparentColor(Value: TColor);
begin
  if FTransparentColor <> Value then
  begin
    FTransparentColor := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00461b7c
// KEEP: TDaviGraphicButton(nil).WordWrap := False;
procedure TDaviGraphicButton.SetWordWrap(Value: Boolean);
begin
  if FWordWrap <> Value then
  begin
    FWordWrap := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00461bb0
// KEEP: TDaviGraphicButton.Create(nil).Free;
procedure TDaviGraphicButton.DoShowHint(var HintStr: string; var CanShow: Boolean; var HintInfo: THintInfo);
begin
  if (FDefinition <> nil) and not FDefinition.GetGraphic(gsHint).Empty then
  begin
    HintInfo.HintWindowClass := TDaviGraphicHintWindow;
    HintInfo.HintData := FDefinition;
  end;
end;

end.

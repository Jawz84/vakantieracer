// FOLDER: d:\entertainmentlib
// A slider with a needle that is a graphic button. The names of the classes and the published properties
// are in Menu.exe; the others are ours.
unit DaviGraphicSlider;

interface

uses
  Windows, Messages, Classes, Graphics, Controls, DaviGraphicDefinition, DaviGraphicButton;

type
  TDaviGraphicSlider = class;

  TDaviSliderNeedle = class(TDaviGraphicButton)
  private
    FSlider: TDaviGraphicSlider;
    FMousePos: TPoint;
    procedure WMGetDlgCode(var Message: TWMGetDlgCode); message WM_GETDLGCODE;
  protected
    procedure KeyDown(var Key: Word; Shift: TShiftState); override;
    procedure MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
    procedure MouseMove(Shift: TShiftState; X, Y: Integer); override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  end;

  TDaviGraphicSlider = class(TCustomControl)
  private
    FLargeStep: Integer;
    FMin: Integer;
    FMax: Integer;
    FPosition: Integer;
    FBackImage: TBitmap;
    FDefinition: TDaviGraphicDef;
    FNeedle: TDaviSliderNeedle;
    FMarginVert: Integer;
    FMarginHorz: Integer;
    FDelayTime: Integer;
    FRepeatTime: Integer;
    FOnChange: TNotifyEvent;
    procedure StepDown(Step: Integer);
    procedure StepUp(Step: Integer);
    function LeftToPosition(X: Integer): Integer;
    function PositionToX(Value: Integer): Integer;
    function PositionToLeft(Value: Integer): Integer;
    procedure PlaceNeedle;
    procedure SetBackImage(Value: TBitmap);
    procedure SetDefinition(Value: TDaviGraphicDef);
    procedure SetLargeStep(Value: Integer);
    procedure SetMarginHorz(Value: Integer);
    procedure SetMarginVert(Value: Integer);
    procedure SetMax(Value: Integer);
    procedure SetMin(Value: Integer);
    procedure SetPosition(Value: Integer);
    procedure WMTimer(var Message: TWMTimer); message WM_TIMER;
    procedure RepeatMouseDown;
    procedure WMGetDlgCode(var Message: TWMGetDlgCode); message WM_GETDLGCODE;
  protected
    procedure Change; virtual;
    procedure KeyDown(var Key: Word; Shift: TShiftState); override;
    procedure MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
    procedure MouseUp(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property BackImage: TBitmap read FBackImage write SetBackImage;
    property Definition: TDaviGraphicDef read FDefinition write SetDefinition;
    property DelayTime: Integer read FDelayTime write FDelayTime;
    property LargeStep: Integer read FLargeStep write SetLargeStep;
    property MarginHorz: Integer read FMarginHorz write SetMarginHorz;
    property MarginVert: Integer read FMarginVert write SetMarginVert;
    property Min: Integer read FMin write SetMin;
    property Max: Integer read FMax write SetMax;
    property Position: Integer read FPosition write SetPosition;
    property RepeatTime: Integer read FRepeatTime write FRepeatTime;
    property OnChange: TNotifyEvent read FOnChange write FOnChange;
    property Cursor;
    property Enabled;
    property Font;
    property Height;
    property HelpContext;
    property Hint;
    property Left;
    property Name;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property TabOrder;
    property TabStop;
    property Text;
    property Top;
    property Visible;
    property Width;
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnStartDrag;
  end;

implementation

const
  DelayTimer = 1;
  RepeatTimer = 2;

{ TDaviSliderNeedle }



















// FUNCTION: MENU 0x00474980
constructor TDaviSliderNeedle.Create(AOwner: TComponent);
begin
  Assert(AOwner is TDaviGraphicSlider);
  inherited Create(AOwner);
  FSlider := AOwner as TDaviGraphicSlider;
end;

// FUNCTION: MENU 0x00474a54
destructor TDaviSliderNeedle.Destroy;
begin
  inherited Destroy;
end;

// FUNCTION: MENU 0x00474a88
// KEEP: TDaviSliderNeedle.Create(nil).Free;
procedure TDaviSliderNeedle.KeyDown(var Key: Word; Shift: TShiftState);
begin
  FSlider.KeyDown(Key, Shift);
end;

// FUNCTION: MENU 0x00474ab8
// KEEP: TDaviSliderNeedle.Create(nil).Free;
procedure TDaviSliderNeedle.MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  inherited MouseDown(Button, Shift, X, Y);
  FMousePos.X := X + Left;
  FMousePos.Y := Y + Top;
  MouseCapture := True;
end;

// FUNCTION: MENU 0x00474b20
// KEEP: TDaviSliderNeedle.Create(nil).Free;
procedure TDaviSliderNeedle.MouseMove(Shift: TShiftState; X, Y: Integer);
var
  MousePos: TPoint;
  NewLeft: Integer;
begin
  inherited MouseMove(Shift, X, Y);
  if ssLeft in Shift then
  begin
    MousePos.X := X + Left;
    MousePos.Y := Y + Top;
    if (MousePos.X <> FMousePos.X) and (FSlider.ClientWidth - Width - FSlider.FMarginHorz * 2 <> 0) then
    begin
      NewLeft := MousePos.X - FMousePos.X + Left;
      if FSlider.FMarginHorz > NewLeft then
        NewLeft := FSlider.FMarginHorz;
      if FSlider.ClientWidth - Width - FSlider.FMarginHorz < NewLeft then
        NewLeft := FSlider.ClientWidth - Width - FSlider.FMarginHorz;
      if NewLeft <> Left then
      begin
        FMousePos := MousePos;
        Left := NewLeft;
        FSlider.FPosition := FSlider.LeftToPosition(Left);
        FSlider.Change;
      end;
    end;
  end;
end;

// FUNCTION: MENU 0x00474cdc
// KEEP: TDaviSliderNeedle.Create(nil).Free;
procedure TDaviSliderNeedle.WMGetDlgCode(var Message: TWMGetDlgCode);
begin
  inherited;
  Inc(Message.Result, DLGC_WANTARROWS);
end;

{ TDaviGraphicSlider }

// FUNCTION: MENU 0x00474d08
constructor TDaviGraphicSlider.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FBackImage := TBitmap.Create;
  FNeedle := TDaviSliderNeedle.Create(Self);
  FNeedle.Parent := Self;
  FNeedle.Definition := FDefinition;
  FDelayTime := 250;
  FRepeatTime := 50;
  FLargeStep := 5;
  FMarginHorz := 5;
  FMarginVert := 5;
  Width := 200;
  Height := FNeedle.Height + 10;
end;

// FUNCTION: MENU 0x00474e10
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.StepDown(Step: Integer);
begin
  Position := FPosition - Step;
end;

// FUNCTION: MENU 0x00474e3c
destructor TDaviGraphicSlider.Destroy;
begin
  FNeedle.Free;
  FBackImage.Free;
  inherited Destroy;
end;

// FUNCTION: MENU 0x00474e8c
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.StepUp(Step: Integer);
begin
  Position := FPosition + Step;
end;

// FUNCTION: MENU 0x00474eb8
// KEEP: TDaviGraphicSlider.Create(nil).Free;
function TDaviGraphicSlider.LeftToPosition(X: Integer): Integer;
begin
  Result := 0;
  if ClientWidth - FNeedle.Width <> FMarginHorz * 2 then
    Result := (X - FMarginHorz) * (FMax - FMin) div (ClientWidth - FNeedle.Width - FMarginHorz * 2) + FMin;
end;

// FUNCTION: MENU 0x00474f88
// KEEP: TDaviGraphicSlider.Create(nil).Free;
function TDaviGraphicSlider.PositionToX(Value: Integer): Integer;
begin
  Result := 0;
  if FMax <> FMin then
    Result := (ClientWidth - FMarginHorz * 2) * (Value - FMin) div (FMax - FMin) + FMarginHorz;
end;

// Uses FPosition instead of Value; the only call passes FPosition.
// FUNCTION: MENU 0x00475024
// KEEP: TDaviGraphicSlider.Create(nil).Free;
function TDaviGraphicSlider.PositionToLeft(Value: Integer): Integer;
begin
  Result := FMarginHorz;
  if FMax <> FMin then
    Result := (ClientWidth - FNeedle.Width - FMarginHorz * 2) * (FPosition - FMin) div (FMax - FMin) + FMarginHorz;
end;

// FUNCTION: MENU 0x004750e4
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.Change;
begin
  if Assigned(FOnChange) then
    FOnChange(Self);
end;

// FUNCTION: MENU 0x00475110
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.KeyDown(var Key: Word; Shift: TShiftState);
begin
  inherited KeyDown(Key, Shift);
  case Key of
    VK_LEFT, VK_DOWN: StepDown(1);
    VK_RIGHT, VK_UP: StepUp(1);
    VK_PRIOR: StepUp(FLargeStep);
    VK_NEXT: StepDown(FLargeStep);
    VK_HOME: Position := FMax;
    VK_END: Position := FMin;
  end;
end;

// FUNCTION: MENU 0x004751d4
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  inherited MouseDown(Button, Shift, X, Y);
  if PositionToX(FPosition) > X then
  begin
    StepDown(FLargeStep);
    SetTimer(Handle, DelayTimer, FDelayTime, nil);
  end
  else
  begin
    StepUp(FLargeStep);
    SetTimer(Handle, DelayTimer, FDelayTime, nil);
  end;
end;

// FUNCTION: MENU 0x00475284
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.MouseUp(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  inherited MouseUp(Button, Shift, X, Y);
  KillTimer(Handle, DelayTimer);
  KillTimer(Handle, RepeatTimer);
end;

// FUNCTION: MENU 0x004752d0
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.Paint;
begin
  Canvas.Draw(0, 0, FBackImage);
end;

// FUNCTION: MENU 0x004752f8
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.PlaceNeedle;
begin
  FNeedle.Left := PositionToLeft(FPosition);
  FNeedle.Top := FMarginVert;
end;

// FUNCTION: MENU 0x0047533c
// KEEP: TDaviGraphicSlider(nil).BackImage := nil;
procedure TDaviGraphicSlider.SetBackImage(Value: TBitmap);
begin
  FBackImage.Assign(Value);
  Invalidate;
end;

// FUNCTION: MENU 0x00475368
// KEEP: TDaviGraphicSlider(nil).Definition := nil;
procedure TDaviGraphicSlider.SetDefinition(Value: TDaviGraphicDef);
begin
  FDefinition := Value;
  FNeedle.Definition := FDefinition;
end;

// FUNCTION: MENU 0x0047539c
// KEEP: TDaviGraphicSlider(nil).LargeStep := 0;
procedure TDaviGraphicSlider.SetLargeStep(Value: Integer);
begin
  FLargeStep := Value;
end;

// FUNCTION: MENU 0x004753b8
// KEEP: TDaviGraphicSlider(nil).MarginHorz := 0;
procedure TDaviGraphicSlider.SetMarginHorz(Value: Integer);
begin
  FMarginHorz := Value;
  PlaceNeedle;
end;

// FUNCTION: MENU 0x004753dc
// KEEP: TDaviGraphicSlider(nil).MarginVert := 0;
procedure TDaviGraphicSlider.SetMarginVert(Value: Integer);
begin
  FMarginVert := Value;
  PlaceNeedle;
end;

// FUNCTION: MENU 0x00475400
// KEEP: TDaviGraphicSlider(nil).Max := 0;
procedure TDaviGraphicSlider.SetMax(Value: Integer);
begin
  FMax := Value;
  PlaceNeedle;
end;

// FUNCTION: MENU 0x00475424
// KEEP: TDaviGraphicSlider(nil).Min := 0;
procedure TDaviGraphicSlider.SetMin(Value: Integer);
begin
  FMin := Value;
  PlaceNeedle;
end;

// FUNCTION: MENU 0x00475448
// KEEP: TDaviGraphicSlider(nil).Position := 0;
procedure TDaviGraphicSlider.SetPosition(Value: Integer);
begin
  if FPosition <> Value then
  begin
    FPosition := Value;
    if FPosition > FMax then
      FPosition := FMax;
    if FPosition < FMin then
      FPosition := FMin;
    PlaceNeedle;
    Change;
  end;
end;

// FUNCTION: MENU 0x004754d4
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.WMTimer(var Message: TWMTimer);
begin
  inherited;
  if Message.TimerID = DelayTimer then
  begin
    KillTimer(Handle, DelayTimer);
    SetTimer(Handle, RepeatTimer, FRepeatTime, nil);
    RepeatMouseDown;
  end;
  if Message.TimerID = RepeatTimer then
    RepeatMouseDown;
end;

// FUNCTION: MENU 0x00475548
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.RepeatMouseDown;
var
  MousePos: TPoint;
begin
  GetCursorPos(MousePos);
  MousePos := ScreenToClient(MousePos);
  if PtInRect(FNeedle.BoundsRect, MousePos) then
    KillTimer(Handle, RepeatTimer)
  else
    MouseDown(mbLeft, [ssLeft], MousePos.X, MousePos.Y);
end;

// FUNCTION: MENU 0x004755d0
// KEEP: TDaviGraphicSlider.Create(nil).Free;
procedure TDaviGraphicSlider.WMGetDlgCode(var Message: TWMGetDlgCode);
begin
  inherited;
  Inc(Message.Result, DLGC_WANTARROWS);
end;

end.

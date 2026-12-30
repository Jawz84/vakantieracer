// FOLDER: d:\entertainmentlib
// Shows a TDaviLinkedDIB. The names of the class and its published properties are in Menu.exe; the
// others are ours.
unit DaviImage;

interface

uses
  Windows, Classes, Graphics, Controls, DaviLinkedDIB;

type
  TDaviImage = class(TGraphicControl)
  private
    FCenter: Boolean;
    FLinkedDIB: TDaviLinkedDIB;
    FStretch: Boolean;
    FTransparent: Boolean;
    FTransparentColor: TColor;
  protected
    procedure Paint; override;
    procedure SetCenter(Value: Boolean); virtual;
    procedure SetLinkedDIB(Value: TDaviLinkedDIB); virtual;
    procedure SetStretch(Value: Boolean); virtual;
    procedure SetTransparent(Value: Boolean); virtual;
    procedure SetTransparentColor(Value: TColor); virtual;
    procedure DIBChanged(Sender: TObject); virtual;
    function GetDrawRect: TRect; virtual;
    function GetGraphic: TGraphic; virtual;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure Invalidate; override;
  published
    property Center: Boolean read FCenter write SetCenter default False;
    property LinkedDIB: TDaviLinkedDIB read FLinkedDIB write SetLinkedDIB;
    property Stretch: Boolean read FStretch write SetStretch default False;
    property TransparentColor: TColor read FTransparentColor write SetTransparentColor default clDefault;
    property Transparent: Boolean read FTransparent write SetTransparent;
    property Align;
    property Anchors;
    property Autosize;
    property DragCursor;
    property DragKind;
    property DragMode;
    property Enabled;
    property ParentShowHint;
    property ShowHint;
    property Visible;
    property OnClick;
    property OnContextPopup;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDock;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnStartDock;
    property OnStartDrag;
  end;

implementation

// FUNCTION: MENU 0x0046213c
constructor TDaviImage.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FLinkedDIB := TDaviLinkedDIB.Create(Self);
  FLinkedDIB.DIB.OnChange := DIBChanged;
  FTransparentColor := clDefault;
  Width := 64;
  Height := 64;
end;

// FUNCTION: MENU 0x004621e0
destructor TDaviImage.Destroy;
begin
  FLinkedDIB.Free;
  FLinkedDIB := nil;
  inherited Destroy;
end;

// FUNCTION: MENU 0x0046222c
// KEEP: TDaviImage.Create(nil).Free;
function TDaviImage.GetDrawRect: TRect;
begin
  if FStretch then
    Result := ClientRect
  else if FCenter then
    Result := Bounds((Width - FLinkedDIB.DIB.Width) div 2, (Height - FLinkedDIB.DIB.Height) div 2,
      FLinkedDIB.DIB.Width, FLinkedDIB.DIB.Height)
  else
    Result := Rect(0, 0, FLinkedDIB.DIB.Width, FLinkedDIB.DIB.Height);
end;

// Does nothing with TransparentColor.
// FUNCTION: MENU 0x0046230c
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.Paint;
var
  Graphic: TGraphic;
begin
  Graphic := GetGraphic;
  if Graphic <> nil then
  begin
    Graphic.Transparent := FTransparent;
    Canvas.StretchDraw(GetDrawRect, Graphic);
  end;
  if csDesigning in ComponentState then
    Canvas.DrawFocusRect(ClientRect);
end;

// FUNCTION: MENU 0x00462388
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.SetCenter(Value: Boolean);
begin
  if Value <> FCenter then
  begin
    FCenter := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x004623bc
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.SetLinkedDIB(Value: TDaviLinkedDIB);
begin
  FLinkedDIB.Assign(Value);
  Invalidate;
end;

// FUNCTION: MENU 0x004623e8
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.SetStretch(Value: Boolean);
begin
  if Value <> FStretch then
  begin
    FStretch := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x0046241c
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.SetTransparent(Value: Boolean);
begin
  if Value <> FTransparent then
  begin
    FTransparent := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00462450
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.SetTransparentColor(Value: TColor);
begin
  if Value <> FTransparentColor then
  begin
    FTransparentColor := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00462484
// KEEP: TDaviImage.Create(nil).Free;
procedure TDaviImage.DIBChanged(Sender: TObject);
begin
  Invalidate;
end;

// FUNCTION: MENU 0x0046249c
procedure TDaviImage.Invalidate;
begin
  if FTransparent or not EqualRect(GetDrawRect, ClientRect) then
    ControlStyle := ControlStyle - [csOpaque]
  else
    ControlStyle := ControlStyle + [csOpaque];
  inherited Invalidate;
end;

// FUNCTION: MENU 0x00462514
// KEEP: TDaviImage.Create(nil).Free;
function TDaviImage.GetGraphic: TGraphic;
begin
  Result := FLinkedDIB.DIB;
end;

end.

// FOLDER: d:\entertainmentlib
// A list with columns that a form draws cell by cell. The names of the class, its published properties
// and the event with its parameters are in Menu.exe; the others are ours.
unit DaviGraphicGrid;

interface

uses
  Windows, Classes, Graphics, Controls;

type
  TDaviHorzAlign = (haLeft, haCenter, haRight);
  TDaviVertAlign = (vaTop, vaCenter, vaBottom);

  TDaviDrawCellEvent = procedure(aCanvas: TCanvas; aRect: TRect; aSelected: Boolean;
    aCol, aRow: Integer) of object;

  TDaviGraphicGrid = class(TGraphicControl)
  private
    FColCount: Integer;
    FColWidths: TList;
    FRowCount: Integer;
    FRow: Integer;
    FBorderColor: TColor;
    FGridLineColor: TColor;
    FShowBorder: Boolean;
    FShowGridLines: Boolean;
    FRowHeight: Integer;
    FTopRow: Integer;
    FMouseTracking: Boolean;
    FFontHighlight: TFont;
    FFontHeader: TFont;
    FOnDrawCell: TDaviDrawCellEvent;
    procedure DrawBorder;
    procedure DrawRow(Index: Integer);
    procedure DrawCell(Rect: TRect; Selected: Boolean; Col, Row: Integer);
    function GetColWidths(Index: Integer): Integer;
    procedure SetBorderColor(Value: TColor);
    procedure SetColCount(Value: Integer);
    procedure SetColWidths(Index, Value: Integer);
    procedure SetGridLineColor(Value: TColor);
    procedure SetRow(Value: Integer);
    procedure SetRowCount(Value: Integer);
    procedure SetRowHeight(Value: Integer);
    procedure SetShowBorder(Value: Boolean);
    procedure SetShowGridLines(Value: Boolean);
    procedure SetTopRow(Value: Integer);
    function GetVisibleRowCount: Integer;
    procedure SetFontHeader(Value: TFont);
    procedure SetFontHighlight(Value: TFont);
    procedure InvalidateRow(Index: Integer);
  protected
    procedure MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
    procedure MouseMove(Shift: TShiftState; X, Y: Integer); override;
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure DrawCellText(const Text: string; var Rect: TRect; HorzAlign: TDaviHorzAlign;
      VertAlign: TDaviVertAlign);
    property ColWidths[Index: Integer]: Integer read GetColWidths write SetColWidths;
    property VisibleRowCount: Integer read GetVisibleRowCount;
  published
    property BorderColor: TColor read FBorderColor write SetBorderColor;
    property ColCount: Integer read FColCount write SetColCount;
    property FontHighlight: TFont read FFontHighlight write SetFontHighlight;
    property FontHeader: TFont read FFontHeader write SetFontHeader;
    property GridLineColor: TColor read FGridLineColor write SetGridLineColor;
    property MouseTracking: Boolean read FMouseTracking write FMouseTracking;
    property RowCount: Integer read FRowCount write SetRowCount;
    property Row: Integer read FRow write SetRow;
    property RowHeight: Integer read FRowHeight write SetRowHeight;
    property ShowBorder: Boolean read FShowBorder write SetShowBorder;
    property ShowGridLines: Boolean read FShowGridLines write SetShowGridLines;
    property TopRow: Integer read FTopRow write SetTopRow;
    property OnDrawCell: TDaviDrawCellEvent read FOnDrawCell write FOnDrawCell;
    property Align;
    property Cursor;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Font;
    property Height;
    property Hint;
    property Left;
    property Name;
    property ParentColor;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property Top;
    property Visible;
    property Width;
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnStartDrag;
  end;

implementation

const
  DefaultColWidth = 64;

// FUNCTION: MENU 0x004713f4
constructor TDaviGraphicGrid.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  Width := 100;
  Height := 100;
  FColCount := 5;
  FRowCount := 5;
  FRow := 0;
  FRowHeight := 24;
  FBorderColor := clSilver;
  FGridLineColor := clSilver;
  FShowBorder := True;
  FShowGridLines := True;
  FColWidths := TList.Create;
  FFontHighlight := TFont.Create;
  FFontHeader := TFont.Create;
end;

// FUNCTION: MENU 0x004714f4
destructor TDaviGraphicGrid.Destroy;
begin
  FColWidths.Free;
  FColWidths := nil;
  FFontHighlight.Free;
  FFontHighlight := nil;
  FFontHeader.Free;
  FFontHeader := nil;
  inherited Destroy;
end;

// FUNCTION: MENU 0x00471570
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.DrawBorder;
begin
  if FShowBorder then
  begin
    Canvas.Brush.Style := bsSolid;
    Canvas.Brush.Color := FBorderColor;
    Canvas.FrameRect(ClientRect);
  end;
end;

// FUNCTION: MENU 0x004715d4
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.DrawRow(Index: Integer);
var
  Col: Integer;
  Selected: Boolean;
  Rect: TRect;
begin
  Selected := Index = FRow;
  Rect := ClientRect;
  Rect.Top := (Index - FTopRow) * FRowHeight;
  Rect.Bottom := (Index - FTopRow + 1) * FRowHeight;
  if RectVisible(Canvas.Handle, Rect) then
  begin
    Col := 0;
    Rect.Left := 0;
    while Col < FColCount do
    begin
      Rect.Right := Rect.Left + ColWidths[Col];
      if FShowGridLines then
      begin
        Canvas.Pen.Color := FGridLineColor;
        Canvas.MoveTo(Rect.Left, Rect.Bottom);
        Canvas.LineTo(Rect.Right, Rect.Bottom);
        Canvas.LineTo(Rect.Right, Rect.Top - 1);
      end;
      DrawCell(Rect, Selected, Col, Index);
      Rect.Left := Rect.Right;
      Inc(Col);
    end;
  end;
end;

// FUNCTION: MENU 0x00471744
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.DrawCell(Rect: TRect; Selected: Boolean; Col, Row: Integer);
begin
  if Assigned(FOnDrawCell) then
    FOnDrawCell(Canvas, Rect, Selected, Col, Row);
end;

// FUNCTION: MENU 0x004717a0
// KEEP: TDaviGraphicGrid(nil).ColWidths[0];
function TDaviGraphicGrid.GetColWidths(Index: Integer): Integer;
begin
  if (Index < 0) or (FColWidths.Count <= Index) then
    Result := DefaultColWidth
  else
    Result := Integer(FColWidths[Index]);
end;

// FUNCTION: MENU 0x004717e8
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  if ssLeft in Shift then
    Row := Y div FRowHeight + FTopRow;
  inherited MouseDown(Button, Shift, X, Y);
end;

// FUNCTION: MENU 0x00471844
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.MouseMove(Shift: TShiftState; X, Y: Integer);
begin
  if (PtInRect(ClientRect, Point(X, Y)) or FMouseTracking) and (ssLeft in Shift) then
    Row := Y div FRowHeight + FTopRow;
  inherited MouseMove(Shift, X, Y);
end;

// FUNCTION: MENU 0x004718d4
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.Paint;
var
  Index: Integer;
begin
  DrawBorder;
  Canvas.Font := Font;
  Index := FTopRow;
  while (Index < FRowCount) and (FTopRow + VisibleRowCount > Index) do
  begin
    DrawRow(Index);
    Inc(Index);
  end;
end;

// FUNCTION: MENU 0x0047194c
// KEEP: TDaviGraphicGrid(nil).BorderColor := 0;
procedure TDaviGraphicGrid.SetBorderColor(Value: TColor);
begin
  FBorderColor := Value;
  Invalidate;
end;

// Adds one width too many.
// FUNCTION: MENU 0x00471970
// KEEP: TDaviGraphicGrid(nil).ColCount := 0;
procedure TDaviGraphicGrid.SetColCount(Value: Integer);
var
  I: Integer;
begin
  FColCount := Value;
  for I := FColWidths.Count to FColCount do
    FColWidths.Add(Pointer(DefaultColWidth));
  Invalidate;
end;

// FUNCTION: MENU 0x004719d0
// KEEP: TDaviGraphicGrid(nil).ColWidths[0] := 0;
procedure TDaviGraphicGrid.SetColWidths(Index, Value: Integer);
begin
  FColWidths[Index] := Pointer(Value);
end;

// FUNCTION: MENU 0x004719f8
// KEEP: TDaviGraphicGrid(nil).GridLineColor := 0;
procedure TDaviGraphicGrid.SetGridLineColor(Value: TColor);
begin
  FGridLineColor := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x00471a1c
// KEEP: TDaviGraphicGrid(nil).Row := 0;
procedure TDaviGraphicGrid.SetRow(Value: Integer);
begin
  if (Value >= 0) and (Value < FRowCount) and (Value <> FRow) then
  begin
    InvalidateRow(FRow);
    FRow := Value;
    InvalidateRow(FRow);
  end;
end;

// FUNCTION: MENU 0x00471a7c
// KEEP: TDaviGraphicGrid(nil).RowCount := 0;
procedure TDaviGraphicGrid.SetRowCount(Value: Integer);
begin
  FRowCount := Value;
  if FRow >= FRowCount then
    FRow := FRowCount - 1;
  Invalidate;
end;

// FUNCTION: MENU 0x00471ad0
// KEEP: TDaviGraphicGrid(nil).RowHeight := 0;
procedure TDaviGraphicGrid.SetRowHeight(Value: Integer);
begin
  FRowHeight := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x00471af4
// KEEP: TDaviGraphicGrid(nil).ShowBorder := False;
procedure TDaviGraphicGrid.SetShowBorder(Value: Boolean);
begin
  FShowBorder := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x00471b18
// KEEP: TDaviGraphicGrid(nil).ShowGridLines := False;
procedure TDaviGraphicGrid.SetShowGridLines(Value: Boolean);
begin
  FShowGridLines := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x00471b3c
// KEEP: TDaviGraphicGrid(nil).TopRow := 0;
procedure TDaviGraphicGrid.SetTopRow(Value: Integer);
begin
  if (Value >= 0) and (Value < FRowCount) and (FTopRow <> Value) then
  begin
    FTopRow := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00471b84
procedure TDaviGraphicGrid.DrawCellText(const Text: string; var Rect: TRect; HorzAlign: TDaviHorzAlign;
  VertAlign: TDaviVertAlign);
var
  Flags: Integer;
begin
  Flags := DT_SINGLELINE;
  case HorzAlign of
    haLeft: Flags := Flags or DT_LEFT;
    haCenter: Flags := Flags or DT_CENTER;
    haRight: Flags := Flags or DT_RIGHT;
  end;
  case VertAlign of
    vaTop: Flags := Flags or DT_TOP;
    vaCenter: Flags := Flags or DT_VCENTER;
    vaBottom: Flags := Flags or DT_BOTTOM;
  end;
  Canvas.Brush.Style := bsClear;
  DrawText(Canvas.Handle, PChar(Text), -1, Rect, Flags);
end;

// FUNCTION: MENU 0x00471c24
// KEEP: TDaviGraphicGrid(nil).VisibleRowCount;
function TDaviGraphicGrid.GetVisibleRowCount: Integer;
begin
  Result := ClientHeight div FRowHeight;
end;

// FUNCTION: MENU 0x00471c4c
// KEEP: TDaviGraphicGrid(nil).FontHeader := nil;
procedure TDaviGraphicGrid.SetFontHeader(Value: TFont);
begin
  FFontHeader.Assign(Value);
  Invalidate;
end;

// FUNCTION: MENU 0x00471c78
// KEEP: TDaviGraphicGrid(nil).FontHighlight := nil;
procedure TDaviGraphicGrid.SetFontHighlight(Value: TFont);
begin
  FFontHighlight.Assign(Value);
  Invalidate;
end;

// FUNCTION: MENU 0x00471ca4
// KEEP: TDaviGraphicGrid.Create(nil).Free;
procedure TDaviGraphicGrid.InvalidateRow(Index: Integer);
var
  Rect: TRect;
begin
  Rect := ClientRect;
  Rect.Top := (Index - FTopRow) * FRowHeight - 1;
  Rect.Bottom := (Index - FTopRow + 1) * FRowHeight;
  OffsetRect(Rect, Left, Top);
  InvalidateRect(Parent.Handle, @Rect, False);
end;

end.

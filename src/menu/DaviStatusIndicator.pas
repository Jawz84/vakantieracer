// A bar of three colors: up to Position, the change Delta from there, and the rest.
// The names of the unit, the class and the published properties are in Menu.exe; the others are ours.
unit DaviStatusIndicator;

interface

uses
  Classes, Graphics, Controls;

type
  TDaviStatusIndicator = class(TGraphicControl)
  private
    FDelta: Integer;
    FMin: Integer;
    FPosition: Integer;
    FMax: Integer;
    FDeltaColor: TColor;
    FBackColor: TColor;
    procedure SetBackColor(Value: TColor);
    procedure SetDelta(Value: Integer);
    procedure SetDeltaColor(Value: TColor);
    procedure SetMax(Value: Integer);
    procedure SetMin(Value: Integer);
    procedure SetPosition(Value: Integer);
  protected
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property BackColor: TColor read FBackColor write SetBackColor;
    property Color;
    property DeltaColor: TColor read FDeltaColor write SetDeltaColor;
    property Min: Integer read FMin write SetMin;
    property Max: Integer read FMax write SetMax;
    property Position: Integer read FPosition write SetPosition;
    property Delta: Integer read FDelta write SetDelta;
  end;

implementation

// FUNCTION: MENU 0x00471f98
constructor TDaviStatusIndicator.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  BackColor := clBlack;
  Color := clGreen;
  DeltaColor := clBlue;
  Min := 0;
  Max := 100;
  Position := 0;
  Delta := 0;
  Width := 100;
  Height := 10;
end;

// FUNCTION: MENU 0x00472048
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.Paint;
var
  PositionWidth, DeltaWidth: Integer;
begin
  PositionWidth := 0;
  DeltaWidth := 0;
  if FMax > FMin then
  begin
    PositionWidth := (FPosition - FMin) * Width div (FMax - FMin);
    DeltaWidth := Width * FDelta div (FMax - FMin);
  end;
  if DeltaWidth > 0 then
  begin
    Canvas.Brush.Color := Color;
    Canvas.FillRect(Rect(0, 0, PositionWidth, Height));
    Canvas.Brush.Color := FDeltaColor;
    Canvas.FillRect(Rect(PositionWidth, 0, PositionWidth + DeltaWidth, Height));
    Canvas.Brush.Color := FBackColor;
    Canvas.FillRect(Rect(PositionWidth + DeltaWidth, 0, Width, Height));
  end
  else
  begin
    Canvas.Brush.Color := Color;
    Canvas.FillRect(Rect(0, 0, PositionWidth + DeltaWidth, Height));
    Canvas.Brush.Color := FDeltaColor;
    Canvas.FillRect(Rect(PositionWidth + DeltaWidth, 0, PositionWidth, Height));
    Canvas.Brush.Color := FBackColor;
    Canvas.FillRect(Rect(PositionWidth, 0, Width, Height));
  end;
end;

// FUNCTION: MENU 0x004722b8
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetBackColor(Value: TColor);
begin
  FBackColor := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x004722dc
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetDelta(Value: Integer);
begin
  if FDelta <> Value then
  begin
    FDelta := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00472310
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetDeltaColor(Value: TColor);
begin
  FDeltaColor := Value;
  Invalidate;
end;

// FUNCTION: MENU 0x00472334
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetMax(Value: Integer);
begin
  if FMax <> Value then
  begin
    FMax := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x00472368
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetMin(Value: Integer);
begin
  if FMin <> Value then
  begin
    FMin := Value;
    Invalidate;
  end;
end;

// FUNCTION: MENU 0x0047239c
// KEEP: TDaviStatusIndicator.Create(nil).Free;
procedure TDaviStatusIndicator.SetPosition(Value: Integer);
begin
  if FPosition <> Value then
  begin
    FPosition := Value;
    Invalidate;
  end;
end;

end.

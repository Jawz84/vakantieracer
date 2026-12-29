// FOLDER: d:\entertainmentlib
// A hint with the picture and the font of a graphic definition.
// The names of the unit and the class are in Menu.exe; the names of the fields are ours.
unit DaviGraphicHint;

interface

uses
  Windows, Messages, Classes, Graphics, Controls;

type
  TDaviGraphicHintWindow = class(THintWindow)
  private
    FGraphic: TGraphic;
    FHintFont: TFont;
    procedure WMNCPaint(var Message: TMessage); message WM_NCPAINT;
  protected
    procedure Paint; override;
  public
    procedure ActivateHintData(Rect: TRect; const AHint: string; AData: Pointer); override;
    function CalcHintRect(MaxWidth: Integer; const AHint: string; AData: Pointer): TRect; override;
  end;

implementation

uses
  DaviGraphicDefinition;










































// FUNCTION: MENU 0x004608dc
procedure TDaviGraphicHintWindow.ActivateHintData(Rect: TRect; const AHint: string; AData: Pointer);
var
  Definition: TDaviGraphicDef;
begin
  Assert(AData <> nil);
  Assert(TObject(AData) is TDaviGraphicDef);
  Definition := AData;
  FGraphic := Definition.GetGraphicOrUp(Ord(gsHint));
  FHintFont := Definition.HintFont;
  inherited ActivateHintData(Rect, AHint, AData);
end;








// FUNCTION: MENU 0x004609cc
function TDaviGraphicHintWindow.CalcHintRect(MaxWidth: Integer; const AHint: string; AData: Pointer): TRect;
var
  Definition: TDaviGraphicDef;
begin
  Assert(AData <> nil);
  Assert(TObject(AData) is TDaviGraphicDef);
  Definition := AData;
  Result := Rect(0, 0, MaxWidth, Definition.GetGraphicOrUp(Ord(gsHint)).Height - 1);
  Canvas.Font.Assign(Definition.HintFont);
  DrawText(Canvas.Handle, PChar(AHint), -1, Result, DT_CALCRECT or DT_LEFT or DT_WORDBREAK or DT_NOPREFIX or
    DrawTextBiDiModeFlagsReadingOnly);
  Inc(Result.Right, 6);
  Result.Bottom := Result.Top + Definition.GetGraphicOrUp(Ord(gsHint)).Height - 1;
  Dec(Result.Bottom);
end;

// DT_VCENTER does nothing here: it only works together with DT_SINGLELINE.
// FUNCTION: MENU 0x00460b3c
// KEEP: P := Pointer(TDaviGraphicHintWindow);
procedure TDaviGraphicHintWindow.Paint;
var
  R: TRect;
begin
  Canvas.Draw(0, 0, FGraphic);
  R := ClientRect;
  Inc(R.Left, 2);
  Canvas.Font.Assign(FHintFont);
  DrawText(Canvas.Handle, PChar(Caption), -1, R, DT_LEFT or DT_VCENTER or DT_WORDBREAK or DT_NOPREFIX or
    DrawTextBiDiModeFlagsReadingOnly);
end;

// Does nothing, so the window has no border
// FUNCTION: MENU 0x00460c0c
// KEEP: P := Pointer(TDaviGraphicHintWindow);
procedure TDaviGraphicHintWindow.WMNCPaint(var Message: TMessage);
begin
end;

end.

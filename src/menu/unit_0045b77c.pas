// Draws a picture without the parts that have the transparent color.
// The name of the unit is not known, so it has its address. The name of the routine is ours.
unit unit_0045b77c;

interface

uses
  Windows, Graphics, DIB;

procedure DrawTransparent(Canvas: TCanvas; Rect: TRect; DIB: TDIB; TransparentColor: TColor);

implementation

// FUNCTION: MENU 0x0045b77c
procedure DrawTransparent(Canvas: TCanvas; Rect: TRect; DIB: TDIB; TransparentColor: TColor);
var
  Bitmap: TBitmap;
begin
  Bitmap := TBitmap.Create;
  try
    Bitmap.Width := DIB.Width;
    Bitmap.Height := DIB.Height;
    BitBlt(Bitmap.Canvas.Handle, 0, 0, Bitmap.Width, Bitmap.Height, DIB.Canvas.Handle, 0, 0, SRCCOPY);
    Bitmap.Transparent := True;
    Bitmap.TransparentColor := TransparentColor;
    Canvas.StretchDraw(Rect, Bitmap);
  finally
    Bitmap.Free;
  end;
end;

end.

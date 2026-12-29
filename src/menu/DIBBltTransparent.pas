// Draws a picture without the parts that have the transparent color.
// The name of the unit is in Menu.exe; the names of the routines are ours.
unit DIBBltTransparent;

interface

uses
  Windows, Graphics, DIB;

procedure DrawTransparentDIB(Canvas: TCanvas; DIB: TDIB; TransparentColor: TColor; Rect: TRect);
procedure DrawMaskedDIB(Canvas: TCanvas; DIB: TDIB; TransparentColor: TColor; Rect: TRect);

implementation

// With clDefault, the color is white when the picture is transparent, else that of its bottom left pixel.
// Bug in the original: Pixels gives the raw value of the pixel, which is not a color with 8, 16 or 32 bits.
// FUNCTION: MENU 0x004605e8
procedure DrawTransparentDIB(Canvas: TCanvas; DIB: TDIB; TransparentColor: TColor; Rect: TRect);
begin
  if TransparentColor = clDefault then
    if DIB.Transparent then
      TransparentColor := ColorToRGB(clWhite)
    else
      TransparentColor := DIB.Pixels[0, DIB.Height - 1]
  else
    TransparentColor := ColorToRGB(TransparentColor);
  DrawMaskedDIB(Canvas, DIB, TransparentColor, Rect);
end;

// FUNCTION: MENU 0x0046067c
procedure DrawMaskedDIB(Canvas: TCanvas; DIB: TDIB; TransparentColor: TColor; Rect: TRect);
var
  Bitmap: TBitmap;
begin
  Bitmap := TBitmap.Create;
  try
    Bitmap.Width := DIB.Width;
    Bitmap.Height := DIB.Height;
    Bitmap.Canvas.Draw(0, 0, DIB);
    Bitmap.Transparent := True;
    Bitmap.TransparentColor := TransparentColor;
    Canvas.StretchDraw(Rect, Bitmap);
  finally
    Bitmap.Free;
  end;
end;

end.

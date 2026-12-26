// FOLDER: d:\entertainmentlib
// DECLARATIONS ONLY: this unit is not written yet. It has what the finished units need from it.
// The names of the class and its published properties are in Menu.exe.
unit DaviImage;

interface

uses
  Controls, DaviLinkedDIB;

type
  TDaviImage = class(TGraphicControl)
  private
    FCenter: Boolean;
    FLinkedDIB: TDaviLinkedDIB;
  published
    property LinkedDIB: TDaviLinkedDIB read FLinkedDIB;
  end;

implementation

end.

// FOLDER: d:\entertainmentlib
// DECLARATIONS ONLY: this unit is not written yet. It has what the finished units need from it.
// The names of the class, its published properties and the two events are in Menu.exe. The names of
// the states are ours, after the properties UpLink to DisabledLink, which have the numbers 0 to 4.
unit DaviGraphicDefinition;

interface

uses
  Windows, Classes, Graphics, StdCtrls, DaviLinkedDIB;

type
  TDaviGraphicState = (gsUp, gsDown, gsFocused, gsHovered, gsDisabled);

  TGetCaptionRectEvent = function(aSender: TObject; aState: TDaviGraphicState): TRect of object;
  TButtonStateChange = procedure(aSender: TObject; aButton: TButtonControl;
    aOldState, aNewState: TDaviGraphicState) of object;

  TDaviGraphicDef = class(TComponent)
  private
    FLinks: array[0..6] of TDaviLinkedDIB;
    FRegion: HRGN;
    FWidth: Integer;
    FHeight: Integer;
    FUnk4C: TList;
    FHintFont: TFont;
    FOnGetCaptionRect: TGetCaptionRectEvent;
    FOnButtonStateChange: TButtonStateChange;
  published
    property Width: Integer read FWidth write FWidth;
    property Height: Integer read FHeight write FHeight;
    property OnGetCaptionRect: TGetCaptionRectEvent read FOnGetCaptionRect write FOnGetCaptionRect;
    property OnButtonStateChange: TButtonStateChange read FOnButtonStateChange write FOnButtonStateChange;
  end;

implementation

end.

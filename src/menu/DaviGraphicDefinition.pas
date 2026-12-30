// FOLDER: d:\entertainmentlib
// The pictures of a button in each state. Several buttons can use one definition.
// The names of the unit, the class, its published properties, the types of the two events, their parameters
// and TDaviGraphicState are in Menu.exe; the others are ours.
// The states have the names of the properties UpLink to HintLink, which have the numbers 0 to 6.
unit DaviGraphicDefinition;

interface

uses
  Windows, Messages, Classes, Graphics, Controls, StdCtrls, DaviLinkedDIB;

const
  // Messages to the buttons that use a definition
  WM_DEFREDRAW = WM_USER + $4000;
  WM_DEFRESIZE = WM_USER + $4001;
  WM_DEFREMOVE = WM_USER + $4002;
  WM_DEFDESTROY = WM_USER + $4003;

type
  TDaviGraphicState = (gsUp, gsDown, gsFocused, gsHovered, gsDisabled, gsRegion, gsHint);

  TGetCaptionRectEvent = function(aSender: TObject; aState: TDaviGraphicState): TRect of object;
  TButtonStateChange = procedure(aSender: TObject; aButton: TButtonControl;
    aOldState, aNewState: TDaviGraphicState) of object;

  TDaviGraphicDef = class(TComponent)
  private
    FLinks: array[TDaviGraphicState] of TDaviLinkedDIB;
    FRegion: HRGN;
    FWidth: Integer;
    FHeight: Integer;
    FControls: TList;
    FHintFont: TFont;
    FOnGetCaptionRect: TGetCaptionRectEvent;
    FOnButtonStateChange: TButtonStateChange;
    function GetLink(Index: Integer): TDaviLinkedDIB;
    procedure SetLink(Index: Integer; Value: TDaviLinkedDIB);
    procedure SetHintFont(Value: TFont);
    procedure GraphicChanged(Sender: TObject);
    procedure RegionChanged(Sender: TObject);
    procedure NotifyControls(Msg: Cardinal);
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    function GetGraphicOrUp(Index: Integer): TGraphic;
    procedure ButtonStateChange(Button: TButtonControl; OldState, NewState: TDaviGraphicState);
    function GetCaptionRect(State: TDaviGraphicState): TRect;
    function GetGraphic(State: TDaviGraphicState): TGraphic;
    procedure AddControl(Control: TControl);
    procedure RemoveControl(Control: TControl);
    property Region: HRGN read FRegion;
  published
    property UpLink: TDaviLinkedDIB index 0 read GetLink write SetLink;
    property DownLink: TDaviLinkedDIB index 1 read GetLink write SetLink;
    property FocusedLink: TDaviLinkedDIB index 2 read GetLink write SetLink;
    property HoveredLink: TDaviLinkedDIB index 3 read GetLink write SetLink;
    property DisabledLink: TDaviLinkedDIB index 4 read GetLink write SetLink;
    property RegionLink: TDaviLinkedDIB index 5 read GetLink write SetLink;
    property HintLink: TDaviLinkedDIB index 6 read GetLink write SetLink;
    property Width: Integer read FWidth write FWidth;
    property Height: Integer read FHeight write FHeight;
    property HintFont: TFont read FHintFont write SetHintFont;
    property OnGetCaptionRect: TGetCaptionRectEvent read FOnGetCaptionRect write FOnGetCaptionRect;
    property OnButtonStateChange: TButtonStateChange read FOnButtonStateChange write FOnButtonStateChange;
  end;

implementation

uses
  SysUtils, DIB;

// The part of a picture that does not have this color
// FUNCTION: MENU 0x0045ff48
// KEEP: P := Pointer(TDaviGraphicDef);
function CreateRegion(DIB: TDIB; TransparentColor: TColor): HRGN;
var
  Start, X, Y: Integer;
  Color: TColorRef;

  // FUNCTION: MENU 0x0045fee4
  // KEEP: P := Pointer(TDaviGraphicDef);
  procedure AddRect(Left, Top, Right, Bottom: Integer);
  var
    Rgn: HRGN;
  begin
    Rgn := CreateRectRgn(Left, Top, Right, Bottom);
    if Result = 0 then
      Result := Rgn
    else
    begin
      CombineRgn(Result, Result, Rgn, RGN_OR);
      DeleteObject(Rgn);
    end;
  end;

begin
  Result := 0;
  if DIB <> nil then
  begin
    Color := TransparentColor and $FFFFFF;
    for Y := 0 to DIB.Height - 1 do
    begin
      X := 0;
      while X < DIB.Width do
        if TColorRef(DIB.Canvas.Pixels[X, Y]) and $FFFFFF <> Color then
        begin
          Start := X;
          repeat
            Inc(X);
          until (X >= DIB.Width) or (TColorRef(DIB.Canvas.Pixels[X, Y]) and $FFFFFF = Color);
          AddRect(Start, Y, X, Y + 1);
        end
        else
          repeat
            Inc(X);
          until (X >= DIB.Width) or (TColorRef(DIB.Canvas.Pixels[X, Y]) and $FFFFFF <> Color);
    end;
  end;
end;

// FUNCTION: MENU 0x00460078
constructor TDaviGraphicDef.Create(AOwner: TComponent);
var
  State: TDaviGraphicState;
begin
  inherited Create(AOwner);
  for State := Low(State) to High(State) do
  begin
    FLinks[State] := TDaviLinkedDIB.Create(Self);
    if State <> gsRegion then
      FLinks[State].DIB.OnChange := GraphicChanged
    else
      FLinks[State].DIB.OnChange := RegionChanged;
  end;
  FControls := TList.Create;
  FWidth := 104;
  FHeight := 24;
  FRegion := 0;
  FHintFont := TFont.Create;
end;

// FUNCTION: MENU 0x00460168
destructor TDaviGraphicDef.Destroy;
var
  State: TDaviGraphicState;
begin
  NotifyControls(WM_DEFDESTROY);
  FreeAndNil(FHintFont);
  for State := Low(State) to High(State) do
  begin
    FLinks[State].Free;
    FLinks[State] := nil;
  end;
  if FRegion <> 0 then
  begin
    DeleteObject(FRegion);
    FRegion := 0;
  end;
  FControls.Free;
  inherited Destroy;
end;






































































































// FUNCTION: MENU 0x00460208
// KEEP: TDaviGraphicDef(nil).UpLink;
function TDaviGraphicDef.GetLink(Index: Integer): TDaviLinkedDIB;
begin
  Assert(Index in [Ord(Low(TDaviGraphicState))..Ord(High(TDaviGraphicState))]);
  Result := FLinks[TDaviGraphicState(Index)];
end;

// FUNCTION: MENU 0x0046029c
// KEEP: TDaviGraphicDef(nil).UpLink := nil;
procedure TDaviGraphicDef.SetLink(Index: Integer; Value: TDaviLinkedDIB);
begin
  GetLink(Index).Assign(Value);
  if Index = Ord(gsRegion) then
    NotifyControls(WM_DEFRESIZE)
  else
    NotifyControls(WM_DEFREDRAW);
end;

// The up picture when there is none for this number
// FUNCTION: MENU 0x004602e4
function TDaviGraphicDef.GetGraphicOrUp(Index: Integer): TGraphic;
begin
  Result := GetLink(Index).DIB;
  if Result.Empty then
    Result := GetLink(Ord(gsUp)).DIB;
end;

// FUNCTION: MENU 0x00460324
// KEEP: P := Pointer(TDaviGraphicDef);
procedure TDaviGraphicDef.GraphicChanged(Sender: TObject);
begin
  NotifyControls(WM_DEFREDRAW);
end;

// FUNCTION: MENU 0x00460344
// KEEP: P := Pointer(TDaviGraphicDef);
procedure TDaviGraphicDef.RegionChanged(Sender: TObject);
var
  Graphic: TDIB;
begin
  if FRegion <> 0 then
  begin
    DeleteObject(FRegion);
    FRegion := 0;
  end;
  Graphic := GetGraphic(gsRegion) as TDIB;
  if (Graphic <> nil) and not Graphic.Empty then
  begin
    FRegion := CreateRegion(Graphic, clBlack);
    FWidth := Graphic.Width;
    FHeight := Graphic.Height;
  end;
  NotifyControls(WM_DEFRESIZE);
end;

// FUNCTION: MENU 0x004603d4
// KEEP: P := Pointer(TDaviGraphicDef);
procedure TDaviGraphicDef.NotifyControls(Msg: Cardinal);
var
  I: Integer;
begin
  for I := FControls.Count - 1 downto 0 do
    TControl(FControls[I]).Perform(Msg, 0, 0);
end;

// FUNCTION: MENU 0x00460424
procedure TDaviGraphicDef.ButtonStateChange(Button: TButtonControl; OldState, NewState: TDaviGraphicState);
begin
  if Assigned(FOnButtonStateChange) then
    FOnButtonStateChange(Self, Button, OldState, NewState);
end;

// FUNCTION: MENU 0x0046045c
function TDaviGraphicDef.GetCaptionRect(State: TDaviGraphicState): TRect;
begin
  Result := Rect(0, 0, GetGraphic(State).Width, GetGraphic(State).Height);
  if Assigned(FOnGetCaptionRect) then
    Result := FOnGetCaptionRect(Self, State);
end;

// FUNCTION: MENU 0x004604c0
function TDaviGraphicDef.GetGraphic(State: TDaviGraphicState): TGraphic;
begin
  Result := FLinks[State].DIB;
end;

// FUNCTION: MENU 0x004604e8
procedure TDaviGraphicDef.AddControl(Control: TControl);
begin
  if FControls.IndexOf(Control) = -1 then
  begin
    FControls.Add(Control);
    Control.Perform(WM_DEFREDRAW, 0, 0);
    Control.Perform(WM_DEFRESIZE, 0, 0);
  end;
end;

// FUNCTION: MENU 0x0046053c
procedure TDaviGraphicDef.RemoveControl(Control: TControl);
var
  Index: Integer;
begin
  Index := FControls.IndexOf(Control);
  if Index <> -1 then
  begin
    FControls.Delete(Index);
    Control.Perform(WM_DEFREMOVE, 0, 0);
  end;
end;

// FUNCTION: MENU 0x00460584
// KEEP: TDaviGraphicDef(nil).HintFont := nil;
procedure TDaviGraphicDef.SetHintFont(Value: TFont);
begin
  FHintFont.Assign(Value);
  NotifyControls(WM_DEFREDRAW);
end;

end.

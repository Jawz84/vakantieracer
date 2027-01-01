// A picture whose frames are next to each other in one bitmap.
// The names of the class, NumberOfFrames and FramesPerSecond are in Menu.exe; the others are ours.
unit RacerAnimatedImage;

interface

uses
  Windows, Classes, Graphics, Contnrs, ExtCtrls, DaviImage;

type
  TRacerAnimatedImage = class(TDaviImage)
  private
    FNumberOfFrames: Word;
    FFramesPerSecond: Word;
    FCurrentFrame: Word;
    FFrames: TObjectList;
    FTimer: TTimer;
  protected
    procedure DIBChanged(Sender: TObject); override;
    function GetDrawRect: TRect; override;
    function GetGraphic: TGraphic; override;
    procedure NextFrame(Sender: TObject); virtual;
    procedure SetNumberOfFrames(Value: Word); virtual;
    procedure SetFramesPerSecond(Value: Word); virtual;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    property CurrentFrame: Word read FCurrentFrame write FCurrentFrame;
  published
    property NumberOfFrames: Word read FNumberOfFrames write SetNumberOfFrames;
    property FramesPerSecond: Word read FFramesPerSecond write SetFramesPerSecond;
  end;

implementation

uses
  SysUtils, DIB;

// Cuts the bitmap into its frames. Not written here: its assertions store the folder d:\avak\components,
// which tools/delphi/compare.py does not know.
// STUB: MENU 0x0046ffa4
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure SplitFrames(DIB: TDIB; Count: Word; Frames: TObjectList);
begin
end;

// FUNCTION: MENU 0x00470160
constructor TRacerAnimatedImage.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FFrames := TObjectList.Create;
  FTimer := TTimer.Create(nil);
end;

// FUNCTION: MENU 0x004701d4
destructor TRacerAnimatedImage.Destroy;
begin
  FreeAndNil(FTimer);
  FreeAndNil(FFrames);
  inherited Destroy;
end;

// FUNCTION: MENU 0x00470220
// KEEP: TRacerAnimatedImage.Create(nil).Free;
function TRacerAnimatedImage.GetGraphic: TGraphic;
begin
  if FCurrentFrame < FNumberOfFrames then
  begin
    if FFrames.Count <> FNumberOfFrames then
      SplitFrames(LinkedDIB.DIB, FNumberOfFrames, FFrames);
    Result := FFrames[FCurrentFrame] as TGraphic;
  end
  else
    Result := inherited GetGraphic;
end;

// FUNCTION: MENU 0x004702b8
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.NextFrame(Sender: TObject);
begin
  Inc(FCurrentFrame);
  if FCurrentFrame >= FNumberOfFrames then
    FCurrentFrame := 0;
  Invalidate;
end;

// FUNCTION: MENU 0x00470304
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.SetFramesPerSecond(Value: Word);
begin
  if FFramesPerSecond <> Value then
  begin
    FFramesPerSecond := Value;
    if FFramesPerSecond <> 0 then
    begin
      FTimer.Interval := 1000 div FFramesPerSecond;
      FTimer.OnTimer := NextFrame;
      FTimer.Enabled := True;
    end;
  end;
end;

// FUNCTION: MENU 0x00470394
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.SetNumberOfFrames(Value: Word);
begin
  if FNumberOfFrames <> Value then
  begin
    FNumberOfFrames := Value;
    FFrames.Clear;
  end;
end;

// Divides the top by the number of frames as well, which is only right when it is 0.
// FUNCTION: MENU 0x004703d4
// KEEP: TRacerAnimatedImage.Create(nil).Free;
function TRacerAnimatedImage.GetDrawRect: TRect;
begin
  Result := inherited GetDrawRect;
  if not Stretch and (FNumberOfFrames > 0) then
  begin
    Result.Left := Result.Left div FNumberOfFrames;
    Result.Top := Result.Top div FNumberOfFrames;
    Result.Right := Result.Right div FNumberOfFrames;
  end;
end;

// FUNCTION: MENU 0x00470458
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.DIBChanged(Sender: TObject);
begin
  inherited DIBChanged(Sender);
  FFrames.Clear;
end;

end.

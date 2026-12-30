// DECLARATIONS ONLY: this unit is not written yet. It has what the finished units need from it.
// The names of the class, NumberOfFrames and FramesPerSecond are in Menu.exe; the others are ours.
unit RacerAnimatedImage;

interface

uses
  Classes, DaviImage;

type
  TRacerAnimatedImage = class(TDaviImage)
  private
    FNumberOfFrames: Word;
    FFramesPerSecond: Word;
    FCurrentFrame: Word;
  protected
    // Only here for its place among the virtual methods
    procedure NextFrame(Sender: TObject); virtual;
    procedure SetNumberOfFrames(Value: Word); virtual;
    procedure SetFramesPerSecond(Value: Word); virtual;
  public
    constructor Create(AOwner: TComponent); override;
    property CurrentFrame: Word read FCurrentFrame write FCurrentFrame;
  published
    property NumberOfFrames: Word read FNumberOfFrames write SetNumberOfFrames;
    property FramesPerSecond: Word read FFramesPerSecond write SetFramesPerSecond;
  end;

implementation

// STUB: MENU 0x00470160
constructor TRacerAnimatedImage.Create(AOwner: TComponent);
begin
end;

// STUB: MENU 0x004702b8
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.NextFrame(Sender: TObject);
begin
end;

// STUB: MENU 0x00470304
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.SetFramesPerSecond(Value: Word);
begin
end;

// STUB: MENU 0x00470394
// KEEP: TRacerAnimatedImage.Create(nil).Free;
procedure TRacerAnimatedImage.SetNumberOfFrames(Value: Word);
begin
end;

end.

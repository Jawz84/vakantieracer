// The picture after a track that the player qualified on. A click or the timer goes on to the track screen.
// The names of the unit, the class, its component and the event handlers are in Menu.exe; HasBulbs is ours.
unit FormTrackIntro;

interface

uses
  ExtCtrls, BaseForm;

type
  TfrmTrackIntro = class(TGameMenuScreen)
    timClose: TTimer;
    procedure imgBackGroundClick(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure timCloseTimer(Sender: TObject);
  public
    function HasBulbs: Boolean; override;
  end;

implementation

uses
  MenuSoundUtils, FormTrack;

// FUNCTION: MENU 0x0048984c
procedure TfrmTrackIntro.imgBackGroundClick(Sender: TObject);
begin
  ShowScreen(TfrmTrack);
end;

// FUNCTION: MENU 0x00489870
function TfrmTrackIntro.HasBulbs: Boolean;
begin
  Result := False;
end;

// FUNCTION: MENU 0x00489884
procedure TfrmTrackIntro.FormShow(Sender: TObject);
begin
  inherited;
  PlayWaveFromFile('NextTrck', True, True, DefaultVolume);
  timClose.Enabled := True;
end;

// FUNCTION: MENU 0x004898d4
procedure TfrmTrackIntro.timCloseTimer(Sender: TObject);
begin
  timClose.Enabled := False;
  ShowScreen(TfrmTrack);
end;

end.

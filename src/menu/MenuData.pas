// DECLARATIONS ONLY: this unit is not written yet. It has what the finished units need from it.
// The published fields are in Menu.exe, with their offsets. MenuFont1 and MenuFont2 are a
// TDaviEmbeddedFont and the def... fields a TDaviGraphicDef.
unit MenuData;

interface

uses
  Classes, Forms, DirectX, DaviWave, DataPlayer, DataMenu, DataStatic, DataGameIni;

type
  TPreviousState = (psNone, psQuickRace, psVakantieRace);

  TData = class(TDataModule)
    MenuFont1: TComponent;
    MenuFont2: TComponent;
    defSmallBtn: TComponent;
    wavMusic: TDaviWave;
    defRadio: TComponent;
    defCheckBox: TComponent;
    defSlider: TComponent;
    defMainMenuBtn: TComponent;
    defOkBtn: TComponent;
    defBtn: TComponent;
    defHelpBtn: TComponent;
    defSmallYellowBtn: TComponent;
    wavBtnDown: TDaviWave;
    wavReqClose: TDaviWave;
    wavRequest: TDaviWave;
    defNextOraBtn: TComponent;
    defPrevOraBtn: TComponent;
    defPrevYelBtn: TComponent;
    defNextYelBtn: TComponent;
    defBackBtn: TComponent;
  private
    FPlayerPos: Integer;
    FState: TPreviousState;
    FCurrentWav: string;
    FMusic: IDirectSoundBuffer;
    FSoundBuffers: TList;
    FMusicLoaded: Boolean;
    FPath: string;
    FHelpFile: string;
    FPlayer: TSaveGame;
    FMenuIni: TMenuIni;
    FGameIni: TGameIni;
    FComputerIni: TObject;
    FStatic: TStatic;
    FUnkD4: Byte;
    FRankResults: TList;
    FExiting: Boolean;
    procedure SetCurrentWav(Value: string);
  public
    property State: TPreviousState read FState write FState;
    property CurrentWav: string read FCurrentWav write SetCurrentWav;
    property Music: IDirectSoundBuffer read FMusic write FMusic;
    property SoundBuffers: TList read FSoundBuffers;
    property MusicLoaded: Boolean read FMusicLoaded write FMusicLoaded;
    property Path: string read FPath;
    property Player: TSaveGame read FPlayer;
    property MenuIni: TMenuIni read FMenuIni;
    property GameIni: TGameIni read FGameIni;
    property Static: TStatic read FStatic;
  end;

var
  Data: TData;

implementation

// STUB: MENU 0x004694a4
// KEEP: Data.CurrentWav := '';
procedure TData.SetCurrentWav(Value: string);
begin
end;

end.

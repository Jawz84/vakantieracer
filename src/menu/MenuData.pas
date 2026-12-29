// What the whole menu shares: the settings, the player, the sounds and the looks of the buttons.
// The names of the classes, the published fields and the event handlers are in Menu.exe, and so are
// LoadPlayer, SavePlayer, CreateNewPlayer, DeletePlayer, Exit, FillRankResults, FPlayerPos and the race
// results (RR_QUALIFY and so on). The others are ours. Assertions store their line numbers, so blank lines
// stand for lines of the original that we do not know.
unit MenuData;

interface

uses
  Windows, SysUtils, Classes, Forms, StdCtrls, ExtCtrls, DirectX, DaviWave, DaviEmbeddedFont,
  DaviGraphicDefinition, DaviImage, DataGameCharacter, DataPlayer, DataMenu, DataStatic, DataGameIni, DataRankResults;

type
  TLanguage = (laDutch, laGerman);
  TPreviousState = (psNone, psQuickRace, psVakantieRace);

  // What the player achieved in the last race
  TRaceResult = (RR_QUALIFY, RR_WINRACE, RR_FORTUNE, RR_WINALL, RR_BESTLAP);
  TRaceResults = set of TRaceResult;

  TData = class(TDataModule)
    MenuFont1: TDaviEmbeddedFont;
    MenuFont2: TDaviEmbeddedFont;
    defSmallBtn: TDaviGraphicDef;
    wavMusic: TDaviWave;
    defRadio: TDaviGraphicDef;
    defCheckBox: TDaviGraphicDef;
    defSlider: TDaviGraphicDef;
    defMainMenuBtn: TDaviGraphicDef;
    defOkBtn: TDaviGraphicDef;
    defBtn: TDaviGraphicDef;
    defHelpBtn: TDaviGraphicDef;
    defSmallYellowBtn: TDaviGraphicDef;
    wavBtnDown: TDaviWave;
    wavReqClose: TDaviWave;
    wavRequest: TDaviWave;
    defNextOraBtn: TDaviGraphicDef;
    defPrevOraBtn: TDaviGraphicDef;
    defPrevYelBtn: TDaviGraphicDef;
    defNextYelBtn: TDaviGraphicDef;
    defBackBtn: TDaviGraphicDef;
    procedure DataCreate(Sender: TObject);
    procedure DataDestroy(Sender: TObject);
    function defFriendlyMatchGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
    procedure btnDefButtonStateChange(aSender: TObject; aButton: TButtonControl;
      aOldState, aNewState: TDaviGraphicState);
    function defBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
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
  public
    RaceResults: TRaceResults;
  private
    FRankResults: TList;
    FExiting: Boolean;
    procedure ReadDebugIni;
    function GetRankResult(Index: Integer): TRankResults;
    procedure SetCurrentWav(Value: string);
  public
    procedure LoadPlayer(Index: Integer);
    procedure SavePlayer;
    procedure CreateNewPlayer(Name: string);
    procedure DeletePlayer(Index: Integer);
    procedure Exit;
    procedure FillRankResults;
    procedure LoadPicture(Image: TImage; Name: string);
    procedure LoadDaviImage(Image: TDaviImage; Name: string);
    property PlayerPos: Integer read FPlayerPos;
    property State: TPreviousState read FState write FState;
    property CurrentWav: string read FCurrentWav write SetCurrentWav;
    property Music: IDirectSoundBuffer read FMusic write FMusic;
    property SoundBuffers: TList read FSoundBuffers;
    property MusicLoaded: Boolean read FMusicLoaded write FMusicLoaded;
    property Path: string read FPath;
    property HelpFile: string read FHelpFile;
    property Player: TSaveGame read FPlayer write FPlayer;
    property MenuIni: TMenuIni read FMenuIni;
    property GameIni: TGameIni read FGameIni;
    property Static: TStatic read FStatic;
    property RankResults[Index: Integer]: TRankResults read GetRankResult;
  end;

var
  Language: TLanguage;
  Data: TData;

implementation

uses
  IniFiles, CoolBug, DirectSound, MenuSoundUtils, MenuUtils;

const
  GameIniName = 'game.ini';

// FUNCTION: MENU 0x00467ec4
procedure TData.DataCreate(Sender: TObject);
begin
  Debug.ClearFile;
  Debug.InProc('TData.DataCreate', []);
  FRankResults := TList.Create;
  Randomize;
  FPath := ExtractFilePath(Application.ExeName);
  ReadDebugIni;
  ClearReadOnly(FPath + 'menu.ini');
  ClearReadOnly(FPath + GameIniName);
  ClearReadOnly(FPath + 'raser.ini');
  FHelpFile := FPath + 'VRacer.hlp';
  if not FileExists(FHelpFile) then
    FHelpFile := ''
  else
    Application.HelpFile := FHelpFile + '>first';
  FStatic := TStatic.Create;
  FStatic.LoadFromIniFile(FPath + 'static.ini');
  FMenuIni := TMenuIni.Create;
  FMenuIni.LoadFromFile(FPath + 'menu.ini');
  if not FMenuIni.FirstTime then
  begin
    FGameIni := TGameIni.Create;
    FGameIni.LoadFromFile(FPath + GameIniName);
    Debug.WriteString(FGameIni.DumpToString);
  end;
  FSoundBuffers := TList.Create;
  LoadMusic;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004681cc
procedure TData.DataDestroy(Sender: TObject);
begin
  Debug.InProc('TData.DataDestroy', []);
  FRankResults.Free;
  FRankResults := nil;
  Debug.WriteString('--TData.DataDestroy: stopping music');
  StopMusic;
  FMusic := nil;
  Debug.WriteString('--TData.DataDestroy: stopping soundbuffers');
  StopAllBuffers;
  FSoundBuffers.Free;
  FSoundBuffers := nil;
  Debug.WriteString('--TData.DataDestroy: finalize directsound');
  FreeDirectSound;
  if not FExiting then
    FState := psNone;
  FMenuIni.SaveToFile(FPath + 'menu.ini');
  if FPlayer <> nil then
  begin
    SavePlayer;
    Debug.WriteString(FPlayer.DumpToString);
  end;
  FPlayer.WriteToInis;
  Debug.WriteString('freeing player, menuini and computerini');
  FPlayer.Free;
  FMenuIni.Free;
  FComputerIni.Free;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00468460
// KEEP: TData.Create(nil).DataCreate(nil);
procedure TData.ReadDebugIni;
var
  Ini: TIniFile;
begin
  Ini := nil;
  try
    Ini := TIniFile.Create(FPath + 'debug.ini');
    if not Ini.ReadBool('GENERAL', 'debug', False) then
      Debug.Deactivate;
  finally
    Ini.Free;
  end;
end;

// FUNCTION: MENU 0x00468550
function TData.defFriendlyMatchGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin





















































































  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 32, Def.Width - 10, Def.Height - 5);
end;

// FUNCTION: MENU 0x00468610
procedure TData.btnDefButtonStateChange(aSender: TObject; aButton: TButtonControl;
  aOldState, aNewState: TDaviGraphicState);
begin
  if aNewState = gsDown then
    if FPlayer <> nil then
      PlayWave(wavBtnDown, False, False, FPlayer.Settings.EffectsVolume)
    else
      PlayWave(wavBtnDown, False, False, DefaultVolume);
end;

// FUNCTION: MENU 0x00468670
procedure TData.LoadPlayer(Index: Integer);
var
  FileName: string;
begin
  Debug.InProc('TData.LoadPlayer', [], [Index]);
  FileName := FPath + 'SaveGame' + IntToStr(Index) + '.rcr';
  if FileExists(FileName) then
  begin
    if FPlayer = nil then
      FPlayer := TSaveGame.Create;
    try
      FPlayer.LoadFromFile(FileName);
      FMenuIni.CurrentPlayer := Index;
    except
      raise Exception.CreateFmt('techn: could not load player', [Index]);
    end;
  end
  else
    raise Exception.CreateFmt('fileexists = false; could not load player', [Index]);
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00468880
procedure TData.SavePlayer;
begin
  Debug.InProc('TData.SavePlayer', []);












































  Assert(FPlayer <> nil, ' Player = nil: TData.SavePlayer');
  FPlayer.SaveToFile(FPath + 'SaveGame' + IntToStr(FMenuIni.CurrentPlayer) + '.rcr');
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004689d8
procedure TData.CreateNewPlayer(Name: string);
var
  I: Integer;
begin
  Debug.InProc(ClassName + '.' + 'CreateNewPlayer', [], [Name]);
  I := 0;
  while FileExists(FPath + 'SaveGame' + IntToStr(I) + '.rcr') do
    I := I + 1;
  FPlayer := TSaveGame.CreateNewPlayer(Name, I);
  FPlayer.ReadInstalledResolution;
  FPlayer.SaveToFile(FPath + 'SaveGame' + IntToStr(I) + '.rcr');
  Debug.WriteString('playerdump : '#10#13 + FPlayer.DumpToString);
  FMenuIni.CurrentPlayer := I;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00468c4c
procedure TData.DeletePlayer(Index: Integer);
var
  FileName: string;
begin
  Debug.InProc(ClassName + '.' + 'DeletePlayer', [], [Index]);
  FileName := FPath + 'SaveGame' + IntToStr(Index) + '.rcr';
  if not SysUtils.DeleteFile(FileName) then
  begin
    Debug.WriteString('failed to delete ' + FileName);
    raise Exception.Create('failed to delete ' + FileName);
  end;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x00468e24
procedure TData.Exit;
begin
  Debug.InProc(ClassName + '.' + 'Exit', [dfResetIndent, dfNoIndent]);
  FExiting := True;
  Application.Terminate;
end;

// FUNCTION: MENU 0x00468ef0
// KEEP: TData.Create(nil).FillRankResults;
function CompareTimes(Item1, Item2: Pointer): Integer;
begin
  Result := TRankResults(Item1).Time - TRankResults(Item2).Time;
end;

// FUNCTION: MENU 0x00468f1c
procedure TData.FillRankResults;
var
  I: Integer;
  Character: TCharacterIndex;
begin
  Debug.InProc(ClassName + '.' + 'FillRankResults', [dfNoIndent]);


















  Assert(FGameIni <> nil, 'GameIni = nil: ' + ClassName + '.' + 'FillRankResults');
  Character := 0;
  case FMenuIni.PrevState of
    1: Character := FPlayer.QRState.Character;
    2: Character := FPlayer.CurrentCharacter;
  end;
  for I := 0 to 3 do begin
    Assert(FGameIni.Racers[I].Character <> Character, 'double racers : ' + FStatic.Characters[Character].Name + ' : ' + ClassName + '.' + 'FillRankResults');
    FRankResults.Add(TRankResults.Create(FGameIni.Racers[I].Character, FGameIni.Racers[I].Time));
  end;
  FRankResults.Add(TRankResults.Create(Character, FGameIni.TrackTime));
  FRankResults.Sort(CompareTimes);
  for I := 0 to 4 do
    if RankResults[I].Character = Character then
    begin
      FPlayerPos := I;
      Debug.WriteString('FPlayerPos : ' + IntToStr(FPlayerPos));
    end;
end;

// FUNCTION: MENU 0x004692bc
// KEEP: TData(nil).RankResults[0];
function TData.GetRankResult(Index: Integer): TRankResults;
begin
  Result := FRankResults[Index];
end;

// FUNCTION: MENU 0x004692e4
procedure TData.LoadPicture(Image: TImage; Name: string);
var
  FileName: string;
begin
  FileName := FPath + Name + '.bmp';
  if FileExists(FileName) then
    Image.Picture.LoadFromFile(FileName)
  else
    Debug.WriteString('CANT FIND BMP: ' + FileName);
end;

// FUNCTION: MENU 0x004693c0
procedure TData.LoadDaviImage(Image: TDaviImage; Name: string);
var
  FileName: string;
begin
  FileName := FPath + Name + '.bmp';
  if FileExists(FileName) then
    Image.LinkedDIB.Filename := FileName
  else
    Debug.WriteString('CANT FIND BMP (DAVI): ' + FileName);
end;

// FUNCTION: MENU 0x004694a4
// KEEP: Data.CurrentWav := '';
procedure TData.SetCurrentWav(Value: string);
begin
  FCurrentWav := Value;
  Debug.WriteString('setting currwav to: ' + Value);
end;

// FUNCTION: MENU 0x00469540
function TData.defBtnGetCaptionRect(aSender: TObject; aState: TDaviGraphicState): TRect;
var
  Def: TDaviGraphicDef;
begin









  Assert(aSender is TDaviGraphicDef);
  Def := aSender as TDaviGraphicDef;
  Result := Rect(10, 38, Def.Width - 10, Def.Height - 5);
end;

end.

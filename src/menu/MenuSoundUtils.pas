// The sounds and the music of the menu. The names TDaviSoundBuffer, StopSoundBuffer, PlayWave,
// PlayWaveFromFile, LoadMusic and SetMusicVolume are in Menu.exe; the others are ours.
unit MenuSoundUtils;

interface

uses
  DirectX, DaviWave;

type
  TDaviSoundBuffer = class
  private
    FBuffer: IDirectSoundBuffer;
    FName: string;
  public
    constructor Create(ABuffer: IDirectSoundBuffer; AName: string);
    destructor Destroy; override;
    property Buffer: IDirectSoundBuffer read FBuffer;
    property Name: string read FName;
  end;

const
  DefaultVolume = -1;

procedure StopSoundBuffer(Name: string);
procedure PlayMusic;
procedure PlayWave(Wave: TDaviWave; MakeCurrent, StopCurrent: Boolean; Volume: Integer);
procedure PlayWaveFromFile(Name: string; MakeCurrent, StopCurrent: Boolean; Volume: Integer);
procedure StopMusic;
procedure LoadMusic;
function MusicAvailable: Boolean;
procedure FreeFinishedBuffers;
procedure StopAllBuffers;
procedure SetMusicVolume(Volume: Integer);
function VolumeToDecibels(Volume: Integer): Integer;
procedure PlayRandomWave(Name: string; MakeCurrent, StopCurrent: Boolean; Count: Integer);
procedure StopCurrentWave;
function MusicVolume: Integer;

implementation

uses
  Windows, SysUtils, Math, CoolBug, DirectSound, MenuData;

// FUNCTION: MENU 0x00466d2c
constructor TDaviSoundBuffer.Create(ABuffer: IDirectSoundBuffer; AName: string);
begin
  inherited Create;
  FName := AName;
  FBuffer := ABuffer;
end;

// FUNCTION: MENU 0x00466dd4
destructor TDaviSoundBuffer.Destroy;
begin
  if FBuffer <> nil then
  begin
    FBuffer.Stop;
    FBuffer := nil;
  end;
  inherited Destroy;
end;

// FUNCTION: MENU 0x00466e28
procedure StopSoundBuffer(Name: string);
var
  Sound: TDaviSoundBuffer;
  I: Integer;
begin
  Debug.InProc('StopSoundBuffer', [dfNoIndent], [Name]);
  for I := Data.SoundBuffers.Count - 1 downto 0 do
  begin
    Sound := Data.SoundBuffers[I];
    if Sound.Name = Name then
    begin
      Sound.Buffer.Stop;
      Data.SoundBuffers.Delete(I);
      Sound.Free;
    end;
  end;
end;

// FUNCTION: MENU 0x00466f28
procedure PlayMusic;
begin
  if MusicAvailable then
  begin
    Data.Music := CreateWaveBuffer(Data.wavMusic);
    SetMusicVolume(MusicVolume);
    FillWaveBuffer(Data.wavMusic, Data.Music);
    Data.Music.Play(0, 0, DSBPLAY_LOOPING);
  end;
end;

// The menu's sounds follow the volume of the voices, not that of the effects.
// FUNCTION: MENU 0x00466fcc
procedure PlayWave(Wave: TDaviWave; MakeCurrent, StopCurrent: Boolean; Volume: Integer);
var
  Buffer: IDirectSoundBuffer;
  Sound: TDaviSoundBuffer;
begin
  Debug.InProc('PlayWave', [], [Wave.Filename]);
  FreeFinishedBuffers;
  if SoundAvailable then
  begin
    if StopCurrent then
      StopCurrentWave;
    if MakeCurrent then
      Data.CurrentWav := Wave.Filename;
    Buffer := CreateWaveBuffer(Wave);
    if Buffer <> nil then
    begin
      FillWaveBuffer(Wave, Buffer);
      if Volume = DefaultVolume then
      begin
        if Data.Player = nil then
          Buffer.SetVolume(VolumeToDecibels(60))
        else
          Buffer.SetVolume(VolumeToDecibels(Data.Player.Settings.VoicesVolume));
      end
      else
        Buffer.SetVolume(VolumeToDecibels(Volume));
      Sound := TDaviSoundBuffer.Create(Buffer, Wave.Filename);
      Data.SoundBuffers.Add(Sound);
      Buffer.Play(0, 0, 0);
    end;
  end;
  Debug.ExitProc;
end;

// Loads the file twice: a new Filename loads it as well.
// FUNCTION: MENU 0x00467154
procedure PlayWaveFromFile(Name: string; MakeCurrent, StopCurrent: Boolean; Volume: Integer);
var
  Wave: TDaviWave;
  FileName: string;
begin
  Debug.InProc('PlayWaveFromFile', [], [Name]);
  Wave := TDaviWave.Create(nil);
  FileName := Data.Path + Name + '.WAV';
  if FileExists(FileName) then
  begin
    Wave.LoadFromFile(FileName);
    Wave.Filename := FileName;
    PlayWave(Wave, MakeCurrent, StopCurrent, Volume);
  end
  else
    Debug.WriteString('CANT FIND WAV: ' + FileName);
  Wave.Free;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x004672c0
procedure StopMusic;
begin
  if Data.Music <> nil then
    Data.Music.Stop;
end;

// FUNCTION: MENU 0x004672e8
procedure LoadMusic;
var
  FileName: string;
begin
  Debug.InProc('LoadMusic', [dfNoIndent]);
  FileName := Data.Path + 'menumsc.wav';
  if FileExists(FileName) then
  begin
    Data.wavMusic.LoadFromFile(FileName);
    Data.MusicLoaded := True;
  end
  else
  begin
    Data.MusicLoaded := False;
    Debug.WriteString('unable to load music : ' + FileName);
  end;
end;

// FUNCTION: MENU 0x004673fc
function MusicAvailable: Boolean;
begin
  Result := Data.MusicLoaded and SoundAvailable;
end;

// FUNCTION: MENU 0x0046742c
procedure FreeFinishedBuffers;
var
  Sound: TDaviSoundBuffer;
  I: Integer;
  Status: DWORD;
begin
  for I := Data.SoundBuffers.Count - 1 downto 0 do
  begin
    Sound := Data.SoundBuffers[I];
    Sound.Buffer.GetStatus(Status);
    if Status and DSBSTATUS_PLAYING = 0 then
    begin
      Data.SoundBuffers.Delete(I);
      Sound.Free;
    end;
  end;
end;

// FUNCTION: MENU 0x004674ac
procedure StopAllBuffers;
var
  Sound: TDaviSoundBuffer;
  I: Integer;
begin
  for I := Data.SoundBuffers.Count - 1 downto 0 do
  begin
    Sound := Data.SoundBuffers[I];
    Sound.Buffer.Stop;
    Data.SoundBuffers.Delete(I);
    Sound.Free;
  end;
end;

// FUNCTION: MENU 0x00467524
procedure SetMusicVolume(Volume: Integer);
begin
  Debug.InProc('SetMusicVolume', [], [Volume]);
  if SoundAvailable and (Data.Music <> nil) then
  begin
    Debug.WriteString('setting vol.');
    Data.Music.SetVolume(VolumeToDecibels(Volume));
  end;
  Debug.ExitProc;
end;

// From 0..100 to DirectSound's hundredths of a decibel, -4000..-100, along a logarithmic curve.
// FUNCTION: MENU 0x004675dc
function VolumeToDecibels(Volume: Integer): Integer;
var
  Part, Power10, Range, Max, Min: Double;
  Value: Integer;
begin
  Max := Log10(4000);
  Min := Log10(100);
  Range := Max - Min;
  Part := (100 - Volume) / 100;
  Power10 := Part * Range + Min;
  Value := -Trunc(Power(10, Power10));
  if Value > -100 then
    Value := -100;
  if Value < -4000 then
    Value := -4000;
  Result := Value;
end;

// FUNCTION: MENU 0x004676b4
procedure PlayRandomWave(Name: string; MakeCurrent, StopCurrent: Boolean; Count: Integer);
var
  Number: Integer;
  FileName: string;
begin
  Number := Round(Random(Count));
  FileName := Name + IntToStr(Number);
  PlayWaveFromFile(FileName, MakeCurrent, StopCurrent, DefaultVolume);
end;

// FUNCTION: MENU 0x00467764
procedure StopCurrentWave;
begin
  StopSoundBuffer(Data.CurrentWav);
end;

// FUNCTION: MENU 0x0046777c
function MusicVolume: Integer;
begin
  if Data.Player = nil then
    Result := Data.Static.Settings.MusicVolume
  else
    Result := Data.Player.Settings.MusicVolume;
end;

end.

// The menu's side of DirectSound. The name of the unit is in Menu.exe; the others are ours.
// When a call fails, the menu goes on without sound.
unit DirectSound;

interface

uses
  Controls, DirectX, DaviWave;

var
  SoundAvailable: Boolean = False;

procedure InitDirectSound(Control: TWinControl);
procedure FreeDirectSound;
function CreateWaveBuffer(Wave: TDaviWave): IDirectSoundBuffer;
procedure FillWaveBuffer(Wave: TDaviWave; Buffer: IDirectSoundBuffer);

implementation

uses
  Windows, SysUtils;

var
  TheDirectSound: IDirectSound;
  PrimaryBuffer: IDirectSoundBuffer;

// FUNCTION: MENU 0x0045b1c4
// KEEP: InitDirectSound(nil);
procedure CheckResult(Code: HResult; Text: string);
begin







  Assert(Code = 0, Text + ' (' + IntToHex(Code, 8) + ')');
end;

// FUNCTION: MENU 0x0045b29c
// KEEP: InitDirectSound(nil);
function CreateBuffer(Desc: TDSBufferDesc): IDirectSoundBuffer;
begin
  if SoundAvailable then
    try
      CheckResult(TheDirectSound.CreateSoundBuffer(Desc, Result, nil), 'CreateSoundBuffer failed.');
    except
      FreeDirectSound;
      Result := nil;
      SoundAvailable := False;
    end;
end;

// SoundAvailable is still False when this calls CreateBuffer, so there never is a primary buffer.
// FUNCTION: MENU 0x0045b344
procedure InitDirectSound(Control: TWinControl);
var
  Desc: TDSBufferDesc;
begin
  try
    CheckResult(DirectSoundCreate(nil, TheDirectSound, nil), 'DirectSoundCreate failed.');
    FillChar(Desc, SizeOf(Desc), 0);
    Desc.dwSize := SizeOf(Desc);
    Desc.dwFlags := DSBCAPS_PRIMARYBUFFER;
    PrimaryBuffer := CreateBuffer(Desc);
    CheckResult(TheDirectSound.SetCooperativeLevel(Control.Handle, DSSCL_NORMAL), 'SetCooperativeLevel failed.');
    SoundAvailable := True;
  except
    FreeDirectSound;
    SoundAvailable := False;
  end;
end;

// FUNCTION: MENU 0x0045b478
procedure FreeDirectSound;
begin
  PrimaryBuffer := nil;
  TheDirectSound := nil;
end;

// FUNCTION: MENU 0x0045b494
function CreateWaveBuffer(Wave: TDaviWave): IDirectSoundBuffer;
var
  Desc: TDSBufferDesc;
begin
  if SoundAvailable then
    try
      FillChar(Desc, SizeOf(Desc), 0);
      Desc.dwSize := SizeOf(Desc);
      Desc.dwFlags := DSBCAPS_CTRLFREQUENCY or DSBCAPS_CTRLPAN or DSBCAPS_CTRLVOLUME or DSBCAPS_GLOBALFOCUS;
      Desc.dwBufferBytes := Wave.SampleSize;
      Desc.lpwfxFormat := Wave.Format;
      Result := CreateBuffer(Desc);
    except
      FreeDirectSound;
      Result := nil;
      SoundAvailable := False;
    end;
end;

// FUNCTION: MENU 0x0045b524
procedure FillWaveBuffer(Wave: TDaviWave; Buffer: IDirectSoundBuffer);
var
  Data1, Data2: Pointer;
  Size1, Size2: DWORD;
begin
  if SoundAvailable then
    try
      CheckResult(Buffer.Lock(0, Wave.SampleSize, Data1, Size1, Data2, Size2, 0), 'Buffer locking failed.');
      Move(Wave.Samples^, Data1^, Size1);
      if Data2 <> nil then
        Move(Pointer(Cardinal(Wave.Samples) + Size1)^, Data2^, Size2);
      CheckResult(Buffer.Unlock(Data1, Size1, Data2, Size2), 'Buffer locking failed.');
    except
      FreeDirectSound;
      SoundAvailable := False;
    end;
end;

// Delphi writes this one: it releases the two interfaces.
initialization

// FUNCTION: MENU 0x0045b660
finalization
end.

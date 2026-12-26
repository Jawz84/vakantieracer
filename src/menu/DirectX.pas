// DECLARATIONS ONLY: the part of DirectX 6 that the menu's sound uses, written from Microsoft's
// documentation. Menu.exe has a unit with this name and an interface IDirectSoundBuffer in it.
unit DirectX;

interface

uses
  Windows, MMSystem;

const
  DSSCL_NORMAL = 1;

  DSBCAPS_PRIMARYBUFFER = $00000001;
  DSBCAPS_CTRLFREQUENCY = $00000020;
  DSBCAPS_CTRLPAN = $00000040;
  DSBCAPS_CTRLVOLUME = $00000080;
  DSBCAPS_GLOBALFOCUS = $00008000;

  DSBPLAY_LOOPING = 1;
  DSBSTATUS_PLAYING = 1;

type
  TDSBufferDesc = record
    dwSize: DWORD;
    dwFlags: DWORD;
    dwBufferBytes: DWORD;
    dwReserved: DWORD;
    lpwfxFormat: PWaveFormatEx;
  end;

  IDirectSoundBuffer = interface(IUnknown)
    ['{279AFA85-4981-11CE-A521-0020AF0BE560}']
    function GetCaps(Caps: Pointer): HResult; stdcall;
    function GetCurrentPosition(PlayPos, WritePos: PDWORD): HResult; stdcall;
    function GetFormat(Format: PWaveFormatEx; Size: DWORD; Written: PDWORD): HResult; stdcall;
    function GetVolume(var Volume: Longint): HResult; stdcall;
    function GetPan(var Pan: Longint): HResult; stdcall;
    function GetFrequency(var Frequency: DWORD): HResult; stdcall;
    function GetStatus(var Status: DWORD): HResult; stdcall;
    function Initialize(DirectSound: IUnknown; const Desc: TDSBufferDesc): HResult; stdcall;
    function Lock(Offset, Bytes: DWORD; var Ptr1: Pointer; var Bytes1: DWORD; var Ptr2: Pointer;
      var Bytes2: DWORD; Flags: DWORD): HResult; stdcall;
    function Play(Reserved1, Reserved2, Flags: DWORD): HResult; stdcall;
    function SetCurrentPosition(Position: DWORD): HResult; stdcall;
    function SetFormat(const Format: TWaveFormatEx): HResult; stdcall;
    function SetVolume(Volume: Longint): HResult; stdcall;
    function SetPan(Pan: Longint): HResult; stdcall;
    function SetFrequency(Frequency: DWORD): HResult; stdcall;
    function Stop: HResult; stdcall;
    function Unlock(Ptr1: Pointer; Bytes1: DWORD; Ptr2: Pointer; Bytes2: DWORD): HResult; stdcall;
    function Restore: HResult; stdcall;
  end;

  IDirectSound = interface(IUnknown)
    ['{279AFA83-4981-11CE-A521-0020AF0BE560}']
    function CreateSoundBuffer(const Desc: TDSBufferDesc; out Buffer: IDirectSoundBuffer;
      Outer: IUnknown): HResult; stdcall;
    function GetCaps(Caps: Pointer): HResult; stdcall;
    function DuplicateSoundBuffer(Original: IDirectSoundBuffer;
      out Duplicate: IDirectSoundBuffer): HResult; stdcall;
    function SetCooperativeLevel(Window: HWND; Level: DWORD): HResult; stdcall;
    function Compact: HResult; stdcall;
    function GetSpeakerConfig(var Config: DWORD): HResult; stdcall;
    function SetSpeakerConfig(Config: DWORD): HResult; stdcall;
    function Initialize(Guid: PGUID): HResult; stdcall;
  end;

function DirectSoundCreate(Guid: PGUID; out DirectSound: IDirectSound;
  Outer: IUnknown): HResult; stdcall;

implementation

function DirectSoundCreate; external 'DSound.dll';

end.

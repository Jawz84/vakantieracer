// FOLDER: d:\entertainmentlib
// A component that holds a sound file. The names of the class, the unit, the property Filename and
// WavFileData are in Menu.exe; the others are ours.
unit DaviWave;

interface

uses
  Windows, Classes, MMSystem;

type
  TDaviWave = class(TComponent)
  private
    FFilename: string;
    FData: Pointer;
    FSize: Cardinal;
    FFormat: PWaveFormatEx;
    FSampleSize: DWORD;
    FSamples: Pointer;
    procedure SetFilename(Value: string);
    procedure Clear;
    procedure ReadFile(Stream: TStream);
    procedure WriteFile(Stream: TStream);
    procedure ReadData(Stream: TStream);
    procedure WriteData(Stream: TStream);
  protected
    procedure DefineProperties(Filer: TFiler); override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure LoadFromFile(FileName: string);
    property Format: PWaveFormatEx read FFormat;
    property SampleSize: DWORD read FSampleSize;
    property Samples: Pointer read FSamples;
  published
    property Filename: string read FFilename write SetFilename;
  end;

implementation

uses
  SysUtils;

type
  TChunkId = array[0..3] of Char;
  PChunkId = ^TChunkId;

const
  RiffId: TChunkId = 'RIFF';

// FUNCTION: MENU 0x0045acf0
constructor TDaviWave.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FFilename := '';
  Clear;
end;

// FUNCTION: MENU 0x0045ad4c
destructor TDaviWave.Destroy;
begin
  Clear;
  inherited Destroy;
end;

// FUNCTION: MENU 0x0045ad88
// KEEP: TDaviWave(nil).Filename := '';
procedure TDaviWave.SetFilename(Value: string);
begin
  if FFilename <> Value then
  begin
    FFilename := Value;
    if not (csLoading in ComponentState) then
    begin
      Clear;
      if Value <> '' then
        LoadFromFile(Value);
    end;
  end;
end;

// FUNCTION: MENU 0x0045ae0c
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.DefineProperties(Filer: TFiler);
begin
  inherited DefineProperties(Filer);
  Filer.DefineBinaryProperty('WavFileData', ReadData, WriteData, True);
end;

// FUNCTION: MENU 0x0045ae60
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.Clear;
begin
  if FData <> nil then
    FreeMem(FData);
  FData := nil;
  FSize := 0;
  FFormat := nil;
  FSampleSize := 0;
  FSamples := nil;
end;

// The places are fixed: this only works for a file with a format chunk of 16 bytes and the samples
// right behind it.
// FUNCTION: MENU 0x0045aea8
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.ReadFile(Stream: TStream);
var
  Id: TChunkId;
begin
  ReallocMem(FData, FSize);
  Stream.ReadBuffer(FData^, FSize);
  Id := PChunkId(FData)^;






















  Assert(Id = RiffId, 'Geen geldig wave bestand.');
  FFormat := Pointer(Cardinal(FData) + $14);
  FSampleSize := PDWORD(Cardinal(FData) + $28)^;
  FSamples := Pointer(Cardinal(FData) + $2C);
end;

// FUNCTION: MENU 0x0045afb0
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.WriteFile(Stream: TStream);
begin
  Stream.WriteBuffer(FData^, FSize);
end;

// FUNCTION: MENU 0x0045afe0
procedure TDaviWave.LoadFromFile(FileName: string);
var
  Stream: TFileStream;
begin
  Clear;
  Stream := TFileStream.Create(FileName, fmOpenRead);
  try
    FSize := Stream.Size;
    ReadFile(Stream);
  finally
    Stream.Free;
  end;
end;

// FUNCTION: MENU 0x0045b08c
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.ReadData(Stream: TStream);
begin
  Clear;
  Stream.ReadBuffer(FSize, SizeOf(FSize));
  if FSize <> 0 then
    ReadFile(Stream);
end;

// FUNCTION: MENU 0x0045b0cc
// KEEP: TDaviWave.Create(nil).Free;
procedure TDaviWave.WriteData(Stream: TStream);
begin
  Stream.WriteBuffer(FSize, SizeOf(FSize));
  if FSize <> 0 then
    WriteFile(Stream);
end;

end.

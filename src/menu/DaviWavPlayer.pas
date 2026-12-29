// A sound that is kept in the form: the file is only read while designing.
// The names of the unit, the class, the property Filename and MemoryWav are in Menu.exe; the others are ours.
unit DaviWavPlayer;

interface

uses
  Classes;

type
  TDaviWavPlayer = class(TComponent)
  private
    FFilename: string;
    FSize: Integer;
    FData: Pointer;
    procedure SetFilename(Value: string);
    procedure ReadMemoryWav(Stream: TStream);
    procedure WriteMemoryWav(Stream: TStream);
    procedure Clear;
  protected
    procedure DefineProperties(Filer: TFiler); override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure Play;
  published
    property Filename: string read FFilename write SetFilename;
  end;

implementation

uses
  SysUtils, MMSystem;

// FUNCTION: MENU 0x0048b624
constructor TDaviWavPlayer.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FData := nil;
  FSize := 0;
  FFilename := '';
end;

// FUNCTION: MENU 0x0048b688
destructor TDaviWavPlayer.Destroy;
begin
  Clear;
  inherited Destroy;
end;

// FUNCTION: MENU 0x0048b6c4
// KEEP: TDaviWavPlayer.Create(nil).Free;
procedure TDaviWavPlayer.SetFilename(Value: string);
var
  Stream: TFileStream;
begin
  if FFilename <> Value then
  begin
    FFilename := Value;
    if csDesigning in ComponentState then
    begin
      Clear;
      if Value <> '' then
      try
        Stream := TFileStream.Create(Value, fmOpenRead);
        try
          FSize := Stream.Size;
          GetMem(FData, FSize);
          Stream.Seek(0, soFromBeginning);
          Stream.Read(FData^, FSize);
        finally
          Stream.Free;
        end;
      except
        Clear;
        raise;
      end;
    end;
  end;
end;

// FUNCTION: MENU 0x0048b7fc
// KEEP: TDaviWavPlayer.Create(nil).Free;
procedure TDaviWavPlayer.ReadMemoryWav(Stream: TStream);
begin
  if FData <> nil then
  begin
    FreeMem(FData);
    FData := nil;
    FSize := 0;
  end;
  Stream.Read(FSize, SizeOf(FSize));
  if FSize <> 0 then
  begin
    GetMem(FData, FSize);
    Stream.Read(FData^, FSize);
  end;
end;

// FUNCTION: MENU 0x0048b874
// KEEP: TDaviWavPlayer.Create(nil).Free;
procedure TDaviWavPlayer.WriteMemoryWav(Stream: TStream);
begin
  Stream.Write(FSize, SizeOf(FSize));
  if FSize <> 0 then
    Stream.Write(FData^, FSize);
end;

// FUNCTION: MENU 0x0048b8b8
// KEEP: TDaviWavPlayer.Create(nil).Free;
procedure TDaviWavPlayer.DefineProperties(Filer: TFiler);
begin
  inherited DefineProperties(Filer);
  Filer.DefineBinaryProperty('MemoryWav', ReadMemoryWav, WriteMemoryWav, True);
end;

// FUNCTION: MENU 0x0048b90c
// KEEP: TDaviWavPlayer.Create(nil).Free;
procedure TDaviWavPlayer.Clear;
begin
  if FData <> nil then
  begin
    FreeMem(FData);
    FData := nil;
    FSize := 0;
  end;
end;

// FUNCTION: MENU 0x0048b93c
procedure TDaviWavPlayer.Play;
begin
  sndPlaySound(FData, SND_ASYNC or SND_NODEFAULT or SND_MEMORY);
end;

end.

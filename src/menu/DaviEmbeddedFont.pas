// FOLDER: d:\entertainmentlib
// A TrueType font that is stored in the form. The names of the class, its published properties and
// 'Data' are in Menu.exe; the others are ours.
unit DaviEmbeddedFont;

interface

uses
  Windows, SysUtils, Classes, Graphics;

type
  TDaviEmbeddedFont = class(TComponent)
  private
    FFont: TFont;
    FTrueType: TFileName;
    FSize: Integer;
    FData: Pointer;
    FFaceName: string;
    FTempFileName: string;
    procedure InstallFont;
    procedure RemoveFont;
    procedure ReadData(Stream: TStream);
    procedure WriteData(Stream: TStream);
    procedure SetTrueType(Value: TFileName);
    procedure SetFaceName(Value: string);
  protected
    procedure DefineProperties(Filer: TFiler); override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    property Font: TFont read FFont;
  published
    property FaceName: string read FFaceName write SetFaceName;
    property TempFileName: string read FTempFileName write FTempFileName;
    property TrueType: TFileName read FTrueType write SetTrueType;
  end;

implementation

// FUNCTION: MENU 0x004666a4
constructor TDaviEmbeddedFont.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FData := nil;
  FSize := 0;
  FFaceName := '';
  FTempFileName := 'Font';
end;

// FUNCTION: MENU 0x00466728
destructor TDaviEmbeddedFont.Destroy;
begin
  RemoveFont;
  if FData <> nil then
  begin
    FreeMem(FData);
    FData := nil;
    FSize := 0;
  end;
  inherited Destroy;
end;

// FUNCTION: MENU 0x00466788
// KEEP: TDaviEmbeddedFont(nil).TrueType := '';
procedure TDaviEmbeddedFont.SetTrueType(Value: TFileName);
var
  Stream: TFileStream;
begin
  if FTrueType <> Value then
  begin
    FTrueType := Value;
    if csDesigning in ComponentState then
    begin
      Stream := TFileStream.Create(FTrueType, fmOpenRead);
      try
        FSize := Stream.Size;
        ReallocMem(FData, FSize);
        Stream.Seek(0, soFromBeginning);
        Stream.ReadBuffer(FData^, FSize);
      finally
        Stream.Free;
      end;
    end;
  end;
end;

// FUNCTION: MENU 0x00466880
// KEEP: TDaviEmbeddedFont(nil).FaceName := '';
procedure TDaviEmbeddedFont.SetFaceName(Value: string);
begin
  FFaceName := Value;
end;

// FUNCTION: MENU 0x004668d4
// KEEP: TDaviEmbeddedFont.Create(nil).Free;
procedure TDaviEmbeddedFont.DefineProperties(Filer: TFiler);
begin
  inherited DefineProperties(Filer);
  Filer.DefineBinaryProperty('Data', ReadData, WriteData, True);
end;

// FUNCTION: MENU 0x00466924
// KEEP: TDaviEmbeddedFont.Create(nil).Free;
procedure TDaviEmbeddedFont.ReadData(Stream: TStream);
begin
  Stream.Read(FSize, SizeOf(FSize));
  ReallocMem(FData, FSize);
  if FSize <> 0 then
    Stream.Read(FData^, FSize);
  InstallFont;
end;

// FUNCTION: MENU 0x00466980
// KEEP: TDaviEmbeddedFont.Create(nil).Free;
procedure TDaviEmbeddedFont.WriteData(Stream: TStream);
begin
  Stream.Write(FSize, SizeOf(FSize));
  if FSize <> 0 then
    Stream.Write(FData^, FSize);
end;

// AddFontResource needs a file, so the data goes to disk first.
// FUNCTION: MENU 0x004669c4
// KEEP: TDaviEmbeddedFont.Create(nil).Free;
procedure TDaviEmbeddedFont.InstallFont;
var
  Stream: TFileStream;
begin
  try
    if not (csDesigning in ComponentState) then
    begin
      Stream := TFileStream.Create(FTempFileName + '.dat', fmCreate);
      try
        Stream.WriteBuffer(FData^, FSize);
      finally
        Stream.Free;
      end;
      CreateScalableFontResource(1, PChar(FTempFileName + '.res'), PChar(FTempFileName + '.dat'), nil);
      AddFontResource(PChar(FTempFileName + '.dat'));
      FFont := TFont.Create;
      FFont.Handle := CreateFont(11, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH or FF_DONTCARE, PChar(FFaceName));
    end;
  except
    FFont := TFont.Create;
    FFont.Name := 'Arial';
  end;
end;

// FUNCTION: MENU 0x00466ba8
// KEEP: TDaviEmbeddedFont.Create(nil).Free;
procedure TDaviEmbeddedFont.RemoveFont;
begin
  if not (csDesigning in ComponentState) then
  begin
    RemoveFontResource(PChar(FTempFileName + '.dat'));
    DeleteFile(FTempFileName + '.dat');
    DeleteFile(FTempFileName + '.res');
    FFont.Free;
    FFont := nil;
  end;
end;

end.

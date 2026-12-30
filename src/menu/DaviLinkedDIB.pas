// FOLDER: d:\entertainmentlib
// A picture that is in the form or in a file. The names of the unit, the class, its published properties,
// TStorageLocation and its values are in Menu.exe; the others are ours.
unit DaviLinkedDIB;

interface

uses
  SysUtils, Classes, DIB;

type
  TStorageLocation = (SL_INTERNAL, SL_EXTERNAL);

  TDaviLinkedDIB = class(TPersistent)
  private
    FOwner: TComponent;
    FStorage: TStorageLocation;
    FFilename: TFileName;
    FDIB: TDIB;
    function GetFilename: TFileName;
    procedure SetFilename(Value: TFileName);
    procedure ReadFilename(Reader: TReader);
    procedure WriteFilename(Writer: TWriter);
    procedure ReadDIB(Stream: TStream);
    procedure WriteDIB(Stream: TStream);
  protected
    procedure DefineProperties(Filer: TFiler); override;
  public
    constructor Create(AOwner: TComponent); virtual;
    destructor Destroy; override;
    procedure Assign(Source: TPersistent); override;
    property DIB: TDIB read FDIB;
  published
    property Storage: TStorageLocation read FStorage write FStorage;
    property Filename: TFileName read GetFilename write SetFilename stored False;
  end;

implementation

uses
  DIBUtils;

// FUNCTION: MENU 0x0045f70c
constructor TDaviLinkedDIB.Create(AOwner: TComponent);
begin
  inherited Create;
  FStorage := SL_EXTERNAL;
  FOwner := AOwner;
  FDIB := TDIB.Create;
end;

// FUNCTION: MENU 0x0045f774
destructor TDaviLinkedDIB.Destroy;
begin
  FDIB.Free;
  FDIB := nil;
  inherited Destroy;
end;

// FUNCTION: MENU 0x0045f7b8
// KEEP: P := Pointer(TDaviLinkedDIB);
procedure TDaviLinkedDIB.DefineProperties(Filer: TFiler);
begin
  inherited DefineProperties(Filer);
  Filer.DefineProperty('Filename', ReadFilename, WriteFilename, FStorage <> SL_INTERNAL);
  Filer.DefineBinaryProperty('DIB', ReadDIB, WriteDIB, FStorage = SL_INTERNAL);
end;

















































































































// FUNCTION: MENU 0x0045f848
// KEEP: P := Pointer(TDaviLinkedDIB);
procedure TDaviLinkedDIB.ReadDIB(Stream: TStream);
begin
  Assert(Stream <> nil);
  FDIB.LoadFromStream(Stream);
end;


// FUNCTION: MENU 0x0045f8cc
// KEEP: P := Pointer(TDaviLinkedDIB);
procedure TDaviLinkedDIB.WriteDIB(Stream: TStream);
begin
  Assert(Stream <> nil);
  FDIB.SaveToStream(Stream);
end;

// FUNCTION: MENU 0x0045f950
procedure TDaviLinkedDIB.Assign(Source: TPersistent);
begin
  if Source is TDaviLinkedDIB then
    with Source as TDaviLinkedDIB do
    begin
      Self.FStorage := FStorage;
      Self.Filename := Filename;
      Self.FDIB.Assign(FDIB);
    end
  else
    inherited Assign(Source);
end;

// FUNCTION: MENU 0x0045f9f4
// KEEP: TDaviLinkedDIB(nil).Filename;
function TDaviLinkedDIB.GetFilename: TFileName;
begin
  Result := ExpandImagePath(FFilename);
end;

// FUNCTION: MENU 0x0045fa14
// KEEP: TDaviLinkedDIB(nil).Filename := '';
procedure TDaviLinkedDIB.SetFilename(Value: TFileName);
begin
  if Value <> Filename then
  begin
    FFilename := CollapseImagePath(Value);
    if Filename <> '' then
      FDIB.LoadFromFile(Filename)
    else
      FDIB.Clear;
  end;
end;

// FUNCTION: MENU 0x0045fae0
// KEEP: P := Pointer(TDaviLinkedDIB);
procedure TDaviLinkedDIB.ReadFilename(Reader: TReader);
begin
  FFilename := Reader.ReadString;
end;

// FUNCTION: MENU 0x0045fb3c
// KEEP: P := Pointer(TDaviLinkedDIB);
procedure TDaviLinkedDIB.WriteFilename(Writer: TWriter);
begin
  Writer.WriteString(FFilename);
end;

end.

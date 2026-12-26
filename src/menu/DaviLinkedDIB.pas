// FOLDER: d:\entertainmentlib
// DECLARATIONS ONLY: this unit is not written yet. It has what the finished units need from it.
// The names of the class, its published properties and TStorageLocation are in Menu.exe.
unit DaviLinkedDIB;

interface

uses
  SysUtils, Classes;

type
  TStorageLocation = (SL_INTERNAL, SL_EXTERNAL);

  TDaviLinkedDIB = class(TPersistent)
  private
    FUnk4: Integer;
    FStorage: TStorageLocation;
    FUnkC: TObject;
    FUnk10: TObject;
    function GetFilename: TFileName;
    procedure SetFilename(Value: TFileName);
  published
    property Storage: TStorageLocation read FStorage write FStorage;
    property Filename: TFileName read GetFilename write SetFilename;
  end;

implementation

// STUB: MENU 0x0045f9f4
// KEEP: TDaviLinkedDIB(nil).Filename;
function TDaviLinkedDIB.GetFilename: TFileName;
begin
end;

// STUB: MENU 0x0045fa14
// KEEP: TDaviLinkedDIB(nil).Filename := '';
procedure TDaviLinkedDIB.SetFilename(Value: TFileName);
begin
end;

end.

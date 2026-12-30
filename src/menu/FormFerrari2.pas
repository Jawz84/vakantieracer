// The message with the picture pop_gwin. The names of the unit, the class and FormShow are in Menu.exe.
unit FormFerrari2;

interface

uses
  FormGameMenuPopup;

type
  TfrmFerrari2 = class(TGameMenuPopup)
    procedure FormShow(Sender: TObject);
  end;

implementation

uses
  MenuData;

// FUNCTION: MENU 0x00472fa0
procedure TfrmFerrari2.FormShow(Sender: TObject);
begin
  inherited;
  Data.LoadPicture(imgBackGround, 'pop_gwin');
end;

end.

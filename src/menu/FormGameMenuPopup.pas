// The base class of the windows on top of a menu screen, such as messages and settings. The names are in
// Menu.exe.
unit FormGameMenuPopup;

interface

uses
  ExtCtrls, CaptionFrm, DaviGraphicButton;

type
  TGameMenuPopup = class(TCaptionForm)
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    imgBackGround: TImage;
    btnHelp: TDaviGraphicButton;
    procedure FormShow(Sender: TObject);
  end;

implementation

uses
  MenuStrings;

// FUNCTION: MENU 0x0046f09c
procedure TGameMenuPopup.FormShow(Sender: TObject);
begin
  btnHelp.Caption := Strings[18];
end;

end.

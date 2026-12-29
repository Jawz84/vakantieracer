// The message that asks for the CD. The names are in Menu.exe.
unit FormNoCd;

interface

uses
  StdCtrls, FormGameMenuPopup, DaviGraphicButton;

type
  TfrmNoCd = class(TGameMenuPopup)
    btnNo: TDaviGraphicButton;
    lblPutCd: TLabel;
    procedure FormShow(Sender: TObject);
  end;

implementation

uses
  MenuData;

// FUNCTION: MENU 0x0046f298
procedure TfrmNoCd.FormShow(Sender: TObject);
begin
  inherited;
  Data.LoadPicture(imgBackGround, 'pop_nocd');
end;

end.

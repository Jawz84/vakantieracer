// The window that asks for the player's name, for a new player and for a lap record.
// The names of the unit, the class, its published fields and the event handlers are in Menu.exe; the others
// are ours.
unit FormPlayerName;

interface

uses
  Forms, StdCtrls, ExtCtrls, CaptionFrm, DaviGraphicButton;

type
  TfrmPlayerName = class(TCaptionForm)
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    txtPlayerName: TEdit;
    lblEnterName: TLabel;
    imgBackGround: TImage;
    btnHelp: TDaviGraphicButton;
    procedure FormShow(Sender: TObject);
    procedure txtPlayerNameChange(Sender: TObject);
    procedure FormClose(Sender: TObject; var Action: TCloseAction);
    procedure btnHelpClick(Sender: TObject);
  private
    FUnk2E8: Integer;
  public
    Picture: string;
  end;

var
  frmPlayerName: TfrmPlayerName;

implementation

uses
  DirectSound, MenuData;

// FUNCTION: MENU 0x00485ec8
procedure TfrmPlayerName.FormShow(Sender: TObject);
begin
  Data.LoadPicture(imgBackGround, Picture);
  btnOk.Enabled := txtPlayerName.Text <> '';
  txtPlayerName.Color := $00D6FF;
  txtPlayerName.SetFocus;
  txtPlayerName.SelectAll;
end;

// FUNCTION: MENU 0x00485f80
procedure TfrmPlayerName.txtPlayerNameChange(Sender: TObject);
begin
  btnOk.Enabled := txtPlayerName.Text <> '';
end;

// The original does nothing with this test.
// FUNCTION: MENU 0x00485fe8
procedure TfrmPlayerName.FormClose(Sender: TObject; var Action: TCloseAction);
begin
  if SoundAvailable then;
end;

// FUNCTION: MENU 0x00486004
procedure TfrmPlayerName.btnHelpClick(Sender: TObject);
begin
  Application.HelpContext(20);
end;

end.

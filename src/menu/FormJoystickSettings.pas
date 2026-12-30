// The sensitivity of the joystick. The names of the unit, the class and its published members are in
// Menu.exe; the others are ours.
unit FormJoystickSettings;

interface

uses
  FormGameMenuPopup, DaviGraphicSlider, DataSettings;

type
  TfrmJoystickSettings = class(TGameMenuPopup)
    sldrSensitivity: TDaviGraphicSlider;
    procedure FormShow(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FControls: TControls;
    procedure ShowSettings;
    procedure SaveSettings;
  public
    // Has to be set before the form is shown
    property Controls: TControls read FControls write FControls;
  end;

implementation

uses
  Forms, MenuData;

// FUNCTION: MENU 0x0047580c
procedure TfrmJoystickSettings.FormShow(Sender: TObject);
begin
  inherited;
  Data.LoadPicture(imgBackGround, 'pop_joys');
  ShowSettings;
  btnOk.SetFocus;
end;

// FUNCTION: MENU 0x00475870
procedure TfrmJoystickSettings.btnOkClick(Sender: TObject);
begin
  SaveSettings;
end;

// FUNCTION: MENU 0x00475888
// KEEP: TfrmJoystickSettings.Create(nil);
procedure TfrmJoystickSettings.ShowSettings;
begin
  sldrSensitivity.Position := FControls.JoySensitivity;
end;

// FUNCTION: MENU 0x004758ac
// KEEP: TfrmJoystickSettings.Create(nil);
procedure TfrmJoystickSettings.SaveSettings;
begin
  FControls.JoySensitivity := sldrSensitivity.Position;
end;

// FUNCTION: MENU 0x004758d4
procedure TfrmJoystickSettings.btnHelpClick(Sender: TObject);
begin
  Application.HelpContext(18);
end;

end.

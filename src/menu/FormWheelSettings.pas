// The sensitivity of the steering wheel. The names of the unit, the class and its published members are in
// Menu.exe; the others are ours.
unit FormWheelSettings;

interface

uses
  FormGameMenuPopup, DaviGraphicSlider, DataSettings;

type
  TfrmWheelSettings = class(TGameMenuPopup)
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

// FUNCTION: MENU 0x00475b04
procedure TfrmWheelSettings.FormShow(Sender: TObject);
begin
  inherited;
  ShowSettings;
  Data.LoadPicture(imgBackGround, 'pop_whee');
end;

// FUNCTION: MENU 0x00475b58
procedure TfrmWheelSettings.btnOkClick(Sender: TObject);
begin
  SaveSettings;
end;

// FUNCTION: MENU 0x00475b70
// KEEP: TfrmWheelSettings.Create(nil);
procedure TfrmWheelSettings.ShowSettings;
begin
  sldrSensitivity.Position := FControls.WheelSensitivity;
end;

// FUNCTION: MENU 0x00475b94
// KEEP: TfrmWheelSettings.Create(nil);
procedure TfrmWheelSettings.SaveSettings;
begin
  FControls.WheelSensitivity := sldrSensitivity.Position;
end;

// FUNCTION: MENU 0x00475bbc
procedure TfrmWheelSettings.btnHelpClick(Sender: TObject);
begin
  Application.HelpContext(17);
end;

end.

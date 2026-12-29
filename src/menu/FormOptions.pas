// The options screen. The names of the unit, the class and its published members, CopySettingsToControls and
// CopyControlsToSettings are in Menu.exe; the others are ours. Assertions store their line numbers, so blank
// lines stand for lines of the original that we do not know.
unit FormOptions;

interface

uses
  SysUtils, Controls, Forms, StdCtrls, ExtCtrls, BaseForm, TransparentControl, DaviGraphicButton,
  DaviGraphicCheckBox, DaviGraphicRadioButton, DaviGraphicSlider, DaviImage, DaviWave, DataSettings;

type
  TfrmOptions = class(TGameMenuScreen)
    btnOk: TDaviGraphicButton;
    chkStartInfoOn: TDaviGraphicCheckBox;
    btnCancel: TDaviGraphicButton;
    lblStartInfoOn: TLabel;
    pnlControls: TTransparentControl;
    imgJoypad: TDaviImage;
    imgKeyboard: TDaviImage;
    imgWheel: TDaviImage;
    imgJoystick: TDaviImage;
    lblKeyboard: TLabel;
    optKeyboard: TDaviGraphicRadioButton;
    lblJoypad: TLabel;
    optJoypad: TDaviGraphicRadioButton;
    lblJoystick: TLabel;
    optJoystick: TDaviGraphicRadioButton;
    lblWheel: TLabel;
    optWheel: TDaviGraphicRadioButton;
    btnControls: TDaviGraphicButton;
    pnlVideo: TTransparentControl;
    imgVideoMedium: TDaviImage;
    imgVideoHigh: TDaviImage;
    imgVideoLow: TDaviImage;
    lblVideo3d: TLabel;
    lblVideoLow: TLabel;
    lblVideoHigh: TLabel;
    optVideoLow: TDaviGraphicRadioButton;
    optVideoHigh: TDaviGraphicRadioButton;
    btnVideoAdvanced: TDaviGraphicButton;
    chkVideo3d: TDaviGraphicCheckBox;
    optVideoMedium: TDaviGraphicRadioButton;
    lblVideoMedium: TLabel;
    wavIrritatingAsHell: TDaviWave;
    imgVideo3d: TImage;
    imgDisableLow: TImage;
    imgDisableHigh: TImage;
    sldrSound: TDaviGraphicSlider;
    sldrMusic: TDaviGraphicSlider;
    sldrVoice: TDaviGraphicSlider;
    imgMusicOn: TImage;
    imgSoundOn: TImage;
    imgVoiceOn: TImage;
    procedure btnCancelClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure sldrMusicChange(Sender: TObject);
    procedure FormShow(Sender: TObject);
    procedure sldrSoundChange(Sender: TObject);
    procedure lblStartInfoOnClick(Sender: TObject);
    procedure optKeyboardClick(Sender: TObject);
    procedure optJoypadClick(Sender: TObject);
    procedure optJoystickClick(Sender: TObject);
    procedure optWheelClick(Sender: TObject);
    procedure sldrVoiceChange(Sender: TObject);
    procedure btnControlsClick(Sender: TObject);
    procedure optVideoLowClick(Sender: TObject);
    procedure optVideoMediumClick(Sender: TObject);
    procedure optVideoHighClick(Sender: TObject);
    procedure chkVideo3dClick(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure btnVideoAdvancedClick(Sender: TObject);
    procedure lblVideoLowClick(Sender: TObject);
    procedure lblKeyboardClick(Sender: TObject);
    procedure lblJoypadClick(Sender: TObject);
    procedure lblJoystickClick(Sender: TObject);
    procedure lblWheelClick(Sender: TObject);
    procedure lblVideo3dClick(Sender: TObject);
    procedure lblVideoMediumClick(Sender: TObject);
    procedure lblVideoHighClick(Sender: TObject);
    procedure btnHelpClick(Sender: TObject);
  private
    FSettings: TSettings;
    procedure CopySettingsToControls;
    procedure CopyControlsToSettings;
    procedure ShowControlImage(Image: TDaviImage);
    procedure ShowVideoImage(Image: TDaviImage);
    procedure UpdateVideoOptions;
    procedure UpdateVideoImages;
    function HasOtherResolution: Boolean;
  end;

implementation

uses
  CoolBug, MenuData, MenuSoundUtils, DisplayModeUtils, FormMainScreen, FormKeySettings,
  FormJoystickSettings, FormWheelSettings, FormDisplaySettings;

// FUNCTION: MENU 0x0047c880
procedure TfrmOptions.btnCancelClick(Sender: TObject);
begin
  Debug.WriteString('options cancel. settings: ' + Data.Player.Settings.DumpToString);
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x0047c934
procedure TfrmOptions.btnOkClick(Sender: TObject);
begin
  CopyControlsToSettings;
  Debug.WriteString('options ok. tempsettings: ' + FSettings.DumpToString);
  Data.Player.Settings.Assign(FSettings);
  Debug.WriteString('options ok. settings: '#13 + Data.Player.Settings.DumpToString);
  ShowScreen(TfrmMainScreen);
end;

// FUNCTION: MENU 0x0047ca5c
procedure TfrmOptions.sldrMusicChange(Sender: TObject);
begin
  if sldrMusic.Position = 0 then
    imgMusicOn.Hide
  else
  begin
    imgMusicOn.Show;
    SetMusicVolume(sldrMusic.Position);
  end;
end;

// FUNCTION: MENU 0x0047cab0
procedure TfrmOptions.sldrSoundChange(Sender: TObject);
begin
  PlayWave(wavIrritatingAsHell, False, False, sldrSound.Position);
  if sldrSound.Position = 0 then
    imgSoundOn.Hide
  else
    imgSoundOn.Show;
end;

// FUNCTION: MENU 0x0047cb14
procedure TfrmOptions.sldrVoiceChange(Sender: TObject);
begin
  PlayWave(wavIrritatingAsHell, False, False, sldrVoice.Position);
  if sldrVoice.Position = 0 then
    imgVoiceOn.Hide
  else
    imgVoiceOn.Show;
end;

// FUNCTION: MENU 0x0047cb78
procedure TfrmOptions.FormShow(Sender: TObject);
begin
  inherited;
  Debug.WriteString('options formshow. settings: ' + Data.Player.Settings.DumpToString);
  FSettings.Assign(Data.Player.Settings);
  CopySettingsToControls;
  btnOk.SetFocus;
end;

























































// FUNCTION: MENU 0x0047cc64
// KEEP: TfrmOptions(nil).FormShow(nil);
procedure TfrmOptions.CopySettingsToControls;
begin
  Debug.WriteString('in CopySettingsToControls. resolution: ' + IntToStr(FSettings.Resolution));
  chkVideo3d.Checked := IsHighColor(FSettings.Resolution);
  optVideoLow.Checked := FSettings.Resolution in [0, 6];
  optVideoMedium.Checked := FSettings.Resolution in [1, 3];
  optVideoHigh.Checked := (FSettings.Resolution = 4) or HasOtherResolution;
  UpdateVideoImages;
  UpdateVideoOptions;
  chkStartInfoOn.Checked := FSettings.ShowStartInfo;
  sldrMusic.Position := FSettings.MusicVolume;
  if not FSettings.MusicOn then
    sldrMusic.Position := 0;
  sldrSound.Position := FSettings.EffectsVolume;
  if not FSettings.EffectsOn then
    sldrSound.Position := 0;
  sldrVoice.Position := FSettings.VoicesVolume;
  case FSettings.Controls.ControlType of
    1: optKeyboard.Click;
    2: optJoypad.Click;
    3: optJoystick.Click;
    4: optWheel.Click;
  else
    Assert(False, 'Unknown controler type specified');
  end;
  Debug.WriteString('in CopySettingsToControls. resolution: ' + IntToStr(FSettings.Resolution));
end;

// Bugs in the original: VoicesOn is not set, unlike MusicOn and EffectsOn. A resolution without a button here
// stays, also when the player chooses another one with the buttons.
// FUNCTION: MENU 0x0047cf7c
// KEEP: TfrmOptions(nil).btnOkClick(nil);
procedure TfrmOptions.CopyControlsToSettings;
begin
  Debug.WriteString('in CopyControlsToSettings. resolution: ' + IntToStr(FSettings.Resolution));
  if not HasOtherResolution then
  begin
    if optVideoLow.Checked then
    begin
      if chkVideo3d.Checked then
        FSettings.Resolution := 6
      else
        FSettings.Resolution := 0;
    end
    else if optVideoMedium.Checked then
    begin
      if chkVideo3d.Checked then
        FSettings.Resolution := 3
      else
        FSettings.Resolution := 1;
    end
    else if optVideoHigh.Checked then
      FSettings.Resolution := 4;
  end;
  FSettings.ShowStartInfo := chkStartInfoOn.Checked;
  FSettings.MusicVolume := sldrMusic.Position;
  FSettings.MusicOn := sldrMusic.Position > 0;
  FSettings.EffectsVolume := sldrSound.Position;
  FSettings.EffectsOn := sldrSound.Position > 0;
  FSettings.VoicesVolume := sldrVoice.Position;
  if optKeyboard.Checked then
    FSettings.Controls.ControlType := 1
  else if optJoypad.Checked then
    FSettings.Controls.ControlType := 2
  else if optJoystick.Checked then
    FSettings.Controls.ControlType := 3
  else if optWheel.Checked then
    FSettings.Controls.ControlType := 4;
  Debug.WriteString('out CopyControlsToSettings. resolution: ' + IntToStr(FSettings.Resolution));
end;

// FUNCTION: MENU 0x0047d2b0
procedure TfrmOptions.lblStartInfoOnClick(Sender: TObject);
begin
  chkStartInfoOn.Checked := not chkStartInfoOn.Checked;
end;





















// FUNCTION: MENU 0x0047d2e8
// KEEP: TfrmOptions(nil).optWheelClick(nil);
procedure TfrmOptions.ShowControlImage(Image: TDaviImage);
begin
  Assert((Image = imgKeyboard) or (Image = imgJoypad) or (Image = imgJoystick) or (Image = imgWheel));
  imgKeyboard.Visible := Image = imgKeyboard;
  imgJoypad.Visible := Image = imgJoypad;
  imgJoystick.Visible := Image = imgJoystick;
  imgWheel.Visible := Image = imgWheel;
end;

// FUNCTION: MENU 0x0047d3fc
procedure TfrmOptions.optKeyboardClick(Sender: TObject);
begin
  ShowControlImage(imgKeyboard);
  btnControls.Enabled := True;
end;

// FUNCTION: MENU 0x0047d430
procedure TfrmOptions.optJoypadClick(Sender: TObject);
begin
  ShowControlImage(imgJoypad);
  btnControls.Enabled := False;
end;

// FUNCTION: MENU 0x0047d464
procedure TfrmOptions.optJoystickClick(Sender: TObject);
begin
  ShowControlImage(imgJoystick);
  btnControls.Enabled := True;
end;

// FUNCTION: MENU 0x0047d498
procedure TfrmOptions.optWheelClick(Sender: TObject);
begin
  ShowControlImage(imgWheel);
  btnControls.Enabled := True;
end;















// FUNCTION: MENU 0x0047d4cc
procedure TfrmOptions.btnControlsClick(Sender: TObject);
var
  KeySettings: TfrmKeySettings;
  JoystickSettings: TfrmJoystickSettings;
  WheelSettings: TfrmWheelSettings;
begin
  if optKeyboard.Checked then
  begin
    KeySettings := TfrmKeySettings.Create(nil);
    KeySettings.Controls := FSettings.Controls;
    KeySettings.ShowModal;
    KeySettings.Free;
  end
  else if optJoystick.Checked then
  begin
    JoystickSettings := TfrmJoystickSettings.Create(nil);
    JoystickSettings.Controls := FSettings.Controls;
    JoystickSettings.ShowModal;
    JoystickSettings.Free;
  end
  else if optWheel.Checked then
  begin
    WheelSettings := TfrmWheelSettings.Create(nil);
    WheelSettings.Controls := FSettings.Controls;
    WheelSettings.ShowModal;
    WheelSettings.Free;
  end
  else
    Assert(False, 'Unknown or invalid controler type selected');
end;








// FUNCTION: MENU 0x0047d640
// KEEP: TfrmOptions(nil).optVideoLowClick(nil);
procedure TfrmOptions.ShowVideoImage(Image: TDaviImage);
begin
  Assert((Image = imgVideoLow) or (Image = imgVideoMedium) or (Image = imgVideoHigh));
  imgVideoLow.Visible := Image = imgVideoLow;
  imgVideoMedium.Visible := Image = imgVideoMedium;
  imgVideoHigh.Visible := Image = imgVideoHigh;
end;

// FUNCTION: MENU 0x0047d72c
procedure TfrmOptions.optVideoLowClick(Sender: TObject);
begin
  ShowVideoImage(imgVideoLow);
end;

// FUNCTION: MENU 0x0047d750
procedure TfrmOptions.optVideoMediumClick(Sender: TObject);
begin
  ShowVideoImage(imgVideoMedium);
end;

// FUNCTION: MENU 0x0047d774
procedure TfrmOptions.optVideoHighClick(Sender: TObject);
begin
  ShowVideoImage(imgVideoHigh);
end;

// FUNCTION: MENU 0x0047d798
procedure TfrmOptions.chkVideo3dClick(Sender: TObject);
begin
  UpdateVideoOptions;
  UpdateVideoImages;
  if (not optVideoLow.Enabled and optVideoLow.Checked) or
    (not optVideoHigh.Enabled and optVideoHigh.Checked) then
    optVideoMedium.Click;
end;

// FUNCTION: MENU 0x0047d81c
procedure TfrmOptions.FormDestroy(Sender: TObject);
begin
  inherited;
  SetMusicVolume(Data.Player.Settings.MusicVolume);
  FSettings.Free;
  FSettings := nil;
end;

// FUNCTION: MENU 0x0047d868
procedure TfrmOptions.FormCreate(Sender: TObject);
begin
  inherited;
  FSettings := TSettings.Create;
  Data.LoadPicture(imgDisableLow, 'OPT_DLOW');
  Data.LoadPicture(imgDisableHigh, 'OPT_DHIG');
  Data.LoadPicture(imgVoiceOn, 'OPT_STE1');
  Data.LoadPicture(imgMusicOn, 'OPT_MUZ1');
  Data.LoadPicture(imgSoundOn, 'OPT_SFX1');
end;

// FUNCTION: MENU 0x0047d980
procedure TfrmOptions.btnVideoAdvancedClick(Sender: TObject);
var
  DisplaySettings: TfrmDisplaySettings;
begin
  Debug.WriteString('in btnVideoAdvancedClick. resolution: ' + IntToStr(FSettings.Resolution));
  CopyControlsToSettings;
  DisplaySettings := TfrmDisplaySettings.Create(nil);
  DisplaySettings.Settings := FSettings;
  if DisplaySettings.ShowModal = mrOk then
    CopySettingsToControls;
  DisplaySettings.Free;
  Debug.WriteString('out btnVideoAdvancedClick. resolution: ' + IntToStr(FSettings.Resolution));
end;

// FUNCTION: MENU 0x0047dad8
// KEEP: TfrmOptions(nil).chkVideo3dClick(nil);
procedure TfrmOptions.UpdateVideoOptions;
begin
  optVideoLow.Enabled := not chkVideo3d.Checked;
  imgDisableLow.Visible := chkVideo3d.Checked;
  optVideoHigh.Enabled := chkVideo3d.Checked;
  imgDisableHigh.Visible := not chkVideo3d.Checked;
end;

// FUNCTION: MENU 0x0047db6c
// KEEP: TfrmOptions(nil).chkVideo3dClick(nil);
procedure TfrmOptions.UpdateVideoImages;
begin
  imgVideoLow.Visible := optVideoLow.Checked;
  imgVideoMedium.Visible := optVideoMedium.Checked;
  imgVideoHigh.Visible := optVideoHigh.Checked or HasOtherResolution;
  imgVideo3d.Visible := chkVideo3d.Checked;
end;

// FUNCTION: MENU 0x0047dc10
procedure TfrmOptions.lblKeyboardClick(Sender: TObject);
begin
  optKeyboard.Click;
end;

// FUNCTION: MENU 0x0047dc34
procedure TfrmOptions.lblJoypadClick(Sender: TObject);
begin
  optJoypad.Click;
end;

// FUNCTION: MENU 0x0047dc58
procedure TfrmOptions.lblJoystickClick(Sender: TObject);
begin
  optJoystick.Click;
end;

// FUNCTION: MENU 0x0047dc7c
procedure TfrmOptions.lblWheelClick(Sender: TObject);
begin
  optWheel.Click;
end;

// FUNCTION: MENU 0x0047dca0
procedure TfrmOptions.lblVideo3dClick(Sender: TObject);
begin
  chkVideo3d.Click;
end;

// FUNCTION: MENU 0x0047dcc4
procedure TfrmOptions.lblVideoLowClick(Sender: TObject);
begin
  if optVideoLow.Enabled then
    optVideoLow.Click;
end;

// FUNCTION: MENU 0x0047dcfc
procedure TfrmOptions.lblVideoMediumClick(Sender: TObject);
begin
  if optVideoMedium.Enabled then
    optVideoMedium.Click;
end;

// FUNCTION: MENU 0x0047dd34
procedure TfrmOptions.lblVideoHighClick(Sender: TObject);
begin
  if optVideoHigh.Enabled then
    optVideoHigh.Click;
end;

// Is this a resolution that has no button here?
// FUNCTION: MENU 0x0047dd6c
// KEEP: TfrmOptions(nil).chkVideo3dClick(nil);
function TfrmOptions.HasOtherResolution: Boolean;
begin
  if (FSettings.Resolution <> 0) and (FSettings.Resolution <> 6) and (FSettings.Resolution <> 1) and
    (FSettings.Resolution <> 3) and (FSettings.Resolution <> 4) then
    Result := True
  else
    Result := False;
end;

// FUNCTION: MENU 0x0047ddd4
procedure TfrmOptions.btnHelpClick(Sender: TObject);
begin
  inherited;
  Application.HelpContext(23);
end;

end.

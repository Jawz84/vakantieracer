// The display settings. The names of the unit, the class and its published members are in Menu.exe; the
// others are ours.
unit FormDisplaySettings;

interface

uses
  Classes, StdCtrls, ComCtrls, FormGameMenuPopup, DataSettings;

type
  TfrmDisplaySettings = class(TGameMenuPopup)
    lblDriver: TLabel;
    cboDriver: TComboBox;
    cboResolution: TComboBox;
    lblResolution: TLabel;
    lblDriverExplanation: TLabel;
    lblResolutionExplanation: TLabel;
    lblBrightness: TLabel;
    lblBrightnessLight: TLabel;
    lblBrightnessDark: TLabel;
    lblSolvingProblems: TLabel;
    lblBilinearFiltering: TLabel;
    lblAlphaBlending: TLabel;
    lblRenderToVideoMemory: TLabel;
    lblWaitVbl: TLabel;
    lblBilinearFilteringExplanation: TLabel;
    lblAlphaBlendingExplanation: TLabel;
    lblRenderToVideoMemoryExplanation: TLabel;
    lblWaitVblExplanation: TLabel;
    PageControl: TPageControl;
    pnlGeneral: TTabSheet;
    pnlProblems: TTabSheet;
    btnBrightnessLight: TRadioButton;
    btnBrightnessDark: TRadioButton;
    btnBilinearFiltering: TCheckBox;
    btnAlphaBlending: TCheckBox;
    btnRenderToVideoMemory: TCheckBox;
    btnWaitVbl: TCheckBox;
    btnOk1: TButton;
    btnCancel1: TButton;
    btnHelpStd: TButton;
    procedure FormShow(Sender: TObject);
    procedure cboDriverChange(Sender: TObject);
    procedure lblBrightnessLightClick(Sender: TObject);
    procedure lblBrightnessDarkClick(Sender: TObject);
    procedure lblBilinearFilteringClick(Sender: TObject);
    procedure lblAlphaBlendingClick(Sender: TObject);
    procedure lblRenderToVideoMemoryClick(Sender: TObject);
    procedure lblWaitVblClick(Sender: TObject);
    procedure btnOkClick(Sender: TObject);
    procedure FormCreate(Sender: TObject);
    procedure FormDestroy(Sender: TObject);
    procedure btnCancel1Click(Sender: TObject);
    procedure btnHelpStdClick(Sender: TObject);
  private
    FSettings: TSettings;
    procedure ShowSettings;
    procedure SaveSettings;
    function HasHighColor: Boolean;
  public
    // Has to be set before the form is shown
    property Settings: TSettings read FSettings write FSettings;
  end;

implementation

uses
  Windows, SysUtils, Forms, ComObj, DirectX, DisplayModeUtils, MenuData, MenuStrings;

// Bug in the original: "or" where "and" was meant, so every format counts as RGB.
// FUNCTION: MENU 0x0047b4ac
// KEEP: TfrmDisplaySettings.Create(nil);
function GetBitsPerPixel(const PixelFormat: TDDPixelFormat): Byte;
begin
  if PixelFormat.dwFlags or DDPF_RGB <> 0 then
    Result := PixelFormat.dwRGBBitCount
  else
    Result := 0;
end;

// FUNCTION: MENU 0x0047b4e4
// KEEP: TfrmDisplaySettings.Create(nil);
function AddDriver(Guid: PGUID; Description, Name: PChar; Items: TStrings): BOOL; stdcall;
var
  NewGuid: PGUID;
begin
  if Guid <> nil then
  begin
    New(NewGuid);
    NewGuid^ := Guid^;
  end
  else
    NewGuid := nil;
  Items.AddObject(Description, TObject(NewGuid));
  Result := True;
end;

// FUNCTION: MENU 0x0047b574
// KEEP: TfrmDisplaySettings.Create(nil);
function AddDisplayMode(const Desc: TDDSurfaceDesc; Items: TStrings): HResult; stdcall;
var
  Mode: Integer;
begin
  Mode := FindDisplayMode(Desc.dwWidth, Desc.dwHeight, GetBitsPerPixel(Desc.ddpfPixelFormat));
  if Mode <> -1 then
    Items.AddObject(Format('%d x %d', [Desc.dwWidth, Desc.dwHeight]), TObject(Mode));
  Result := DDENUMRET_OK;
end;

// FUNCTION: MENU 0x0047b64c
procedure TfrmDisplaySettings.FormShow(Sender: TObject);
begin
  inherited;
  PageControl.Pages[0].Caption := Strings[22];
  PageControl.Pages[1].Caption := Strings[23];
  ShowSettings;
  btnOk1.SetFocus;
end;

// FUNCTION: MENU 0x0047b6c0
procedure TfrmDisplaySettings.btnOkClick(Sender: TObject);
begin
  SaveSettings;
end;

// Bugs in the original: RenderFocus is changed in the settings of the player and not in FSettings, so Cancel
// does not undo it. ShowSettings calls this too, which clears the check box that it has just set.
// FUNCTION: MENU 0x0047b8b0
procedure TfrmDisplaySettings.cboDriverChange(Sender: TObject);

  // FUNCTION: MENU 0x0047b6d8
  // KEEP: TfrmDisplaySettings.Create(nil);
  procedure AddDisplayModes;
  var
    DirectDraw: IDirectDraw;
    Guid: PGUID;
  begin
    Guid := PGUID(cboDriver.Items.Objects[cboDriver.ItemIndex]);
    OleCheck(DirectDrawCreate(Guid, DirectDraw, nil));
    OleCheck(DirectDraw.EnumDisplayModes(0, TDDSurfaceDesc(nil^), cboResolution.Items, @AddDisplayMode));
  end;

  // FUNCTION: MENU 0x0047b784
  // KEEP: TfrmDisplaySettings.Create(nil);
  procedure SelectMode(Mode: Integer);
  var
    I: Integer;
  begin
    for I := 0 to cboResolution.Items.Count - 1 do
      if Integer(cboResolution.Items.Objects[I]) = Mode then
      begin
        cboResolution.ItemIndex := I;
        Break;
      end;
  end;

  // FUNCTION: MENU 0x0047b800
  // KEEP: TfrmDisplaySettings.Create(nil);
  procedure AddMode(Mode: Integer);
  begin
    cboResolution.Items.AddObject(Format('%d x %d', [GetDisplayMode(Mode).Width, GetDisplayMode(Mode).Height]),
      TObject(Mode));
  end;

begin
  cboResolution.Items.Clear;
  cboResolution.ItemIndex := -1;
  if cboDriver.ItemIndex >= 0 then
  begin
    Data.Player.Settings.RenderFocus := 1;
    btnRenderToVideoMemory.Checked := False;
    if cboDriver.ItemIndex > 1 then
    begin
      AddDisplayModes;
      cboResolution.Enabled := True;
      SelectMode(FSettings.Resolution);
    end
    else
    begin
      if IsHighColor(FSettings.Resolution) then
      begin
        AddMode(3);
        SelectMode(3);
      end
      else
      begin
        // Mode 2 has no size in DisplayModeUtils, so the list shows "0 x 0".
        AddMode(2);
        SelectMode(2);
      end;
      cboResolution.Enabled := False;
    end;
  end;
end;

// FUNCTION: MENU 0x0047b9bc
procedure TfrmDisplaySettings.lblBrightnessLightClick(Sender: TObject);
begin
  btnBrightnessLight.Checked := True;
end;

// FUNCTION: MENU 0x0047b9e0
procedure TfrmDisplaySettings.lblBrightnessDarkClick(Sender: TObject);
begin
  btnBrightnessDark.Checked := True;
end;

// FUNCTION: MENU 0x0047ba04
procedure TfrmDisplaySettings.lblBilinearFilteringClick(Sender: TObject);
begin
  btnBilinearFiltering.Checked := not btnBilinearFiltering.Checked;
end;

// FUNCTION: MENU 0x0047ba3c
procedure TfrmDisplaySettings.lblAlphaBlendingClick(Sender: TObject);
begin
  btnAlphaBlending.Checked := not btnAlphaBlending.Checked;
end;

// FUNCTION: MENU 0x0047ba74
procedure TfrmDisplaySettings.lblRenderToVideoMemoryClick(Sender: TObject);
begin
  btnRenderToVideoMemory.Checked := not btnRenderToVideoMemory.Checked;
end;

// FUNCTION: MENU 0x0047baac
procedure TfrmDisplaySettings.lblWaitVblClick(Sender: TObject);
begin
  btnWaitVbl.Checked := not btnWaitVbl.Checked;
end;

// FUNCTION: MENU 0x0047bae4
// KEEP: TfrmDisplaySettings.Create(nil);
procedure TfrmDisplaySettings.ShowSettings;
begin
  btnBilinearFiltering.Checked := FSettings.BilinearFiltering;
  btnBilinearFiltering.Enabled := HasHighColor;
  btnAlphaBlending.Checked := FSettings.AlphaBlending;
  btnAlphaBlending.Enabled := HasHighColor;
  btnRenderToVideoMemory.Checked := FSettings.RenderFocus = 0;
  btnWaitVbl.Checked := FSettings.WaitVbl;
  btnBrightnessLight.Checked := FSettings.Gamma = 0;
  btnBrightnessLight.Enabled := HasHighColor;
  btnBrightnessDark.Checked := FSettings.Gamma = 1;
  btnBrightnessDark.Enabled := HasHighColor;
  if FSettings.DriverIndex in [0..cboDriver.Items.Count - 1] then
    cboDriver.ItemIndex := FSettings.DriverIndex + 1;
  cboDriverChange(cboDriver);
  if cboDriver.ItemIndex > 1 then
    cboResolution.Text := Format('%d x %d', [GetDisplayMode(FSettings.Resolution).Width,
      GetDisplayMode(FSettings.Resolution).Height]);
  cboResolution.Enabled := HasHighColor;
end;

// Bug in the original: TSettings.Assign copies only the pointer DriverGuid, so the settings of the player still
// point to the memory that is freed here.
// FUNCTION: MENU 0x0047bda0
// KEEP: TfrmDisplaySettings.Create(nil);
procedure TfrmDisplaySettings.SaveSettings;

  // FUNCTION: MENU 0x0047bd60
  // KEEP: TfrmDisplaySettings.Create(nil);
  function CopyGuid(Guid: PGUID): PGUID;
  begin
    if Guid <> nil then
    begin
      New(Result);
      Result^ := Guid^;
    end
    else
      Result := nil;
  end;

begin
  FSettings.BilinearFiltering := btnBilinearFiltering.Checked;
  FSettings.AlphaBlending := btnAlphaBlending.Checked;
  if btnRenderToVideoMemory.Checked then
    FSettings.RenderFocus := 0
  else
    FSettings.RenderFocus := 1;
  FSettings.WaitVbl := btnWaitVbl.Checked;
  if btnBrightnessLight.Checked then
    FSettings.Gamma := 0
  else
    FSettings.Gamma := 1;
  if cboDriver.ItemIndex > -1 then
  begin
    FSettings.DriverIndex := cboDriver.ItemIndex - 1;
    if FSettings.DriverGuid <> nil then
      FreeMem(FSettings.DriverGuid);
    FSettings.DriverGuid := CopyGuid(PGUID(cboDriver.Items.Objects[cboDriver.ItemIndex]));
    FSettings.HasDriverGuid := True;
  end;
  if cboResolution.ItemIndex > -1 then
  begin
    FSettings.Resolution := Integer(cboResolution.Items.Objects[cboResolution.ItemIndex]);
    OutputDebugString(PChar(Format('Resolution set to %d (%dx%dx%d)', [FSettings.Resolution,
      GetDisplayMode(FSettings.Resolution).Width, GetDisplayMode(FSettings.Resolution).Height,
      GetDisplayMode(FSettings.Resolution).BitsPerPixel])));
  end;
end;

// FUNCTION: MENU 0x0047c044
procedure TfrmDisplaySettings.FormCreate(Sender: TObject);
begin
  DirectDrawEnumerate(@AddDriver, cboDriver.Items);
end;

// FUNCTION: MENU 0x0047c070
procedure TfrmDisplaySettings.FormDestroy(Sender: TObject);
begin
  while cboDriver.Items.Count > 2 do
  begin
    FreeMem(Pointer(cboDriver.Items.Objects[2]));
    cboDriver.Items.Delete(2);
  end;
end;

// FUNCTION: MENU 0x0047c0d4
// KEEP: TfrmDisplaySettings.Create(nil);
function TfrmDisplaySettings.HasHighColor: Boolean;
begin
  Result := IsHighColor(FSettings.Resolution);
end;

// FUNCTION: MENU 0x0047c0f8
procedure TfrmDisplaySettings.btnCancel1Click(Sender: TObject);
begin
  Close;
end;

// FUNCTION: MENU 0x0047c110
procedure TfrmDisplaySettings.btnHelpStdClick(Sender: TObject);
begin
  if PageControl.ActivePageIndex = 0 then
    Application.HelpContext(24)
  else
    Application.HelpContext(11);
end;

end.

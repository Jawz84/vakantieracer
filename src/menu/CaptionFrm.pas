// Forms that read their texts, fonts and places from MenuCaps.ini. The names of the unit and the class
// are in Menu.exe; the others are ours.
unit CaptionFrm;

interface

uses
  Classes, Graphics, Forms;

type
  TCaptionForm = class(TForm)
  private
    function GetMenuFont(Index: Integer): TFont;
    procedure ReadCaptions;
  protected
    procedure Loaded; override;
  public
    constructor Create(AOwner: TComponent); override;
    procedure CaptionsSet; virtual;
  end;

implementation

uses
  Windows, SysUtils, StdCtrls, ExtCtrls, IniFiles, DaviGraphicButton, DaviGraphicGrid,
  DaviStatusIndicator, MenuData;

type
  TDefaultValues = record
    Caption: string;
    Hint: string;
    Font: Integer;
    FontSize: Integer;
    ButtonFontSize: Integer;
    FontColor: TColor;
    ButtonFontColor: TColor;
    DisabledFontColor: TColor;
    HighlightSize: Integer;
    HighlightColor: TColor;
    HeaderSize: Integer;
    HeaderColor: TColor;
    ColWidths: array[0..9] of Integer;
  end;

const
  DefaultSection = 'Default';
  CaptionKey = 'Caption';
  HintKey = 'Hint';
  FontKey = 'Font';
  FontSizeKey = 'FontSize';
  FontColorKey = 'FontColor';
  LeftKey = 'Left';
  TopKey = 'Top';

var
  Ini: TIniFile;
  Defaults: TDefaultValues;
  I: Integer;

// FUNCTION: MENU 0x00490ad0
constructor TCaptionForm.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ReadCaptions;
  CaptionsSet;
end;

// FUNCTION: MENU 0x00490b2c
procedure TCaptionForm.CaptionsSet;
begin
end;

// FUNCTION: MENU 0x00490b38
// KEEP: TCaptionForm.Create(nil);
function TCaptionForm.GetMenuFont(Index: Integer): TFont;
begin
  case Index of
    1: Result := Data.MenuFont1.Font;
  else
    Result := Data.MenuFont2.Font;
  end;
end;

// FUNCTION: MENU 0x00490b74
// KEEP: TCaptionForm.Create(nil);
procedure TCaptionForm.Loaded;
begin
  inherited Loaded;
end;

// FUNCTION: MENU 0x00490b88
// KEEP: TCaptionForm.Create(nil);
procedure TCaptionForm.ReadCaptions;
var
  I, Col: Integer;
  Component: TComponent;
  Lbl: TLabel;
  Button: TButton;
  Edit: TEdit;
  Indicator: TDaviStatusIndicator;
  Grid: TDaviGraphicGrid;
  Image: TImage;
  Prefix: string;
  Size: Integer;
begin
  for I := 0 to ComponentCount - 1 do
  begin
    Component := Components[I];
    Prefix := Component.Name + '.';
    if Component is TImage then
    begin
      Image := TImage(Component);
      Image.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Image.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Image.Left);
      Image.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Image.Top);
    end;
    if Component is TLabel then
    begin
      Lbl := TLabel(Component);
      Lbl.Font := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Lbl.Caption := Ini.ReadString(ClassName, Prefix + CaptionKey, Defaults.Caption);
      Lbl.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Size := Ini.ReadInteger(ClassName, Prefix + FontSizeKey, Defaults.FontSize);
      Lbl.Font.Height := -MulDiv(Size, 96, 72);
      Lbl.Font.Color := Ini.ReadInteger(ClassName, Prefix + FontColorKey, Defaults.FontColor);
      Lbl.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Lbl.Left);
      Lbl.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Lbl.Top);
    end;
    if Component is TButton then
    begin
      Button := TButton(Component);
      Button.Font := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Button.Caption := Ini.ReadString(ClassName, Prefix + CaptionKey, Defaults.Caption);
      Button.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Size := Ini.ReadInteger(ClassName, Prefix + FontSizeKey, Defaults.ButtonFontSize);
      Button.Font.Height := -MulDiv(Size, 96, 72);
      Button.Font.Color := Ini.ReadInteger(ClassName, Prefix + FontColorKey, Defaults.ButtonFontColor);
      Button.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Button.Left);
      Button.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Button.Top);
      if Button is TDaviGraphicButton then
        (Button as TDaviGraphicButton).DisabledFontColor :=
          Ini.ReadInteger(ClassName, Prefix + 'DisabledFontColor', Defaults.DisabledFontColor);
    end;
    if Component is TEdit then
    begin
      Edit := TEdit(Component);
      Edit.Font := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Edit.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Edit.Font.Size := Ini.ReadInteger(ClassName, Prefix + FontSizeKey, Defaults.FontSize);
      Edit.Font.Color := Ini.ReadInteger(ClassName, Prefix + FontColorKey, clWindowText);
      Edit.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Edit.Left);
      Edit.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Edit.Top);
    end;
    if Component is TDaviStatusIndicator then
    begin
      Indicator := TDaviStatusIndicator(Component);
      Indicator.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Indicator.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Indicator.Left);
      Indicator.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Indicator.Top);
    end;
    if Component is TDaviGraphicGrid then
    begin
      Grid := TDaviGraphicGrid(Component);
      Grid.Font := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Grid.Hint := Ini.ReadString(ClassName, Prefix + HintKey, Defaults.Hint);
      Size := Ini.ReadInteger(ClassName, Prefix + FontSizeKey, Defaults.FontSize);
      Grid.Font.Height := -MulDiv(Size, 96, 72);
      Grid.Font.Color := Ini.ReadInteger(ClassName, Prefix + FontColorKey, Defaults.FontColor);
      Grid.FontHighlight := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Size := Ini.ReadInteger(ClassName, Prefix + 'HighlightSize', Defaults.HighlightSize);
      Grid.FontHighlight.Height := -MulDiv(Size, 96, 72);
      Grid.FontHighlight.Color := Ini.ReadInteger(ClassName, Prefix + 'HighlightColor', Defaults.HighlightColor);
      Grid.FontHeader := GetMenuFont(Ini.ReadInteger(ClassName, Prefix + FontKey, Defaults.Font));
      Size := Ini.ReadInteger(ClassName, Prefix + 'HeaderSize', Defaults.HeaderSize);
      Grid.FontHeader.Height := -MulDiv(Size, 96, 72);
      Grid.FontHeader.Color := Ini.ReadInteger(ClassName, Prefix + 'HeaderColor', Defaults.HeaderColor);
      Grid.Left := Ini.ReadInteger(ClassName, Prefix + LeftKey, Grid.Left);
      Grid.Top := Ini.ReadInteger(ClassName, Prefix + TopKey, Grid.Top);
      for Col := 0 to Grid.ColCount - 1 do
        Grid.ColWidths[Col] := Ini.ReadInteger(ClassName, Prefix + 'ColWidth' + IntToStr(Col),
          Defaults.ColWidths[Col]);
    end;
  end;
end;

// FUNCTION: MENU 0x00491e64
initialization
  Ini := TIniFile.Create(ExtractFilePath(Application.ExeName) + 'MenuCaps.ini');
  Defaults.Caption := Ini.ReadString(DefaultSection, CaptionKey, '<No Value>');
  Defaults.Hint := Ini.ReadString(DefaultSection, HintKey, '');
  Defaults.Font := Ini.ReadInteger(DefaultSection, FontKey, 1);
  Defaults.FontSize := Ini.ReadInteger(DefaultSection, FontSizeKey, 10);
  Defaults.ButtonFontSize := Ini.ReadInteger(DefaultSection, 'BtnFontSize', 10);
  Defaults.FontColor := Ini.ReadInteger(DefaultSection, FontColorKey, clWhite);
  Defaults.ButtonFontColor := Ini.ReadInteger(DefaultSection, 'BtnFontColor', clWhite);
  Defaults.DisabledFontColor := Ini.ReadInteger(DefaultSection, 'DisabledFontColor', clSilver);
  Defaults.HighlightSize := Ini.ReadInteger(DefaultSection, 'HighlightSize', 10);
  Defaults.HighlightColor := Ini.ReadInteger(DefaultSection, 'HighlightColor', clYellow);
  Defaults.HeaderSize := Ini.ReadInteger(DefaultSection, 'HeaderSize', 10);
  Defaults.HeaderColor := Ini.ReadInteger(DefaultSection, 'HeaderColor', clWhite);
  for I := 0 to 9 do
    Defaults.ColWidths[I] := Ini.ReadInteger(DefaultSection, 'ColWidth' + IntToStr(I), 100);
// FUNCTION: MENU 0x00491e10
finalization
  Ini.Free;
  Ini := nil;
end.

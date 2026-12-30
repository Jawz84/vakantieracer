// FOLDER: d:\entertainmentlib
// A button that stays down until it is clicked again. The names of the class and of Checked are in
// Menu.exe; Toggle and the fields are ours.
unit DaviGraphicCheckBox;

interface

uses
  Windows, DaviGraphicButton;

type
  TDaviGraphicCheckBox = class(TDaviGraphicButton)
  protected
    FChecked: Boolean;
    function GetChecked: Boolean; override;
    procedure SetChecked(Value: Boolean); override;
    procedure DrawItem(const DrawItemStruct: TDrawItemStruct); override;
    procedure Toggle; virtual;
  public
    procedure Click; override;
  published
    property Checked;
  end;

implementation

uses
  Classes, Graphics, DaviGraphicDefinition;

// FUNCTION: MENU 0x0047259c
procedure TDaviGraphicCheckBox.Click;
begin
  Toggle;
  inherited Click;
end;

// FUNCTION: MENU 0x004725bc
// KEEP: TDaviGraphicCheckBox.Create(nil);
procedure TDaviGraphicCheckBox.Toggle;
begin
  Checked := not Checked;
end;

// FUNCTION: MENU 0x004725e4
// KEEP: TDaviGraphicCheckBox.Create(nil);
procedure TDaviGraphicCheckBox.DrawItem(const DrawItemStruct: TDrawItemStruct);
var
  IsDown, HasFocus: Boolean;
  Graphic: TGraphic;
  R, CaptionRect: TRect;
begin
  FCanvas.Handle := DrawItemStruct.hDC;
  R := ClientRect;
  if FDefinition = nil then
    DrawFrameControl(FCanvas.Handle, R, DFC_BUTTON, DFCS_BUTTONCHECK)
  else
  begin
    IsDown := (DrawItemStruct.itemState and ODS_SELECTED <> 0) and FMouseInside;
    HasFocus := DrawItemStruct.itemState and ODS_FOCUS <> 0;
    if not Enabled then
    begin
      SetState(gsDisabled);
      Graphic := FDefinition.GetGraphicOrUp(Ord(gsDisabled));
    end
    else if Checked or IsDown then
    begin
      SetState(gsDown);
      Graphic := FDefinition.GetGraphicOrUp(Ord(gsDown));
    end
    else if FMouseInside then
    begin
      SetState(gsHovered);
      Graphic := FDefinition.GetGraphicOrUp(Ord(gsHovered));
    end
    else if HasFocus then
    begin
      SetState(gsFocused);
      Graphic := FDefinition.GetGraphicOrUp(Ord(gsFocused));
    end
    else
    begin
      SetState(gsUp);
      Graphic := FDefinition.GetGraphicOrUp(Ord(gsUp));
    end;
    FCanvas.Draw(0, 0, Graphic);
    FCanvas.Font := Font;
    FCanvas.Brush.Style := bsClear;
    CaptionRect := FDefinition.GetCaptionRect(FState);
    DrawText(FCanvas.Handle, PChar(Caption), -1, CaptionRect, DT_CENTER or DT_VCENTER or DT_SINGLELINE);
    if csDesigning in ComponentState then
    begin
      FCanvas.Brush.Color := clWhite;
      FCanvas.FrameRect(ClientRect);
    end;
    FCanvas.Handle := 0;
  end;
end;

// FUNCTION: MENU 0x00472844
// KEEP: TDaviGraphicCheckBox.Create(nil);
function TDaviGraphicCheckBox.GetChecked: Boolean;
begin
  Result := FChecked;
end;

// FUNCTION: MENU 0x00472860
// KEEP: TDaviGraphicCheckBox.Create(nil);
procedure TDaviGraphicCheckBox.SetChecked(Value: Boolean);
begin
  if FChecked <> Value then
  begin
    FChecked := Value;
    Invalidate;
  end;
end;

end.

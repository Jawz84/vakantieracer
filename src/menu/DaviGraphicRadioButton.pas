// FOLDER: d:\entertainmentlib
// A check box that switches the other ones on the same parent off. The name of the class is in Menu.exe;
// Toggle is ours.
unit DaviGraphicRadioButton;

interface

uses
  Windows, DaviGraphicCheckBox;

type
  TDaviGraphicRadioButton = class(TDaviGraphicCheckBox)
  protected
    procedure SetChecked(Value: Boolean); override;
    procedure DrawItem(const DrawItemStruct: TDrawItemStruct); override;
    procedure Toggle; override;
  end;

implementation

uses
  Classes, Graphics, DaviGraphicDefinition;

// FUNCTION: MENU 0x00472a3c
// KEEP: TDaviGraphicRadioButton.Create(nil);
procedure TDaviGraphicRadioButton.Toggle;
begin
  if not Checked then
    Checked := True;
end;

// FUNCTION: MENU 0x00472a64
// KEEP: TDaviGraphicRadioButton.Create(nil);
procedure TDaviGraphicRadioButton.DrawItem(const DrawItemStruct: TDrawItemStruct);
var
  IsDown, HasFocus: Boolean;
  Graphic: TGraphic;
  R, CaptionRect: TRect;
begin
  FCanvas.Handle := DrawItemStruct.hDC;
  R := ClientRect;
  if FDefinition = nil then
    DrawFrameControl(FCanvas.Handle, R, DFC_BUTTON, DFCS_BUTTONRADIO)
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

// FUNCTION: MENU 0x00472cc4
// KEEP: TDaviGraphicRadioButton.Create(nil);
procedure TDaviGraphicRadioButton.SetChecked(Value: Boolean);
var
  I: Integer;
begin
  if FChecked <> Value then
  begin
    FChecked := Value;
    if Value and (Parent <> nil) then
      for I := 0 to Parent.ControlCount - 1 do
        if (Parent.Controls[I] is TDaviGraphicRadioButton) and (Parent.Controls[I] <> Self) then
        begin
          (Parent.Controls[I] as TDaviGraphicRadioButton).FChecked := not Value;
          (Parent.Controls[I] as TDaviGraphicRadioButton).Invalidate;
        end;
    Invalidate;
  end;
end;

end.

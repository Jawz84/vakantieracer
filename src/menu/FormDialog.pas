// The message box of the menu. The names of the unit, the class and its published fields are in Menu.exe; the others are ours.
unit FormDialog;

interface

uses
  Windows, Messages, Classes, Forms, StdCtrls, ExtCtrls, CaptionFrm, DaviGraphicButton;

type
  TDialogButton = (dbOk, dbCancel, dbYes, dbNo);
  TDialogButtons = set of TDialogButton;

  TDialogOption = (doUnk0, doMenuBitmap);
  TDialogOptions = set of TDialogOption;

  TfrmMenuDialog = class(TCaptionForm)
    lblDialogText: TLabel;
    btnOk: TDaviGraphicButton;
    btnCancel: TDaviGraphicButton;
    btnYes: TDaviGraphicButton;
    btnNo: TDaviGraphicButton;
    Image1: TImage;
    lblTitle: TLabel;
  private
    procedure WMNCHitTest(var Message: TWMNCHitTest); message WM_NCHITTEST;
  end;

const
  OkButton: TDialogButtons = [dbOk];
  YesNoButtons: TDialogButtons = [dbYes, dbNo];

function ShowMenuDialog(Text, Title: string; Buttons: TDialogButtons; Options: TDialogOptions): TModalResult;

implementation

uses
  MenuData, MenuSoundUtils;

// FUNCTION: MENU 0x00473210
function ShowMenuDialog(Text, Title: string; Buttons: TDialogButtons; Options: TDialogOptions): TModalResult;
var
  Dialog: TfrmMenuDialog;
  ButtonsWidth, X: Integer;
begin
  Dialog := TfrmMenuDialog.Create(nil);
  try
    Dialog.lblDialogText.Caption := Text;
    Dialog.lblTitle.Caption := Title;
    Dialog.Position := poScreenCenter;
    Dialog.btnOk.Visible := False;
    Dialog.btnCancel.Visible := False;
    Dialog.btnYes.Visible := False;
    Dialog.btnNo.Visible := False;
    ButtonsWidth := 0;
    if dbOk in Buttons then
    begin
      ButtonsWidth := ButtonsWidth + Dialog.btnOk.Width;
      Dialog.btnOk.Visible := True;
    end;
    if dbCancel in Buttons then
    begin
      ButtonsWidth := ButtonsWidth + Dialog.btnCancel.Width;
      Dialog.btnCancel.Visible := True;
    end;
    if dbYes in Buttons then
    begin
      ButtonsWidth := ButtonsWidth + Dialog.btnYes.Width;
      Dialog.btnYes.Visible := True;
    end;
    if dbNo in Buttons then
    begin
      ButtonsWidth := ButtonsWidth + Dialog.btnNo.Width;
      Dialog.btnNo.Visible := True;
    end;
    X := (Dialog.Width - ButtonsWidth) div 2;
    if Dialog.btnOk.Visible then
    begin
      Dialog.btnOk.Left := X;
      X := Dialog.btnOk.Width + X - 1;
      Dialog.ActiveControl := Dialog.btnOk;
    end;
    if Dialog.btnYes.Visible then
    begin
      Dialog.btnYes.Left := X;
      X := Dialog.btnYes.Width + X - 1;
      Dialog.ActiveControl := Dialog.btnYes;
    end;
    if Dialog.btnNo.Visible then
    begin
      Dialog.btnNo.Left := X;
      X := Dialog.btnNo.Width + X - 1;
    end;
    if Dialog.btnCancel.Visible then
      Dialog.btnCancel.Left := X;
    Dialog.lblDialogText.WordWrap := True;
    if doMenuBitmap in Options then
    begin
      Dialog.Height := Data.MenuIni.Bitmaps[1].Height;
      Dialog.Width := Data.MenuIni.Bitmaps[1].Width;
      Dialog.Image1.Picture.Bitmap := Data.MenuIni.Bitmaps[1];
      Dialog.lblDialogText.Height := Dialog.Height - 60;
      Dialog.lblDialogText.Top := 10;
      Dialog.lblDialogText.Left := 25;
      Dialog.lblDialogText.Width := Dialog.Width - 40;
      Dialog.lblDialogText.Alignment := taLeftJustify;
    end;
    PlayWave(Data.wavRequest, False, False, DefaultVolume);
    Result := Dialog.ShowModal;
    PlayWave(Data.wavReqClose, False, False, DefaultVolume);
  finally
    Dialog.Free;
  end;
end;

// The whole window can be dragged as if it were its caption.
// FUNCTION: MENU 0x00473630
// KEEP: TfrmMenuDialog.Create(nil);
procedure TfrmMenuDialog.WMNCHitTest(var Message: TWMNCHitTest);
begin
  Message.Result := HTCAPTION;
end;

end.

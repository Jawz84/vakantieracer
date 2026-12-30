// Writes unexpected errors to a log file, whose name it puts in the registry.
// The names of the class and of HandleException are in Menu.exe; the others are ours.
unit GameMenuExceptionLogger;

interface

uses
  SysUtils;

type
  TExceptionLogger = class
  private
    FProduct: string;
    FVersion: string;
    FLanguage: string;
  public
    class procedure Init(Product, Version, Language: string);
    class procedure Done;
    class procedure HandleException(Sender: TObject; E: Exception);
    class procedure LogException(AClass, AWhere: string; E: TObject);
    class procedure Log(const AClass: string; AWhere, Text: string; WithException: Boolean);
    class procedure ShowError(Text: string);
    class function LogFileName: string;
    class procedure RegisterLogFile;
    function RegistryKey: string;
  end;

implementation

uses
  Windows, Forms, Registry, CoolBug, MenuData;

resourcestring
  SUnknownException = 'Unknown exception';

var
  Logger: TExceptionLogger = nil;

// FUNCTION: MENU 0x00492280
class procedure TExceptionLogger.Init(Product, Version, Language: string);
begin
  if Logger = nil then
    Logger := TExceptionLogger.Create;
  Logger.FProduct := Product;
  Logger.FVersion := Version;
  Logger.FLanguage := Language;
  RegisterLogFile;
end;

// FUNCTION: MENU 0x00492338
class procedure TExceptionLogger.Done;
begin
  Logger.Free;
  Logger := nil;
end;

// FUNCTION: MENU 0x00492354
class procedure TExceptionLogger.HandleException(Sender: TObject; E: Exception);
var
  Text: string;
begin
  case Language of
    laDutch:
      Text := 'Er is een onverwachte fout opgetreden in %0:s.'#13#10 +
        'Controleer met Davi-Service of er een oplossing is voor dit probleem.'#13#10 +
        'Het is raadzaam om %0:s nu af te sluiten en opnieuw op te starten voordat u verder werkt.';
    laGerman:
      Text := 'Ein unerwarteter Fehler ist aufgetreten in %0:s.'#13#10 +
        'Benutze Davi-Service, um eine L'#246'sung f'#252'r das Problem'#13#10 +
        'zu erhalten. Es ist ratsam, das Spiel zu beenden und erneut'#13#10 +
        'zu starten bevor Du weitermachst.';
  end;
  LogException(ClassName, 'TExceptionLogger.HandleException:', E);
  ShowError(Format(Text, [Application.Title]));
end;

// FUNCTION: MENU 0x00492650
class procedure TExceptionLogger.LogException(AClass, AWhere: string; E: TObject);
var
  Text: string;
begin
  if E is EAssertionFailed then
    Text := 'Assertion of type ' + E.ClassName + ' : <' + (E as Exception).Message + '>'
  else if E is Exception then
    Text := 'Exception of type ' + E.ClassName + ' : <' + (E as Exception).Message + '>'
  else
    Text := SUnknownException;
  Log(AClass, AWhere, Text, False);
end;

// FUNCTION: MENU 0x00492804
class procedure TExceptionLogger.Log(const AClass: string; AWhere, Text: string; WithException: Boolean);
var
  F: TextFile;
begin
  if Logger <> nil then
    try
      try
        AssignFile(F, LogFileName);
        if FileExists(LogFileName) then
          Append(F)
        else
          Rewrite(F);
        Writeln(F, FormatDateTime('yyyymmdd', Date) + ' ' + FormatDateTime('hh:mm:ss', Now));
        Write(F, 'An error occurred in ' + AClass + AWhere);
        Writeln(F, Text);
        Debug.WriteString('GameMenuExceptionLogger : ' + Text);
        if WithException and (ExceptObject <> nil) then
          Writeln(F, 'Exception : ' + (ExceptObject as Exception).Message);
        Writeln(F);
      except
        IOResult;
      end;
    finally
      try
        CloseFile(F);
      except
        IOResult;
      end;
    end;
end;

// FUNCTION: MENU 0x00492b68
class procedure TExceptionLogger.ShowError(Text: string);
var
  Flags: Integer;
begin
  Flags := MB_ICONINFORMATION;
  Flags := Flags + MB_OK;
  SetForegroundWindow(Application.Handle);
  Application.MessageBox(PChar(Text), PChar(Application.Title), Flags);
end;

// FUNCTION: MENU 0x00492c10
class function TExceptionLogger.LogFileName: string;
var
  Registry: TRegistry;
begin
  Registry := TRegistry.Create;
  try
    Registry.RootKey := HKEY_LOCAL_MACHINE;
    if Registry.OpenKey(Logger.RegistryKey, False) then
      Result := Registry.ReadString('ProgramLog');
  finally
    Registry.CloseKey;
    Registry.Free;
  end;
end;

// FUNCTION: MENU 0x00492ce4
class procedure TExceptionLogger.RegisterLogFile;
var
  FileName: string;
  Registry: TRegistry;
  P: Integer;
begin
  Registry := TRegistry.Create;
  try
    Registry.RootKey := HKEY_LOCAL_MACHINE;
    if Registry.OpenKey(Logger.RegistryKey, True) then
    begin
      FileName := ExtractFileName(ParamStr(0));
      P := Pos('.', FileName);
      if P > 0 then
        Delete(FileName, P + 1, Length(FileName) - P);
      FileName := ExtractFileDir(ParamStr(0)) + '\' + FileName + 'log';
      Registry.WriteString('ProgramLog', FileName);
    end;
  finally
    Registry.CloseKey;
    Registry.Free;
  end;
end;

// FUNCTION: MENU 0x00492e70
function TExceptionLogger.RegistryKey: string;
begin
  Result := '\Software\Davilex\' + FProduct + '\' + FVersion + '\' + FLanguage;
end;

end.

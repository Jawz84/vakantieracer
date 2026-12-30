// Forms that GetSingletonForm makes only once for each class. The names of the unit, TSingletonForm and
// TSingletonInfo are in Menu.exe; the others are ours.
unit SingletonForm;

interface

uses
  Classes, CaptionFrm;

type
  TSingletonForm = class(TCaptionForm)
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  end;

  TSingletonFormClass = class of TSingletonForm;

  TSingletonInfo = class
  private
    FFormClass: TSingletonFormClass;
    FForm: TSingletonForm;
  end;

function GetSingletonForm(FormClass: TSingletonFormClass): TSingletonForm;

implementation

uses
  Forms;

var
  Singletons: TList;

// Gives the form of this class, and makes it when there is none yet.
// FUNCTION: MENU 0x0046f5ec
function GetSingletonForm(FormClass: TSingletonFormClass): TSingletonForm;
var
  I: Integer;
  Info: TSingletonInfo;
begin
  Result := nil;
  if Singletons <> nil then
    for I := 0 to Singletons.Count - 1 do
    begin
      Info := Singletons[I];
      if Info.FFormClass = FormClass then
      begin
        Result := Info.FForm;
        Break;
      end;
    end;
  if Result = nil then
    Result := FormClass.Create(Application);
end;

// FUNCTION: MENU 0x0046f674
constructor TSingletonForm.Create(AOwner: TComponent);
var
  Info: TSingletonInfo;
begin
  inherited Create(AOwner);
  Info := TSingletonInfo.Create;
  Info.FFormClass := TSingletonFormClass(ClassType);
  Info.FForm := Self;
  if Singletons = nil then
    Singletons := TList.Create;
  Singletons.Add(Info);
end;

// The TSingletonInfo itself is not freed.
// FUNCTION: MENU 0x0046f708
destructor TSingletonForm.Destroy;
var
  Info: TSingletonInfo;
  I: Integer;
begin
  if Singletons <> nil then
  begin
    for I := Singletons.Count - 1 downto 0 do
    begin
      Info := Singletons[I];
      if ClassType = Info.FFormClass then
      begin
        Singletons.Delete(I);
        Break;
      end;
    end;
    if Singletons.Count = 0 then
    begin
      Singletons.Free;
      Singletons := nil;
    end;
  end;
  inherited Destroy;
end;

end.

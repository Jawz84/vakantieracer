// How far a player is with one of the characters. The names of the unit and the class are in Menu.exe;
// the others are ours, Points and NextUndrivenTrack after the texts in DumpToString.
unit DataCharResult;

interface

uses
  SysUtils, BaseData, DataTuneUp;

type
  TCharResult = class(TDataObject)
  public
    // Fields and not properties, because other units use Inc and Dec on some of them
    Points: Integer;
    NextUndrivenTrack: Integer;
    HasWon: Boolean;
    Damage: Integer;
    Turbo: Integer;
  private
    FTuneUps: array[TTuneUpIndex] of Boolean;
    // The class is four bytes larger than the fields above; nothing was found that uses them.
    FUnk1C: Integer;
  public
    constructor Create; override;
    destructor Destroy; override;
    function DumpToString: string; override;
    function HasTuneUp(Index: TTuneUpIndex): Boolean;
    procedure AddTuneUp(Index: TTuneUpIndex);
    procedure LoadFromStream(Stream: TDataStream); override;
    procedure SaveToStream(Stream: TDataStream); override;
    procedure ClearTuneUps;
  end;

implementation

// FUNCTION: MENU 0x0046c8e4
constructor TCharResult.Create;
begin
  inherited Create;
end;

// FUNCTION: MENU 0x0046c928
destructor TCharResult.Destroy;
begin
  inherited Destroy;
end;

// FUNCTION: MENU 0x0046c95c
function TCharResult.DumpToString: string;
var
  S: string;
begin
  S := 'NextUndrivenTrack : ' + IntToStr(NextUndrivenTrack) + #13;
  S := S + 'FPoints : ' + IntToStr(Points) + #13;
  S := S + 'damage : ' + IntToStr(Damage) + #13;
  S := S + 'turbo : ' + IntToStr(Turbo) + #13;
  Result := S;
end;

// FUNCTION: MENU 0x0046cac0
function TCharResult.HasTuneUp(Index: TTuneUpIndex): Boolean;
begin
  Result := FTuneUps[Index];
end;

// FUNCTION: MENU 0x0046cae4
procedure TCharResult.AddTuneUp(Index: TTuneUpIndex);
begin
  FTuneUps[Index] := True;
end;

// FUNCTION: MENU 0x0046cb04
procedure TCharResult.LoadFromStream(Stream: TDataStream);
var
  I: TTuneUpIndex;
  Value: Boolean;
begin
  inherited LoadFromStream(Stream);
  Stream.ReadInteger(NextUndrivenTrack);
  Stream.ReadInteger(Points);
  Stream.ReadBoolean(HasWon);
  Stream.ReadInteger(Damage);
  Stream.ReadInteger(Turbo);
  for I := 0 to 3 do
  begin
    Stream.ReadBoolean(Value);
    if Value then
      AddTuneUp(I);
  end;
end;

// FUNCTION: MENU 0x0046cb90
procedure TCharResult.SaveToStream(Stream: TDataStream);
var
  I: TTuneUpIndex;
begin
  inherited SaveToStream(Stream);
  Stream.WriteInteger(NextUndrivenTrack);
  Stream.WriteInteger(Points);
  Stream.WriteBoolean(HasWon);
  Stream.WriteInteger(Damage);
  Stream.WriteInteger(Turbo);
  for I := 0 to 3 do
    Stream.WriteBoolean(HasTuneUp(I));
end;

// FUNCTION: MENU 0x0046cc14
procedure TCharResult.ClearTuneUps;
var
  I: TTuneUpIndex;
begin
  for I := 0 to 3 do
    FTuneUps[I] := False;
end;

end.

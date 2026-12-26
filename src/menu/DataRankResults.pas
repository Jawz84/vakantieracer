// The time of one racer, for the list of results. The names of the class and the unit are in Menu.exe;
// the others are ours.
unit DataRankResults;

interface

uses
  DataGameCharacter;

type
  TRankResults = class
  private
    FTime: Integer;
    FCharacter: TCharacterIndex;
  public
    constructor Create(ACharacter: TCharacterIndex; ATime: Integer);
    property Character: TCharacterIndex read FCharacter;
    property Time: Integer read FTime;
  end;

implementation

// FUNCTION: MENU 0x004664c8
constructor TRankResults.Create(ACharacter: TCharacterIndex; ATime: Integer);
begin
  FCharacter := ACharacter;
  FTime := ATime;
end;

end.

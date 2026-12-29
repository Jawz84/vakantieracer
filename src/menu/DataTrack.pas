// A track, with its texts and sounds. The names of the unit, the class and LoadFromIniFile are in
// Menu.exe; the others are ours, after the names in STATIC.INI.
unit DataTrack;

interface

uses
  SysUtils, Classes, BaseData, IniStuff, DataSettings;

type
  TTrack = class(TDataObject)
  private
    FName: TDataName;
    FTrackType: string;
    FStory: string;
    FWinText: string;
    FLoseText: string;
    FQualifyText: string;
    FIntroWav: string;
    FWinWavName: string;
    FLoseWavName: string;
    FQualifyWavName: string;
    FTrackLength: string;
    FIndexInGame: Integer;
    FBitmap: TDataName;
    FNrLaps: Integer;
    FQualifyPositions: array[TDifficulty] of Integer;
    function GetQualifyPosition(Index: TDifficulty): Integer;
  public
    function DumpToString: string; override;
    procedure LoadFromIniFile(Index: Integer; Ini: TSafeIniFile);
    property Name: TDataName read FName;
    property TrackType: string read FTrackType;
    property Story: string read FStory;
    property WinText: string read FWinText;
    property LoseText: string read FLoseText;
    property QualifyText: string read FQualifyText;
    property IntroWav: string read FIntroWav;
    property IndexInGame: Integer read FIndexInGame;
    property NrLaps: Integer read FNrLaps;
    property QualifyPositions[Index: TDifficulty]: Integer read GetQualifyPosition;
  end;

implementation

uses
  CoolBug;

// FUNCTION: MENU 0x0046dab8
function TTrack.DumpToString: string;
var
  S: string;
begin
  S := 'Name : ' + FName + #10;
  S := S + 'zero-b. index : ' + IntToStr(FIndexInGame) + #10;
  S := S + 'zero-based qual.pos for easy setting : ' + IntToStr(FQualifyPositions[dfEasy]) + #10;
  Result := S;
end;

// FUNCTION: MENU 0x0046dc14
procedure TTrack.LoadFromIniFile(Index: Integer; Ini: TSafeIniFile);
var
  Section, Line: string;
  List: TStringList;
  I: TDifficulty;
begin
  Debug.InProc(ClassName + '.' + 'LoadFromIniFile', []);
  Section := 'track' + IntToStr(Index);
  FName := Ini.ReadString(Section, 'name', '...');
  FBitmap := Ini.ReadString(Section, 'bitmap', '...');
  FStory := Ini.ReadString(Section, 'story', '...');
  FTrackType := Ini.ReadString(Section, 'type', '...');
  FTrackLength := Ini.ReadString(Section, 'length', '...');
  FNrLaps := Ini.ReadInteger(Section, 'nrlaps', 2);
  FWinText := Ini.ReadString(Section, 'wintext', '...');
  FQualifyText := Ini.ReadString(Section, 'QualifyText', '...');
  FLoseText := Ini.ReadString(Section, 'losetext', '...');
  FIntroWav := Ini.ReadString(Section, 'IntroWav', '');
  FWinWavName := Ini.ReadString(Section, 'winWavName', '...');
  FQualifyWavName := Ini.ReadString(Section, 'QualifyWavName', '...');
  FLoseWavName := Ini.ReadString(Section, 'loseWavName', '...');
  FIndexInGame := Ini.ReadInteger(Section, 'indexingame', 0);
  List := TStringList.Create;
  Line := Ini.ReadList(Section, 'qualifyposition', List);
  for I := dfEasy to dfHard do
    FQualifyPositions[I] := StrToInt(List[Ord(I)]);
  List.Free;
  Debug.ExitProc;
end;

// FUNCTION: MENU 0x0046e12c
// KEEP: TTrack(nil).QualifyPositions[dfEasy];
function TTrack.GetQualifyPosition(Index: TDifficulty): Integer;
begin
  Result := FQualifyPositions[Index];
end;

end.

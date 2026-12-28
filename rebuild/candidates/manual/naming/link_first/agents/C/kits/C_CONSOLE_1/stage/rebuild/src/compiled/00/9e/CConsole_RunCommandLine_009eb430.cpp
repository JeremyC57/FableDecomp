// CConsole::RunCommandLine() -- the first item of the front command line must be the name of a registered input, which gets the whole line; otherwise a
// message says what is wrong. An empty line does nothing.
// Leaf: ?RunCommandLine@CConsole@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EB430, 345 bytes. The file of 0x009EB220 holds the code: retail has both functions in one source file.
// Name: stands in all three PDBs; private; lib_console2.cpp 1326-1351 in FableWin.pdb. GetRegisteredConsoleInput (1357-1364) is expanded in it,
//   and so is CConsoleCommandLine::GetString, twice.
// Callees: CCharString 0x0099EC30 0x0099EBF0 0x0099E4B0 0x0099EAE0, GetAsLowerCase 0x0099ED10, operator+ 0x0099F690; CStringParser 0x00404720, its
//   destructor expanded (0x004046B0, ~CBaseClass 0x0099A2E0), ReadNextItem 0x009BA080; CParsedItem::GetString 0x009B9880; the map's _M_find 0x009EED20;
//   SendMessageToUser 0x009EB260; CConsoleInputBase::ProcessCommandLine by the table, slot 1.
#include "../src/compiled/00/9e/CConsole_GetRegisteredConsoleInput_009eb220.cpp"

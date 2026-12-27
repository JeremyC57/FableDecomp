// CConsole::ResetCommandLineBuffers() -- empty both command lines and leave guess and history mode
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA5A0, length 53 bytes.
// Name: ?ResetCommandLineBuffers@CConsole@@AAEXXZ stands in all three PDBs; private; lib_console2.cpp 1271-1276 in FableWin.pdb.
// Callees: CCharString::operator=(const char*) 0x0099EFE0, inside the two CConsoleCommandLine::Reset(), which are expanded.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?ResetCommandLineBuffers@CConsole@@AAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCONSOLE_HISTORY
#define FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
#include "engine/CConsole.h"

void CConsole::ResetCommandLineBuffers()
{
    FrontCommandLine.Reset();
    BackCommandLine.Reset();
    GuessMode = false;
    HistoryMode = false;
}

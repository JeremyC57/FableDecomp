// CConsole::GetRegisteredConsoleInput(const CCharString&) -- look up a registered console input by its name in lower case; null when there is none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EB220, length 59 bytes.
// Name: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z stands in all three PDBs; private; lib_console2.cpp 1357-1364 in
//   FableWin.pdb.
// Callees: CCharString::GetAsLowerCase 0x0099ED10 (its result lies in the argument's place), the map's _M_find 0x009EED20, ~CCharString 0x0099EAE0.
// Layout: engine/CConsole.h; the offsets in Fable.exe are smaller than in Ego_r.pdb, because its maps take 12 bytes and its list is one pointer.
// Leaf: ?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z
// Pick-any: this object also gets a copy of ??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z (17 bytes; the search has the compare expanded). Nothing refers to
//   it, and it is the copy that 0x00501450 has. Its home is 0x0042AAB3 with 41 bytes, from a size-optimised file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLECOMMAND_CTORS
#define FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#include "engine/CConsole.h"

CConsoleInputBase* CConsole::GetRegisteredConsoleInput(const CCharString& name)
{
    TInputsMap::iterator it = RegisteredConsoleInputs.find(name.GetAsLowerCase());
    if (it != RegisteredConsoleInputs.end())
        return it->second.Get();
    return 0;
}

#pragma optimize("s", on)

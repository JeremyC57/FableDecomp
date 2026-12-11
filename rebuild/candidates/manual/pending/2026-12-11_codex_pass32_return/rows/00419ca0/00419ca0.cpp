// Leaf: ?ConsoleSetConsoleDebugString@NGlobalConsole@@YIXABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_CGENERICVAR_GET_CHARSTRING
#define FABLE_RETAIL_GLOBAL_CONSOLE_COMMANDS_PASS32
#include "fable_string.h"
#include "engine/CGenericVar.h"
#include "engine/NGlobalConsole.h"

void FABLE_FASTCALL NGlobalConsole::ConsoleSetConsoleDebugString(const std::vector<CGenericVar>& params)
{
    CCharString str;
    params[0].Get(str);
    GConsoleDebugString = str;
}

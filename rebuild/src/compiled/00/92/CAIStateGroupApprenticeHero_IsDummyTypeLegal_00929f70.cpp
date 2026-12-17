// Leaf: ?IsDummyTypeLegal@CAIStateGroup_ApprenticeHero@@SG_NJ@Z
// CAIStateGroup_ApprenticeHero::IsDummyTypeLegal(long dummyType) -- static: is the practice dummy of this type free?
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00929F70, length 68 bytes (+ int3 padding).
// No callees. Globals: three "dummy in use" bools @ 0x013BAE18 / 0x013BAE19 / 0x013BAE1A
// (one per dummy type 0..2). A three-case switch (`sub eax,0 ; je ; dec ; je ; dec ; je`)
// returns `!g_used` for each type (`xor eax,eax ; test cl,cl ; sete al`) and false for any
// other value (`xor al,al`). `ret 4` with no `this`: a static member compiled __stdcall (this TU is built with /Gz, the callee cleans its one argument).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"   // CTCAIScratchpad script flags (Ego_d.pdb static members)
// PlayerUsingMeleeDummies: was extern bool g_dummyTypeInUse0;              // 0x013BAE18
// PlayerUsingRangedDummies: was extern bool g_dummyTypeInUse1;              // 0x013BAE19
// PlayerUsingWillDummies: was extern bool g_dummyTypeInUse2;              // 0x013BAE1A

struct CAIStateGroup_ApprenticeHero {
    static bool __stdcall IsDummyTypeLegal(long dummyType);
};

bool __stdcall CAIStateGroup_ApprenticeHero::IsDummyTypeLegal(long dummyType)
{
    switch (dummyType) {
    case 0: return !CTCAIScratchpad::PlayerUsingMeleeDummies;
    case 1: return !CTCAIScratchpad::PlayerUsingRangedDummies;
    case 2: return !CTCAIScratchpad::PlayerUsingWillDummies;
    }
    return false;
}
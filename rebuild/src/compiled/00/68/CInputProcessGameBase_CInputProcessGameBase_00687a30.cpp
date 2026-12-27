// CInputProcessGameBase::CInputProcessGameBase(const CInputProcessGameBaseInit&) -- copies the four pointers of the init block, clears the player interface
// Leaf: ??0CInputProcessGameBase@@QAE@ABVCInputProcessGameBaseInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00687A30, thiscall, `ret 4`; stores the class table 0x0125BE98 (RTTI: CInputProcessGameBase : CAInputProcess).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callee: CAInputProcess::CAInputProcess 0x00A0D290.
// The object has the class table, and with it the deleting destructor 0x00687DF0, whose row includes this file.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#include "engine/CInputProcessGameBase.h"

CInputProcessGameBase::CInputProcessGameBase(const CInputProcessGameBaseInit& init)
{
    World = init.World;
    MyPlayer = init.MyPlayer;
    DefinitionManager = init.DefinitionManager;
    Component = init.Component;
    PGamePlayerInterface = 0;
}

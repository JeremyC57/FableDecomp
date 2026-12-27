// CTCInGameMenu::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCInGameMenu@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D559D, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x0047DF8A.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINGAMEMENU
#define FABLE_RETAIL_CTCINGAMEMENU_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInGameMenu.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCInGameMenu::Alloc(CThing& thing)
{
    return new CTCInGameMenu(thing);
}

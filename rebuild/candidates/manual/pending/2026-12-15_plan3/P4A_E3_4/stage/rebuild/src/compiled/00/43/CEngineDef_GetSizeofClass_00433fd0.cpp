// CEngineDef::GetSizeofClass(): vftable slot 20 of CEngineDef (retail RTTI; CDefClassBase's pure virtual); returns sizeof(CEngineDef) = 0x80.
// Leaf: ?GetSizeofClass@CEngineDef@@UAEKXZ
// Naming (PLAN5 agent A, E3): was a stand-in member (?Get@T@@QAEHXZ) on a local model; now the override declared in engine/CEngineDef.h
// behind FABLE_RETAIL_CENGINEDEF_GETSIZEOFCLASS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEDEF_GETSIZEOFCLASS
#include "rebuild_abi.h"
#include "engine/CEngineDef.h"

unsigned long CEngineDef::GetSizeofClass()
{
    return sizeof(CEngineDef);
}

// NUISystem::CUIMiscThingsDef::~CUIMiscThingsDef() -- release the UI maps and strings, then the parent definition resource.
// Leaf: ??1CUIMiscThingsDef@NUISystem@@UAE@XZ
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26    // _M_erase and clear copies as 0x0042FE07 / 0x00430046
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3
#include "engine/NUISystem_CUIMiscThingsDef.h"
// The original factory makes the implicit destructor available to the compiler.
// PDB exact factory plus native00432c40: new sizeof0x260, constructor004304e0.
CDefClassBase* __fastcall NUISystem::CUIMiscThingsDef::Alloc()
{
    return new CUIMiscThingsDef;
}
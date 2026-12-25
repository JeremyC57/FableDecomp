// NUISystem::CMorphingSprite::CMorphingSprite(long def) -- the CSprite base (0x0041B800 with the def), the three vtables of this class, RenderCount = 0,
//   an empty Handles list and GraphicIndices map, then GetDataFromDef().
// Leaf: ??0CMorphingSprite@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005545D0, 137 bytes (`ret 4`, returns `this`).
// Label: the catalog's "CMorphingSprite::Initialize" is the constructor (eax = this, three vtable stores 0x0124A49C / 0x0124A474 / 0x0124A46C =
//   NUISystem::CMorphingSprite in rtti-vtables.tsv).
// Callees: CSprite::CSprite(long) @ 0x0041B800, malloc @ 0x00BFEA0E (list node 0x0c, tree header 0x18; one `add esp,8`), CMorphingSprite::GetDataFromDef
//   @ 0x005542F0.
// Layout: engine/CMorphingSprite.h (Ego_r.pdb, 0x1d8) has RenderCount +0x1b4, Handles +0x1b8, GraphicIndices +0x1c4; retail CSprite is 0x30 bytes
//   smaller and the STLport list is one word.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/NUISystem_CMorphingSprite.h"
namespace NUISystem {
CMorphingSprite::CMorphingSprite(long def)
    : CSprite(def)
    , RenderCount(0)
{
    GetDataFromDef();
}
}

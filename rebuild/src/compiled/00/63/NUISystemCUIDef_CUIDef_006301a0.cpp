// NUISystem::CUIDef::~CUIDef() -- destroy the UI def's members in reverse order (shape children, swapping times/states, movie name, action order, the two action maps, the four child/separation vectors, the sprite map, the text value, the state vector), then the inlined def bases free the SubDefInfoMap buffer and tail-call ~CResource
// Leaf: ??1CUIDef@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006301A0, length 432 bytes (428 + int3 padding), tail `jmp`, no EH frame.
// Label correction: the catalog's "CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip" is propagated; the body stores
//   vtable 0x01259F8C, which rtti-vtables.tsv names NUISystem::CUIDef, and frees exactly the PDB CUIDef containers.
// Callees: free 0x00BFEA14, CWideString::~CWideString 0x0099B510, the STLport _Rb_tree::_M_erase instantiations
//   0x00630A10 (Sprites), 0x00630D90 (ActionMap), 0x0042FE07 (ActionMapAliases) (manifest "BuildTreeArray" labels are
//   propagated), CResource::~CResource 0x009FC550 (tail; manifest "~CMemoryBlock" is propagated). Vtables: CUIDef 0x01259F8C,
//   CDefPointeeBase 0x01230BA0.
// Layout (retail; Ego_r.pdb CUIDef with the 0x39-byte packed CParentDefClassBase and 12-byte STLport vectors/maps):
//   States +0x40 (0x7c-byte CUIStateDef, virtual dtor), TextValue +0x54, Sprites +0x64, Children +0x70, Horizontal/Vertical/
//   NonScrolling separations +0x7c/+0x88/+0x94, ActionMap +0x1a8, ActionMapAliases +0x1b4, ActionOrder +0x1c0, MovieFilename
//   +0x1d8, SwappingStates +0x1e0, SwappingTimes +0x1ec, ShapeChildren +0x214; the base's SubDefInfoMap buffer at +0x29.
// Model: engine/NUISystem_CUIDef.h (FABLE_RETAIL_CUIDEF) with the complete CUIStateDef; the destructor body is empty, the members and the
//   compiler-generated destructors of the definition bases do the work, and those bases store no vtable of their own.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26    // _M_erase and clear copies as 0x0042FE07 / 0x00430046
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/NUISystem_CUIDef.h"

namespace NUISystem {

CUIDef::~CUIDef()
{
}

}

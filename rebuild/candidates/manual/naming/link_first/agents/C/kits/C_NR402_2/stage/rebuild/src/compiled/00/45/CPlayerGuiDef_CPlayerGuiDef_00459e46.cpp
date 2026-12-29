// CPlayerGuiDef::~CPlayerGuiDef() -- compiler-generated member teardown: the strings, the vectors of plain values (inline free) and the
// container members with out-of-line destructors, in reverse declaration order, then the CParentDefClassBase part
// Leaf: ??1CPlayerGuiDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00459E46.
// Pragma: #pragma optimize("s", on) -- the def module is size-optimised (`pop ecx` after each free).
// Label correction: the catalog "~CPatchTesselationEdgeStrip" is propagated over byte-similar def destructors.
// Callees: free @ 0x00BFEA14 (inline STLport POD-vector destructors), CCharString::~CCharString @ 0x0099EAE0,
// the out-of-line container destructors listed on each type, CParentDefClassBase::~CParentDefClassBase @ 0x00430300 (tail jump).
// Layout: engine/CPlayerGuiDef.h, the whole class with its base (0x39 bytes, packed).
// Shape: the implicit destructor of the class (Ego_r.pdb and FableWin.pdb mark ~CPlayerGuiDef as written by the compiler): no store of its own class table, 680 bytes;
//   a written `CPlayerGuiDef::~CPlayerGuiDef() { }` stores the class table first (686 bytes).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object by name, so that VC7.1 emits the implicit destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#include "engine/CPlayerGuiDef.h"
template <> std::vector<CQuickAccessItemButtonGuiDef>::~vector();   // 0x004532C3
template <> std::vector<CAbilityButtonGuiDef>::~vector();           // 0x004532E6
template <> std::vector<CCharString>::~vector();                    // 0x00414EA0
#pragma optimize("s", on)

namespace {
void EmitCPlayerGuiDefDestructor(CPlayerGuiDef* p)
{
    p->CPlayerGuiDef::~CPlayerGuiDef();
}
}

// Leaf: ?Transfer@COccupiableDef@@UAEXAAVCPersistContext@@@Z
// Class-model move (NF322, 2026-11-23): defined on the real class of engine/COccupiableDef.h under FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL (the opt-in polymorphic model;
//   was COccupiableDef_Methods::Transfer); the retail RTTI vftable placement names this PDB member here.
// Size mode: 0x004DE8B2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/COccupiableDef.h"  // retyped onto the PDB layout; byte parity re-verified
class CPersistContext { public: template <class T> void Transfer(T& value); };
void COccupiableDef::Transfer(CPersistContext& ctx) { ctx.Transfer(*(unsigned long*)(reinterpret_cast<char*>(this) + 0x28)); }

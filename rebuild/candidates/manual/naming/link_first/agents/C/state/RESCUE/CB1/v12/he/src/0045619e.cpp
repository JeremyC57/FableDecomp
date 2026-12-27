// CHeroStatsDef::~CHeroStatsDef() -- frees the tables, then the base class
// Leaf: ??1CHeroStatsDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045619E, 166 bytes, thiscall, `jmp` at the end.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: free 0x00BFEA14, ~vector 0x004533E3 and 0x00453406, ~CParentDefClassBase 0x00430300. No class table is stored: the compiler writes the destructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CAbilityTrackDef.h"
#include "engine/CHeroStatsDef.h"

// Fidelity: scaffolding, not retail: a destruction by name makes the compiler write the destructor out.
void DestroyOne(CHeroStatsDef* def)
{
    def->CHeroStatsDef::~CHeroStatsDef();
}

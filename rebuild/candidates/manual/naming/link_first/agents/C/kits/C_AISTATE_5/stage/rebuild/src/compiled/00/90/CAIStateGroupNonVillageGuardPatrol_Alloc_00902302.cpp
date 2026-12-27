// CAIStateGroup_NonVillageGuardPatrol::Alloc() -- the AI state-group factory: new CAIStateGroup_NonVillageGuardPatrol (operator new 0x00BFEA1A, 0x1C bytes), then a tail jump to the out-of-line default constructor 0x008FF5D6 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_NonVillageGuardPatrol@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902302, 22 bytes (/Os: push 0x1c ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_NonVillageGuardPatrol@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_NonVillageGuardPatrol) (Ego_r.pdb 28 bytes);
//   ctor ??0CAIStateGroup_NonVillageGuardPatrol@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF5D6 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_NonVillageGuardPatrol.h. Ego_r.pdb and FableWin.pdb mark the default constructor compiler-generated, so the class declares none (rule R1)
//   and this object holds it.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL
#define FABLE_RETAIL_CAISTATEGROUP_NONVILLAGEGUARDPATROL_ALLOC_UNIT
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroup_NonVillageGuardPatrol.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_NonVillageGuardPatrol::Alloc()
{
    return new CAIStateGroup_NonVillageGuardPatrol;
}

// CAIStateGroup_ThrowLogsOnFire::Alloc() -- the AI state-group factory: new CAIStateGroup_ThrowLogsOnFire (operator new 0x00BFEA1A, 0x1C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase 0x008FDA5D, then the CAIStateGroup_ThrowLogsOnFire vftable 0x012899C4
// Leaf: ?Alloc@CAIStateGroup_ThrowLogsOnFire@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFE58, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb 0x0091D0F0 + FableWin.pdb 0x02B12C89 ?Alloc@CAIStateGroup_ThrowLogsOnFire@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_ThrowLogsOnFire)
//   (Ego_r.pdb, header assert); vftable 0x012899C4 (RTTI .?AVCAIStateGroup_ThrowLogsOnFire@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_ThrowLogsOnFire's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_ThrowLogsOnFire` inlines the implicit one, as retail does. Preamble: the landed includer 0x00917110 IsRunnable (VIRTUAL_MODEL branch) plus the
//   add-only FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_R1_DECLS (the Alloc declaration the branch lacked) and FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE_ALLOC_DECLS
//   (the user-declared base ctor 0x008FDA5D, called out of line as retail does, and the public Cleanup of both PDBs at vftable slot 9).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_THROWLOGSONFIRE_R1_DECLS
class CThing; enum EMovementType;   // forward declarations the base header's _FILTER branch names (MS forward enum)
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CAIStateGroup_ThrowLogsOnFire.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ThrowLogsOnFire::Alloc()
{
    return new CAIStateGroup_ThrowLogsOnFire;
}
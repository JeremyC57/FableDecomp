// CAIStateGroup_CreatureFindCover::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureFindCover (operator new 0x00BFEA1A, 0x4c bytes) with its compiler-generated default constructor inlined: CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase 0x00902FB9, then the CAIStateGroup_CreatureFindCover vftable 0x0128D64C
// Leaf: ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ
// Class (account C, 2026-12-27): the default constructor of the base CAIStateGroup_CreatureUseCoverBase 0x00902FB9 is implicit (compiler-generated in both PDBs) and
//   written by this object, with the member types of the shared header.
// Retail: Fable.exe @ 0x009034B5, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureFindCover@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_CreatureFindCover) (Ego_r.pdb, header assert); vftable 0x0128D64C (RTTI .?AVCAIStateGroup_CreatureFindCover@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CreatureFindCover's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_CreatureFindCover` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_CREATUREFINDCOVER_VIRTUAL_MODEL (the landed sibling rows' preamble,
//   e.g. IsCombatStateGroup 0x00903151) plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration.
// Mode: this function is size-mode code. The size option ends behind it, because Fable.exe holds the vector's destructor (0x004406D0, 50 bytes) and the deleting destructor of
//   CIntelligentPointer<CThing> (0x004A9710), which this object writes too, as speed-mode code; the one of CIntelligentPointer<CThingCreatureBase> (0x004D6915) is size-mode code.
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREFINDCOVER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_TYPED_PTARGETTHING
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_MEMBERS
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#include "engine/CAIStateGroup_CreatureFindCover.h"

#pragma optimize("s",on)
CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureFindCover::Alloc()
{
    return new CAIStateGroup_CreatureFindCover;
}
#pragma optimize("",on)

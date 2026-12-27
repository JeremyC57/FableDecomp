// CAIStateGroup_EatAtTavern::Alloc() -- the AI state-group factory: new CAIStateGroup_EatAtTavern (operator new 0x00BFEA1A, 0x4C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_EatAtTable::CAIStateGroup_EatAtTable 0x009019AA, then the CAIStateGroup_EatAtTavern vftable 0x0128CEB4
// Leaf: ?Alloc@CAIStateGroup_EatAtTavern@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902C83, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_EatAtTable::CAIStateGroup_EatAtTable ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_EatAtTavern@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_EatAtTavern) (Ego_r.pdb: no own
//   members); vftable 0x0128CEB4 (RTTI .?AVCAIStateGroup_EatAtTavern@@ : CAIStateGroup_EatAtTable).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_EatAtTavern's default ctor compiler-generated (R1_CTOR_FLAGS.tsv): none declared, the implicit one inlines;
//   the base's implicit ctor (real CIntelligentPointer member) stays out of line as retail 0x009019AA, as in the landed sibling EatAtHome::Alloc 0x00902E99.
// The class has no engine header: declared here over engine/CAIStateGroup_EatAtTable.h (the EatAtHome Alloc's preamble), with its overrides (Ego_r.pdb + FableWin.pdb,
//   protected virtual const): slot 14 GetBuilding 0x0096D260, slot 15 IsTime 0x0096D380.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_EatAtTable.h"
class CAIStateGroup_EatAtTavern : public CAIStateGroup_EatAtTable {   // RTTI : CAIStateGroup_EatAtTable
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00902C83 Ego_r.pdb + FableWin.pdb
protected:
    virtual CThingBuilding* GetBuilding() const;                        // slot 14 0x0096D260
    virtual bool IsTime() const;                                        // slot 15 0x0096D380
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_EatAtTavern) == 0x4c);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_EatAtTavern::Alloc()
{
    return new CAIStateGroup_EatAtTavern;
}
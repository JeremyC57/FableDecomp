// Leaf: ?InvalidateAndClearAllSecuritySweepTasks@CTCVillage@@AAEXXZ
// Name (agentNF32, 2026-11-12; was the free __fastcall ?CTCVillage_InvalidateAndClearAllSecuritySweepTasks@@YIXPAVCTCVillage@@@Z): Ego_r.pdb
//   0x0069D86E and FableWin.pdb 0x021619D9 ?InvalidateAndClearAllSecuritySweepTasks@CTCVillage@@AAEXXZ (private member, no arguments);
//   engine/CTCVillage.h declares it private (FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE); EndSecuritySweep 0x006590BF tail-jumps here.
//   The layout stays the pre-existing local model of this row (the list clear 0x0065FEFC keeps its stand-in spelling).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVillageTaskSecuritySweep.h"
#pragma optimize("s", on)
// InvalidateAndClearAllSecuritySweepTasks 0x006590a0  thiscall (this in ecx)
// this+0x5c is an intrusive doubly-linked list (sentinel node). Each list node:
//   +0 next, +8 payload(task). task+0x30 = invalidate flag byte.
// After marking all tasks invalid, tail-calls the list clear routine.


typedef CCountedPointer<CVillageTaskSecuritySweep> CTaskPointer;


class CTCVillage { public:
    char pad[0x5c];
    std::list<CTaskPointer> list;        // +0x5c
private:
    void InvalidateAndClearAllSecuritySweepTasks();
};

// The tail-called clear routine (0x65fefc). Thiscall on the List* (ecx = this+0x5c).


void CTCVillage::InvalidateAndClearAllSecuritySweepTasks()
{
    std::list<CTaskPointer>::iterator end = list.end();
    for (std::list<CTaskPointer>::iterator it = list.begin(); it != end; ++it)
        (*it)->HasBecomeInvalid = true;
    list.clear();                             // jmp 0x65fefc (tail call)
}
// Leaf: ?FrameEnd@CEngineSimulationManager@@UAEXABVCEngineComponentParams@@@Z
// CEngineSimulationManager::FrameEnd -- erase uniquely held simulation records from all three update lists.
// Retail00b819e0,226bytes; free BFEA14. A member of the shared retail class since 2026-12-23 (slot 2 of vftable 0x012A394C;
// Ego_r.pdb and FableWin.pdb); `this` is the CEngineComponent subobject (+4). Was a local class SimulationListsNative. RemoveUnused is a descriptive name:
// retail has the loop expanded three times.
#include "fable_compiler.h"
#define FABLE_RETAIL_VT_CENGINESIMULATIONMANAGER
#define FABLE_RETAIL_CENGINESIMULATIONMANAGER_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEngineSimulationManager.h"

typedef std::list<CIVCountedPointer<CEnginePrimitiveSimulationInfo> > CSimulationInfoList;

static FABLE_FORCEINLINE void RemoveUnused(CSimulationInfoList& list)
{
    CSimulationInfoList::iterator itr = list.begin();
    while (itr != list.end()) {
        CSimulationInfoList::iterator next = itr;
        ++next;
        if ((*itr).GetRefCount() == 1)
            list.erase(itr);
        itr = next;
    }
}

void CEngineSimulationManager::FrameEnd(const CEngineComponentParams&)
{
    RemoveUnused(FullUpdateOnlySimulationInfoList);
    RemoveUnused(AlwaysUpdateSimulationInfoList);
    RemoveUnused(PausedSimulationInfoList);
}

// CDefendingCombatantInfo::CCombatWheel::AddRing(const CCombatTypeDef& def) -- appends a new combat ring, built from the combat type with the number of rings as its index, and returns a reference to it
// Leaf: ?AddRing@CCombatWheel@CDefendingCombatantInfo@@QAEAAVCCombatRing@2@ABVCCombatTypeDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EC7D0, 118 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The label of the manifest (RemoveCombatType) is wrong.
// Callees: CCombatRing constructor 0x006EC380, vector<CCombatRing>::push_back 0x006F4930, ~CBaseIntelligentPointer 0x00A01C10, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATRING_CTOR
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"

CDefendingCombatantInfo::CCombatRing& CDefendingCombatantInfo::CCombatWheel::AddRing(const CCombatTypeDef& combat_type_def)
{
    long index = CombatRings.size();
    CombatRings.push_back(CCombatRing(index, combat_type_def));
    return CombatRings.back();
}

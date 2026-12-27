// CAIStateGroup_SummonerLightningAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_SummonerLightningAttack (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x00902D03 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SummonerLightningAttack@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x00902EBD, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SummonerLightningAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_SummonerLightningAttack) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SummonerLightningAttack@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902D03.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUMMONERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_TYPED_MEMBERS
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CSummonerDef.h"
// Fidelity: scaffolding, not retail: the unused copy of ~CDefPointer<const CSummonerDef> in this object in speed mode, as Fable.exe holds it (0x008CBF90).
template<> inline void CDefPointer<const CSummonerDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CSummonerDef>::~CDefPointer() { Release(); }
#pragma optimize("s",on)
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_SummonerLightningAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SummonerLightningAttack::Alloc()
{
    return new CAIStateGroup_SummonerLightningAttack;
}
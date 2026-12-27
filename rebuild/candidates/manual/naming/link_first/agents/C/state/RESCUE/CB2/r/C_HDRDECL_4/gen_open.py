import glob
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_HDRDECL_4/'
s=open(glob.glob(G+'src/compiled/00/5f/*_005f05e5.cpp')[0]).read(); h=s[:s.index('// Plan phase 4')]
open(R+'e/005f05e5.cpp','w').write(h+'''#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_ANIMBOX
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_ADDTOINVENTORY
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST
#define FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_C2DBOXF_CORNERS_FORCEINLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
#include "engine/CInventoryDef.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NUISystem_CManager.h"
class CTCDNone { public:                                    // RTTI .?AVCTCDNone@@ : CTCDriverBase
    static CThing* __fastcall Create(long defIndex, const C3DVector& position, bool flag);   // 0x00835A20 (Ego_r.pdb / FableWin.pdb)
};

void CTCInventoryAbilities::OpenInventory()
{
    std::vector<CCharString> toGive;
    std::vector<CCharString> toTake;
    for (long ability = 1; ability < 20; ++ability)
        AddAbilityToCorrectList((EHeroAbility)ability, toGive, toTake);
    CGameDefinitionManager& defs = CGameDefinitionManager::Get();
    for (std::vector<CCharString>::iterator it = toGive.begin(); it != toGive.end(); ++it) {
        long defIndex = defs.GetDefGlobalIndexFromName(*it);
        if (defIndex && GetNumberOfItemsOfTypeInInventory(defIndex) == 0) {
            CThing* item = CTCDNone::Create(defIndex, ParentThing->GetPos(), true);
            if (item) {
                CTCInventoryItem* inventoryItem;
                item->GetTC(&inventoryItem);
                inventoryItem->AddToInventory(*this, false, true, 0, true, false);
            }
        }
    }
    for (std::vector<CCharString>::iterator it = toTake.begin(); it != toTake.end(); ++it) {
        long defIndex = defs.GetDefGlobalIndexFromName(*it);
        if (defIndex && GetNumberOfItemsOfTypeInInventory(defIndex) > 0)
            RemoveItemFromInventory(defIndex, 1);
    }
    NInventory::CTCInventoryBase::OpenInventory();
    SetInventoryAnimRenderBox(C2DBoxF(GetPDef()->MeshAreaTLPos, GetPDef()->MeshAreaBRPos));
    NUISystem::CManager::GetInstance()->SetAbilitiesInventory(this);
}
''')

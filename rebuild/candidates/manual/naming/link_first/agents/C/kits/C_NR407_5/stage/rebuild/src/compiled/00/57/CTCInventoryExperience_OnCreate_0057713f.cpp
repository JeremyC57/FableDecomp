// Leaf: ?OnCreate@CTCInventoryExperience@@UAEXXZ
// CTCInventoryExperience::OnCreate() -- registers the experience screen with the hero-information screen manager, points the inventory at the owner's CCreatureDef ExperienceScreenInventory def, runs the base OnCreate, resets the stat indicators and the spend state and sizes the three spend-record vectors (10 stats, 20 abilities, 4 pools)
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057713F, length 215 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CPlayerGui::GetPHeroInfoScreensManager() const @ 0x00437CD0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) (0x013B8790), NHeroInformationScreens::CManager::
// RegisterScreen(const CBase*) @ 0x0066EB11, CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815, CTCInventoryBase::SetPDef(long)
// @ 0x005BDB4D, CTCInventoryBase::OnCreate() @ 0x005C0121, CTCInventoryExperience::ResetStatIndicatorValues() @ 0x0056E5AB,
// vector<ExperienceSpendInfo>::resize(n) @ 0x00579F8A (manifest "_Umove<EWeaponClass*>" is propagated; called with the count on the
// three 12-byte-element vectors), the defs' virtual slot 1 on release.
// Twin of CTCInventoryTrade::OnCreate 0x0059C8F2 / CTCInventoryWeapons::OnCreate 0x005C3057: the owner's def is held by the temporary
// CDefPointer of GetPBaseDef() round GetSubDef, the sub-def by a CDefPointer local released at the end.
// Layout: CThing PDef +0x70; retail NInventory::CTCInventoryBase 0x130 bytes with the NHeroInformationScreens::CBase secondary base at +0x130;
// CCreatureDef::ExperienceScreenInventory at retail +0x98 (PDB +0xA8); CTCInventoryExperience ExperienceSpendAdd +0x1C8 and
// ExperienceSpendRemove +0x1D0 ({bool enable, bool initiate, long time}), the three vectors at +0x1E0/+0x1EC/+0x1F8 and
// ExperienceSpendMagnitude at +0x204 (PDB offsets minus 0x44: 16-byte debug containers).
// Shape: the zero stores (one zero register, ebx) are sunk below the first resize call's argument push and `lea ecx`; they are written
// in retail's store order (magnitude first, then the two events).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGISTER_REFERENCE   // the PDB reference form (0x0066EB11)
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONCREATE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/NHeroInformationScreens_CBase.h"
#include "stlport/fable_containers.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif
struct ExperienceSpendEvent {                   // 8 bytes
    bool enable;                                // +0
    bool initiate;                              // +1
    long time;                                  // +4
};
class CTCInventoryExperience : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
    struct ExperienceSpendInfo {                    // Ego_r.pdb, 12 bytes
        long currentSpend;                          // +0x0
        long initialSpend;                          // +0x4
        long levelUpSpend;                          // +0x8
    };
    unsigned char _pad_0x134[0x1C8 - 0x134];
    ExperienceSpendEvent ExperienceSpendAdd;        // +0x1C8
    ExperienceSpendEvent ExperienceSpendRemove;     // +0x1D0
    unsigned char _pad_0x1d8[0x1E0 - 0x1D8];
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesPool;     // +0x1E0
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesStats;    // +0x1EC
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesAbility;  // +0x1F8
    long ExperienceSpendMagnitude;                  // +0x204
    void ResetStatIndicatorValues();                // 0x0056E5AB
    virtual void OnCreate();
};

void CTCInventoryExperience::OnCreate()
{
    CPlayerGui::Get().GetPHeroInfoScreensManager()->RegisterScreen(*this);
    CDefPointer<const CCreatureDef> creature_def;
    GetParentThing().GetPBaseDef()->GetSubDef(&creature_def);
    SetPDef(creature_def->ExperienceScreenInventory);
    NInventory::CTCInventoryBase::OnCreate();
    ResetStatIndicatorValues();
    ExperienceSpendMagnitude = 0;
    ExperienceSpendAdd.enable = false;
    ExperienceSpendAdd.initiate = false;
    ExperienceSpendAdd.time = 0;
    ExperienceSpendRemove.enable = false;
    ExperienceSpendRemove.initiate = false;
    ExperienceSpendRemove.time = 0;
    ExperienceSpendValuesStats.resize(10);
    ExperienceSpendValuesAbility.resize(20);
    ExperienceSpendValuesPool.resize(4);
}

// Leaf: ?ProcessAlbionPopulationSim@CV_RandomPopulationSimScript@NScript@@QAEXXZ
// CV_RandomPopulationSimScript::ProcessAlbionPopulationSim() -- each time a region loads (outside the Greatwood/Fisherman regions while Q_BountyHunt runs) look up its REGION_<NAME> def, set the current population region and copy the def's three population maxima; the high-detail sim is active unless all three are zero
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EC2240, 0x2DF bytes, plain `ret`.
// Callees: CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / (const CCharString&) 0x0099EC30 / ToUpper 0x0099EE20 /
//   ~ 0x0099EAE0, operator+ 0x0099F570 (__fastcall, hidden result in ecx), Compare 0x00411570 and
//   CDefinitionManager::GetDef<T> 0x00CDE280 (both DEFINED here under auto_inline(off): with their bodies in the TU VC7.1
//   knows neither leaks or writes the locals, so it keeps the region's PData and the def pointer in esi across the
//   following calls as retail does; declared extern they are reloaded after every call), GFGetPDefinitionManager
//   0x00CD3EF0, GetPDefFromInstantiationName 0x009ADA40, SetCurrentPopulationRegionFromRegionName 0x00EC2520 (the
//   manifest's CScriptBase_ProcessAlbionPopulationSim_Filter), IsActiveThreadTerminating 0x00CB7940; Game slots 7
//   NewScriptFrame, 22 MsgOnRegionLoaded, 284 IsQuestActive. The def is CRegionScriptDef (RandomBanditMax, RandomVillagerMax, RandomGuardMax).
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, HighDetailSimulationActive +0x58, PopulationSim[3] +0x78.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(strcmp)
// LF8 (link-first, Compare_00411570 family D): the local CBasicString / CCharStringData / CCharString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the comparison calls
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) as a pick-any copy identical to the home.
// B_GETDEF_1 (2026-12-22): the row-local manager, def pointer and strong copy of 0x00CDE280 are gone; the row binds GetDef<CRegionScriptDef>(name) through the shared headers. Leaf unchanged.
//   The text equality uses the existing forced-inline CBasicString<char>::operator==(const char*) (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
//   with FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27, the 0x00E4FB8F form): the plain inline body is called out of line here, where
//   retail expands it (`call Compare ; neg ; sbb ; inc`). The object's pick-any copies of Compare and of ??8?$CBasicString@D@@QBE_NPBD@Z
//   (0x004115A0) are comdat_cmp IDENTICAL to their homes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASUPPERCASE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#include "fable_string.h"
CCharString __fastcall operator+(const CCharString& a, const CCharString& b);   // 0x0099F570
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CRegionScriptDef.h"
#include "engine/CDefinitionManager.h"
CDefinitionManager* GFGetPDefinitionManager();              // 0x00CD3EF0
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
struct CPopulationSim {
    long MaxPopulation;
};
namespace NScript {
class CV_RandomPopulationSimScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                             // +0x40
    void*                 PMasterData;                      // +0x44
    float CurrentPopulationScale[4];                        // +0x48
    bool  HighDetailSimulationActive;                       // +0x58
    long  CurrentPopulationRegion;                          // +0x5c
    long  CreaturesAlive[3];                                // +0x60
    unsigned long BanditCreatureGeneratorIndex;             // +0x6c
    unsigned long VillagerCreatureGeneratorIndex;           // +0x70
    unsigned long GuardCreatureGeneratorIndex;              // +0x74
    CPopulationSim PopulationSim[3];                        // +0x78
    void SetCurrentPopulationRegionFromRegionName(CCharString& region);   // 0x00EC2520
    void ProcessAlbionPopulationSim();
};
} // namespace NScript
using NScript::CV_RandomPopulationSimScript;

void NScript::CV_RandomPopulationSimScript::ProcessAlbionPopulationSim()
{
    CCharString region;
    while (!IsActiveThreadTerminating()) {
        if (Game->MsgOnRegionLoaded(region)) {
            if (IsActiveThreadTerminating())
                return;
            bool bountyHuntRegion = false;
            if (Game->IsQuestActive("Q_BountyHunt")) {
                if (IsActiveThreadTerminating())
                    return;
                if (region == "GreatwoodEntrance" || region == "GreatwoodLake" || region == "Fisherman") {
                    if (IsActiveThreadTerminating())
                        return;
                    bountyHuntRegion = true;
                }
            }
            HighDetailSimulationActive = false;
            CDefPointer<const CRegionScriptDef> def;
            CCharString defName = CCharString("REGION_") + CCharString(region).GetAsUpperCase();
            if (!bountyHuntRegion && GFGetPDefinitionManager()->GetDef(defName, &def)) {
                if (IsActiveThreadTerminating())
                    return;
                SetCurrentPopulationRegionFromRegionName(region);
                PopulationSim[0].MaxPopulation = def->RandomVillagerMax;
                PopulationSim[1].MaxPopulation = def->RandomGuardMax;
                PopulationSim[2].MaxPopulation = def->RandomBanditMax;
                if (PopulationSim[0].MaxPopulation == 0 && PopulationSim[1].MaxPopulation == 0 && PopulationSim[2].MaxPopulation == 0) {
                    if (IsActiveThreadTerminating())
                        return;
                    HighDetailSimulationActive = false;
                } else {
                    if (IsActiveThreadTerminating())
                        return;
                    HighDetailSimulationActive = true;
                }
            }
        }
        Game->NewScriptFrame();
    }
}

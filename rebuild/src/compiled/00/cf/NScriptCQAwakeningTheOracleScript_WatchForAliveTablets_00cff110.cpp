// NScript::CQ_AwakeningTheOracleScript::WatchForAliveTablets() -- each time the hero is in Northern Wastes 2, rebuild the digging points
// (every "OracleTablet") and, until the digging rewards have been handed out, pick three tablets at random for the C / M / Y expression
// tablets ("GOOD_ONE"), then one per ATO_DiggingRewards entry ("Neutral"), and make every tablet left a numbered cursed tablet ("BAD_ONE");
// each pick labels its nearest "NecropolisGrave" TEXT_QST_B03_NECROPOLIS_GRAVE_<n> and keeps it persistent. No tablets: the thread ends.
// Then wait for the hero to leave Northern Wastes 2.
// Leaf: ?WatchForAliveTablets@CQ_AwakeningTheOracleScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CFF110, 2180 bytes, plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForAliveTablets@CQ_AwakeningTheOracleScript@NScript@@QAEXXZ (declared in
//   engine/CQ_AwakeningTheOracleScript.h); bound at 0x00CFF110 (witness Main 0x00CFB080, which spawns the thread).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   vector<CScriptThing>::erase(first, last) 0x008AC9D0 / erase(position) 0x00CD3152 / ~vector 0x008AC970, CBaseClass() 0x0099A2D0 /
//   ~CBaseClass 0x0099A2E0, ~CScriptThing 0x004AA840, CCountedPointer<CScriptThing>::operator= 0x00704580, GFIntToCharString 0x0099F830,
//   operator+(const char*, const CCharString&) 0x0099F690, CDefStringTable::GetString 0x009D49B0 (GDefStringTable 0x013CA828), rand
//   0x00BFEB16, operator delete 0x00BFE9BC; through the interface (+0x40) NewScriptFrame (7), IsRegionLoaded (12),
//   GetAllThingsWithScriptName (75), GetNearestWithScriptName (77), SetThingPersistent (477), AddItemToContainer (585); the tablet's
//   SetDataString (CScriptThing slot 4) and IsEqualTo (slot 78, through the inline operator==); the grave's SetDataString inline.
// Layout: PositionTaken +0x54, GivenDiggingSpotsRewards +0x58, DiggingPoints +0x74 (engine/CQ_AwakeningTheOracleScript.h);
//   pGlobalScriptDef 0x0143E90C, CScriptDef::ATO_DiggingRewards +0xAF4 (engine/CScriptDef.h).
// Shape: the generated-script form (TRetVoid _Fail_Val, `return _Fail_Val.Return();`, the endless loop `for (; !false;
//   Game->NewScriptFrame())`); every inner `for` (reward, cursed, both find-and-erase loops) in the generated FOR form `if (false) {}
//   else for (...)` (landed 0x00D20A40): it is what puts VC7.1's per-site ~CScriptThing split where retail has it (plain `for`: 2418 v
//   2180, ~CScriptThing expanded at the reward and cursed loops' GetNearestWithScriptName temporaries and at the terminate exits of the
//   reward / cursed loops; the guard on the endless loop too: 2047; probes/RESULTS.tsv). The wait for leaving the region is `while (!(!x))` (retail `setne`, landed form).
//   No tablets: the terminate check, then `break` out of the endless loop to the closing check (retail 0x00CFF900).
// Pick-any (EXTRA_RULES 2026-11-21): one emitted copy differs from retail, not referenced by the leaf and bound at HEAD (reloc_bindings
//   ??4CScriptThing@@QAEAAV0@ABV0@@Z 0x008AB980, witness 0x00CBF9DE): 25 v 74 bytes (this TU declares CCountedPointer<CScriptThing>::
//   operator= only, as the leaf calls 0x00704580; the retail COMDAT expands it). Debt, booked (T3_PROPOSED.tsv).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY        // retail calls CCountedPointer<CScriptThing>::operator= 0x00704580
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE          // retail calls ~vector<CScriptThing> 0x008AC970
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // retail calls vector<CScriptThing>::erase(first, last) 0x008AC9D0
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE         // retail calls vector<CScriptThing>::erase(position) 0x00CD3152
#include <stdlib.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_text.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline bool CScriptThing::operator==(const CScriptThing& other) const { return PImp->IsEqualTo(*other.PImp); }
inline void CScriptThing::SetDataString(const CCharString& data) { if (!PImp.IsNull()) PImp->SetDataString(data); }

void NScript::CQ_AwakeningTheOracleScript::WatchForAliveTablets()
{
    TRetVoid _Fail_Val;
    for (; !false; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (!Game->IsRegionLoaded("NorthernWastes2")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        DiggingPoints.clear();
        Game->GetAllThingsWithScriptName("OracleTablet", DiggingPoints);
        std::vector<CScriptThing> tablets;
        Game->GetAllThingsWithScriptName("OracleTablet", tablets);
        PositionTaken = 0;
        if (!GivenDiggingSpotsRewards) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            unsigned long count = tablets.size();
            long pass = 3;
            long grave_number = 1;
            CScriptThing grave;
            if (count == 0) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                break;
            }
            while (pass > 0) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                unsigned long n = rand() % tablets.size();
                switch (pass) {
                case 1: Game->AddItemToContainer(tablets[n], "OBJECT_SS_EXPRESSION_TABLET_Y"); break;
                case 2: Game->AddItemToContainer(tablets[n], "OBJECT_SS_EXPRESSION_TABLET_M"); break;
                case 3: Game->AddItemToContainer(tablets[n], "OBJECT_SS_EXPRESSION_TABLET_C"); break;
                }
                tablets[n].SetDataString("GOOD_ONE");
                grave = Game->GetNearestWithScriptName(tablets[n], "NecropolisGrave");
                grave.SetDataString("TEXT_QST_B03_NECROPOLIS_GRAVE_" + GFIntToCharString(grave_number));
                Game->SetThingPersistent(grave, true);
                ++grave_number;
                if (false) {} else for (std::vector<CScriptThing>::iterator it = tablets.begin(); it != tablets.end(); ++it) {
                    if (tablets[n] == *it) {
                        tablets.erase(it);
                        break;
                    }
                }
                --pass;
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            long rewards = pGlobalScriptDef->ATO_DiggingRewards.size();
            if (false) {} else for (long i = 0; i < rewards; ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                unsigned long n = rand() % tablets.size();
                Game->AddItemToContainer(tablets[n], pGlobalScriptDef->ATO_DiggingRewards[i]);
                tablets[n].SetDataString("Neutral");
                grave = Game->GetNearestWithScriptName(tablets[n], "NecropolisGrave");
                grave.SetDataString("TEXT_QST_B03_NECROPOLIS_GRAVE_" + GFIntToCharString(grave_number));
                Game->SetThingPersistent(grave, true);
                ++grave_number;
                if (false) {} else for (std::vector<CScriptThing>::iterator it = tablets.begin(); it != tablets.end(); ++it) {
                    if (tablets[n] == *it) {
                        tablets.erase(it);
                        break;
                    }
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (false) {} else for (unsigned long i = 0; i < tablets.size(); ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game->AddItemToContainer(tablets[i], "OBJECT_SS_EXPRESSION_TABLET_CURSED_" + GFIntToCharString(i + 1));
                tablets[i].SetDataString("BAD_ONE");
                grave = Game->GetNearestWithScriptName(tablets[i], "NecropolisGrave");
                grave.SetDataString("TEXT_QST_B03_NECROPOLIS_GRAVE_" + GFIntToCharString(grave_number));
                Game->SetThingPersistent(grave, true);
                ++grave_number;
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            GivenDiggingSpotsRewards = true;
        }
        while (!(!Game->IsRegionLoaded("NorthernWastes2"))) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
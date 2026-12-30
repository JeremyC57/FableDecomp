// CTCVillage::ClearCrimes() -- forget every crime the hero's deed log still knows (RemoveCrime on each handle), then reset the fines paid and the crime-enemy flag
// Leaf: ?ClearCrimes@CTCVillage@@QAEXXZ
// The global 0x013B86A0 is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065C2D0, 158 bytes, thiscall `leave ; ret`. Name: Ego_r.pdb `?ClearCrimes@CTCVillage@@QAEXXZ`
// (name set); the landed callers EnableGuards 0x0065C45A ("most likely ClearCrimes") and PayFines 0x0065C760 call it,
// plus 0x004A547E, 0x0065C54F, 0x006A95CB, 0x007B36FE, 0x007E2BEF.
// Callees: CWorld::PeekMyPlayer 0x0049D9D0 (CMainGameComponent::Get() 0x013B86A0 +0x24), CPlayer::GetPControlledCreature 0x00487DC0,
// std::bitset::test 0x00410DE0 (interface 0x51 = CTCHeroOpinionDeedLog), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// 0x0040F020, _Rb_global<bool>::_M_increment 0x004292C0 (cdecl), CTCHeroOpinionDeedLog::GetDeedFromHandle 0x006C58F0,
// CTCVillage::RemoveCrime 0x0065C146 (landed).
// Label correction: the catalog "CTCHeroOpinionDeedLog_ProcessCrimeDeeds" is descriptive; this is CTCVillage::ClearCrimes.
// Shape: the landed RemoveCrime model: the deed log from the unchecked out-parameter GetInterface (the absent arm leaves
// the log's frame word [ebp-8] unwritten -- it shares the interface key's home), then a walk of PlayersCrimes with end()
// cached in a named iterator (edi survives the RemoveCrime calls that erase from the set), the handle read before the
// `++it` (so erasing the current node is safe), RemoveCrime for every handle the log still has a deed for; finally
// AmountOfFineAlreadyPaid = 0 (`and dword ptr [ebx+0A0h],0`) and IsEnemyBecauseOfCrime = false.
// Layout: retail CTCVillage PlayersCrimes (set<long>: header, count, compare) +0x64, IsEnemyBecauseOfCrime +0x7c,
// AmountOfFineAlreadyPaid +0xa0 (PDB +0x12C; retail lists are 4 bytes).
// Opt: frame-pointer size TU: `optimize("s", on)`.
// Name fix (2026-11-10): CTCHeroOpinionDeedLog::GetDeedFromHandle 0x006C58F0 is const and returns a const pointer (?GetDeedFromHandle@CTCHeroOpinionDeedLog@@QBEPBVCOpinionDeed@@J@Z, Ego_r.pdb / FableWin.pdb).
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#define FABLE_RETAIL_CTCVILLAGE_CRIMES
#define FABLE_RETAIL_CTCVILLAGE_FINEDIALOGUE
#define FABLE_RETAIL_CTCVILLAGE_WITNESSEDCRIME
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CTCVillage.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCVillage::ClearCrimes()
{
    CThing* hero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (hero) {
        CTCHeroOpinionDeedLog* log;
        hero->GetTC(&log);
        std::set<long>::iterator last = PlayersCrimes.end();
        for (std::set<long>::iterator it = PlayersCrimes.begin(); it._M_node != last._M_node; ) {   // node words compared in place (F-DEF64-5: no /Os operator!= copy)
            long handle = *it;
            ++it;
            if (log->GetDeedFromHandle(handle))
                RemoveCrime(handle);
        }
    }
    AmountOfFineAlreadyPaid = 0;
    IsEnemyBecauseOfCrime = false;
}

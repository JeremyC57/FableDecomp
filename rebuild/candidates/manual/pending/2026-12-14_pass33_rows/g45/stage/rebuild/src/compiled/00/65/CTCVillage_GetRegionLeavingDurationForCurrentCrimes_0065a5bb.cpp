// CTCVillage::GetRegionLeavingDurationForCurrentCrimes() -- the longest knowledge life, in frames, of the hero's deeds recorded as crimes against this village (0 when there is no hero)
// Leaf: ?GetRegionLeavingDurationForCurrentCrimes@CTCVillage@@QAEJXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065A5BB, 203 bytes (plain `ret`, `leave`): frame-pointer size TU,
// `#pragma optimize("y", off)` + `#pragma optimize("s", on)` (`and [ebp-4],0`, `push 51h ; pop edi`).
// Callees: CWorld::PeekMyPlayer() const 0x0049D9D0 (on CMainGameComponent::Get() 0x013B86A0 +0x24); CPlayer::GetPControlledCreature()
//          0x00487DC0; std::bitset<>::test(size_t) const 0x00410DE0 (interface 0x51, the deed log); CVectorMap<
//          ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (inlined GetTC); CTCHeroOpinionDeedLog::GetDeedFromHandle(
//          long) 0x006C58F0; the deed log's effects-def getter 0x006C5630 (CDefPointer by hidden pointer; landed spelling
//          GetDeedEffectsDef, Ego_r.pdb PeekPDeedEffectsDef(EOpinionDeedType) const); the STLport tree increment
//          Successor 0x004292C0 (`__cdecl`); CMainGameComponent::GetConstantFPS() 0x01375550; the def's slot 1 on the last release.
// Layout: retail CTCVillage PlayersCrimes (set<long>, header node pointer first) +0x64 (as the landed IsHeroMurderer
//         0x0065A1FD); set node value +0x10; COpinionDeed DeedType +0x00; retail COpinionDeedEffectsDef
//         KnowledgeLifeInSeconds +0x3c (PDB +0x40, 0x3c-byte def base).
// Shape: the deed log is assigned only when present (`T* log; if (HasTC) log = GetTC;`, kept in a frame word); the set walk
//        keeps end() in ebx; the effects def is a temporary whose null-tested destructor releases it and clears its
//        pointer (the store survives because the compare follows; `__forceinline`, this size TU otherwise calls it out
//        of line); its frame word is the lookup key's.
// Re-author (pass 33 rows kit g45, 2026-12-14, census 0x0065A5BB): onto the shared engine headers of its landed sibling 0x0065A41C
//   CTCVillage::GetFineAmountForCurrentCrimes (same TU: the crime-set walk, the deed log, PeekPDeedEffectsDef); the row-local CThing /
//   CPlayer / CWorld / CMainGameComponent / COpinionDeedEffectsDef / CDefPointer / COpinionDeed / CTCHeroOpinionDeedLog / SNode / CTCVillage
//   models (10 classes; HEADER_POLICY under strict headers) are gone. engine/CTCVillage.h gains the add-only declaration opt-in
//   FABLE_RETAIL_CTCVILLAGE_REGIONLEAVINGDURATION (Ego_r 0x0069BFC6 / FableWin 0x02166124). The census found the row matches only with the
//   verify_and_land /EHsc sweep (the CDefPointer temporary's destructor is an EH state): the flag is on the `// Flags:` line and in the catalog.
//   Existing size / speed owner scaffolding (EXTRA_RULES 2026-11-20; each block resets with optimize("", on) before this row's own pragmas):
//   FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27 (the 0x004292C0 _M_increment copy, 48 -> 44 B, EQ) and
//   FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER (the 0x0040F020 LowerBound copy, 64 -> 60 B, EQ); the leaf is unchanged by either.
// Pick-any: debt under EXTRA_RULES 2026-11-24 (coordinator ruling for this row): this TU emits ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z
//   (0x004118C0) as an 8-byte `add ecx,20h ; jmp std::bitset<274>::test` copy where retail's is 58 bytes (test expanded). Not leaf-called
//   (the leaf expands HasTC and calls test 0x00410DE0 itself, which needs FABLE_RETAIL_STLP_BITSET_TEST_DECL and forces this copy shape).
//   The copy is object-identical (selection, bytes, relocation symbols) to the one landed 0x0065A41C emits (kit g45 logs/COMDAT_CMP.txt);
//   the probes that fail to fix it are recorded in pass 33 g49 (FABLE_RETAIL_CTHING_HASTC_FORCEINLINE: copy still emitted;
//   FABLE_RETAIL_TARGET_INFO_PASS30 + ..._HASTC_SPEED_OWNER_PASS27 without the test declaration: HasTC EQ but the leaf DIFF(202v203)).
//   Queued in naming/T3_PORT_QUEUE.tsv (0x004118C0, emitters 0x0065A41C, 0x0065A5BB).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_MIRROREDCRIMES
#define FABLE_RETAIL_CTCVILLAGE_REGIONLEAVINGDURATION
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CWorldMap.h"
#include "engine/CRegion.h"
#include "engine/CDefPointer.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CTCVillage.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

long CTCVillage::GetRegionLeavingDurationForCurrentCrimes()
{
    long longest = 0;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (hero) {
        CTCHeroOpinionDeedLog* deed_log;
        hero->GetTC(&deed_log);
        std::set<long>::iterator end = PlayersCrimes.end();
        for (std::set<long>::iterator it = PlayersCrimes.begin(); it != end; ++it) {
            const COpinionDeed* deed = deed_log->GetDeedFromHandle(*it);
            if (deed) {
                long duration = deed_log->PeekPDeedEffectsDef(deed->DeedType)->KnowledgeLifeInSeconds * CMainGameComponent::GetConstantFPS();
                if (duration > longest)
                    longest = duration;
            }
        }
    }
    return longest;
}

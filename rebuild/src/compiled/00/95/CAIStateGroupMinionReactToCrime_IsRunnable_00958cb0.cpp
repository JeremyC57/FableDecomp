// CAIStateGroup_MinionReactToCrime::IsRunnable() -- for a villager who knows of a crime to run and report (the most recent such deed): validate a hero-crime deed against the hero's deed log, then runnable when a guard is on the level, the village does not already handle the deed and (except for crime types 7/8) nobody else is getting help
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToCrime@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00958CB0, length 368 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface 0x23 bit 3 of +0x24 and 0x4f bit 15 of +0x28,
//          ternary picks into ecx) / non-const @ 0x0040F020 (0x51 = CTCHeroOpinionDeedLog on the hero, bit 17 of +0x28),
//          CTCVillageMember::GetPVillage @ 0x007EE540, CTCCreatureOpinionOfHero::FindMostRecentDeed<
//          COpinionDeedFilter_IsCrimeToRunAndFindAGuard> @ 0x006610C7, GetPPlayerManager @ 0x008FCF90 / GetMainPlayer
//          @ 0x00449970 / GetPControlledCreature @ 0x00487DC0, CTCHeroOpinionDeedLog::GetDeedFromHandle @ 0x006C58F0 and the deed
//          removal @ 0x006C59E0, IsGuardOnLevel @ 0x00958C00, the village's deed test @ 0x0065914B (manifest
//          "CBankFileAsyncData::StartRead" is wrong), GetSomeoneElseGettingHelpMessage @ 0x00958770.
// Shape: nested success path; both villager lookups are const one-ternary picks; the village pointer is a named local
//          spilled across the calls (its home doubles as the hero log lookup miss slot).
// Layout: engine/CAIStateGroup_MinionReactToCrime.h (OpinionDeedHandle +0x14, AllowDuplicateReactToCrime +0x19);
//          PBrain is the first dword at +0x04; the deed's +0x00 type / +0x04 / +0x24 handle are descriptive.
// Name fix (agentNF5 2026-11-10): CTCHeroOpinionDeedLog::GetDeedFromHandle 0x006C58F0 is const and returns a const pointer (?GetDeedFromHandle@CTCHeroOpinionDeedLog@@QBEPBVCOpinionDeed@@J@Z, Ego_r.pdb / FableWin.pdb).
// NF561 (2026-11-30, F559-9): onto engine/CAIStateGroup_MinionReactToCrime.h (FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME declares the public
//   virtual IsRunnable, slot 11 of vftable 0x0128C580, and the private IsGuardOnLevel const / GetSomeoneElseGettingHelpMessage) as the landed
//   siblings 0x00958C00 / 0x00958B20 / 0x00958840; GetPlayerManager from CAIStateGroupBase.h (FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS +
//   _SPEECH, ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ). Self Ego_r.pdb / FableWin.pdb ?IsRunnable@CAIStateGroup_MinionReactToCrime@@UAE_NXZ
//   (tabled here from 0x00958F00). Callees respelled from the row's Methods stand-ins to their tabled PDB spellings: IsGuardOnLevel
//   (?IsGuardOnLevel@CAIStateGroup_MinionReactToCrime@@ABE_NXZ, 0x00958C00's self), GetPlayerManager (0x008FCF90), GetSomeoneElseGettingHelpMessage
//   (?..@CAIStateGroup_MinionReactToCrime@@AAEPBVCMessageEvent@@J@Z, 0x00958770). Second check (NF542-2): the Ego_r twin 0x0097D820 calls
//   LowerBound, GetPVillage, LowerBound, FindMostRecentDeed, GetPlayerManager, GetMainPlayer, GetPControlledCreature, LowerBound,
//   GetDeedFromHandle, RemoveDeed, IsGuardOnLevel, HasCrimeBeenReported, GetSomeoneElseGettingHelpMessage, as retail (evidence/identity).
//   The row-local CThing interface lookups, deed / village / player models stay (shape-critical, NF557-3). Was the stand-in
//   ?IsRunnable@CAIStateGroupMinionReactToCrimeMethods@@QAE_NXZ on a Methods struct over the flat header view. The row-local
//   CTCCreatureOpinionOfHero is engine/CTCCreatureOpinionOfHero.h (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_FINDMOSTRECENTDEED_FILTER, as the
//   landed 0x0065BFFA): FindMostRecentDeed is the template const member tabled at 0x006610C7 from 0x0092D060,
//   ??$FindMostRecentDeed@VCOpinionDeedFilter_IsCrimeToRunAndFindAGuard@@@CTCCreatureOpinionOfHero@@QBEPBVCOpinionDeed@@ABV..@PAJ_N@Z;
//   was the untabled non-template ?FindMostRecentDeed@..@@QAEPAV..@Z on a row-local class.
// NF563 (2026-12-01, F561-8 unit): NF561's draft (F559-9 port) with FABLE_RETAIL_DEF_CLASS_BASE, the opinion header's prelude: without it
//   VC7.1 spins (GOTCHAS nf558 / F558-11; NF561's 900 s compile, evidence/probes/f561_8.txt).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIME
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionReactToCrime.h"

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceX(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { };
class COpinionDeed { public:
    long Type;                                  // +0x00 (descriptive)
    long Data;                                  // +0x04 (descriptive)
    unsigned char _pad08[0x24 - 0x08];
    long Handle;                                // +0x24 (descriptive)
};
class COpinionDeedFilter_IsCrimeToRunAndFindAGuard { public:
    COpinionDeedFilter_IsCrimeToRunAndFindAGuard() { }
};
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_FINDMOSTRECENTDEED_FILTER
#include "engine/CTCCreatureOpinionOfHero.h"     // interface 0x4f; the filter-only FindMostRecentDeed template (0x006610C7)
class CTCHeroOpinionDeedLog { public:                  // interface 0x51
    const COpinionDeed* GetDeedFromHandle(long handle) const;   // 0x006C58F0
    void RemoveDeed(long data);                 // 0x006C59E0 (descriptive)
};
class CTCVillage { public:
    bool HasCrimeBeenReported(long handle);            // 0x0065914B NF296: PDB name, was IsDeedHandled
};
class CTCVillageMember { public:                       // interface 0x23
    CTCVillage* GetPVillage() const;              // 0x007EE540
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                    // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMessageEvent;
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

bool CAIStateGroup_MinionReactToCrime::IsRunnable()
{
    CTCVillageMember* member;
    if (((const CThing*)PBrain->PCreature)->GetInterfaceX(&member, 0x23)) {
        CTCVillage* village = member->GetPVillage();
        CTCCreatureOpinionOfHero* opinion;
        if (village && ((const CThing*)PBrain->PCreature)->GetInterfaceX(&opinion, 0x4f)) {
            const COpinionDeed* deed = opinion->FindMostRecentDeed(COpinionDeedFilter_IsCrimeToRunAndFindAGuard(),
                                                            &OpinionDeedHandle, true);
            if (deed) {
                if (deed->Type == 0x35) {
                    CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                    if (hero) {
                        CTCHeroOpinionDeedLog* log;
                        hero->GetInterface(&log, 0x51);
                        if (!log->GetDeedFromHandle(deed->Handle)) {
                            log->RemoveDeed(deed->Data);
                            return false;
                        }
                    }
                    OpinionDeedHandle = deed->Handle;
                }
                if (IsGuardOnLevel() && !village->HasCrimeBeenReported(OpinionDeedHandle)) {
                    long type = deed->Type;
                    if (type == 7 || type == 8) {
                        AllowDuplicateReactToCrime = true;
                        return true;
                    }
                    if (!GetSomeoneElseGettingHelpMessage(OpinionDeedHandle)) {
                        AllowDuplicateReactToCrime = false;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
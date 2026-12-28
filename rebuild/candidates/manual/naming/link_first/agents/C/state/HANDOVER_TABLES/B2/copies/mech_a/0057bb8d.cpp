// CTCHeroStats::AddNewMarriage(const CThingAICreature*, const CThingBuilding*, EMarriageState) -- records a marriage, counts the wedding and reports both wedding scores
// Leaf: ?AddNewMarriage@CTCHeroStats@@AAEXPBVCThingAICreature@@PBVCThingBuilding@@W4EMarriageState@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057BB8D, 225 bytes; frame-pointer size TU
// (`#pragma optimize("y", off)` + `optimize("s", on)`).
// Callees: CThingCreatureBase::GetSex() @ 0x00661FF0 (label "CPixelShader::CountReferences" is propagated),
//          CHeroMarriageInfo::CHeroMarriageInfo(ulong64, ulong64, EMarriageState, bool) @ 0x0057A376,
//          std::list<CHeroMarriageInfo>::push_back(const CHeroMarriageInfo&) @ 0x0058056F (label
//          "ListPushFrontWrapper" is generic), std::bitset::test @ 0x00410DE0, CVectorMap<ETCInterfaceType,
//          CTCBase*>::LowerBound @ 0x0040F020, CTCHeroOnlineScoreboard::UpdateScoreForActivity(long, float, bool)
//          @ 0x0055F3B0 (x2).
// Shape: the marital home's UID (0 without a home) is a 64-bit named local built first in the frame, the spouse's
// UID a named local held in edi:ebx; GayMarriage is `GetSex() == 1` (the 8-bit `dec ; neg ; sbb ; inc` tail).
// The record is a 24-byte temporary pushed through push_back. The scoreboard (interface 0x10D) comes from the
// unchecked out-parameter GetInterface (key homed in the dead home-pointer slot); activity 12 gets the wedding
// count, activity 9 the weddings minus the dead and murdered spouses (an int spilled into the same dead slot
// for the `fild`).
// Names (kit P2_HS_2): Ego_r.pdb / FableWin.pdb ?AddNewMarriage@CTCHeroStats@@AAEXPBVCThingAICreature@@PBVCThingBuilding@@W4EMarriageState@@@Z
// (private; CTCWife::Marry 0x006D18A0 calls it as a friend, engine/CTCHeroStats.h CTCWIFE_MARRY opt-in) and the const GetSex.
// Layout: retail CTCHeroStats sits below the PDB (engine/CTCHeroStats.h): NumWeddings +0x144 (PDB +0x158),
// NumSpousesMurdered +0x148, NumSpousesDied +0x14C, Marriages (a 4-byte list head) +0x1D8 (PDB +0x1F0).
#pragma optimize("s", on)

class CTCBase;

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

enum ESex;                                           // MS forward enum
class CThingCreatureBase : public CThing { public:
    ESex GetSex() const;                             // 0x00661FF0 Ego_r.pdb / FableWin.pdb ?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ
};
class CThingAICreature;                              // a CThingCreatureBase (the wife); reached through the base below
class CThingBuilding;                                // a CThing (the marital home)

enum EMarriageState { MARRIAGE_STATE_NONE };

class CHeroMarriageInfo { public:
    unsigned __int64 WifeUID;                        // +0x00
    unsigned __int64 MaritalHomeUID;                 // +0x08
    EMarriageState   State;                          // +0x10
    bool             GayMarriage;                    // +0x14
    CHeroMarriageInfo(unsigned __int64 wife, unsigned __int64 home, EMarriageState state, bool gay);  // 0x0057A376
};

struct CHeroMarriageList {                           // std::list<CHeroMarriageInfo> (retail: the head pointer only)
    void* _M_node;
    void push_back(const CHeroMarriageInfo& info);   // 0x0058056F
};

class CTCHeroOnlineScoreboard { public:
    enum EOnlineScoreboardActivity { };   /* NF35: nested enum, Ego_r + FableWin ?UpdateScoreForActivity@CTCHeroOnlineScoreboard@@QAEXW4EOnlineScoreboardActivity@1@M_N@Z */
    void UpdateScoreForActivity(EOnlineScoreboardActivity activity, float score, bool onlyIfBetter);  // 0x0055F3B0
};

class CTCHeroStats { public:
    void*             __vftable;                     // +0x000
    CThing*           ParentThing;                   // +0x004 CTCBase
    unsigned char     _pad_0x008[0x13C];
    long              NumWeddings;                   // +0x144 (PDB +0x158)
    long              NumSpousesMurdered;            // +0x148 (PDB +0x15C)
    long              NumSpousesDied;                // +0x14C (PDB +0x160)
    unsigned char     _pad_0x150[0x88];
    CHeroMarriageList Marriages;                     // +0x1D8 (PDB +0x1F0)

private:
    friend class CTCWife;
    void AddNewMarriage(const CThingAICreature* wife, const CThingBuilding* home, EMarriageState state);   // private (AAE), const pointers
};

void CTCHeroStats::AddNewMarriage(const CThingAICreature* wife, const CThingBuilding* home, EMarriageState state)
{
    unsigned __int64 homeUID;
    if (home)
        homeUID = ((const CThing*)home)->GetUniqueID();
    else
        homeUID = 0;
    unsigned __int64 wifeUID = ((const CThingCreatureBase*)wife)->GetUniqueID();
    Marriages.push_back(CHeroMarriageInfo(wifeUID, homeUID, state, ((const CThingCreatureBase*)wife)->GetSex() == 1));
    ++NumWeddings;
    CTCHeroOnlineScoreboard* scoreboard;
    ParentThing->GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)12, (float)NumWeddings, false);
    long currentSpouses = NumWeddings - NumSpousesDied - NumSpousesMurdered;
    scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)9, (float)currentSpouses, false);
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif

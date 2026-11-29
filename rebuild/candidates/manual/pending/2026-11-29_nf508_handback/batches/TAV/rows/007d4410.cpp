// CTCTavernGameCoinGolf::UpdateValues() -- settle the round through the base CTCTavernGame::UpdateValues; on a won coin-golf table (the plain or the Snowspire one, by def name) award the prize once (lower score wins), report score and winning streak to the online scoreboard and keep the hero's best (lowest) coin-golf score
// Leaf: ?UpdateValues@CTCTavernGameCoinGolf@@UAE_NXZ
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D4410, 693 bytes (+ int3 padding), plain `ret`; referenced from the CoinGolf vtable
//   at 0x0126F53C (the catalog's "CTCTavernGameShoveHaPenny" label is wrong; the ShoveHaPenny one is 0x007D0850).
// Callees: CTCTavernGame::UpdateValues() 0x005EA010; GetHeroStats 0x005EB4B0; GetDef 0x005EA000; CThing::GetDefName
//   0x004C7CC0; CDefString::operator==(const char*) 0x005B3440; GivePrize 0x005EB590; GetMainPlayer 0x00449960;
//   GetPControlledCreature 0x00487DC0; LowerBound 0x0040F020; UpdateScoreForActivity 0x0055F3B0.
// Layout: as the landed ShoveHaPenny UpdateValues 0x007D0850; CTCHeroStats (retail) BestScoreCoinGolf +0x184,
//   BestScoreCoinGolfSnowspire +0x188, PrizeGivenCoinGolf +0x197, PrizeGivenCoinGolfSnowspire +0x198.
#include "fable_compiler.h"
class CDefString { public:                                 // 4-byte def-name handle (user constructor: hidden-pointer return)
    long m_tablePos;
    CDefString();
    bool operator==(const char* text) const;        // 0x005B3440
};
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    CDefString GetDefName() const;           // 0x004C7CC0
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];          // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;              // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { };

class CTCHeroOnlineScoreboard { public:
    enum EOnlineScoreboardActivity { };   /* NF35: nested enum, Ego_r + FableWin ?UpdateScoreForActivity@CTCHeroOnlineScoreboard@@QAEXW4EOnlineScoreboardActivity@1@M_N@Z */
    void UpdateScoreForActivity(EOnlineScoreboardActivity activity, float score, bool onlyIfBetter);   // 0x0055F3B0
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                  // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char   _pad_0x00[0x1c];
    CPlayerManager* PlayerManager;           // +0x1c
    const CPlayerManager& PeekPlayerManager() const { return *PlayerManager; }   // FableWin.pdb ?PeekPlayerManager@CMainGameComponent@@QBEABVCPlayerManager@@XZ
};

class CPrizeScoreDef { public:
    unsigned char _pad_0x00[0x28];
    float Score;                             // +0x28
    float Mult;                              // +0x2c
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                  // slot 1
};
class CTavernGameDef : public CDefVirtual { public:
    long m_count;                            // +0x04
    unsigned char _pad_0x08[0x16c];
    CPrizeScoreDef* PrizeScores;             // +0x174 (vector _M_start)
    void Release() { if (--m_count == 0) Destroy(); }
};
template <class T> class CDefPointer;
template <> class CDefPointer<const CTavernGameDef> { public:   // agentNF19: the retail class template (Ego_r ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z)
    CTavernGameDef* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer() { if (Object) Object->Release(); }
    CTavernGameDef* operator->() const { return Object; }
};

class CTCHeroStats { public:                        // retail layout
    unsigned char _pad_0x00[0x184];
    float BestScoreCoinGolf;                 // +0x184
    float BestScoreCoinGolfSnowspire;        // +0x188
    unsigned char _pad_0x18c[0x197 - 0x18c];
    bool  PrizeGivenCoinGolf;                // +0x197
    bool  PrizeGivenCoinGolfSnowspire;       // +0x198
};

class CTCTavernGame { public:
    virtual void v00();
    CThing*       ParentThing;               // +0x04
    unsigned char _pad_0x08[0x19];
    bool          GameWon;                   // +0x21
    unsigned char _pad_0x22[0xa];
    float         Score;                     // +0x2c
    unsigned char _pad_0x30[0x74];
    long          NumConsecutiveRoundsWon;   // +0xa4
    virtual bool UpdateValues();                     // 0x005EA010
    void GetHeroStats(CTCHeroStats** stats); // 0x005EB4B0
    void GetDef(CDefPointer<const CTavernGameDef>* out);           // 0x005EA000
    void GivePrize();                        // 0x005EB590
};
class CTCTavernGameCoinGolf : public CTCTavernGame { public:
    virtual bool UpdateValues();
};

bool CTCTavernGameCoinGolf::UpdateValues()
{
    bool result = CTCTavernGame::UpdateValues();
    CTCHeroStats* stats = 0;
    GetHeroStats(&stats);
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    if (ParentThing->GetDefName() == "OBJECT_TAVERN_TABLE_COIN_GOLF") {
        if (GameWon) {
            if (!stats->PrizeGivenCoinGolf && Score <= def->PrizeScores[0].Score) {
                stats->PrizeGivenCoinGolf = true;
                GivePrize();
            }
            CThing* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
            CTCHeroOnlineScoreboard* scoreboard;
            hero->GetInterface(&scoreboard, 0x10d);
            scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)0x16, Score, true);
            scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)0x1e, (float)NumConsecutiveRoundsWon, false);
            if (stats->BestScoreCoinGolf == 0.0f || Score < stats->BestScoreCoinGolf) {
                stats->BestScoreCoinGolf = Score;
                return true;
            }
        }
    } else if (ParentThing->GetDefName() == "OBJECT_TAVERN_TABLE_COIN_GOLF_SNOWSPIRE" && GameWon) {
        if (!stats->PrizeGivenCoinGolfSnowspire && Score <= def->PrizeScores[0].Score) {
            stats->PrizeGivenCoinGolfSnowspire = true;
            GivePrize();
        }
        CThing* hero = CMainGameComponent::Get()->PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
        CTCHeroOnlineScoreboard* scoreboard;
        hero->GetInterface(&scoreboard, 0x10d);
        scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)0x17, Score, true);
        scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)0x1f, (float)NumConsecutiveRoundsWon, false);
        if (stats->BestScoreCoinGolfSnowspire == 0.0f || Score < stats->BestScoreCoinGolfSnowspire) {
            stats->BestScoreCoinGolfSnowspire = Score;
            return true;
        }
    }
    return result;
}
// CAIStateGroup_MinionGuardReactToCriminal::IsRunnable() -- runnable when the guard's village holds the hero as a criminal, the guard perceives (and can see or smell) the hero, and either the village has no warning string for the current crimes or nobody is handling the criminal yet
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToCriminal@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00932990, length 435 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined lookup 0x23 = CTCVillager) and the const LowerBound @ 0x004365B0
// (0x34 = CTCPerceiveThing), GFGetPVillageInterface @ 0x007EE540 (manifest "IS_THING_ALIVE<..>" propagated),
// CTCVillage::IsHeroCriminal @ 0x0065BFCE, CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer
// @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 /
// SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, CTCPerceiveThing::GetPerceivedThing @ 0x007446A0 (twice), the this-TU
// operator==(const CThing*, const CIntelligentPointer&) @ 0x00933250 (register arguments; manifest label propagated),
// CTCPerceiveThing::CanSeeOrSmellPerceivedThing @ 0x00661600, CTCVillage::GetWarningStringForCurrentCrimes @ 0x0065A075,
// CBasicString<char>::operator== @ 0x004115A0, ~CCharString @ 0x0099EAE0, IS_THING_ALIVE<CThing*> @ 0x004A88F0.
// Globals: the empty literal @ 0x0122D70E; CIntelligentPointer<CThingPlayerCreature> vtable 0x01231C4C.
// Shape: the villager lookup is the out-pointer GetInterface whose miss path passes the never-written word; nested ifs
// share one false exit; `== ""` is the inline CCharString compare (strcmp intrinsic on the null block); the pointer
// operator= names the item before SetPItem, which keeps the &PHero lea after the temporary's GetPItem call.
// Layout: Ego_r.pdb CAIStateGroup_MinionGuardReactToCriminal (PHero +0x14); the engine header flattens the base, so the
// model is local. CTCVillage::PCriminalHandler +0xdc as in the landed 0x009331E0.
// HP37 (F564-4, RHP35-2): the row-local CThing (with its interface-map typedef and empty ETCInterfaceType), CBaseIntelligentPointer /
//   CIntelligentPointer and CBasicString / CCharStringData / CCharString moved onto engine/CThing.h (FABLE_RETAIL_CTHING +
//   _GETTC_EXPANDED: GetTC / PeekTC with the out-of-line LowerBound 0x0040F020 / 0x004365B0), engine/CIntelligentPointer.h
//   (CIntelligentPointer<CThingPlayerCreature>, inline ctor / operator=; the raw-item-first operator== 0x00933250 declared under
//   FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST) and fable_string.h (FABLE_RETAIL_CCHARSTRING: the inline
//   CCharString::operator==(const char*), forced as retail expands it; CBasicString<char>::operator==(const char*) out of line 0x004115A0).
//   Every other row-local model is HEAD's, character for character.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#include "fable_compiler.h"
#include <string.h>

class CTCBase;
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

class CThingPlayerCreature : public CThing { };
template<class T> bool __fastcall IS_THING_ALIVE(T* const& thing);     // 0x004A88F0 <CThing*>

class CBaseObject;

class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                     // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCVillage { public:
    unsigned char _pad0[0xdc];
    CBaseIntelligentPointer PCriminalHandler;   // +0xdc the guard assigned to the current criminal
    bool IsHeroCriminal();                      // 0x0065BFCE
    CCharString GetWarningStringForCurrentCrimes(long crime, bool& isFine, long& amount) const;   // 0x0065A075
};
struct CTCVillager;
class CTCVillageMember { public: CTCVillage* GetPVillage() const; };   // 0x007EE540 (Ego_r.pdb CTCVillageMember::GetPVillage, const)

class CTCPerceiveThing { public:                       // interface 0x34
    const CThing* GetPerceivedThing() const;                // 0x007446A0 Ego_r/FableWin ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (agentNF16)
    bool CanSeeOrSmellPerceivedThing() const;   // 0x00661600
};

class CAIBrain { public:
    virtual void v00();
    unsigned char _pad[0x14];
    CThing* PCreature;                          // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated, Priority, Enabled, _pad13;
    protected:
    CPlayerManager& GetPlayerManager() const;        // 0x008FCF90
    public:
};

struct CAIStateGroup_MinionGuardReactToCriminal : CAIStateGroupBase {
    CIntelligentPointer<CThingPlayerCreature> PHero;   // +0x14
    virtual bool IsRunnable();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

bool CAIStateGroup_MinionGuardReactToCriminal::IsRunnable()
{
    CTCVillager* villager;
    PBrain->PCreature->GetTC(TCI_VILLAGE_MEMBER, &villager);
    CTCVillage* village = ((CTCVillageMember*)villager)->GetPVillage();
    if (village != 0 && village->IsHeroCriminal()) {
        const CThing* creature = PBrain->PCreature;
        const CTCPerceiveThing* perceive;
        if (creature->PeekTC(TCI_PERCEIVE_THING, &perceive)) {
            PHero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (((CThing*)PHero.GetPItem()) != 0 && perceive->GetPerceivedThing() != 0
                && perceive->GetPerceivedThing() == PHero && perceive->CanSeeOrSmellPerceivedThing()) {
                bool isFine;
                long amount;
                bool noWarning = village->GetWarningStringForCurrentCrimes(0, isFine, amount) == "";
                if (noWarning)
                    return true;
                return !IS_THING_ALIVE(((CThing*)village->PCriminalHandler.GetPItem()));
            }
        }
    }
    return false;
}
// NF196 (2026-11-20, q6447): the 0x00436380 call is IS_THING_ALIVE<const CThing*> (FableWin.pdb 0x01AE3C10
//   ??$IS_THING_ALIVE@PBVCThing@@@@YI_NABQBVCThing@@@Z; was the renamed stand-in template ??$IS_THING_ALIVE_00436380@PBVCThing@@..). Its body
//   stays visible in this TU, now the retail body as an inline explicit specialisation (the declaration-only form grades DIFFER 301v301:
//   VC7.1 then assumes the address-taken local escapes); its COMDAT is byte-identical to the landed owner 0x00436380 (cmpbody, 21 bytes).
#include "fable_compiler.h"
// NPlayerGui::CDrawPerceivers::Update() -- rebuild the perceiver summary: for each perceiving thing still alive, its perception component raises State to 2 (hostile perception) or 1 (aware) and counts it; each counted thing makes the allegiance 2 (an enemy of the hero) or else 1 (an ally); dead things are erased from the list
// Leaf: ?Update@CDrawPerceivers@NPlayerGui@@QAEXXZ
// Link-first (strong-copy rows, 2026-12-22): 0x0076D2F0 / 0x0076D4F0 are the static members of CTCEnemy (Ego_r.pdb, FableWin.pdb; engine/CTCEnemy.h),
//   where the row had strong free-function stand-ins. CThing, CVectorMap, CIntelligentPointer and IS_THING_ALIVE come from the shared headers.
// Pick-any: ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z (engine/CThing.h, home 0x004118C0), a frame-pointer copy that nothing in this TU calls;
//   it is identical to the copy landed 0x005840A6 emits. The home comes first in link order.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A1AE, length 301 bytes (frame pointer).
// Callees: CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::PeekPControlledCreature @ 0x00487DD0, IS_THING_ALIVE @ 0x0043DBF0 (the
// hero) and @ 0x00436380 (each thing) -- `__fastcall`, by reference, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, std::bitset::test
// @ 0x00410DE0, the interface map LowerBound const @ 0x004365B0, CTCPerceiveThing::IsAwareOfThing @ 0x00643B3B, AreThingsEnemies /
// AreThingsAllies @ 0x0076D2F0 / 0x0076D4F0 (`__fastcall` (hero, thing)), list::erase(iterator) @ 0x006550E2 (by-value iterator,
// hidden result).
// Layout: as the landed GetPerceivedThings 0x0064D3A5 (Things list +0x3c, PDB names State +0x28, Allegiance +0x2c, ThingCount +0x38;
// PlayerManager +8); the perception component's two flags +0x2d/+0x2e (descriptive).
// Shape: frame-pointer size TU; the hero and each thing are named locals bound by reference to IS_THING_ALIVE (kept in the frame and
// re-read for the relation tests); the count before the interface test is kept in a local; the component lookup is one ternary.
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/CVectorMap.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCENEMY_QUERIES
#include "engine/CTCEnemy.h"
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const; // 0x00487DD0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

class CTCPerceiveThing { public:                          // the thing's interface 0x34
    unsigned char _pad[0x2d];
    bool          PerceivesHostile;                // +0x2d
    bool          PerceivesSomething;              // +0x2e
public:
    bool IsAwareOfThing() const;   // 0x00643B3B
};

struct CRetailThingPointerList {                   // VC6 Dinkumware list<CIntelligentPointer<const CThing>>: one sentinel pointer
    struct node { node* next; node* prev; CIntelligentPointer<CThing> value; };
    struct iterator {
        node* m_pNode;
        iterator() { }
        explicit iterator(node* n) : m_pNode(n) { }
        iterator(const iterator& o) : m_pNode(o.m_pNode) { }
        CIntelligentPointer<CThing>& operator*() const { return m_pNode->value; }
        iterator& operator++() { m_pNode = m_pNode->next; return *this; }
        bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
    };
    node* head;
    iterator begin() { return iterator(head->next); }
    iterator end() { return iterator(head); }
    iterator erase(iterator where);                // 0x006550E2
};

namespace NPlayerGui {

class CDrawPerceivers { public:
    void*                   _vtable;               // +0x00
    void*                   PlayerGui;             // +0x04
    CPlayerManager*         PlayerManager;         // +0x08
    unsigned char           _pad0c[0x28 - 0x0c];
    long                    State;                 // +0x28
    long                    Allegiance;            // +0x2c
    unsigned char           _pad30[8];             // FrameInterp, ThrobScale
    long                    ThingCount;            // +0x38
    CRetailThingPointerList Things;                // +0x3c
    void Update();
};

void CDrawPerceivers::Update()
{
    State = 0;
    Allegiance = 0;
    ThingCount = 0;
    const CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().PeekPControlledCreature();
    if (!IS_THING_ALIVE(hero))
        return;
    for (CRetailThingPointerList::iterator it = Things.begin(); it != Things.end(); ) {
        const CThing* thing = (*it).Get();
        if (IS_THING_ALIVE(thing)) {
            long countBefore = ThingCount;
            const CTCPerceiveThing* perceive;
            if (thing->PeekTC(TCI_PERCEIVE_THING, &perceive)) {
                long level;
                if (perceive->PerceivesHostile)
                    level = 2;
                else if (perceive->IsAwareOfThing() || perceive->PerceivesSomething)
                    level = 1;
                else
                    goto counted;
                if (State < level)
                    State = level;
                ++ThingCount;
            }
        counted:
            if (ThingCount > countBefore) {
                if (Allegiance != 2 && CTCEnemy::AreThingsEnemies(*hero, *thing))
                    Allegiance = 2;
                if (Allegiance == 0 && CTCEnemy::AreThingsAllies(*hero, *thing))
                    Allegiance = 1;
            }
            ++it;
        } else
            it = Things.erase(it);
    }
}

}
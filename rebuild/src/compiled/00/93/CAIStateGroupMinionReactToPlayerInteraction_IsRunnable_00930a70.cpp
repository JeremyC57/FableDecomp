// CAIStateGroup_MinionReactToPlayerInteraction::IsRunnable() -- react to the live hero's pending interaction event: a villager in a guarded village (guards on duty) who knows of an unhandled crime only reacts when married to the hero; a type-5 interaction is runnable when the hero is too far or too near (reaction 5); otherwise pick the first reaction slot whose next-reaction frame has passed (slot 2 always, the others only while the 0xC3 component's flag is set) and test the interaction; a failure calls InteractionFailed
// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToPlayerInteraction@@UAE_NXZ
// Name fix (PLAN3 S2_STY, Ego_r.pdb / FableWin.pdb): the calls to IsTooFarFromThePlayer 0x0092ECD0 / IsTooNearToThePlayer 0x0092ED40 bind their
//   PDB selves (private const, `const CThingPlayerCreature&`); the player pointer is passed as that reference (same push).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00930A70, length 559 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: GetPWorld @ 0x008FCFC0, CWorld::PeekMyPlayer @ 0x0049D9D0, CPlayer::GetPControlledCreature @ 0x00487DC0,
// FindPlayerInteractionEvent @ 0x0092EDC0, CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface 0x23
// CTCVillageMember, 0x4F CTCCreatureOpinionOfHero, 0xD7 CTCWife, 0xC3), CTCVillageMember::GetPVillage @ 0x007EE540 (manifest
// "IS_THING_ALIVE" is wrong), CTCCreatureOpinionOfHero::FindMostRecentDeed<COpinionDeedFilter_IsCrimeToRunAndFindAGuard> @
// 0x006610C7, the village's deed test @ 0x0065914B (manifest "CBankFileAsyncData::StartRead" is wrong), CTCWife::
// IsMarriedToThePlayer @ 0x006CEC80, IsTooFarFromThePlayer @ 0x0092ECD0, IsTooNearToThePlayer @ 0x0092ED40,
// CWorld::GetFrame @ 0x0049D870, TestOrDoInteraction @ 0x0092FAB0, InteractionFailed @ 0x0092F240.
// Layout: engine/CAIStateGroup_MinionReactToPlayerInteraction.h flattens the base and types ReactionType as bytes, so the
// model is local: NextReactionFrame[5] +0x14, ReactionType +0x28 (Ego_r.pdb); the village's +0x88 count and the event's
// +0x3c type are descriptive.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                            // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const { return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)); }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { };
class COpinionDeed { public:
    long Type;                                          // +0x00
    unsigned char _pad04[0x24 - 0x04];
    long Handle;                                        // +0x24
};
class COpinionDeedFilter_IsCrimeToRunAndFindAGuard { public:
    COpinionDeedFilter_IsCrimeToRunAndFindAGuard() { }
};
// NF565 (2026-12-01, F563-7): the same-TU stand-in of a non-template FindMostRecentDeed (and its FindDeedStandIn callee) is gone; the
//   row-local CTCCreatureOpinionOfHero model is engine/CTCCreatureOpinionOfHero.h (FABLE_RETAIL_CTCCREATUREOPINIONOFHERO + the
//   _FINDMOSTRECENTDEED_FILTER opt-in with its prelude FABLE_RETAIL_DEF_CLASS_BASE, NF563 F8's recipe; NF561-2), so the call binds the
//   template instance 0x006610C7's self ??$FindMostRecentDeed@VCOpinionDeedFilter_IsCrimeToRunAndFindAGuard@@@CTCCreatureOpinionOfHero@@QBE..
//   (Ego_r + FableWin; const, returns a const deed). Frame sharing re-checked against the real (declaration-only) call: with `handle`
//   in the deed block's scope VC7.1 gives it its own frame word (0x14 frame, leaf differs); scoped to the inner block that consumes it
//   (call + deed-handle choice), its word is free again for the later 0xD7 / 0xC3 lookup keys, retail's 0x10 frame (leaf raw-equal).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_FINDMOSTRECENTDEED_FILTER
#include "engine/CTCCreatureOpinionOfHero.h"   // interface 0x4F; the filter-only FindMostRecentDeed template (0x006610C7), as 0x00930EE0
class CTCVillage { public:
    unsigned char _pad[0x88];
    long GuardCount;                                    // +0x88 (descriptive)
    bool HasCrimeBeenReported(long);                    // 0x0065914B (descriptive)
};
class CTCVillageMember { public:                               // interface 0x23
    CTCVillage* GetPVillage() const;                      // 0x007EE540
};
class CTCWife { public:                                        // interface 0xd7
    bool IsMarriedToThePlayer() const;                  // 0x006CEC80
};
struct CTCInteractionState {                            // interface 0xc3 (descriptive)
    unsigned char _pad[0x0c];
    bool Active;                                        // +0x0c
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                            // 0x00487DC0
};
class CWorld {
public:
    CPlayer const* PeekMyPlayer() const;   // 0x0049D9D0 (Ego_r.pdb ?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ)
private:                   // 0x0049D9D0
public:
    static long __fastcall GetFrame();   // 0x0049D870
};
class CMessageEvent { public:
    unsigned char _pad[0x3c];
    long Type;                                          // +0x3c (descriptive)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                                  // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                                   // +0x04
    unsigned char _pad08[0x0c];
    CThing* GetCreature() const { return PBrain->PCreature; }
protected:
    CWorld& GetWorld() const;                                // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
};
struct CAIStateGroup_MinionReactToPlayerInteraction : CAIStateGroupBase { private: bool TestOrDoInteraction(bool, CThingPlayerCreature*); public:
    unsigned long NextReactionFrame[5];                 // +0x14
    long ReactionType;                                  // +0x28
    private: const CMessageEvent* FindPlayerInteractionEvent() const; public:        // 0x0092EDC0
    private: bool IsTooFarFromThePlayer(const CThingPlayerCreature& player) const; public:   // 0x0092ECD0 (Ego_r.pdb / FableWin.pdb private const)
    private: bool IsTooNearToThePlayer(const CThingPlayerCreature& player) const; public:    // 0x0092ED40 (Ego_r.pdb / FableWin.pdb private const)
    private: void InteractionFailed(); public:                           // 0x0092F240
    virtual bool IsRunnable();
};

bool CAIStateGroup_MinionReactToPlayerInteraction::IsRunnable()
{
    CThing* player = ((CPlayer*)((CWorld*)((&GetWorld())))->PeekMyPlayer())->GetPControlledCreature();
    if (!player || (player->m_flags91 & 1))
        return false;
    const CMessageEvent* event = FindPlayerInteractionEvent();
    if (!event)
        return false;
    CTCVillageMember* member;
    if (static_cast<const CThing*>(GetCreature())->GetInterface(&member, 0x23)) {
        CTCVillage* village = member->GetPVillage();
        CTCCreatureOpinionOfHero* opinion;
        if (village && static_cast<const CThing*>(GetCreature())->GetInterface(&opinion, 0x4f)) {
            const COpinionDeed* deed;
            long deedHandle;
            {
                long handle;
                deed = opinion->FindMostRecentDeed(COpinionDeedFilter_IsCrimeToRunAndFindAGuard(), &handle, false);
                if (deed)
                    deedHandle = deed->Type == 0x35 ? deed->Handle : handle;
            }
            if (deed) {
                if (village->GuardCount > 0 && !village->HasCrimeBeenReported(deedHandle)) {
                    CTCWife* wife;
                    if (!GetCreature()->HasTC(0xd7)
                            || !static_cast<const CThing*>(GetCreature())->GetInterface(&wife, 0xd7)
                            || !wife->IsMarriedToThePlayer()) {
                        InteractionFailed();
                        return false;
                    }
                }
            }
        }
    }
    if (event->Type == 5) {
        if (IsTooFarFromThePlayer(*static_cast<const CThingPlayerCreature*>(player)) || IsTooNearToThePlayer(*static_cast<const CThingPlayerCreature*>(player))) {
            ReactionType = 5;
            return true;
        }
    } else {
        ReactionType = 5;
        for (long i = 0; i < 5; ++i) {
            if (CWorld::GetFrame() > NextReactionFrame[i]) {
                CTCInteractionState* state;
                if (!static_cast<const CThing*>(GetCreature())->GetInterface(&state, 0xc3) || !state->Active
                        || i == 2) {
                    ReactionType = i;
                    break;
                }
            }
        }
        if (ReactionType != 5 && this->TestOrDoInteraction(true, (CThingPlayerCreature*)player))
            return true;
    }
    InteractionFailed();
    return false;
}
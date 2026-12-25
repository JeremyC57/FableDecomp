// CTCFollowed::RemoveFollower(CThing& follower) -- drop a follower (and, for an AI creature, its AI-follower entry; a homeless, jobless AI follower also stops being persisted), then remove its emote icon and refresh the GUI
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D5180, length 218 bytes (+ int3 padding). __fastcall, `ret 4`.
//         Ego_r.pdb: `?RemoveFollower@CTCFollowed@@QAEXAAVCThing@@@Z`.
// Callees: CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10
//          (CIntelligentPointer<CThing> vtable 0x01238C6C, CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0);
//          list<CIntelligentPointer<CThing>>::remove @ 0x0065DE8A, list<CIntelligentPointer<CThingAICreature>>::remove
//          @ 0x0065DE48; CTCFollowed::IsAIFollower @ 0x006D4DB0, RemoveEmoteIcon(CThing&) @ 0x006D5050;
//          CThing::SetAsGameStatePersisted(bool) @ 0x004C7880; CPlayerGui::UpdateMiniMapMarkers(bool) @ 0x004378C0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()).
// Shape: the list entries are converting temporaries passed by reference (the follower reference is read after the
//        first base ctor); the persistence drop needs neither HomeBuilding nor WorkBuilding alive (two inlined
//        single-fetch alive tests) and clears the LevelPersistent bit (`and byte ptr [esi+92h],0EFh`).
// Layout: retail CTCFollowed Followers +0x0C, AIFollowers +0x10 (STLport lists); retail CThing ThingClass +0x10 (1 = AI
//         creature), Dead +0x91 bit 0, LevelPersistent +0x92 bit 4; retail CThingAICreature HomeBuilding +0x168,
//         WorkBuilding +0x170 (PDB +0x190/+0x198).
#include "fable_compiler.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
class CThing;
class CBaseObject;
class CThingAICreature;

struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                     // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);               // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};

namespace std {
template <class _Tp> class allocator;
}

#include "engine/CThing.h"
#include "engine/CThingAICreature.h"


FABLE_FORCEINLINE bool IsThingAlive(const CBaseIntelligentPointer& p)   // one GetPItem per pointer here
{
    CThing* thing = ((CThing*)p.GetPItem());
    if (thing && !thing->IsDead())
        return true;
    return false;
}

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void UpdateMiniMapMarkers(bool flag);           // 0x004378C0
};

class CTCFollowed { public:
    virtual void v00();
    CThing* ParentThing;                            // +0x04 (CTCBase)
    unsigned char _pad08[4];
    std::list< CIntelligentPointer<CThing> > Followers;              // +0x0C
    std::list< CIntelligentPointer<CThingAICreature> > AIFollowers;  // +0x10
    bool IsAIFollower(const CThingAICreature* creature) const;   // 0x006D4DB0 (Ego_r.pdb)
    protected: void RemoveEmoteIcon(CThing& thing); public: // 0x006D5050 (NF311: IAE, both PDBs)
    void RemoveFollower(CThing& follower);
};

void CTCFollowed::RemoveFollower(CThing& follower)
{
    Followers.remove(CIntelligentPointer<CThing>(&follower));
    if (follower.ThingClass == 1) {
        if (IsAIFollower((const CThingAICreature*)&follower)) {
            CThingAICreature& creature = (CThingAICreature&)follower;
            if (!IsThingAlive(creature.HomeBuilding) && !IsThingAlive(creature.WorkBuilding)) {
                follower.SetAsGameStatePersisted(false);
                follower.LevelPersistent = false;
            }
        }
        AIFollowers.remove(CIntelligentPointer<CThingAICreature>((CThingAICreature*)&follower));
    }
    RemoveEmoteIcon(follower);
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
}
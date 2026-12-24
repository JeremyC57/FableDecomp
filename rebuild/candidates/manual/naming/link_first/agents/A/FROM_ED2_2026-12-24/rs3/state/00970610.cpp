// CAIStateGroup_CreatureUseCoverBase::OnActivate() -- cache whether the creature has the dive-for-cover and both jump-out anims, say the combat dialogue's take-cover speech and reset the found-position count
// Leaf: ?OnActivate@CAIStateGroup_CreatureUseCoverBase@@MAEXXZ
// Naming (agent BEH59 rS3, 2026-12-07): respelt from the made-up stand-in ?OnActivate@CAIStateGroupCreatureUseCoverBaseMethods@@QAEXXZ to the PDB
//   ?OnActivate@CAIStateGroup_CreatureUseCoverBase@@MAEXXZ (Ego_r + FableWin; protected virtual), as the AdvanceInCover / TakeCover / FindCover vftables bind it at slot 2.
//   The class is the shared header's FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL over ENEMYCREATUREBASE_VIRTUAL_MODEL and the polymorphic retail
//   CAIStateGroupBase (GetWorld: its GOTOBED_WORLD declaration; the landed Cover rows' preamble); the row-local flat base and the _Methods stand-in go, their getters kept
//   as a forceinline view (no symbol).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970610, length 336 bytes.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CThingCreatureBase::HasAnim @ 0x00662C70,
//          CAIStateGroupBase::GetWorld @ 0x008FCFC0, CombatDialogueManager::SaySpeech @ 0x008AFC40.
// Vtables: CAnimFilterAnyGroup 0x0127261C, CAnimFilterBase 0x0122FFCC. Strings DIVE_FOR_COVER / JUMP_OUT_LEFT / JUMP_OUT_RIGHT.
// Shape: each HasAnim goes through an inline (name, filter) wrapper so the name temporary is built before the filter's vtable
//          store and the filter restores CAnimFilterBase's vtable before the name dies; the second flag is an && of two
//          wrapper calls with conditional temporaries (ebx flag mask 3 / 0xF). The dialogue def is add-ref'd from its raw
//          pointer (release has no null test); creature and world are named locals so the pushes follow GetPWorld.
// Layout: engine/CAIStateGroup_CreatureUseCoverBase.h; retail CWorld+0x4C PThingCombatManager, CCombatManager+0x38
//          DialogueManager (PDB +0x40), CombatDialogueManager+0x0C PDialogueDef (PDB +0x10); +0x48 of the group is the
//          retail found-position count (PDB places ValidPositionsFound at +0x4C).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"

// CCharString: the shared fable_string.h class the retail CAIStateGroupBase branch includes (ctor 0x0099EBF0, dtor 0x0099EAE0).
class CAnimationEntry;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CAnimFilterBase.h"
struct CAnimFilterAnyGroup : CAnimFilterBase {          // vtable 0x0127261C
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x00834CC0
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x008350D0
    // slot 0: the implicit destructor, 0x00834CD0
};
class CThingCreatureBase { public:
    bool HasAnim(const CCharString& name, const CAnimFilterBase& filter) const;   // 0x00662C70
};
class CCombatDialogueDef { public:
    virtual void Destroy();
    virtual void Delete();                              // slot 1
    long m_refCount;                                    // +0x04
    unsigned char _08[0x4c - 0x08];
    unsigned long TakeCoverSpeechGroup;                 // +0x4c (descriptive)
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer(T* object) : Object(object) { if (Object) ++Object->m_refCount; }
    ~CDefPointer() { if (--Object->m_refCount == 0) Object->Delete(); }
    T* operator->() const { return Object; }
};
class CombatDialogueManager { public:
    unsigned char _00[0x0c];
    CDefPointer<CCombatDialogueDef> PDialogueDef;       // +0x0c
    bool SaySpeech(CThingCreatureBase& talker, unsigned long speechGroup);   // 0x008AFC40
};
class CCombatManager { public:
    unsigned char _00[0x38];
    CombatDialogueManager DialogueManager;              // +0x38
};
class CWorld { public:
    unsigned char _00[0x4c];
    CCombatManager* PThingCombatManager;                // +0x4c
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                      // +0x18
};

struct CUseCoverView : CAIStateGroup_CreatureUseCoverBase {   // row-local getter view (forceinline only, no symbol): the former _Methods stand-in's getters
    CAIBrain* Brain() const { return PBrain; }
    CThingCreatureBase* GetCreature() const { return Brain()->PCreature; }
    bool CreatureHasAnim(const CCharString& name, const CAnimFilterBase& filter) const { return GetCreature()->HasAnim(name, filter); }
};

void CAIStateGroup_CreatureUseCoverBase::OnActivate()
{
    HasDiveAnim = ((CUseCoverView*)this)->CreatureHasAnim("DIVE_FOR_COVER", CAnimFilterAnyGroup());
    HasJumpOutAnims = ((CUseCoverView*)this)->CreatureHasAnim("JUMP_OUT_LEFT", CAnimFilterAnyGroup()) && ((CUseCoverView*)this)->CreatureHasAnim("JUMP_OUT_RIGHT", CAnimFilterAnyGroup());
    unsigned long speechGroup;
    {
        CDefPointer<CCombatDialogueDef> def(GetWorld().PThingCombatManager->DialogueManager.PDialogueDef.Object);
        speechGroup = def->TakeCoverSpeechGroup;
    }
    CThingCreatureBase* creature = ((CUseCoverView*)this)->GetCreature();
    CWorld* world = &GetWorld();
    world->PThingCombatManager->DialogueManager.SaySpeech(*creature, speechGroup);
    ValidPositionsFound = 0;                            // +0x48 (retail STLport 4.6 header)
}
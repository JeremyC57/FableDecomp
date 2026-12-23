// CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase()
// Leaf: ??1CAIStateGroup_CreatureUseCoverBase@@MAE@XZ
// Naming (agent BEH59 rS3, 2026-12-07): respelt from the made-up public ??1CAIStateGroup_CreatureUseCoverBase@@UAE@XZ to the PDB protected
//   ??1CAIStateGroup_CreatureUseCoverBase@@MAE@XZ (Ego_r + FableWin), the spelling engine/CAIStateGroup_CreatureUseCoverBase.h's VIRTUAL_MODEL declares and the
//   Cover Allocs' ??_G copies (run nS3) call. Access only (R522-7, R57-3). Bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00902F71, length 33 bytes.
// Callees: the cover-list vector destructor @ 0x004406D0 on CoverList (+0x28), CBaseIntelligent
// Pointer::~CBaseIntelligentPointer @ 0x00A01C10 on PCoverThing (+0x1f), then the
// CAIStateGroup_EnemyCreatureBase destructor @ 0x008FD769 (PTargetThing at +0x14, then
// CAIStateGroupBase) tail-called. Own vtable 0x0128D31C stored first (rtti-vtables.tsv).
// Member names/offsets match the engine header (CAIStateGroup_CreatureUseCoverBase.h:
// HasDiveAnim +0x1c, HasJumpOutAnims +0x1d, TimingCritical +0x1e, PCoverThing +0x1f, CoverList
// +0x28); the header's opaque byte arrays cannot be destroyed, so the members are typed here
// (packed to keep the odd +0x1f). The base destructor is modelled non-virtual so the plain
// `??1` body is the TU's largest symbol.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
#include "stlport/fable_containers.h"
class CAIBrain; class CCharString; class CThing; class CThingAICreature; enum EAIStateGroupType; enum EScriptAIPriority;
struct CBaseIntelligentPointer {         // 8 bytes: vptr + the pointee link
    virtual void v00();
    void* m_pItem;                          // +4
    virtual ~CBaseIntelligentPointer();             // 0x00A01C10
};

struct CIntelligentPointer : CBaseIntelligentPointer {
};

struct CThingPointerVector {                // 12-byte retail vector
    void* m_first; void* m_last; void* m_end;
    ~CThingPointerVector();                 // 0x004406D0
};

struct CAIStateGroup_EnemyCreatureBase : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual void Cleanup();
    virtual bool IsRunnable();
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Init();
    virtual bool IsRunnableLeaf();
    virtual void OnActivateLeaf();
    virtual void CleanupLeaf();
    virtual float GetCombatProximity() const;
    virtual float GetCombatMinDistance() const;
    virtual bool IsCombatStateGroup() const = 0;
    virtual bool IsRequireDirectAwarenessOfThing() const;
public:
    virtual ~CAIStateGroup_EnemyCreatureBase();     // 0x008FD769
    unsigned char _pad[8];               // +0x4..+0x1b (brain, priority, name, flags, PTargetThing)
};

#pragma pack(push, 1)
struct CAIStateGroup_CreatureUseCoverBase : CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsTimingCritical() const;
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
protected:
    virtual ~CAIStateGroup_CreatureUseCoverBase();
    virtual void Init();
    virtual bool IsRunnableLeaf();
    virtual bool IsRunnable();
    virtual void CleanupLeaf();
    virtual void OnActivate();
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual void ProcessCoverThingList(std::vector<CThing *,std::allocator<CThing *> > &);
    virtual void GetCoverThingList(std::vector<CThing *,std::allocator<CThing *> > &);
public:   // vtable 0x0128D31C
    bool HasDiveAnim;                       // +0x1c
    bool HasJumpOutAnims;                   // +0x1d
    bool TimingCritical;                    // +0x1e
    CIntelligentPointer PCoverThing;        // +0x1f
    unsigned char _pad_0x27;                // +0x27
    CThingPointerVector CoverList;          // +0x28
protected:
};
#pragma pack(pop)

CAIStateGroup_CreatureUseCoverBase::~CAIStateGroup_CreatureUseCoverBase()
{
}
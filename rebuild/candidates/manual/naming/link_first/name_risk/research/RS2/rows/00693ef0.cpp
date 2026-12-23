// CCreatureActionBase::~CCreatureActionBase() -- destroy the members in reverse: the dependent-thing pointers, the cut-scene event map, the action events, the two animation-entry counted pointers, the removed-item and creature intelligent pointers, then the CBaseObject base
// Leaf: ??1CCreatureActionBase@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00693EF0, 289 bytes, `ret`. Vtable 0x01259D24 (CCreatureActionBase; slot 0 is the
//   deleting destructor 0x0062ED20). ghidra_out/labels_identity_corrections_2026-10-19.tsv already names it.
// Label correction: catalogued as CPhysicsMeshInfo::~CPhysicsMeshInfo (propagated, 434 callers are creature actions).
// Callees: map<long, CCharString>::_M_erase 0x00451B4B (catalogued "LTextTreeWalkThrough::BuildTreeArray"), the `__fastcall`
//   range destroy of the action-event pointers 0x00696790 (first ecx, last edx, allocator by const reference),
//   ~CBaseIntelligentPointer 0x00A01C10, ~CBaseObject 0x0099A430 (catalogued "~CPhysicsMeshInfo"), free 0x00BFEA14,
//   operator delete 0x00BFE9BC.
// Layout: engine/CCreatureActionBase.h carries the Ego_r.pdb offsets, which hold up to +0x84; retail STLport containers are
//   12 bytes, so CutSceneEvents is at +0x90 and DependentThings at +0x9C (retail 0xA8 bytes, as the landed ctor 0x00693B30
//   asserts). The intelligent pointers need their polymorphic CBaseIntelligentPointer base, so a local model is used.
// Shape: STLport vector of intelligent pointers: `_Destroy(first, last)` by value (end loaded first) calling each element's
//   virtual destructor (`push 0 ; call [vtable]`), then the storage free; the counted-pointer vector goes through the
//   out-of-line range destroy with an allocator temporary (top byte of the `push ecx` word); `_Rb_tree::clear()` then the
//   header free; the counted pointers release inline and zero both words.
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)

#include "engine/CCountedPointer.h"

class CBaseObjectPointer;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail; class CThing;

template <class T> inline void _Destroy(T* first, T* last)   // STLport range destroy (bounds by value)
{
    for (; first != last; ++first)
        first->~T();
}
template <class T> struct allocator { allocator() {} };
namespace std {
struct __false_type { __false_type() { } };
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x00696790 for this T (std::__destroy_aux<T*>)
}

template <class T> struct CVectorBase {                 // STLport _Vector_base, 12 bytes
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    ~CVectorBase() { if (_M_start) free(_M_start); }
};
template <class T> struct CInlineDestroyVector : CVectorBase<T> {      // vector<CIntelligentPointer<CThing> >
    ~CInlineDestroyVector() { _Destroy(this->_M_start, this->_M_finish); }
};
template <class T> struct COutOfLineDestroyVector : CVectorBase<T> {   // vector<CCountedPointer<CActionEventBase> >
    ~COutOfLineDestroyVector() { std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type()); }
};

class CCharString;
struct CCutSceneEventMap;
namespace std {                                          // STLport 4.6 shapes and spellings (names only; the nodes stay opaque)
template <class _Tp> class allocator;
template <class _Tp> struct less;
template <class _T1, class _T2> struct pair;
template <class _Tp> struct _Identity;
template <class _Pair> struct _Select1st;
struct _Rb_tree_node_base {
    bool                _M_color;                        // +0x00
    _Rb_tree_node_base* _M_parent;                       // +0x04
    _Rb_tree_node_base* _M_left;                         // +0x08
    _Rb_tree_node_base* _M_right;                        // +0x0c
};
template <class _Value> struct _Rb_tree_node;
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc> class _Rb_tree {
public:
    _Rb_tree_node_base* _M_header;                       // +0x00
    unsigned int        _M_node_count;                   // +0x04
    unsigned long       _M_key_compare;                  // +0x08 (empty functor, padded)
private:
    void _M_erase(_Rb_tree_node<_Value>* __x);           // per instance, out of line
    friend struct ::CCutSceneEventMap;
};
}
typedef std::pair<const long, CCharString> CCutSceneEventValue;
// map<long, CCharString> (Ego_r CCreatureActionBase::CutSceneEvents). Retail expands the tree's clear and destructor here; they are members of this local type, so that
// the object holds no speed copy of the out-of-line clear 0x00453607.
struct CCutSceneEventMap {
    std::_Rb_tree<long, CCutSceneEventValue, std::_Select1st<CCutSceneEventValue>, std::less<long>, std::allocator<CCutSceneEventValue> > _M_t;
    void clear()
    {
        if (_M_t._M_node_count != 0) {
            _M_t._M_erase((std::_Rb_tree_node<CCutSceneEventValue>*)_M_t._M_header->_M_parent);   // 0x00451B4B
            _M_t._M_header->_M_left = _M_t._M_header;
            _M_t._M_header->_M_parent = 0;
            _M_t._M_header->_M_right = _M_t._M_header;
            _M_t._M_node_count = 0;
        }
    }
    ~CCutSceneEventMap()
    {
        clear();
        if (_M_t._M_header)
            free(_M_t._M_header);
    }
};

class CThing;
class CThingCreatureBase;
class CAnimationEntry;
namespace NCreatureAction { class CActionEventBase; }

class CCreatureActionBase : public CBaseObject {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CCreatureActionBase();
    virtual void EditUpdate(float);
    virtual void PerformAction() = 0;
    virtual void FinishAction();
    virtual bool IsPlayingAnimation() const;
    virtual long GetAnimDelayTime() const;
    virtual long GetAnimationIndex() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimationTransitionOutTime() const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual CCreatureActionBase *Clone() const = 0;
    virtual void Initialise();
    virtual bool IsStrikeEvent(long) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsPartOfComboChain() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void OnFrameUpdate(float);
    virtual bool IsQueuable() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
    virtual bool IsBlockable() const;
    virtual bool IsAffectedByHaste() const;
    virtual bool IsAffectedByHeroStats() const;
    virtual bool IsPhysicsPushableByHero() const;
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;
    virtual bool IsAlwaysUseAnimationMovement() const;
    virtual bool IsClearingMovementVector() const;
    virtual bool IsToHaveEmptyHands() const;
    virtual bool IsToReplaceItemIfRemoved() const;
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual bool IsPreventingQuickAccessItemUsage() const;
    virtual void SetHitter(const CThing &);
    virtual void SetHitDirection(C3DVector);
    virtual void SetHitPosition(C3DVector);
    virtual CTCWeaponTrail *GetWeaponTrailUsedInStrikeAction(long &) const;
    virtual float GetTotalTimeSeconds() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual void OnBlowBlocked(bool);
    virtual void OnFollowUpActionFailedToAdd();
    virtual void UpdateActionRunningTime();
    virtual bool IsDecapitatingAttack() const;
    virtual bool PreventSneaking() const;
protected:
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsUsingForcedMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void UpdateActionMoveToPos();
    virtual void InitialiseActionMovement();
    virtual float GetFrameUpdateTime() const;
    virtual float GetActionSpeedParameter() const;
    virtual float GetActionStartRunningTimeSeconds() const;
    virtual bool OverrideFaceWithDefault() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool CanAnimationTransitionOut() const;
    virtual void OnAnimationLoaded();
    virtual bool WaitForMeshToLoad() const;
        // retail 0xA8 bytes, vtable 0x01259D24
public:
    CIntelligentPointer<CThingCreatureBase> PCreature;              // +0x08
    long             TotalTime;                                     // +0x10
    long             ActionTime;                                    // +0x14
    long             AnimDelayTime;                                 // +0x18
    long             FramesRunning;                                 // +0x1c
    long             InterruptionGroupID;                           // +0x20
    long             InterruptionPriority;                          // +0x24
    long             ActionID;                                      // +0x28
    CIntelligentPointer<CThing> PItemRemoved;                       // +0x2c
    long             Sounds[2];                                     // +0x34 CSoundPair
    unsigned long    PlayingSoundID;                                // +0x3c
    float            RunningTimeSeconds;                            // +0x40
    float            LastRunningTimeSeconds;                        // +0x44
    long             StartFrame;                                    // +0x48
    long             PauseFrame;                                    // +0x4c
    long             PauseTimer;                                    // +0x50
    float            AnimMovementStep[3];                           // +0x54 C3DVector
    bool             AddedActionAnim;                               // +0x60
    bool             Finished;                                      // +0x61
    bool             PerformedAction;                               // +0x62
    bool             Initialised;                                   // +0x63
    long             NextMovementPosWorldFrame;                     // +0x64
    float            NextMovementPos[3];                            // +0x68 C3DVector
    CCountedPointer<CAnimationEntry> PAnimEntry;                    // +0x74
    CCountedPointer<CAnimationEntry> PPreceedingPAnimEntry;         // +0x7c
    COutOfLineDestroyVector<CCountedPointer<NCreatureAction::CActionEventBase> > ActionEvents;   // +0x84
    CCutSceneEventMap CutSceneEvents;                               // +0x90
    CInlineDestroyVector<CIntelligentPointer<CThing> > DependentThings;                          // +0x9c
};

CCreatureActionBase::~CCreatureActionBase()
{
}

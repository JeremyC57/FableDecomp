// CCreatureActionBase::FrameUpdate() -- per-frame action tick: report progress, dispatch due action events and drop the finished ones, run the movement update at the animation end, finish at TotalTime, advance FramesRunning from the running time, release / start the haste pause, perform the action at ActionTime (with its sound), fire due cut-scene events, and clamp the frame count
// Leaf: ?FrameUpdate@CCreatureActionBase@@MAEXXZ
// Naming (PLAN3 kit V01): the queued event is NEntityEvents::CEventCutSceneAnimEvent (RTTI at vtable 0x0125C1CC; Ego_r.pdb ??_7 / ??0 /
//   member EventName +0x08); was the made-up global CEventCutScene.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail 0x00694020, 1040 bytes, plain `ret` (virtual).
// Callees: For_each<CDispatchActionEventIfActivationFrame> 0x00695B20, find_if 0x00695E30, remove_copy_if 0x00696240,
//   copy 0x006962C0, _Destroy_range 0x00696790 (all LTCG `__fastcall`); UpdateActionMovement 0x00692AA0; __ftol2;
//   CBaseIntelligentPointer::GetPItem 0x00A01B50; CVectorMap::LowerBound 0x0040F020; CTCHaste pause set erase 0x0058119B /
//   insert 0x00580D21 / recalc 0x00800020; CThing::AddTC 0x004C9D60; CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0;
//   CSoundInit() 0x0041C930 (Ego_r.pdb ??0CSoundInit@@QAE@XZ); CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&,
//   bool, bool, bool) 0x0066B280 (Ego_r.pdb / FableWin.pdb; the three pushes before the CSoundInit temporary are its bools); operator new 0x00BFEA1A; CTCEntityEvents::AddEvent 0x008113C0;
//   _Rb_global::_Rebalance_for_erase 0x0042A34E; free 0x00BFEA14. Cut-scene event vtable 0x0125C1CC.
// Layout: local model -- engine/CCreatureActionBase.h has the PDB (debug STL) container sizes; retail uses 12-byte
//   STLport vectors: ActionEvents {start +0x84, finish +0x88}, CutSceneEvents tree {header +0x90, count +0x94}; scalar
//   members as the header (TotalTime +0x10 .. PAnimEntry +0x74). Interfaces 0x8c CTCHaste, 0x42 events, 0x10 sound.
// NF61 (round 7, q10576): CTCHaste is now the shared engine/CTCHaste.h (FABLE_RETAIL_CTCHASTE: Ego_r.pdb std::map<void*,float>
//   Multipliers +0x18; the inline SetActionSpeedMultiplier and, through the NF61 overlay opt-in FABLE_RETAIL_CTCHASTE_UNSET_INLINE,
//   UnsetActionSpeedMultiplier, both expanded here), CCharString fable_string.h, CTCBase engine/CTCBase.h and ETCInterfaceType
//   engine/ETCInterfaceType.h (STLport pair from stlport/fable_containers.h); the local CTCHaste / CPauseSet / SPausePair / CCharString /
//   CTCBase / empty-enum / pair models are gone. The insert binds NF58's _Rb_tree<void*, pair<void* const, float>, ...>::insert_unique
//   0x00580D21, the erase the tree's erase(const key_type&) 0x0058119B, the recalculation ?UpdateActionSpeedMultiplier@CTCHaste@@AAEXXZ.
//   The other local views (CThing, CVectorMap specialisation, action-event helpers, cut-scene tree) stay.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASTE
#define FABLE_RETAIL_CTCHASTE_UNSET_INLINE
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHaste.h"
void* __cdecl operator new(unsigned int size);
extern "C" void __cdecl free(void* p);
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
namespace NEntityEvents {
class CEventBase { public: CEventBase() : Unknown(0) { } virtual void v00(); long Unknown; };
}
namespace NEntityEvents {
class CEventCutSceneAnimEvent : public CEventBase { public:     // RTTI .?AVCEventCutSceneAnimEvent@NEntityEvents@@ (vtable 0x0125C1CC); Ego_r.pdb, 0x0c bytes
    CCharString EventName;                                                // +0x08
    CEventCutSceneAnimEvent(const CCharString& name) : EventName(name) { }   // Ego_r.pdb ??0CEventCutSceneAnimEvent@NEntityEvents@@QAE@ABVCCharString@@@Z
    virtual void v00();
};
}
class CTCEntityEvents : public CTCBase { public:
    void AddEvent(NEntityEvents::CEventBase* event);                  // 0x008113C0
};
class CCreatureActionBase;
class CSoundPair { public: long FirstSound, LastSound; };
class CSoundInit { public:
    unsigned char _data[0x20];
    CSoundInit();                                      // 0x0041C930
};
class CTCSoundPlayer : public CTCBase { public:
    unsigned long PlayAttachedSample(const CSoundPair& sound_pair, const CSoundInit& init, bool a, bool b, bool c);   // 0x0066B280
};
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;
    SEntry* last;
    SEntry* LowerBound(const ETCInterfaceType& type);              // 0x0040F020
    FABLE_FORCEINLINE CTCBase* FindInline(long key)
    {
        SEntry* end = last;
        SEntry* begin = first;
        long count = end - begin;
        SEntry* it = begin;
        while (count > 0) {
            long half = count / 2;
            if (it[half].first < key) {
                it += half + 1;
                count -= half + 1;
            } else
                count = half;
        }
        return (it == end || key < it->first ? end : it)->second;
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    virtual void v00();
    unsigned char _pad04[0x20 - 0x04];
    unsigned long m_presentBits[9];                    // +0x20
    CInterfaceMap m_interfaces;                        // +0x44
    CTCBase* AddTC(const CCharString& name, bool activate, const class CTCParamsBase* params);   // 0x004C9D60 (Ego_r.pdb; name fix NF21)
    unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE bool LacksTC(long type) const
    {
        if (HasTC(type)) return false;
        return true;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::SEntry* it = map->LowerBound(type);
            *ppOut = (T*)(it == map->last || interfaceType < it->first ? map->last : it)->second;
            return true;
        }
        return false;
    }
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CActionEventPointer { void* Data; void* Info; };
struct CDispatchActionEventIfActivationFrame {
    long                 Frame;
    CCreatureActionBase* Action;
    CDispatchActionEventIfActivationFrame(long frame, CCreatureActionBase* action) : Frame(frame), Action(action) { }
};
struct CIsActionEventDone { bool b; };
struct SRandomTag { SRandomTag() { } };
CDispatchActionEventIfActivationFrame __fastcall For_each(CActionEventPointer* first, CActionEventPointer* last,
                                                          CDispatchActionEventIfActivationFrame f);   // 0x00695B20
CActionEventPointer* __fastcall Find_if(CActionEventPointer* first, CActionEventPointer* last, CIsActionEventDone pred,
                                        const SRandomTag& tag);                                       // 0x00695E30
CActionEventPointer* __fastcall Remove_copy_if(CActionEventPointer* first, CActionEventPointer* last,
                                               CActionEventPointer* out, CIsActionEventDone pred);    // 0x00696240
CActionEventPointer* __fastcall Copy(CActionEventPointer* first, CActionEventPointer* last, CActionEventPointer* out,
                                     const SRandomTag& tag, long* distance);                          // 0x006962C0
void __fastcall Destroy_range(CActionEventPointer* first, CActionEventPointer* last, const SRandomTag& tag);   // 0x00696790
struct CActionEventVector {
    CActionEventPointer* Start;
    CActionEventPointer* Finish;
    CActionEventPointer* End;
    FABLE_FORCEINLINE void Erase(CActionEventPointer* first, CActionEventPointer* last)
    {
        CActionEventPointer* finish = Copy(last, Finish, first, SRandomTag(), 0);
        Destroy_range(finish, Finish, SRandomTag());
        Finish = finish;
    }
};
struct SCutSceneNode {
    long           Color;
    SCutSceneNode* Parent;
    SCutSceneNode* Left;
    SCutSceneNode* Right;
    long           Frame;                              // +0x10
    CCharString    Name;                               // +0x14
};
SCutSceneNode* __cdecl Rebalance_for_erase(SCutSceneNode* z, SCutSceneNode*& root, SCutSceneNode*& leftmost,
                                           SCutSceneNode*& rightmost);   // 0x0042A34E
struct SCutSceneTree {
    SCutSceneNode* _M_header;
    unsigned long  _M_node_count;
    FABLE_FORCEINLINE void erase(SCutSceneNode* pos)
    {
        SCutSceneNode* erased = Rebalance_for_erase(pos, _M_header->Parent, _M_header->Left, _M_header->Right);
        erased->Name.~CCharString();
        if (erased)
            free(erased);
        --_M_node_count;
    }
};
extern "C" long __cdecl _ftol2(double);

class CCreatureActionBase { public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void PerformAction();                      // +0x0c
    virtual void Finish();                             // +0x10
    virtual void v14();
    virtual long GetAnimationLength();                 // +0x18
    virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40();
    virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60();
    virtual void SetProgress(float progress);          // +0x64
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0(); virtual void vb4();
    virtual void vb8(); virtual void vbc(); virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual void vcc(); virtual void vd0();
    virtual void UpdateAnimation();                    // +0xd4
    virtual void vd8(); virtual void vdc(); virtual void ve0(); virtual void ve4(); virtual void ve8();
    virtual void vec(); virtual void vf0(); virtual void vf4(); virtual void vf8();
    virtual float GetSpeedScale();                     // +0xfc

    unsigned char           _pad04[4];
    CBaseIntelligentPointer PCreature;                 // +0x08
    long                    TotalTime;                 // +0x10
    long                    ActionTime;                // +0x14
    long                    AnimDelayTime;             // +0x18
    long                    FramesRunning;             // +0x1c
    unsigned char           _pad20[0x34 - 0x20];
    CSoundPair              Sounds;                    // +0x34
    unsigned long           PlayingSoundID;            // +0x3c
    float                   RunningTimeSeconds;        // +0x40
    float                   LastRunningTimeSeconds;    // +0x44
    long                    StartFrame;                // +0x48
    long                    PauseFrame;                // +0x4c
    long                    PauseTimer;                // +0x50
    unsigned char           _pad54[0x60 - 0x54];
    bool                    AddedActionAnim;           // +0x60
    bool                    Finished;                  // +0x61
    bool                    PerformedAction;           // +0x62
    bool                    Initialised;               // +0x63
    unsigned char           _pad64[0x74 - 0x64];
    long*                   PAnimEntry;                // +0x74
    unsigned char           _pad78[0x84 - 0x78];
    CActionEventVector      ActionEvents;              // +0x84
    SCutSceneTree           CutSceneEvents;            // +0x90

protected:
    void UpdateActionMovement();                       // 0x00692AA0 ?UpdateActionMovement@CCreatureActionBase@@IAEXXZ (protected in Ego_r / FableWin)
    virtual void FrameUpdate();                        // Ego_r.pdb 0x0051A410 / FableWin.pdb 0x01DB65E0 ?FrameUpdate@CCreatureActionBase@@MAEXXZ
                                                       //   (protected virtual, engine/CCreatureActionBase.h; NF64 q10720); the last slot here, so no other slot moves
};

void CCreatureActionBase::FrameUpdate()
{
    LastRunningTimeSeconds = RunningTimeSeconds;
    if (RunningTimeSeconds == 0.0f && TotalTime == 0)
        SetProgress(0.0f);
    else
        SetProgress(RunningTimeSeconds / TotalTime);
    For_each(ActionEvents.Start, ActionEvents.Finish, CDispatchActionEventIfActivationFrame(FramesRunning, this));
    {
        CActionEventPointer* last = ActionEvents.Finish;
        CIsActionEventDone pred;
        pred.b = false;
        CActionEventPointer* first = Find_if(ActionEvents.Start, last, pred, SRandomTag());
        if (first != last)
            first = Remove_copy_if(first + 1, last, first, pred);
        ActionEvents.Erase(first, last);
    }
    UpdateAnimation();
    if (FramesRunning >= GetAnimationLength() + StartFrame && !Finished)
        UpdateActionMovement();
    if (TotalTime >= 0 && FramesRunning >= TotalTime && !Finished) {
        Finished = true;
        Finish();
        return;
    }
    FramesRunning = (long)(CMainGameComponent::GetConstantFPS() * RunningTimeSeconds);
    if (PauseTimer-- == 0) {
        CTCHaste* haste;
        if (((CThing*)PCreature.GetPItem())->GetInterface(&haste, 0x8c)) {
            haste->UnsetActionSpeedMultiplier(this);
        }
    }
    if (FramesRunning == PauseFrame) {
        PauseFrame = -1;
        PauseTimer = (long)((1.0f - GetSpeedScale()) * 5.0f);
        CThing* creature;
        while ((creature = ((CThing*)PCreature.GetPItem()))->LacksTC(0x8c)) {
            CCharString name("CTCHaste");
            ((CThing*)PCreature.GetPItem())->AddTC(name, false, 0);
        }
        CTCHaste* haste = (CTCHaste*)creature->m_interfaces.FindInline(0x8c);
        haste->SetActionSpeedMultiplier(this, 0.0f);
    }
    if (ActionTime >= 0 && FramesRunning >= ActionTime && !PerformedAction &&
        (AddedActionAnim || PAnimEntry == 0 || *PAnimEntry == 0)) {
        PerformAction();
        PerformedAction = true;
        CTCSoundPlayer* sound;
        if (((CThing*)PCreature.GetPItem())->GetInterface(&sound, 0x10))
            PlayingSoundID = sound->PlayAttachedSample(Sounds, CSoundInit(), true, false, false);
    }
    while (CutSceneEvents._M_node_count != 0) {
        SCutSceneNode* node = CutSceneEvents._M_header->Left;
        if (FramesRunning < node->Frame)
            break;
        CThing* creature = ((CThing*)PCreature.GetPItem());
        if (creature->m_presentBits[0x42 >> 5] & (1UL << (0x42 & 31))) {
            CTCEntityEvents* events = (CTCEntityEvents*)creature->m_interfaces.FindInline(0x42);
            events->AddEvent(new NEntityEvents::CEventCutSceneAnimEvent(CutSceneEvents._M_header->Left->Name));
        }
        CutSceneEvents.erase(CutSceneEvents._M_header->Left);
    }
    if (TotalTime >= 0 && FramesRunning > TotalTime)
        FramesRunning = TotalTime;
}
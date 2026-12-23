// CAIStateGroup_HoverHornetQueen::CAIStateGroup_HoverHornetQueen() -- base CAIStateGroup_EnemyCreatureBase() (HoverMovementBase inlined), own vtable, then the empty Things / CircleMarkers vectors
// Leaf: ??0CAIStateGroup_HoverHornetQueen@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090310E, 38 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128D484 (RTTI .?AVCAIStateGroup_HoverHornetQueen@@, base chain CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass); Ego_r.pdb / FableWin.pdb ??0CAIStateGroup_HoverHornetQueen@@QAE@XZ.
// Callees: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720 (??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ).
// Layout: engine/CAIStateGroupBase.h's retail branch; the zeroed words are the STLport vector<CIntelligentPointer<CThing> > Things +0x40 / CircleMarkers +0x50
//   (three pointers each, 12 bytes; Ego_r.pdb's Dinkumware vectors are 16), whose inline default ctors run after the own vtable store.
// History: generated in a chunk batch over CBase_008ff720 with an invented `SZeroed` member; re-authored on the PDB members in naming
//   wave 32 (family aisg).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_EnemyCreatureBase is the implicit one, kept once at 0x008FD769
//   (both PDBs flag it compiler-generated; owner 0x008FF744 on engine/CAIStateGroup_EnemyCreatureBase.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PTargetThing no destructor), so the destructor is declared here and the object
//   references 0x008FD769's ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ; the row's own bytes are unchanged.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255

class CBaseObjectPointer;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class C3DVector; class CAIBrain; class CCharString; class CThingAICreature; enum EAIActionRepeat; enum EAIActionReturn; enum EAIStateGroupType; enum EMovementType; enum EScriptAIPriority;
#pragma pack(pop)
class CThing;

namespace std {                                         // STLport 4.6 _vector.h (the default ctor zeroes the three pointers)
template <class _Tp> class allocator {
public:
    allocator() { }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
    _Vector_base(const _Alloc& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0) { }
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    explicit vector(const _Alloc& __a = _Alloc()) : _Vector_base<_Tp, _Alloc>(__a) { }
    ~vector();
};
}

class CAIStateGroup_EnemyCreatureBase : public CAIStateGroupBase {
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
   // RTTI CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase
public:
    virtual ~CAIStateGroup_EnemyCreatureBase();         // ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ 0x008FD769 (implicit in retail; declared here only)
    CAIStateGroup_EnemyCreatureBase();                  // 0x008FF720 ??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ (Ego_r.pdb / FableWin.pdb)
    unsigned char _unmodeled14[0x1c - 0x14];            // Ego_r.pdb: PTargetThing +0x14
};

class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual ~CAIStateGroup_HoverMovementBase();
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector &, const C3DVector &, bool &, EMovementType);
   // RTTI : CAIStateGroup_EnemyCreatureBase
public:                                                 // ctor inlined into this row (0x00900BEF is its out-of-line copy)
};

#include "engine/C3DVector.h"

class CAIStateGroup_HoverHornetQueen : public CAIStateGroup_HoverMovementBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual bool IsTimingCritical() const;
   // vtable 0x0128D484
public:
    C3DVector StartPos;                                 // +0x1C
    C3DVector ArenaCentrePos;                           // +0x28
    bool      bOneTime;                                 // +0x34
    CThing*   PEmitter;                                 // +0x38
    CThing*   PEmitter2;                                // +0x3C
    std::vector<CIntelligentPointer<CThing> > Things;   // +0x40
    long      CurrentCirclePoint;                       // +0x4C
    std::vector<CIntelligentPointer<CThing> > CircleMarkers;   // +0x50
    CAIStateGroup_HoverHornetQueen();
};

CAIStateGroup_HoverHornetQueen::CAIStateGroup_HoverHornetQueen()
{
}

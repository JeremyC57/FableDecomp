// Retry 10: RELOCATION_MATCH -- the vector modelled as STLport _Vector_base: _M_start/_M_finish plain pointers and _M_end_of_storage an _STLP_alloc_proxy with its own constructor; with three plain pointer members the `lea ecx,[esi+68h]` for StatsNeeded is scheduled one store too early.
// CMeleeCombatAbilityDef::CMeleeCombatAbilityDef() -- base CParentDefClassBase() (0x00430370), this class's vtable, the two flourish def strings -1, the ValidWeaponClasses vector empty, the StatsNeeded package constructed (0x0045324F)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458C19, length 45 bytes.
// Leaf: ??0CMeleeCombatAbilityDef@@QAE@XZ
// The chunk label (CSpecialAbilitiesSummonSpellDef) is propagated: the vtable stored here, 0x01234D5C, is
// CMeleeCombatAbilityDef (rtti-vtables.tsv; its slot 20, GetSizeofClass, is 0x00458C46, right behind this
// body). Callees: 0x00430370 (the shared def root constructor), 0x0045324F (the CHeroAbilityStatPackage
// constructor; its manifest label CDisplayManager::CopyBackBufferToTexture is propagated garbage).
// Layout from the PDB (Ego_r, 136 bytes) shifted to the retail build (def root ends at +0x3c, 12-byte
// retail vectors): FlourishAnimName +0x3c, FlourishResponseAnimName +0x40, DamageMultiplier +0x44, the
// Flourish / BlockCounter bytes +0x48/+0x49, AbilityButtonGraphicOverride +0x4c, ValidWeaponClasses +0x50,
// Decapitate +0x5c, KnockDownEffects +0x60, EvadeAllHits / CauseRecoil +0x64/+0x65, StatsNeeded +0x68,
// the combo bounds +0x78/+0x7c.
// Shape: vtable store, the two CDefString inline constructors as `or dword ptr [..],-1` (size-optimised def
// module, `#pragma optimize("s", on)`), the vector's three zero stores, the package's out-of-line constructor.
// CDefString is defined above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant.
class CDefString { public:                             // a def-name table index, -1 = none
    long m_index;
    CDefString() : m_index(-1) { }
};
#pragma optimize("s", on)
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"

template <class T>
struct CAllocProxy {                            // STLport _STLP_alloc_proxy: the end-of-storage pointer with its own ctor
    T* p;
    CAllocProxy(T* v) : p(v) { }
};
template <class T>
struct CRetailVector {                          // STLport _Vector_base: _M_start / _M_finish / _M_end_of_storage
    T* first;
    T* last;
    CAllocProxy<T> end;
    CRetailVector() : first(0), last(0), end(0) { }
};

class CHeroAbilityStatPackage { public:
    long m_stats[4];                            // 16 bytes (PDB)
    CHeroAbilityStatPackage();                  // 0x0045324F
};

class CDefClassBase;
class CPersistContext;
class CMeleeCombatAbilityDef : public CParentDefClassBase { public:
    CDefString              FlourishAnimName;               // +0x3c
    CDefString              FlourishResponseAnimName;       // +0x40
    float                   DamageMultiplier;               // +0x44
    bool                    Flourish;                       // +0x48
    bool                    BlockCounter;                   // +0x49
    long                    AbilityButtonGraphicOverride;   // +0x4c
    CRetailVector<long>     ValidWeaponClasses;             // +0x50 (vector<EWeaponClass>)
    bool                    Decapitate;                     // +0x5c
    long                    KnockDownEffects;               // +0x60
    bool                    EvadeAllHits;                   // +0x64
    bool                    CauseRecoil;                    // +0x65
    CHeroAbilityStatPackage StatsNeeded;                    // +0x68
    long                    ComboMultiplierLowerBound;      // +0x78
    long                    ComboMultiplierUpperBound;      // +0x7c
public:
    virtual ~CMeleeCombatAbilityDef();                                                         // slot 0  0x00458C4A
    virtual void Transfer(CPersistContext &);                                                  // slot 18  0x00463BFF
    virtual void Copy(const CDefClassBase *);                                                  // slot 19  0x0046244C
    virtual unsigned long GetSizeofClass();                                                    // slot 20  0x00458C46
public:
    
    CMeleeCombatAbilityDef();
};

CMeleeCombatAbilityDef::CMeleeCombatAbilityDef()
    : CParentDefClassBase()
{
}
// CTCOpinionSource::SetupFromDef(long defIndex) -- load the opinion-source def for the index and copy its reaction switches, faction restriction (fetched as a faction def when set), produced opinion set and the 79 reaction flags; false when the def does not exist
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007713C0, 219 bytes (`ret 4`; PDB ?SetupFromDef@CTCOpinionSource@@QAE_NJ@Z: Ego_r 0x005A5D20 + FableWin 0x01F3B340, public; NFB3 corrected the AAE here).
// Callees: CTCBase::PeekWorld() const @ 0x00686A80 -> CWorld::DefinitionManager (+0x10), CGameDefinitionManager::GetDef<COpinionSourceDef>
//   @ 0x007719C0 and GetDef<CFactionDef> @ 0x006B9D90 (both labelled GetDef<CThingPhysicalSwitchDef>), COpinionSet::operator=
//   @ 0x0045EF2D (11 landed callers name it CFloatVector::operator=; the PDB type here is COpinionSet), CMainGameComponent::
//   PeekDefinitionManager() const @ 0x00415FBC (a `jmp CDefinitionManager::Get`; manifest "GFGetPreMainMemoryUsed").
// Layout: Ego_r.pdb CTCOpinionSource with a 12-byte DefStack (PDB offsets - 4 after it); COpinionSourceDef at PDB - 8 / - 0x0c
//   (two 12-byte maps): AlwaysAwareOf..ReactToSelfPermitted +0x48..+0x4b, UseNavLineOfSight..RelativeEffect +0x5c..+0x60,
//   RestrictToFactionAndAllies +0x64, RestrictToFactionIsReversed +0x68, OpinionProduced +0x6c, ReactionFlags +0x78.
// Tried: holder in the arm (this=edi), the manager in a local (fixes the GetWorld order), a raw pointer + hand release, a
//   `__forceinline CopyFromDef(def)` helper (this=esi, as retail). Next: move the holder into the helper (one register for the
//   def) and read CMainGameComponent::Get() into a local before the GetDef pushes; the loop as `def->ReactionFlags[i]` on a local copy.
// NF48 (round 7): COpinionSet's one member is Ego_r.pdb's CArray<float> OpinionValues, from the shared engine/CArray.h (a public
// STLport 4.6.2 std::vector<float>); FABLE_RETAIL_STLP_VECTOR_ASSIGN declares vector<float>::operator= (0x0045EF2D) out of line, which
// COpinionSet's implicit operator= calls (was a local three-word stand-in with its own COpinionSet::operator=).
// NFB3 (acctB_b12b6, 2026-12-08): the faction lookup 0x006B9D90 is FableWin's CDefinitionManager::GetDef<CFactionDef>(long,
//   CDefPointer<const CFactionDef>*) const (0x01F3D3A0, one PDB set), not a CGameDefinitionManager member taking a reference: the local
//   manager now derives from a CDefinitionManager that declares it, the call passes &RestrictToFactionAndAllies, and the same-TU stand-in
//   body of that instance is gone (with the real spelling it would be a second, fake pick-any copy of 0x006B9D90's COMDAT).
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CArray.h"
#include "fable_compiler.h"
void ReleaseDef_s7(void* def);   // stand-in: the def's release (count decrement, Destroy on zero)
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy() const;                       // slot 1
};
struct CDefBase : CDefVirtual {
    mutable long m_refCount;                            // +0x04
};
template <class T> FABLE_FORCEINLINE void ReleaseDef(T* def)
{
    if (def && --def->m_refCount == 0)
        def->Destroy();
}
template <class T> struct CDefSlot {                    // the plain out slot GetDef fills (the reference is handed over)
    T* Object;
    CDefSlot() : Object(0) { }
};
template <class T> struct CDefHolder {                  // owns the handed-over reference
    T* Object;
    FABLE_FORCEINLINE ~CDefHolder() { ReleaseDef(Object); }
};
template <class T> class CDefPointer { public:
    T* Object;
};
class COpinionSet { public:                                    // Ego_r.pdb: one member (retail 12 bytes)
    CArray<float> OpinionValues;                        // implicit operator= -> vector<float>::operator= 0x0045EF2D
};
class COpinionSourceDef : public CDefBase { public:                   // retail = PDB - 0x0c past the first map
    unsigned char _pad08[0x48 - 0x08];
    bool        AlwaysAwareOf;                          // +0x48
    bool        UnknownThreatSource;                    // +0x49
    bool        ReactNonstop;                           // +0x4a
    bool        ReactToSelfPermitted;                   // +0x4b
    bool        ReactionFlagDefault;                    // +0x4c
    unsigned char _pad4d[0x5c - 0x4d];                  // +0x50 ReactionFlag map (12 bytes)
    bool        UseNavLineOfSight;                      // +0x5c
    bool        WitnessesWillNotAttack;                 // +0x5d
    bool        WitnessesWillOverrideFactionEnemy;      // +0x5e
    bool        BypassesPersonality;                    // +0x5f
    bool        RelativeEffect;                         // +0x60
    long        RestrictToFactionAndAllies;             // +0x64 def index
    bool        RestrictToFactionIsReversed;            // +0x68
    COpinionSet OpinionProduced;                        // +0x6c
    bool        ReactionFlags[79];                      // +0x78
};
class CFactionDef : public CDefBase { public: };
class CDefinitionManager { public:
    // FableWin.pdb ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z (0x01F3D3A0; one PDB set):
    // the base-class member template with a pointer out parameter (engine/CDefinitionManager.h line 116), out of line at 0x006B9D90.
    template <class T> bool GetDef(long index, CDefPointer<const T>* out) const;
};
class CGameDefinitionManager : public CDefinitionManager { public:
    using CDefinitionManager::GetDef;
    template <class T> bool GetDef(long index, CDefSlot<T>& out) const;      // 0x007719C0 (T = const COpinionSourceDef)
};
void* FindDef_s7r_0();
#pragma auto_inline(off)
// Same-TU body of GetDef (retail instantiates it in this TU): fetch the def, then assign it to the out pointer the way
// CDefPointer::operator= does (read the old pointer, release it when different, store the new one).
template <class T> __declspec(noinline) bool CGameDefinitionManager::GetDef(long p0, CDefSlot<T>& out) const
{
    void* def = FindDef_s7r_0();
    if (!def)
        return false;
    void* old = *(void**)&out;
    if (old != def) {
        if (old)
            ReleaseDef_s7(old);
        *(void**)&out = def;
    }
    return true;
}
#pragma auto_inline(on)
class CWorld { public:
    unsigned char _pad00[0x10];
    CGameDefinitionManager* DefinitionManager;          // +0x10
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    const CGameDefinitionManager& PeekDefinitionManager() const;   // 0x00415FBC
};
template <class T> struct vector { T* _M_start; T* _M_finish; T* _M_end_of_storage; };
template <class T> class CCountedPointer { public: T* Object; void* Info; };
class CThing;
class CTCBase
{
public:
    virtual void v00();
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
};

class CTCOpinionSource : public CTCBase { public:
    CThing*       ParentThing;                          // +0x04 (CTCBase)
    bool          ToBeRemoved;                          // +0x08
    bool          IsInGlobalUpdateTCs;                  // +0x09
    unsigned char _pad0a[2];
    vector<long>  DefStack;                             // +0x0c
    bool          UseNavLineOfSight;                    // +0x18
    bool          WitnessesWillNotAttack;               // +0x19
    bool          WitnessesWillOverrideFactionEnemy;    // +0x1a
    bool          BypassesPersonality;                  // +0x1b
    bool          RelativeEffect;                       // +0x1c
    CDefPointer<const CFactionDef> RestrictToFactionAndAllies;   // +0x20
    bool          RestrictToFactionIsReversed;          // +0x24
    bool          ReactionFlags[79];                    // +0x25
    bool          ReactToSelfPermitted;                 // +0x74
    bool          AlwaysAwareOf;                        // +0x75
    bool          UnknownThreatSource;                  // +0x76
    bool          ReactNonstopFlag;                     // +0x77
    CCountedPointer<COpinionSet> POpinionProduced;      // +0x78
    FABLE_FORCEINLINE void CopyFromDef(const COpinionSourceDef* def)
    {
        *POpinionProduced.Object = def->OpinionProduced;
        ReactToSelfPermitted = def->ReactToSelfPermitted;
        AlwaysAwareOf = def->AlwaysAwareOf;
        UnknownThreatSource = def->UnknownThreatSource;
        ReactNonstopFlag = def->ReactNonstop;
        UseNavLineOfSight = def->UseNavLineOfSight;
        WitnessesWillNotAttack = def->WitnessesWillNotAttack;
        WitnessesWillOverrideFactionEnemy = def->WitnessesWillOverrideFactionEnemy;
        BypassesPersonality = def->BypassesPersonality;
        RelativeEffect = def->RelativeEffect;
        RestrictToFactionIsReversed = def->RestrictToFactionIsReversed;
        if (def->RestrictToFactionAndAllies)
            CMainGameComponent::Get()->PeekDefinitionManager().GetDef(def->RestrictToFactionAndAllies, &RestrictToFactionAndAllies);
        const bool* flags = def->ReactionFlags;
        for (unsigned long i = 0; i < 79; ++i)
            ReactionFlags[i] = flags[i];
    }
    bool SetupFromDef(long defIndex);
};

bool CTCOpinionSource::SetupFromDef(long defIndex)
{
    CDefSlot<const COpinionSourceDef> fetched;
    const CGameDefinitionManager* manager = PeekWorld().DefinitionManager;
    if (manager->GetDef(defIndex, fetched)) {
        CDefHolder<const COpinionSourceDef> def = { fetched.Object };
        CopyFromDef(def.Object);
        return true;
    }
    ReleaseDef(fetched.Object);
    return false;
}
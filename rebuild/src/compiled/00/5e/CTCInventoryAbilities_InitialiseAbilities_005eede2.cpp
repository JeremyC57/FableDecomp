//   lets the misc def share the loop def's frame word and stay in esi; the palette count is read into a local before the
//   resize call so the misc load precedes the value temporary's zero store
// CTCInventoryAbilities::InitialiseAbilities() -- binds every HERO_ABILITY def to its ability slot and clears the experience spent on it, then sizes the received-ability order list from the UI misc-things def
// Leaf: ?InitialiseAbilities@CTCInventoryAbilities@@QAEXXZ
// Retail 0x005EEDE2, 260 bytes. Frame-pointer size TU: optimize("y", off) + ("s", on).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCBase::GetDefinitionManager 0x006869D0
// const, CDefinitionManager::GetNoInstantiatedDefsOfType(const CCharString&) const 0x009AD3B0, GetDef<CHeroAbilityDef>(const
// CCharString&, long, CDefPointer<const CHeroAbilityDef>*) const 0x005F89F2, CTCInventoryAbilities::GetMiscThingsDef() const
// 0x005EE3B3 (const CDefPointer<const NUISystem::CUIMiscThingsDef> by value),
// vector<EHeroAbility>::resize(n, const EHeroAbility&) 0x005F9DF8 (manifest "CArray<pair<long,long>>::push_back"),
// the defs' slot 1 on release.
// Shape: both type names convert implicitly (built first, re-addressed with `lea`); the count lives in a block that
// closes before the misc-things def, so its frame word is reused by the resize value temporary, and the type-name
// temporary's word is reused by the loop index. Each loop pass binds a fresh def pointer (inline zeroing ctor) into
// Abilities[def->Ability] through the inline operator= (old def released and zeroed, the new one add-ref'd), and the
// def pointers release without a null test.
// Layout (retail; Ego_r.pdb names): ExperienceSpentOnAbilities vector<long> +0x148, ReceivedAbilityOrder +0x154,
// Abilities vector<pair<long, CDefPointer>> +0x160; CHeroAbilityDef::Ability +0x3C; CUIMiscThingsDef::
// TotalSpellsInPalettes +0x148 (PDB +0x14C).
#include "fable_compiler.h"
// NF48 (round 7): ReceivedAbilityOrder is STLport 4.6.2 std::vector<EHeroAbility> (Ego_r.pdb) from the shared
// stlport/fable_containers.h (a local CAbilityOrderVector stand-in before); resize(n, x) is the out-of-line
// vector<EHeroAbility>::resize 0x005F9DF8 (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE). The other two lists keep the row's CVector model.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CCharString { public:
    void* m_pStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                    // 0x0099EAE0
};
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                            // slot 1
    long RefCount;                                     // +0x04
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Destroy(); }
};
enum EHeroAbility { ABILITY_NULL = 0, EHeroAbility_Force32 = 0x7fffffff };
class CHeroAbilityDef : public CDefPointeeBase { public:
    unsigned char _pad_0x08[0x3c - 0x08];
    EHeroAbility Ability;                              // +0x3c
};
namespace NUISystem {
class CUIMiscThingsDef : public CDefPointeeBase { public:
    unsigned char _pad_0x08[0x148 - 0x08];
    unsigned long TotalSpellsInPalettes;               // +0x148
};
}
template <class T> class CDefPointer { public:
    CDefPointeeBase* Object;                           // the pointee as its non-const base (engine/CDefPointer.h)
    CDefPointer() : Object(0) {}
    CDefPointer(const CDefPointer& other) : Object(other.Object) { Object->AddRef(); }
    ~CDefPointer() { Object->Release(); }
    FABLE_FORCEINLINE CDefPointer& operator=(const CDefPointer& other)
    {
        if (Object != other.Object) {
            if (Object) {
                Object->Release();
                Object = 0;
            }
            Object = other.Object;
            Object->AddRef();
        }
        return *this;
    }
    T* operator->() const { return static_cast<T*>(Object); }
    FABLE_FORCEINLINE void SetDynamicCast(const CDefPointer<const class CDefClassBase>& other);
};
class CDefClassBase;
template <> class CDefPointer<const CDefClassBase> { public:   // the handle inside GetDef: may be null
    CDefPointeeBase* Object;
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) { Object->Release(); Object = 0; } }
    bool IsNull() const { return Object == 0; }
};
template <class T> FABLE_FORCEINLINE void CDefPointer<T>::SetDynamicCast(const CDefPointer<const CDefClassBase>& other)
{
    if (Object != other.Object) {
        if (Object) {
            Object->Release();
            Object = 0;
        }
        Object = other.Object;
        if (Object) Object->AddRef();
    }
}
class CDefinitionManager { public:
    CDefPointer<const CDefClassBase> GetPDefFromClassIndex(const CCharString& typeName, long index) const;   // 0x009ADE10
    long GetNoInstantiatedDefsOfType(const CCharString& typeName) const;                             // 0x009AD3B0 (Ego_r / FableWin QBE)
    template <class T> bool GetDef(const CCharString& typeName, long index, CDefPointer<const T>* out) const;   // 0x005F89F2 GetDef<CHeroAbilityDef> (FableWin template)
};
class CGameDefinitionManager : public CDefinitionManager { public: };   // RTTI CGameDefinitionManager : CDefinitionManager
struct SAbilityEntry {                                 // pair<long, CDefPointer<const CHeroAbilityDef>>
    long Level;                                        // +0x00
    CDefPointer<const CHeroAbilityDef> PDef;           // +0x04
};
template <class T> struct CVector {                    // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T* begin() { return _M_start; }
    T& operator[](long n) { return *(begin() + n); }
};

class CTCBase { public:                                // the component base (members this row reads)
    virtual ~CTCBase();
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
};
class CTCInventoryAbilities : public CTCBase { public:
    unsigned char _pad_0x004[0x148 - 0x4];
    CVector<long> ExperienceSpentOnAbilities;          // +0x148
    std::vector<EHeroAbility> ReceivedAbilityOrder;          // +0x154
    CVector<SAbilityEntry> Abilities;                  // +0x160
    void InitialiseAbilities();
private:
    const CDefPointer<const NUISystem::CUIMiscThingsDef> GetMiscThingsDef() const;   // 0x005EE3B3 (Ego_r.pdb ABE, const result)
};

extern "C" int StandInSink(int, int);
#pragma auto_inline(off)
// The body of the home 0x005F89F2 (engine/CDefinitionManager.h), so that this object's copy is equal to it.
template <class T> bool CDefinitionManager::GetDef(const CCharString& typeName, long index, CDefPointer<const T>* out) const
{
    if (index <= 0)
        return false;
    CDefPointer<const CDefClassBase> def = GetPDefFromClassIndex(typeName, index);
    if (!def.IsNull()) {
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
const CDefPointer<const NUISystem::CUIMiscThingsDef> CTCInventoryAbilities::GetMiscThingsDef() const
{
    CDefPointer<const NUISystem::CUIMiscThingsDef> result;
    result.Object = (CDefPointeeBase*)StandInSink((int)this, 2);
    return result;
}
#pragma auto_inline(on)
void CTCInventoryAbilities::InitialiseAbilities()
{
    long count = GetDefinitionManager().GetNoInstantiatedDefsOfType("HERO_ABILITY");
    for (long i = 1; i < count; ++i) {
        CDefPointer<const CHeroAbilityDef> def;
        GetDefinitionManager().GetDef("HERO_ABILITY", i, &def);
        Abilities[def->Ability].PDef = def;
        ExperienceSpentOnAbilities[i] = 0;
    }
    CDefPointer<const NUISystem::CUIMiscThingsDef> misc = GetMiscThingsDef();
    unsigned long n = misc->TotalSpellsInPalettes;
    ReceivedAbilityOrder.resize(n, ABILITY_NULL);
}

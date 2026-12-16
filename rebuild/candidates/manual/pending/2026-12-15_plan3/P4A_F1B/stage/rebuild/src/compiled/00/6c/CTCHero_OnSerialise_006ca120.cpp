// CTCHero::OnSerialise(CPersistContext&, bool) -- persists the last equipped weapon's remapped UID and the hero title def by name
// Leaf: ?OnSerialise@CTCHero@@UAEXAAVCPersistContext@@_N@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CA120, 608 bytes, `ret 8`.
// Callees: CBaseIntelligentPointer::GetPItem() const @ 0x00A01B50, CThing::IsLevelLess() const @ 0x004C7930,
//          CTCBase::GetThingManager() const @ 0x00686AE0, CThingManager::RemapUIDForSerialisation @ 0x0051E210,
//          CPersistContext::Transfer<unsigned __int64> @ 0x0044BB00, CPersistContext::Transfer<CCharString> @ 0x004109A0,
//          CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetPDefFromGlobalIndex @ 0x009AD9E0,
//          CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, CDefStringTable::GetString @ 0x009D49B0 (table
//          object 0x013CA828), CCharString ctors/dtor/operator=.
// Layout (Ego_r.pdb CTCHero, matches retail): HeroTitleObjectDef +0x14, PHeroTitleSubDef +0x18, LastWeaponEquipped
//         +0x1D (an unaligned intelligent pointer), LastWeaponEquippedID +0x28 (unsigned __int64).
class CCharString {
public:
    void* PStringData;
    CCharString();                                  // 0x0099E4B0
    CCharString(const char* s, long len = -1);      // 0x0099EBF0
    CCharString(const CCharString& other);          // 0x0099EC30
    ~CCharString();                                 // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};
// The empty default comes from an inline by-value helper over a named local (no NRVO in VC7.1).
inline CCharString EmptyString()
{
    CCharString empty;
    return empty;
}

class CDefString {
public:
    long Index;
    CDefString() : Index(0) {}
};
class CDefStringTable {
public:
    CCharString GetString(long index) const;              // 0x009D49B0
};
extern CDefStringTable GDefStringTable;   // 0x013CA828 ?GDefStringTable@@3VCDefStringTable@@A (ESTABLISHED; naming wave 21)            // 0x013CA828

class CDefClassBase {
public:
    virtual void v00();
    virtual void Destroy() const;                   // slot 1
    mutable long RefCount;                          // +0x04
    void Release() const
    {
        if (--RefCount == 0)
            Destroy();
    }
    // (the row-local CDefinition layer, a name in no PDB, folded in: Ego_r.pdb returns CDefPointer<const CDefClassBase>)
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09();
    virtual CDefString GetDefName() const;          // slot 10 (+0x28)
};
class CHeroTitleDef : public CDefClassBase { };
template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    ~CDefPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
    T* operator->() const { return Object; }
    CDefPointer& operator=(T* p)
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
        Object = p;
        return *this;
    }
};
class CDefinitionManager {
public:
    CDefPointer<const CDefClassBase> GetPDefFromGlobalIndex(long index) const;   // 0x009AD9E0
    long GetDefGlobalIndexFromName(const CCharString& name) const;                       // 0x009AD410
};
class CGameDefinitionManager : public CDefinitionManager
{
};

class CThing {
public:
    unsigned char _pad00[0x18];
    unsigned __int64 UID;                           // +0x18
    unsigned char _pad20[0x8e - 0x20];
    short LevelIndex;                               // +0x8E
    unsigned char _pad90;
    unsigned char Flags91;                          // +0x91 (bit 0: not saved)
    bool IsLevelLess() const;                       // 0x004C7930
};
class CThingManager {
public:
    unsigned __int64 RemapUIDForSerialisation(bool saving, bool levelLess, unsigned long level, unsigned __int64 uid) const;   // 0x0051E210 (Ego_r / FableWin ?RemapUIDForSerialisation@CThingManager@@QBE_K_N0K_K@Z)
};
// CIntelligentPointer<CThing> sits unaligned at +0x1D in retail; modelled as an opaque byte block.
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CPersistContext {
public:
    unsigned char _pad00[0x18];
    long Mode;                                      // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: unsigned __int64 0x0044BB00; CCharString 0x004109A0
};

class CTCBase {
public:
    virtual void v00();
    CThing* Thing;                                  // +0x04
    unsigned char _pad08[4];
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
    CThingManager& GetThingManager();   // 0x00686AE0
};

class CTCHero : public CTCBase {
public:
    bool WeaponsUsable;                             // +0x0C
    bool WillUsable;                                // +0x0D
    bool WeaponUseOverriddenByScripts;              // +0x0E
    bool WillUseOverriddenByScripts;                // +0x0F
    long Title;                                     // +0x10
    long HeroTitleObjectDef;                        // +0x14
    CDefPointer<const CHeroTitleDef> PHeroTitleSubDef;   // +0x18
    bool OnBoastingPodium;                          // +0x1C
    CBaseIntelligentPointer LastWeaponEquipped;     // +0x1D
    unsigned char _pad25[3];
    unsigned __int64 LastWeaponEquippedID;          // +0x28
    virtual void OnSerialise(CPersistContext& context, bool);   // Ego_r + FableWin ?OnSerialise@CTCHero@@UAEXAAVCPersistContext@@_N@Z (RTTI slot 1)
};

void CTCHero::OnSerialise(CPersistContext& context, bool)
{
    if (context.IsSaving()) {
        LastWeaponEquippedID = 0;
        if (((CThing*)LastWeaponEquipped.GetPItem()) && !(((CThing*)LastWeaponEquipped.GetPItem())->Flags91 & 1)) {
            CThing* weapon = ((CThing*)LastWeaponEquipped.GetPItem());
            unsigned __int64 uid = weapon->UID;
            LastWeaponEquippedID = GetThingManager().RemapUIDForSerialisation(true, Thing->IsLevelLess(), Thing->LevelIndex, uid);
        }
        context.Transfer<unsigned __int64>("LastWeaponEquippedID", LastWeaponEquippedID, 0);
        CCharString defName("");
        CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(HeroTitleObjectDef);
        if (def.Object)
        {
            CCharString name = GDefStringTable.GetString(def->GetDefName().Index);
            defName = name;
        }
        context.Transfer("hero_title_object_def_name", defName, EmptyString());
    } else {
        context.Transfer<unsigned __int64>("LastWeaponEquippedID", LastWeaponEquippedID, 0);
        if (LastWeaponEquippedID)
            LastWeaponEquippedID = GetThingManager().RemapUIDForSerialisation(false, Thing->IsLevelLess(), Thing->LevelIndex, LastWeaponEquippedID);
        CCharString defName("");
        context.Transfer("hero_title_object_def_name", defName, EmptyString());
        HeroTitleObjectDef = GetDefinitionManager().GetDefGlobalIndexFromName(defName);
        PHeroTitleSubDef = 0;
    }
}
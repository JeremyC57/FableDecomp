// Leaf: ?InitialiseMannequin@CTCInventoryClothing@@AAEXXZ
// Link-first (strong-copy rows, 2026-12-22): GetSubDef<CAppearanceDef> 0x0042B0A2 is the shared template of engine/CDefinitionManager.h under its PDB
//   name, body visible, where the row defined its own strong CThingBaseDef / CDefClassBase member; the def classes come from the shared headers.
// CTCInventoryClothing::InitialiseMannequin() -- create the inventory mannequin from the inventory def at the owner, copy the owner's appearance components onto it and start its DEFAULT animation
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x23] removed re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
#include "fable_compiler.h"
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CAnimFilterBase.h"
#pragma optimize("s", on)
#include "engine/CAnimFilterNoGroup.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).

class CAnimFrameInfo { public:
    float Current;
    float Last;
    CAnimFrameInfo() : Current(0), Last(0) {}
    CAnimFrameInfo(const CAnimFrameInfo& o) : Current(o.Current), Last(o.Last) {}
};
#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                                             // 0x2c bytes
    long          UpdateMode;
    unsigned char Type;
    bool          Looping;
    long          Anim;
    float         Speed;
    float         Alpha;
    float         LastAlpha;
    CAnimFrameInfo Frame;                                      // +0x18
    unsigned long Flags;
    unsigned long TypeFlags;
    long          Priority;
    CAnimInit(unsigned char type, unsigned long typeFlags, long anim, long updateMode, bool looping, unsigned long flags,
              long priority)
    {
        Init(type, typeFlags, anim, (EAnimUpdateMode)(updateMode), looping, flags, priority);
    }
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
};
struct CAnimFrameUpdate {
    float Time;
    float Reserved0;
    float Reserved1;
    CAnimFrameUpdate(float time) { Time = time; Reserved0 = 0; Reserved1 = 0; }
};
struct CAnimRef { short Index; };
class CAnimSet { public:
    long          UpdateMode;                                  // +0x00
    CAnimRef*     Anims;                                       // +0x04 vector _M_start
    unsigned char _pad08[0x1c - 0x08];
    CAnimFrameInfo Frame;                                      // +0x1c
};
class CAnimateThing { public:
    CAnimSet MainAnimSet;
    CAnimFrameInfo GetFrameInfo() const { return MainAnimSet.Frame; }
    void SetMainAnim(const CAnimInit& init, long mode, long delay);   // 0x0070D580
    void UpdateFrameLogic(const CAnimFrameUpdate& update);     // 0x0070E8B0
};
class CTCAnimationComplex { public:
    CAnimateThing& GetAnimation();                             // 0x0070B460
};
class CTCBase;
class CTCHeroAttachableAppearanceModifiers { public:                  // interface 0x5E
    void UploadChangesToGraphics();                            // 0x00707930 (Ego_r.pdb QAEXXZ)
};
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C3DVector.h"
class CThing { public:
    unsigned char  _pad00[0x20];
    std::bitset<274>  m_present;                                  // +0x20
    CInterfaceMap  m_interfaces;                               // +0x44
    unsigned char  _pad54[0x10];
    CTCBase*       PTCBase64;                                  // +0x64
    unsigned char  _pad68[0x70 - 0x68];
    CDefPointer<const CThingBaseDef> PBaseDef;                                   // +0x70
    const C3DVector& GetPos() const;                      // 0x004C73D0
    void AddAndCopyTC(const CTCBase& tc, bool activate);       // 0x004C9F60 (Ego_r.pdb, by reference)
    CTCBase* AddTC(const CCharString& name, bool activate, const class CTCParamsBase* params);   // 0x004C9D60 (Ego_r.pdb; name fix NF21)
    bool HasTC(long type) { return m_present.test(type); }
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *out = (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceFound(T** out, long wanted)
    {
        if (m_present.test(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *out = (T*)((it != map->end() && !(wanted < it->first)) ? it : map->end())->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTCFound(long wanted)
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it != map->end() && !(wanted < it->first)) ? it : map->end())->second;
    }
};
class CTCDNone { public:                                    // RTTI .?AVCTCDNone@@ : CTCDriverBase
    static CThing* __fastcall Create(long defIndex, const C3DVector& position, bool flag);   // 0x00835A20 (Ego_r.pdb / FableWin.pdb)
};

class CInventoryDef : public CDefPointeeBase { public:
    unsigned char _pad08[0xd4 - sizeof(CDefPointeeBase)];
    long MannequinDef;                                         // +0xd4
};
// Layout: retail CTCInventoryClothing (12-byte containers): ParentThing +0x04, the inventory def +0x68, PMannequin +0x158.
class CTCInventoryClothing { public:
    void*   __vftable;
    CThing* ParentThing;                                       // +0x04
    unsigned char _pad08[0x68 - 0x08];
    CDefPointer<const CInventoryDef> PInventoryDef;                              // +0x68 (CDefPointer)
    unsigned char _pad6c[0x158 - 0x6c];
    CThing* PMannequin;                                        // +0x158
    FABLE_FORCEINLINE CDefPointer<const CInventoryDef> GetInventoryDef() const { return CDefPointer<const CInventoryDef>(PInventoryDef); }
    FABLE_FORCEINLINE CThing* GetParentThing() const { return ParentThing; }
    private:
    void InitialiseMannequin();
    public:
};
void CTCInventoryClothing::InitialiseMannequin()
{
    if (GetInventoryDef()->MannequinDef == 0) {
        PMannequin = 0;
        return;
    }
    PMannequin = CTCDNone::Create(GetInventoryDef()->MannequinDef, GetParentThing()->GetPos(), true);
    if (PMannequin) {
        PMannequin->AddAndCopyTC(*ParentThing->PTCBase64, false);
        CTCBase* tc;
        if (ParentThing->GetInterface(&tc, 3))
            PMannequin->AddAndCopyTC(*tc, false);
        if (ParentThing->GetInterface(&tc, 0x5e))
            PMannequin->AddAndCopyTC(*tc, false);
        if (ParentThing->GetInterfaceFound(&tc, 0x78))
            PMannequin->AddAndCopyTC(*tc, false);
        CTCBase* tc5c = 0;
        ParentThing->GetInterface(&tc5c, 0x5c);
        PMannequin->AddAndCopyTC(*tc5c, false);
        PMannequin->AddTC("CTCAnimationComplex", false, 0);
        CTCAnimationComplex* complex = 0;
        PMannequin->GetInterface(&complex, 0x5a);
        CDefPointer<const CAppearanceDef> appearance;
        CDefPointer<const CThingBaseDef>(PMannequin->PBaseDef)->GetSubDef(&appearance);
        const CAnimationEntry& entry = appearance->Animation.GetAnim("DEFAULT", 0, CAnimFilterNoGroup());
        CAnimInit init(6, 0, entry.BankIndex, 1, true, entry.GetAnimateThingFlags(), 100);
        complex->GetAnimation().SetMainAnim(init, 1, 0);
        CTCHeroAttachableAppearanceModifiers* modifiers;
        if (PMannequin->GetInterface(&modifiers, 0x5e))
            modifiers->UploadChangesToGraphics();
    }
}

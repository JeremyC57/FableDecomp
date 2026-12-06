// NCreatureMode::CModeDrained::CModeDrained(CThing&, CThing&) -- CModeStandBase(thing), the "DRAINED" group filter, PDrainer = drainer, DrainerMode = the type of the drainer's current creature mode
// Leaf: ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF147, 2026-11-20; q6408 follow-up): own parameters respelled from the stand-in (CThing*, CThing*) to the PDB (CThing&, CThing&)
//   (Ego_r.pdb 0x0083E1B0 / FableWin.pdb 0x0281FB70 ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@0@Z; the body, the same code: both arrive
//   as pointers); its one landed caller 0x008676A0 binds the PDB spelling in the same hand-back.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00868220, 214 bytes (`ret 8`). Vtable 0x01268234 = NCreatureMode::CModeDrained.
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / SetPItem 0x00A01B90;
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020; CTCCreatureModeManager::GetCurrentMode 0x0073A6E0
// (manifest label "CPixelShader::CountReferences" is propagated); CTCCreatureModeManager::CModeBase::GetModeType is vtable slot 1.
// Layout (retail, as the landed one-argument overload 0x007413C0): Filter +0x68, PDrainer +0x74, DrainerMode +0x7c.
// CThing: interface bitset +0x20 (type 0x31 = CTCCreatureModeManager, bit 17 of the second word), interface map +0x44.
// Shape: the inline out-parameter GetInterface (the not-found arm leaves the out pointer untouched, so retail
// reads the shared key/out frame slot); the mode type comes from a virtual call on GetCurrentMode().
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
#include "fable_compiler.h"
class CThing;
class CThingCreatureBase;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0  (CBasicString<char>::PData)
    unsigned long m_length;                // +4  (StringLength)
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    unsigned long GetLength() const { return m_pData == 0 ? 0 : m_pData->m_length; }
    const char* GetPString() const { return m_pData == 0 ? "" : m_pData->m_pData; }
};

class CCRC { public: static unsigned long __fastcall Calc(unsigned long seed, const void* data, unsigned long length); };   // 0x004014A0: CRC

class CAnimFilterOfGroup { public:                // vtable 0x01267568
    virtual void v00();
    CCharString   Group;                   // +4
    unsigned long GroupCRC;                // +8
    CAnimFilterOfGroup(const CCharString& group)
        : Group()
    {
        Group = group;
        GroupCRC = CCRC::Calc(0, group.GetPString(), group.GetLength());
    }
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

struct CIntelligentPointerThing : CBaseIntelligentPointer {      // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointerThing() { }
    CIntelligentPointerThing(CThing* item) { SetPItem((CBaseObject*)item); }
};

struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8
    virtual void v00();
    CIntelligentPointerCreature() { }
};

template <class T> struct CAllocator {     // STLport allocator<T>: empty
    CAllocator() { }
};
template <class T> struct CAllocProxy : CAllocator<T> {    // STLport _STLP_alloc_proxy<T*, T, allocator<T> >
    T* m_data;
    CAllocProxy(const CAllocator<T>& alloc, T* p) : CAllocator<T>(alloc), m_data(p) { }
};
template <class T> struct CVectorBase {    // STLport _Vector_base<T, allocator<T> >
    T*             _M_start;
    T*             _M_finish;
    CAllocProxy<T> _M_end_of_storage;
    CVectorBase(const CAllocator<T>& alloc) : _M_start(0), _M_finish(0), _M_end_of_storage(alloc, 0) { }
};
template <class T> struct CVector : CVectorBase<T> {   // STLport vector<T> (12 bytes)
    CVector() : CVectorBase<T>(CAllocator<T>()) { }
};

#include "engine/C3DVector.h"

struct CModeStandBase {                    // retail sizeof 0x68 (CTCCreatureModeManager::CModeBase 0x1c + the stand-mode members)
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

template <class T> class CDefPointer { public:    // 4 bytes: the def object (add-ref'd by its owner)
    T* Object;
    CDefPointer() : Object(0) { }
};

class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];        // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;            // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};



class CTCCreatureModeManager { public:
    class CModeBase { public:
    virtual void v00();
    virtual unsigned long GetModeType();   // slot 1
};                 // CTCCreatureModeManager::CModeBase (Ego_r.pdb / FableWin.pdb nested class)            // interface type 0x31
    CTCCreatureModeManager::CModeBase& GetCurrentMode() const;           // 0x0073A6E0
};

namespace NCreatureMode {

struct CModeDrained : CModeStandBase {     // vtable 0x01268234
    CAnimFilterOfGroup        Filter;      // +0x68
    CIntelligentPointerThing  PDrainer;    // +0x74
    unsigned long             DrainerMode; // +0x7c
    virtual void v00();
    CModeDrained(CThing& thing, CThing& drainer);
};

CModeDrained::CModeDrained(CThing& thing, CThing& drainer)
    : CModeStandBase(thing)
    , Filter("DRAINED")
    , PDrainer(&drainer)
{
    CTCCreatureModeManager* modes;
    drainer.GetInterface(&modes, 0x31);
    DrainerMode = modes->GetCurrentMode().GetModeType();
}

}
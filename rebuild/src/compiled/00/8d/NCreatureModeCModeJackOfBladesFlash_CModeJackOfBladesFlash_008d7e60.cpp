// NCreatureMode::CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing*) -- CModeStandBase(thing), the "JACK_OF_BLADES_FLASH" group filter, empty target / emitter / spot-light pointers, PCreature = the owner
// Leaf: ??0CModeJackOfBladesFlash
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7E60, 174 bytes (`ret 4`). Vtable 0x012857A8 (NCreatureMode::CModeJackOfBladesFlash).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0x98, matches retail): Timer +0x68, BurnCounter +0x6c (both left for OnActivate), Filter +0x70,
// PCreature +0x7c, PTarget +0x80 (CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), PEmitter +0x88,
// PSpotLight +0x90 (CIntelligentPointer<CThing>, vtable 0x01238C6C).
// Shape: the thing argument is held in ebx from entry; PCreature is stored after every member is built, so it
// is a ctor-body assignment, not an initialiser.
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

class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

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

struct CBaseIntelligentPointer {           // 8 bytes: vptr + the pointed-to item
    virtual void v00();
    CBaseObject* PItem;                    // +4
    CBaseIntelligentPointer();             // 0x00A01B10
    void SetPItem(void* item);             // 0x00A01B90
};

struct CIntelligentPointerThing : CBaseIntelligentPointer {      // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointerThing() { }
    CIntelligentPointerThing(CThing* item) { SetPItem(item); }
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

struct CModeStandBase {                    // retail sizeof 0x68 (CModeBase 0x1c + the stand-mode members)
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

template <class T> class CDefPointer { public:    // 4 bytes: the def object (add-ref'd by its owner)
    T* Object;
    CDefPointer() : Object(0) { }
};

namespace NCreatureMode {

class CModeJackOfBladesFlash : public CModeStandBase { public:   // vtable 0x012857A8
    long                         Timer;        // +0x68
    long                         BurnCounter;  // +0x6c
    CAnimFilterOfGroup           Filter;       // +0x70
    CThingCreatureBase*          PCreature;    // +0x7c
    CIntelligentPointerCreature  PTarget;      // +0x80
    CIntelligentPointerThing     PEmitter;     // +0x88
    CIntelligentPointerThing     PSpotLight;   // +0x90
    virtual void v00();
    CModeJackOfBladesFlash(CThing* thing);
};

CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing* thing)
    : CModeStandBase(*thing)
    , Filter("JACK_OF_BLADES_FLASH")
{
    PCreature = (CThingCreatureBase*)thing;
}

}
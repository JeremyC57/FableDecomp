// NCreatureMode::CModeBriarRoseConcentrate::CModeBriarRoseConcentrate(CThing*, CThingCreatureBase*, bool) -- mode ctor: "POWER_UP" filter, PTarget = target, Imposter = flag, Timer left unset
// Leaf: ??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@_N@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF157, 2026-11-20; PRIORITY q11876 / q11882): in place in the row's local model: the constructor takes both things by reference, as
//   Ego_r.pdb 0x00830DF0 and FableWin.pdb 0x0280A420 spell this 3-argument overload
//   (??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@_N@Z; was PAV/PAV pointer stand-ins). The row's local
//   CModeStandBase (0x00861E00) and PTarget stand-ins still take pointers, so the body passes &thing / &target (same bytes). Its only landed
//   caller 0x008C1C30 already binds this spelling (NF147, engine/NCreatureMode_CModeBriarRoseConcentrate.h _CTOR).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E78C0, 216 bytes (`ret 0Ch`). Vtable 0x01268548 (NCreatureMode::CModeBriarRoseConcentrate).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem 0x00A01B90.
// Layout (PDB CModeBriarRoseConcentrate, 0xA8; retail 0xA4 because the STLport vector is 12 bytes, not the PDB's 16):
// Filter +0x68 (CAnimFilterOfGroup, vtable 0x01267568), Timer +0x74, PTarget +0x78
// (CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), Imposters +0x80 (vector<CIntelligentPointer<CThing>>),
// Imposter +0x8c (bool), PDef +0x90 (CDefPointer<const CBriarRoseDef>), PBodyEffect +0x94, PSwordEffect +0x9c
// (CIntelligentPointer<CThing>, vtable 0x01238C6C).
// Shape: the overload of 0x00741EE0 that takes the target and the imposter flag; Timer is NOT initialised
// here (no store to +0x74); PTarget goes through the inline one-argument ctor (base ctor, vtable, SetPItem);
// the flag byte is loaded before the vector's zero stores (init-list order); the vector is the STLport _Vector_base +
// _STLP_alloc_proxy model (three zero words from the shared ebx); Imposter / PDef interleave with the next
// member's `lea`.
class CThing;
class CThingCreatureBase;
class CBriarRoseDef;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0
    unsigned long m_length;                // +4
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

struct CIntelligentPointerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8
    virtual void v00();
    CIntelligentPointerCreature(CThingCreatureBase* item) { SetPItem((CBaseObject*)item); }
};

struct CIntelligentPointerThing : CBaseIntelligentPointer {      // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointerThing() { }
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

template <class T> class CDefPointer { public:    // 4 bytes: the def object
    T* Object;
    CDefPointer() : Object(0) { }
};

struct CModeStandBase {                    // retail sizeof 0x68
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

namespace NCreatureMode {

class CModeBriarRoseConcentrate : public CModeStandBase { public:   // vtable 0x01268548
    CAnimFilterOfGroup                  Filter;       // +0x68
    long                                Timer;        // +0x74
    CIntelligentPointerCreature         PTarget;      // +0x78
    CVector<CIntelligentPointerThing>   Imposters;    // +0x80
    bool                                Imposter;     // +0x8c
    CDefPointer<const CBriarRoseDef>    PDef;         // +0x90
    CIntelligentPointerThing            PBodyEffect;  // +0x94
    CIntelligentPointerThing            PSwordEffect; // +0x9c
    virtual void v00();
    CModeBriarRoseConcentrate(CThing& thing, CThingCreatureBase& target, bool imposter);
};

CModeBriarRoseConcentrate::CModeBriarRoseConcentrate(CThing& thing, CThingCreatureBase& target, bool imposter)
    : CModeStandBase(thing)
    , Filter("POWER_UP")                // literal @ 0x01268578 (masked)
    , PTarget(&target)
    , Imposter(imposter)
{
}

}
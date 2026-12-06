// NCreatureMode::CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing*) -- CModeStandBase(thing), the "VULNERABLE" group filter, empty target, obstruction list and eye / sting emitters, PCreature = the owner
// Leaf: ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@PAVCThing@@@Z respelled to the PDB spelling ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z (the one the
//   table binds here; engine/NCreatureMode_CModeScorpionKingVulnerable.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// NF542 (2026-11-30; item 1, F539-7, unit 008d8120): the landed 0x008E3A20 (the implicit destructor row) also defines this self (retail's own body, EQ) for its vtable; both
//   copies become pick-any (NF535-1 / NF537-3 form): the definition is row-carried `inline` with an anonymous-namespace inline_depth(0)
//   use below, so this object emits the self pick-any (leaf raw-equal) and the unit link removes HEAD's strong duplicate.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8120, 201 bytes (`ret 4`). Vtable 0x0128582C (NCreatureMode::CModeScorpionKingVulnerable).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Layout (PDB 0xBC; retail 4 bytes smaller from the 12-byte STLport vector): RecoveryCount +0x68, Filter +0x6c,
// PCreature +0x78, bRecovering +0x7c, PTarget +0x7d, Obstructions +0x88, PEyeEmitter +0x94, PStingEmitter +0x9c,
// FrameCount +0xa4, EffectsDone +0xa8, TailEffectIndex +0xac, CollisionRadius +0xb0, TailCurlFinished +0xb4.
// The intelligent pointers are byte-aligned (their classes are declared under pack(1) in this TU, as the
// odd +0x7d offset shows) while the vector keeps its 4-byte alignment (+0x88).
// Shape: PCreature is the ctor-body assignment stored last from ebp; the vector's zero words are immediates
// (the CRC null test used `test ecx,ecx`, no zero register).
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

#pragma pack(push, 1)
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

#pragma pack(pop)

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
#include <new>                                         // placement new (the scaffolding use below)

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

class CModeScorpionKingVulnerable : public CModeStandBase { public:   // vtable 0x0128582C
    long                               RecoveryCount;     // +0x68
    CAnimFilterOfGroup                 Filter;            // +0x6c
    CThingCreatureBase*                PCreature;         // +0x78
    bool                               bRecovering;       // +0x7c
    CIntelligentPointerCreature        PTarget;           // +0x7d
    CVector<CIntelligentPointerThing>  Obstructions;      // +0x88
    CIntelligentPointerThing           PEyeEmitter;       // +0x94
    CIntelligentPointerThing           PStingEmitter;     // +0x9c
    long                               FrameCount;        // +0xa4
    bool                               EffectsDone;       // +0xa8
    long                               TailEffectIndex;   // +0xac
    float                              CollisionRadius;   // +0xb0
    bool                               TailCurlFinished;  // +0xb4
    virtual void v00();
    CModeScorpionKingVulnerable(CThing& thing);
};

inline CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing& thing)
    : CModeStandBase(thing)
    , Filter("VULNERABLE")
{
    PCreature = (CThingCreatureBase*)&thing;
}

}
namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCModeScorpionKingVulnerableConstructor(void* where, CThing& thing)
{
    new (where) NCreatureMode::CModeScorpionKingVulnerable(thing);
}
#pragma inline_depth()
}

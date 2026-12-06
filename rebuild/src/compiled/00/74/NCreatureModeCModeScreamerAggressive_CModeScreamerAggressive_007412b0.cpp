// NCreatureMode::CModeScreamerAggressive::CModeScreamerAggressive(CThing* thing) -- CModeStandBase(thing), own vtable, the "SCREAMER_AGGRESSIVE" filter, null effect and target pointers
// Leaf: ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScreamerAggressive@NCreatureMode@@QAE@PAVCThing@@@Z respelled to the PDB spelling ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@@Z (the one the
//   table binds here; engine/NCreatureMode_CModeScreamerAggressive.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// NF542 (2026-11-30; item 1, F539-7, unit 007412b0): the landed 0x00741390 (the implicit destructor row, now on retail's body) also defines this self (retail's own body, EQ) for its vtable; both
//   copies become pick-any (NF535-1 / NF537-3 form): the definition is row-carried `inline` with an anonymous-namespace inline_depth(0)
//   use below, so this object emits the self pick-any (leaf raw-equal) and the unit link removes HEAD's strong duplicate.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007412B0 (`ret 4`). Vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive (rtti-vtables.tsv); manifest label CModeJackOfBladesFloat is propagated; vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive.
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the literal (temporary
// re-addressed with lea, destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
// single null test; then the remaining init-list members in declaration order.
// Layout (retail): CModeStandBase 0x68, Filter +0x68 (CAnimFilterOfGroup 0xc), members after it as declared below
// (PDB order and sizes; CIntelligentPointer<CThing> is 8 bytes, vptr 0x01238C6C + item).
class CThing;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0  (CBasicString<char>::PData)
    unsigned long m_length;                // +4  (StringLength)
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0 (default argument: the literal converts implicitly)
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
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
        GroupCRC = CCRC::Calc(0, group.m_pData == 0 ? "" : group.m_pData->m_pData, group.m_pData == 0 ? 0 : group.m_pData->m_length);   // one shared null test (CSE of the two guards)
    }
};

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include <new>                                         // placement new (the scaffolding use below)


struct CModeStandBase {                    // retail sizeof 0x68 (CModeBase 0x1c + the stand-mode members)
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

namespace NCreatureMode {

struct CModeScreamerAggressive : CModeStandBase {   // vtable 0x012681EC
    CAnimFilterOfGroup  Filter;            // +0x68
    CIntelligentPointer<CThing> PEffect;           // +0x74
    CIntelligentPointer<CThing> PTarget;           // +0x7c
    virtual void v00();
    CModeScreamerAggressive(CThing& thing);
};

inline CModeScreamerAggressive::CModeScreamerAggressive(CThing& thing)
    : CModeStandBase(thing)
    , Filter("SCREAMER_AGGRESSIVE")
{
}

}
namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCModeScreamerAggressiveConstructor(void* where, CThing& thing)
{
    new (where) NCreatureMode::CModeScreamerAggressive(thing);
}
#pragma inline_depth()
}

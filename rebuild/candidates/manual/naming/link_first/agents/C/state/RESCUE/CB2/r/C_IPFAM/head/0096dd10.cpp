// NCreatureMode::CModeScreamerAggressive::CModeScreamerAggressive(CThing* thing, CThing* target) -- CModeStandBase(thing), own vtable, the "SCREAMER_AGGRESSIVE" filter (CRC through the out-of-line 0x00404310), null effect, PTarget = target
// Leaf: ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@0@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeScreamerAggressive@NCreatureMode@@QAE@PAVCThing@@0@Z respelled to the PDB spelling ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@0@Z (the one the
//   table binds here; no engine header declares the two-argument ctor). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096DD10 (`ret 8`). Vtable 0x012681EC = NCreatureMode::CModeScreamerAggressive (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC of a CCharString @ 0x00404310 (here NOT inlined: the 0x0096xxxx module calls the out-of-line copy), CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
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
    unsigned long GetCRC() const;          // 0x00404310: CRC of the text, the out-of-line copy (NF34: Ego_r + FableWin ?GetCRC@CCharString@@QBEKXZ)
};


class CAnimFilterOfGroup { public:                // vtable 0x01267568
    virtual void v00();
    CCharString   Group;                   // +4
    unsigned long GroupCRC;                // +8
    CAnimFilterOfGroup(const CCharString& group)
        : Group()
    {
        Group = group;
        GroupCRC = group.GetCRC();   // out of line in this module (0x00404310)
    }
};

struct CBaseIntelligentPointer {           // 8 bytes: vptr + the pointed-to item
    virtual void v00();
    CBaseObject* m_pItem;                  // +4
    CBaseIntelligentPointer();             // 0x00A01B10
    void SetPItem(CBaseObject* item);      // 0x00A01B90
};

struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointer() { }
    CIntelligentPointer(CThing* item) { SetPItem((CBaseObject*)item); }
};

struct CModeStandBase {                    // retail sizeof 0x68 (CModeBase 0x1c + the stand-mode members)
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

namespace NCreatureMode {

struct CModeScreamerAggressive : CModeStandBase {   // vtable 0x012681EC
    CAnimFilterOfGroup  Filter;            // +0x68
    CIntelligentPointer PEffect;           // +0x74
    CIntelligentPointer PTarget;           // +0x7c
    virtual void v00();
    CModeScreamerAggressive(CThing& thing, CThing& target);
};

CModeScreamerAggressive::CModeScreamerAggressive(CThing& thing, CThing& target)
    : CModeStandBase(thing)
    , Filter("SCREAMER_AGGRESSIVE")
    , PTarget(&target)
{
}

}
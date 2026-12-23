// CTCDHeroSuit::CTCDHeroSuit(CThing* parent) -- CTCDriverBase(parent), own vtable, null def pointer and empty SuitParts vector
// Leaf: ??0CTCDHeroSuit@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E079C, length 38 bytes.
// Callees: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200 (vtable 0x0126A79C = CTCDriverBase, rtti-vtables.tsv).
// Vtable 0x01242004 = CTCDHeroSuit (rtti-vtables.tsv). PDB CTCDHeroSuit: PDef
// (CDefPointer<const CHeroSuitDef>, one pointer) +0x0c, SuitParts (std::vector<pair<EClothingSuitPart,bool>>)
// +0x10; the retail vector is 12 bytes (first/last/end at +0x10/+0x14/+0x18), not the PDB's 16.
// Shape: the base argument is passed through (`push dword ptr [esp+8]`, the /Os form, as the landed
// CTCDecapitation ctor 0x004DB207 in the same module), then `xor eax,eax`, the vtable store FIRST and
// the four zero stores after it: both members are member objects with inline constructors (an init-list
// scalar would sink the vtable store below the zero stores).
#define FABLE_ONHIT_TEST_ACCESS
#define FABLE_RETAIL_CTCDRIVERBASE_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"
class CCharString; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
class CHeroSuitDef;


template<class T> class CDefPointer { public:
    T* m_pDef;
    CDefPointer() : m_pDef(0) { }
};

template<class T> struct CRetailVector {                    // retail Dinkumware vector: 3 pointers
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    CRetailVector() : m_pFirst(0), m_pLast(0), m_pEnd(0) { }
};

struct SSuitPart {                                          // std::pair<EClothingSuitPart, bool>
    long Part;
    bool Worn;
};

class CTCDHeroSuit : public CTCDriverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual void OnCreate();
 public:
    CDefPointer<const CHeroSuitDef> PDef;                   // +0x0c
    CRetailVector<SSuitPart>        SuitParts;              // +0x10
    CTCDHeroSuit(CThing& parent);
};

CTCDHeroSuit::CTCDHeroSuit(CThing& parent)
    : CTCDriverBase(parent)
    , PDef()
    , SuitParts()
{
}
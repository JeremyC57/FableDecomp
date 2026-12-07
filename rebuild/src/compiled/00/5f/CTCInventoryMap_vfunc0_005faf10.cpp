// CTCInventoryMap::GetScreenName() const -- slot 0 of the screen's NHeroInformationScreens::CBase secondary vtable: the inventory text for the def's title index, returned by value
// Leaf: ?GetScreenName@CTCInventoryMap@@UBE?AVCWideString@@XZ
// Respell (agent DEF38, 2026-12-07, R37-1): the self is the Ego_r.pdb + FableWin.pdb ?GetScreenName@CTCInventoryMap@@UBE?AVCWideString@@XZ,
//   the NHeroInformationScreens::CBase slot-0 override (pure in the base, NHeroInformationScreens_CBase.h) that the CTCInventoryMap ctor's
//   secondary vftable 0x01257A84 emits; was the catalog stand-in vfunc_0 (non-const). In-place rename: name and the const qualifier only.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FAF10, 57 bytes (+7 int3). rtti-vtables: CTCInventoryMap vtable 0x01257A84 slot 0.
// Callee: CTCInventoryBase::GetInventoryText(long) @ 0x005BD273 (CWideString by hidden pointer); def slot 1 (+4) on release.
//
// Shape: the override of a virtual first declared in the SECONDARY base, so `this` arrives as the CBase sub-object at
// +0x130 and every primary member is a negative offset (`mov esi,[ecx-0C8h]` = PDef at +0x68, `add ecx,-130h`
// before the base call). The def pointer is copied into a LOCAL CDefPointer: the copy constructor's null-tested
// `inc [esi+4]`, the destructor's untested `dec [esi+4] ; jne ; call [edx+4]` after the call (a release on the
// object: `if (--m_refCount == 0) Destroy();`, GOTCHAS 24f/24b). The hidden result pointer (edi) is handed straight to
// GetInventoryText and returned (`mov eax,edi ; ret 4`): a by-value CWideString with a user copy constructor and
// destructor. PDef is CTCInventoryBase::PDef (PDB +0x70, retail +0x68: the two retail vectors before it are 12 bytes,
// not 16). Local model (narrow, R37-2: CTCInventoryMap / CInventoryDef / CDefPointer fail strict headers at HEAD and still do); the def
// word at +0x1EC is named from use.
class CWideString { public:
    void* m_pData;
    CWideString(const CWideString& other);
    ~CWideString();
};

class CInventoryDef { public:
    virtual void v00();
    virtual void Destroy();                   // slot 1 (+4)
    long m_refCount;                          // +0x04
    unsigned char _pad_0x08[0x1ec - 8];
    long m_titleTextIndex;                    // +0x1EC (name from use)
    void AddRef() { ++m_refCount; }
    void Release() { if (--m_refCount == 0) Destroy(); }
};

struct CDefPointer {                          // CDefPointer<const CInventoryDef>
    CInventoryDef* m_pDef;
    CDefPointer(const CDefPointer& other) : m_pDef(other.m_pDef) { if (m_pDef) m_pDef->AddRef(); }
    ~CDefPointer() { m_pDef->Release(); }
    CInventoryDef* operator->() const { return m_pDef; }
};

struct CTCInventoryBase_Retail {              // primary base, retail size 0x130
    virtual void v00();
    unsigned char _pad_0x04[0x68 - 4];
    CDefPointer PDef;                         // +0x68
    unsigned char _pad_0x6c[0x130 - 0x6c];
};

namespace NHeroInformationScreens {
class CBase { public:                                // secondary base at +0x130
    virtual CWideString GetScreenName() const;   // slot 0
};
}

class CTCInventoryMap : public CTCInventoryBase_Retail, public NHeroInformationScreens::CBase { public:
    virtual CWideString GetScreenName() const;
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005BD273 ?GetInventoryText@CTCInventoryBase@NInventory@@QBE?AVCWideString@@J@Z (was ?GetInventoryText@CTCInventoryBase_Retail@@QAE?AVCWideString@@J@Z)
namespace NInventory { class CTCInventoryBase { public: CWideString GetInventoryText(long) const; }; }
CWideString CTCInventoryMap::GetScreenName() const
{
    CDefPointer def = PDef;
    return reinterpret_cast<const NInventory::CTCInventoryBase*>(this)->GetInventoryText(def->m_titleTextIndex);
}
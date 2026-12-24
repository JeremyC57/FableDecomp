// CTCInventoryWeapons::OpenInventory() -- opens the base inventory, sets the inventory animation render box from the inventory def's box position and extents, then tells the front-end manager the screen opened
// Leaf: ?OpenInventory@CTCInventoryWeapons@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2F27, length 131 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: CTCInventoryBase::OpenInventory() @ 0x005BD4EA (explicit base call), CTCInventoryBase::SetInventoryAnimRenderBox(
// const C2DBoxF&) @ 0x005BC58F, the def's slot 1 on release, NUISystem::CManager::GetInstance() @ 0x0041E5F2 (__fastcall)
// and its virtual slot 15 (+0x3C) taking the screen (name descriptive).
// Shape: the box is built from two by-value GetPDef() temporaries in one full expression (arguments right to left: the
// extents' copy in edi first, the position's in esi second), each an add-ref with a null test; the 2-float vectors copy as
// dword pairs into the box at [ebp-10h] through a user (forceinline) C2DVector copy ctor (`lea ecx,[esi+0A4h]` address forms); the temporaries release in reverse order (null test, `dec [reg+4] ; jne`, slot 1).
// Layout: retail CTCInventoryBase PDef +0x68 (CDefPointer<const CInventoryDef>); the weapons box position/extents at
// CInventoryDef +0xA4/+0xAC (retail offsets; names descriptive).
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
class C2DVector { public:
    float X, Y;
    FABLE_FORCEINLINE C2DVector(const C2DVector& other) : X(other.X), Y(other.Y) {}
};
class C2DBoxF { public:
    C2DVector TL;
    C2DVector Extents;
    FABLE_FORCEINLINE C2DBoxF(const C2DVector& tl, const C2DVector& extents) : TL(tl), Extents(extents) {}
};
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long m_refCount;                            // +0x04
};
class CInventoryDef : public CDefPointeeBase { public:
    unsigned char _pad08[0xa4 - 0x08];
    C2DVector WeaponsAnimBoxTLPos;                // +0xa4
    C2DVector WeaponsAnimBoxExtents;              // +0xac
};
template <class T> class CDefPointer { public:
    T* Object;
    FABLE_FORCEINLINE CDefPointer(const CDefPointer& other) : Object(other.Object) { if (Object) ++Object->m_refCount; }
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) { if (--Object->m_refCount == 0) Object->Destroy(); } }
    T* operator->() const { return Object; }
};

struct CTCInventoryBase_Weapons {
    virtual void v00();
    unsigned char _pad00[0x64];
    CDefPointer<CInventoryDef> PDef;            // +0x68
    FABLE_FORCEINLINE CDefPointer<CInventoryDef> GetPDef() const { return PDef; }
};
class CTCInventoryWeapons;
namespace NUISystem { class CManager { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void OnScreenOpened(CTCInventoryWeapons* screen);   // slot 15 (+0x3C)
    static CManager* __fastcall GetInstance();          // 0x0041E5F2
}; }
class CTCInventoryWeapons : public CTCInventoryBase_Weapons { public:
    virtual void OpenInventory();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005BC58F ?SetInventoryAnimRenderBox@CTCInventoryBase@NInventory@@QAEXABVC2DBoxF@@@Z (was ?SetInventoryAnimRenderBox@CTCInventoryBase_Weapons@@QAEXABVC2DBoxF@@@Z)
namespace NInventory { class CTCInventoryBase { public: virtual void OpenInventory(); public: void SetInventoryAnimRenderBox(C2DBoxF const&); }; }
void CTCInventoryWeapons::OpenInventory()
{
    ((NInventory::CTCInventoryBase*)this)->NInventory::CTCInventoryBase::OpenInventory();
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->SetInventoryAnimRenderBox(C2DBoxF(GetPDef()->WeaponsAnimBoxTLPos, GetPDef()->WeaponsAnimBoxExtents));
    NUISystem::CManager::GetInstance()->OnScreenOpened(this);
}
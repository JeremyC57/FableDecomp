// CTCLightningOrb::CTCLightningOrb(CThing* owner) -- construct the lightning orb component: CTCBase(owner), the PParent and PTarget intelligent pointers, a null PDef, Timer and LifeTime -1, NumFramesForSplineTraversal 1 and a null PSpline
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB4D7, length 83 bytes.
// Leaf: ??0CTCLightningOrb@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCLightningOrb@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x2).
// Vtables: CTCLightningOrb @ 0x01240A2C, CIntelligentPointer<CThing> @ 0x01238C6C (cached in ebx for both members).
// Layout: PDB CTCLightningOrb (0x34): PParent +0x0c, PTarget +0x14 (8-byte intelligent pointers), PDef +0x1c, Timer +0x20,
// LifeTime +0x24, NumFramesForSplineTraversal +0x28, PSpline +0x2c (CCountedPointer<NBBBMaths::CLinearSpline>: object + block).
// No engine header exists; local model. Shape: as the CTCLightningNode constructor (0x004E6D17): a size-optimised TU
// (pass-through argument push, `or dword ptr [..],0FFFFFFFFh` for -1, the vtable constant in ebx), inline CIntelligentPointer
// constructors, and initialisers in declaration order sharing the `xor eax,eax` zero.
#define FABLE_RETAIL_VT_CTCLIGHTNINGORB
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY   // the destructor of PSpline (0x004D76B8) is not called here; without this the file holds an unused copy of it with other bytes
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CLightningOrbDef;
struct CLinearSpline;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CDefPointer.h"
// Scaffolding, not retail: the two functions of engine/CDefPointer.h once more, with the same bodies. They stand here so that the pragma at the end of the file does not reach them (homes 0x004D6BD8 and 0x004D9B6F, compiled for size).
template<> inline void CDefPointer<const CLightningOrbDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CLightningOrbDef>::~CDefPointer() { Release(); }
#include "engine/CTCLightningOrb.h"
class CCharString; enum ETCInterfaceType;

struct CLightningOrbDefPointer {                   // CDefPointer<CLightningOrbDef const>
    const CLightningOrbDef* m_pDef;
    CLightningOrbDefPointer() : m_pDef(0) { }
};

struct CSplinePointer {                            // CCountedPointer<NBBBMaths::CLinearSpline>
    CLinearSpline* m_pObject;
    void*          m_pBlock;
    CSplinePointer() : m_pObject(0), m_pBlock(0) { }
};

CTCLightningOrb::CTCLightningOrb(CThing& owner)
    : CTCBase(owner), Timer(-1), LifeTime(-1), NumFramesForSplineTraversal(1)
{
}

#pragma optimize("", on)   // the copies of CIntelligentPointer<T>'s deleting destructor get the project's setting, as Fable.exe has them; the function above is not affected

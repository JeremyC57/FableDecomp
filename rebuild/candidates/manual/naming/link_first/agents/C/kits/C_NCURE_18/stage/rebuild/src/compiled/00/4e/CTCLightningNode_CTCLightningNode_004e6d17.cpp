// CTCLightningNode::CTCLightningNode(CThing* owner) -- construct the lightning node component: CTCBase(owner), three intelligent pointers (PParent, PSourceOfFaction, PSourceOfHit), a null PDef, Timer 0 and an empty LightningBranches vector
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6D17, length 90 bytes.
// Leaf: ??0CTCLightningNode@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCLightningNode@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x3).
// Vtables: CTCLightningNode @ 0x0124337C, CIntelligentPointer<CThing> @ 0x01238C6C (kept in ebx for two members),
// CIntelligentPointer<CThing const> @ 0x01237F1C.
// Layout: PDB CTCLightningNode (0x3c; retail 0x38 with the 12-byte vector): PParent +0x0c, PSourceOfFaction +0x14,
// PSourceOfHit +0x1c (8-byte intelligent pointers: vptr + item), PDef +0x24, Timer +0x28, LightningBranches +0x2c.
// The class is engine/CTCLightningNode.h (its destructor 0x004E769F is implicit: members in reverse order, no store of the class table). Shape: the derived vtable store sits between the first member's `lea` and its base
// constructor call; each CIntelligentPointer<T> constructor is inline (out-of-line base constructor, then its own vtable
// store); the five trailing zero stores are PDef's, Timer's and the vector's inline initialisers sharing `xor eax,eax`.
// Size-optimised TU (`#pragma optimize("s", on)`): the pass-through `push dword ptr [esp+10h]` and the vtable constant
// cached in ebx.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE (noinline in fable_containers.h) -- 0x004E769F calls the vector destructor at 0x004E76A5;
//   without it the copy of 0x004E40A0 differs at 5.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector<CCountedPointer<CLightningBranch>> 0x004E40A0 is called
#define FABLE_RETAIL_CTCLIGHTNINGNODE_SETTERS_DECL
#define FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE   // the seven virtuals of the class: without them the class table names those of CTCBase
#include "fable_compiler.h"
#include "engine/CDefPointer.h"
// CDefPointer<const CLightningDef>::Release 0x004D6BC0 and the destructor 0x004D9B57 are size-built; the end of this unit is speed.
// Texts of engine/CDefPointer.h (as its FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
class CLightningDef;
template<> inline void CDefPointer<const CLightningDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0)
            object->Delete();
        Object = 0;
    }
}
template<> inline CDefPointer<const CLightningDef>::~CDefPointer() { Release(); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CTCLightningNode.h"            // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

CTCLightningNode::CTCLightningNode(CThing& owner)
    : CTCBase(owner), Timer(0)
{
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif

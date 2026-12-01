// CThingVillage::CThingVillage() -- CThingPhysical constructed with type 4, the CThingGameObject layer (vtable 0x01244F7C, intelligent pointer at +0xc0), then CThingVillage's vtable and its CurrentGraphic (CEngineGraphic) zeroed
// Leaf: ??0CThingVillage@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005299C0, length 79 bytes.
// Callees: CThingPhysical::CThingPhysical(unsigned long type) @ 0x005296B0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10
// (then the CIntelligentPointer vtable 0x01238C6C). Own vtable 0x012451BC = CThingVillage (RTTI); the
// catalog label "CThingObject::CThingObject" is propagated (callers: 0x0083B80D and a jump at 0x0052AC82).
// Layout: PDB CThingVillage = CThingGameObject + CEngineGraphic CurrentGraphic (14 bytes, packed
// to 2) at retail +0xd0: BankIndex +0xd0, AnimStep +0xd4, RenderSizeX +0xd8, AdditiveAlpha +0xdc,
// Type +0xdd. Shape: the landed CThingSwitch 0x00529B00 layering; every zero store follows the
// derived vtable store, so CurrentGraphic is a member OBJECT with an inline constructor, all five
// fields from one `xor eax,eax`.
// WN1B (wfn1, 2026-12-01; one-binder closure): the base constructor 0x005296B0 is CThingPhysical::CThingPhysical(unsigned long)
//   (Ego_r.pdb / FableWin.pdb ??0CThingPhysical@@QAE@K@Z, the target's self, engine/CThingPhysical.h; the landed 0x0083D460 binds it):
//   PDB CThingGameObject's direct base is CThingPhysical, and the inline CThingGameObject(type) is FableWin.pdb
//   ??0CThingGameObject@@QAE@K@Z (engine/CThingGameObject.h FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR). The row-local base model is renamed
//   (same 0xc0 bytes, vptr + body; R522-7) and the type parameter respelled unsigned long; the intelligent pointer still names
//   CThing. Was ??0CThing@@QAE@J@Z (and the inline ??0CThingGameObject@@QAE@J@Z).
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;
class CThingPhysical { public:                            // 0xc0 bytes
    virtual void v00();
    unsigned char _body[0xbc];
    CThingPhysical(unsigned long type);            // 0x005296B0
};
class CThingGameObject : public CThingPhysical { public:                 // vtable 0x01244F7C
    virtual void v00();
    CIntelligentPointer<CThing> m_owner;                   // +0xc0
    unsigned char       _padc8[0x8];               // +0xc8
    CThingGameObject(unsigned long type) : CThingPhysical(type), m_owner() { }
};
#pragma pack(push, 2)
class CEngineGraphic { public:                            // 14 bytes (PDB size 14)
    unsigned long BankIndex;                       // +0x00
    float         AnimStep;                        // +0x04
    float         RenderSizeX;                     // +0x08
    bool          AdditiveAlpha;                   // +0x0c
    unsigned char Type;                            // +0x0d
    CEngineGraphic() : BankIndex(0), AnimStep(0), RenderSizeX(0), AdditiveAlpha(false), Type(0) { }
};
#pragma pack(pop)
class CThingVillage : public CThingGameObject { public:          // vtable 0x012451BC
    virtual void v00();
    CEngineGraphic CurrentGraphic;                 // +0xd0
    CThingVillage();
};

CThingVillage::CThingVillage()
    : CThingGameObject(4), CurrentGraphic()
{
}
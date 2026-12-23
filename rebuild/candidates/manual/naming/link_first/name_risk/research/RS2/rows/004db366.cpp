// CTCCarriedActionUseRead::CTCCarriedActionUseRead(CThing&) -- CTCCarriedActionUseBase(owner), own vtable, null readable def, not yet read
// Leaf: ??0CTCCarriedActionUseRead@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCCarriedActionUseBase(CThing&) (0x004DAC61, as FableWin.pdb spells it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB366, length 32 bytes (a /Os module: unaligned entry,
// `push dword ptr [esp+8]` pass-through, `and dword ptr [..],0` zero store).
// Callee: CTCCarriedActionUseBase::CTCCarriedActionUseBase(CThing&) @ 0x004DAC61 (it calls
// CTCActionUseBase 0x004DA939 and stores vtable 0x0123F894 = CTCCarriedActionUseBase; the manifest's
// "CEnginePrimitiveGroupManager" label is propagated).
// Identity: the manifest label "CTCActionUseBase::CTCActionUseBase" is propagated; the vtable stored is
// 0x01240834 = CTCCarriedActionUseRead (rtti-vtables.tsv).
//
// Layout = Ego_r.pdb CTCCarriedActionUseRead (0x1c bytes): the 0x14-byte base, CDefPointer<
// CCarriedReadableDef> PDef +0x14, AlreadyRead +0x18. Shape: base constructor, vtable, the def pointer's
// inline constructor (`and` under /Os), then AlreadyRead = false as a byte store.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCCarriedActionUseBase.h"
class CCharString; class CPersistContext; class CThing;
#pragma optimize("s", on)

class CThing;
class CCarriedReadableDef;



struct CTCCarriedActionUseRead : CTCCarriedActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnActionUse(CThing &);
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:  // vtable 0x01240834
    CDefPointer<CCarriedReadableDef> PDef;                  // +0x14
    bool                             AlreadyRead;           // +0x18
    CTCCarriedActionUseRead(CThing& owner);
};

CTCCarriedActionUseRead::CTCCarriedActionUseRead(CThing& owner)
    : CTCCarriedActionUseBase(owner)
    , AlreadyRead(false)
{
}
// CTCResurrectionItem::OnCreate() -- fetch the CResurrectionItemDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCResurrectionItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F04B0, oracle length 16 bytes.
// Retail bytes:  lea eax, [ecx + 0xc] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x5c0cfb ; ret
// Callee: CDefClassBase::GetSubDef<CResurrectionItemDef> @ 0x005C0CFB (Ego_r / FableWin
//   ??$GetSubDef@VCResurrectionItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCResurrectionItemDef@@@@@Z; the landed home row is the
//   template instance), on the parent thing's base def (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN6 P2_GSD_1): the callee was the generated stand-in ?Register@CRegistry@@QAEXPAUSEntry@@@Z on row-local CRegistry / COwner /
//   SEntry models; the row now takes the 0x007EF700 CTCDecapitation::OnCreate form. CTCResurrectionItem has no shared header, so the class
//   stays row-local, built on the shared engine/CTCBase.h (RTTI .?AVCTCResurrectionItem@@ : CTCBase, ghidra_out/rtti_bases.tsv) with the
//   Ego_r.pdb member PDef (CDefPointer<CResurrectionItemDef const>) +0x0c (0x10 bytes, struct_layouts_egor.tsv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"

class CResurrectionItemDef;

class CTCResurrectionItem : public CTCBase { public:
    virtual void OnCreate();                                    // CTCBase slot 4
private:
    CDefPointer<const CResurrectionItemDef> PDef;               // +0x0c
};

void CTCResurrectionItem::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}

// CTCCarriedActionUseRead::OnCreate() -- fetch the CCarriedReadableDef from the parent thing's base def into PDef
// Leaf: ?OnCreate@CTCCarriedActionUseRead@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E1DF0, oracle length 16 bytes.
// Retail bytes:  lea eax, [ecx + 0x14] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x5da3c0 ; ret
// Callee: CDefClassBase::GetSubDef<CCarriedReadableDef> @ 0x005DA3C0 (Ego_r / FableWin
//   ??$GetSubDef@VCCarriedReadableDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCarriedReadableDef@@@@@Z; the landed home row is the
//   template instance), on the parent thing's base def (CThing::PeekBaseDef, inline: `*PBaseDef`, the +0x70 word).
// Name fix (PLAN6 P2_GSD_1): the callee was the generated stand-in ?Register_005da3c0@CRegistry@@QAEXPAUSEntry@@@Z on row-local
//   CRegistry / COwner / SEntry models; the row now takes the 0x007EF700 CTCDecapitation::OnCreate form. CTCCarriedActionUseRead has no
//   shared header, so the class stays row-local, built on the shared engine/CTCCarriedActionUseBase.h (RTTI .?AVCTCCarriedActionUseRead@@ :
//   CTCCarriedActionUseBase, ghidra_out/rtti_bases.tsv) with the Ego_r.pdb members PDef (CDefPointer<CCarriedReadableDef const>) +0x14 and
//   AlreadyRead +0x18 (0x1c bytes, struct_layouts_egor.tsv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCarriedActionUseBase.h"

class CCarriedReadableDef;

class CTCCarriedActionUseRead : public CTCCarriedActionUseBase { public:
    virtual void OnCreate();                                    // CTCBase slot 4
private:
    CDefPointer<const CCarriedReadableDef> PDef;                // +0x14
    bool AlreadyRead;                                           // +0x18
};

void CTCCarriedActionUseRead::OnCreate()
{
    ParentThing->PeekBaseDef().GetSubDef(&PDef);
}

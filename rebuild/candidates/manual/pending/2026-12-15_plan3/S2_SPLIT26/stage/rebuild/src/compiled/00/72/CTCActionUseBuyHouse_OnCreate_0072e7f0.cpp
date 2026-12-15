// CTCActionUseBuyHouse::OnCreate  @ retail 0x0072e7f0
// Leaf: ?OnCreate@CTCActionUseBuyHouse@@QAEXXZ
// Layout inferred from disasm:
//   push esi ; mov esi,ecx            -> save this
//   mov ecx,[esi+4]                   -> A = this->field4
//   mov ecx,[ecx+0x70]                -> B = A->field70
//   lea eax,[esi+0x14] ; push eax     -> arg = &this->field14
//   call 0x72ef60                     -> B->Sub(&this->field14)  (thiscall)
//   mov ecx,esi                       -> this
//   pop esi
//   jmp 0x7eac10                      -> tail base::OnCreate(this)

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
class CBuyHouseDef;
struct AObj {
    char pad[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;   // +0x70 (Ego_r CThing::PBaseDef)
};
struct BaseAction {
};

struct CTCActionUseBuyHouse {
    void* vtbl;        // +0
    AObj* field4;      // +4
    char pad[0x14 - 8];
    CDefPointer<const CBuyHouseDef> PDef;   // +0x14 (Ego_r CTCActionUseBuyHouse::PDef)
    void OnCreate();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x007EAC10 ?OnCreate@CTCActionUseBase@@UAEXXZ (was ?OnCreate@BaseAction@@QAEXXZ)
// Name fix (PLAN3 S2_SPLIT26): the callee 0x0072EF60 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCBuyHouseDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCBuyHouseDef@@@@@Z
//   (was the generated stand-in ?Sub@BObj@@QAEXPAUField14@@@Z). Letters only: the def side takes the shared headers (CDefClassBase's
//   GetSubDef member template, declared with no body here, so this object emits no copy; CDefPointer; CThingBaseDef as the parent
//   thing's PBaseDef at +0x70) and the +0x14 member is the Ego_r CTCActionUseBuyHouse::PDef, CDefPointer<const CBuyHouseDef>.
class CTCActionUseBase { public: virtual void OnCreate(); };
void CTCActionUseBuyHouse::OnCreate()
{
    this->field4->PBaseDef->GetSubDef(&this->PDef);
    reinterpret_cast<CTCActionUseBase*>(((BaseAction*)this))->CTCActionUseBase::OnCreate();
}
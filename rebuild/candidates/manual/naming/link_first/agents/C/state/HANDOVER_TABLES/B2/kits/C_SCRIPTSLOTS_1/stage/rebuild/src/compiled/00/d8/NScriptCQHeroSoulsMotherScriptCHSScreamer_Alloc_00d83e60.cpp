// NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::Alloc(CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script factory of the "HS_Screamer" binding: new CHS_Screamer(parent, data, me) (CEntityScriptBase(*parent.Game, me), ParentClass = &parent, the members' constructors, PMasterData = data) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D83E60, 153 bytes (+ int3 padding), static `__fastcall` (hidden result
//   pointer ecx, parent edx, data and me on the stack), `ret 8`, returns the result pointer.
// Identity: Ego_r.pdb ?Alloc@CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z is exactly the symbol this source emits (and the PDB ctor ??0CHS_Screamer@CQ_HeroSoulsMotherScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z takes the same three arguments).
//   CQ_HeroSoulsMotherScript::Main stores this address as the factory of a CEntityScriptBinding<CQ_HeroSoulsMotherScript> named "HS_Screamer"
//   (site 0x00D8368A, then CScriptBase::AddEntityScriptBinding 0x00CB8230); that Main 0x00D835D0 is slot 2 of the script vtable 0x012D45F0, which the "Q_HeroSoulsMother" script's Alloc stores (CScriptInfoManager registration).
//   Family F014 (15 bodies, one per entity class): the manifest label "CTriangleList::CTriangleList" is propagated and
//   wrong; the landed twins of this shape (0x00D62360 etc.) are named by vtable address (Create_CVtable_...).
// Callees: scalar operator new 0x00BFEA1A (0x2C = sizeof(CHS_Screamer), then 0x0C for the count block),
//   CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (Me), CScriptThing::CScriptThing() 0x006E7B40 (SuperScreamerEffect +0x20), and the
//   count block's deleter 0x00CDEE00 (stored, not called: `if (p) p->~CEntityScriptBase()` deleting, `__fastcall`).
// Data: vtables CEntityScriptBase 0x012C3224 (stored before the Me copy) and CHS_Screamer 0x012D477C.
// Layout: Ego_r.pdb CQ_HeroSoulsMotherScript::CHS_Screamer (44 bytes = the retail new size): ParentClass +0x14, PMasterData +0x18, SuperScreamer +0x1C, SuperScreamerEffect +0x20.
//   CEntityScriptBase: vptr, Game +0x04, Me +0x08 (Ego_r 20 bytes). The parent's Game is CLevelScriptBase's +0x40.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HEROSOULSMOTHERSCRIPT_CHS_SCREAMER_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HeroSoulsMotherScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_HeroSoulsMotherScript::CHS_Screamer::Alloc(CQ_HeroSoulsMotherScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CHS_Screamer(parent, data, me));
}

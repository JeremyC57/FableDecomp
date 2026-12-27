// NScript::CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::Alloc(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me) -- entity-script ClassAllocFunc: new NScript::CArcheryCompetitionSignpost wrapped in a CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CArcheryCompetitionSignpost@CPersonalScript_GlobalThingsScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDEB40, 98 bytes, `__fastcall` returning a CCountedPointer by value
//   (hidden result in ecx, the parent script in edx, the master data and the thing on the stack, `ret 8`).
//   It is the ClassAllocFunc stored at +0x10 of the CEntityScriptBinding that 0x00CDE9A3 registers under
//   "ArcheryCompetitionSignpost" (AddEntityScriptBinding @ 0x00CB8230). The catalog name
//   "CFileInstaller_CFileInfo_CreateInstance" is an autoname; the creator's C++ name is not recovered.
// Callees: scalar operator new @ 0x00BFEA1A (0x1C bytes), CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90
//   (Me, +8), CCountedPointer<CEntityScriptBase>::CCountedPointer(CEntityScriptBase*) @ 0x00CDEDB0 (out of line in
//   this TU: count block {1, deleter 0x00CDEE00, object}).
// Data: CEntityScriptBase's vtable @ 0x012C3224, CArcheryCompetitionSignpost's vtable @ 0x012C3208.
// Layout = Ego_r.pdb CArcheryCompetitionSignpost (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8},
//   ParentClass +0x14 (CPersonalScript_GlobalThingsScript*), PMasterData +0x18 (CQ_SunnyvaleMasterData*).
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSONALSCRIPT_GLOBALTHINGSSCRIPT_CARCHERYCOMPETITIONSIGNPOST_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CPersonalScript_GlobalThingsScript.h"

CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CPersonalScript_GlobalThingsScript::CArcheryCompetitionSignpost::Alloc(CPersonalScript_GlobalThingsScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CArcheryCompetitionSignpost(parent, data, me));
}

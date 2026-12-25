// NScript::CQ_WaspBossScript::CHornetDrone::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CHornetDrone@CQ_WaspBossScript@NScript@@UBEPAVCScriptBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E11D70, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00e0ee87 "HornetDrone" in 00e0ea40; Alloc 00e11cd0; vtable 012e0518 slot 3; PDB ?GetParentScript@CHornetDrone@CQ_WaspBossScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00e11d70.
//   ?GetParentScript@CHornetDrone@CQ_WaspBossScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CQ_WaspBossScript.h"

CScriptBase* NScript::CQ_WaspBossScript::CHornetDrone::GetParentScript() const
{
    return &ParentClass;
}

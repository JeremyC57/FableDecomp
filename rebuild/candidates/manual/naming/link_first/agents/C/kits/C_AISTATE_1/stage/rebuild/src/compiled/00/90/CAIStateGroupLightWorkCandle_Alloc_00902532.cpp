// CAIStateGroup_LightWorkCandle::Alloc() -- the AI state-group factory: new CAIStateGroup_LightWorkCandle (operator new 0x00BFEA1A, 0x1c bytes) with its compiler-generated default constructor inlined: CAIStateGroup_LightHomeCandle::CAIStateGroup_LightHomeCandle 0x00900008 (out of line), then the CAIStateGroup_LightWorkCandle vftable 0x0128BE04
// Leaf: ?Alloc@CAIStateGroup_LightWorkCandle@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902532, 36 bytes (/Os: push esi ; push 0x1c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_LightHomeCandle::CAIStateGroup_LightHomeCandle ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_LightWorkCandle@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_LightWorkCandle) (Ego_r.pdb, header assert);
//   vftable 0x0128BE04 (RTTI .?AVCAIStateGroup_LightWorkCandle@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark the default ctors of CAIStateGroup_LightWorkCandle and of its base CAIStateGroup_LightHomeCandle
//   compiler-generated (ctorq.py), so neither is declared. `new CAIStateGroup_LightWorkCandle` inlines the implicit LightWorkCandle ctor, as retail does;
//   the implicit LightHomeCandle ctor stays out of line because of its real CIntelligentPointer<CThing> PCandle member (BEH8 intermediate-base recipe:
//   the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE, agent BEH12): ??0CAIStateGroup_LightHomeCandle@@QAE@XZ, the landed row 0x00900008.
//   Layout and virtuals: engine/CAIStateGroup_LightWorkCandle.h / CAIStateGroup_LightHomeCandle.h _VIRTUAL_MODEL; Alloc: FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTWORKCANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_LightWorkCandle.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_LightWorkCandle::Alloc()
{
    return new CAIStateGroup_LightWorkCandle;
}
// CAInputProcess::IsInputEventToBeSentToThisInputProcess(const CInputEvent&) const -- the base input process accepts every event
// Leaf: ?IsInputEventToBeSentToThisInputProcess@CAInputProcess@@UBE_NABVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0D400, 5 bytes: `mov al,1 ; ret 4`; reached only through vftable slot 8.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 8 of vftable 0x0129CA10, RTTI .?AVCAInputProcess@@): onto engine/CAInputProcess.h
//   FABLE_RETAIL_INPUTPROCESS_VTABLE (declaration line 52, slot 8) as the landed slot 7 row 0x004863F0; FableWin.pdb
//   ?IsInputEventToBeSentToThisInputProcess@CAInputProcess@@UBE_NABVCInputEvent@@@Z (one PDB). Second check (NF542-2): FableWin's vftable
//   0x044D9C60 agrees with retail slot by slot (slots 1..7 by name, agree_pdb), slot 8 is this member (`ret 4`) after slot 7
//   ProcessWhilePaused (`ret`, a different N). Was the row-local stand-in ?M@C00a0d400@@QAE_NH@Z.
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#include "engine/CAInputProcess.h"

bool CAInputProcess::IsInputEventToBeSentToThisInputProcess(const CInputEvent&) const
{
    return true;
}

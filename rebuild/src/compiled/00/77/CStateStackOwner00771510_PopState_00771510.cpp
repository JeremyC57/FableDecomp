// CTCOpinionSource::PopCurrentSourceDef() -- pops the top of a stack of definition pointers and re-applies the new top; false when the stack was already empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00771510, length 41 bytes.
// Callees: the apply-definition member @ 0x007713C0 (manifest "CTCOpinionSource::SetupFromDef"; `__fastcall`,
// one argument). Called from 0x00700904.
// Label: the manifest's "CTCCameraPointScriptedSpline::EditCycleNextKeyCamera" is propagated and rejected (that
// class's key cameras are 0x38-byte records at +0x68, this is a 4-byte-element vector at +0xc).
// Shape: `if (!empty()) { pop_back(); if (!empty()) Apply(back()); return true; } return false;` -- the
// early `return false` form puts the false exit first and turns the decrement into `add dword ptr
// [ecx+10h],-4`; this nesting keeps `last` in edx for the compare and the `add edx,-4` store, re-reads
// first/last after the store, and places the `xor al,al` tail last.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00771510 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?PopCurrentSourceDef@CTCOpinionSource@@QAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_OPINION_SOURCE_POP_PASS33
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"

bool CTCOpinionSource::PopCurrentSourceDef()
{
    if (!DefStack.empty()) {
        DefStack.pop_back();
        if (!DefStack.empty())
            SetupFromDef(DefStack.back());
        return true;
    }
    return false;
}

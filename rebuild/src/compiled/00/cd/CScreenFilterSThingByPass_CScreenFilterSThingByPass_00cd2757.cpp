// CScreenFilterSThingByPass::CScreenFilterSThingByPass(const CScriptThing& thing, bool bypassSet) -- copies the script thing and keeps the bypass flag
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD2757, length 25 bytes.
// Retail bytes: push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CScriptThing::CScriptThing(const CScriptThing&) ; mov al,[esp+0Ch] ;
//               mov [esi+0Ch],al ; mov eax,esi ; pop esi ; ret 8
// Callee: the CScriptThing copy constructor @ 0x004ABE90 (out of line). Layout (PDB): CScriptThing thing +0 (12 bytes),
// bool bypassSet +0xc. Called from the cutscene-macro code (0x00CD0FFC, 0x00CD10EE: a stack record built from a script thing
// and the literal 1). Shape: the pass-through `push dword ptr [esp+8]` of the reference argument marks a size-optimised
// translation unit (`#pragma optimize("s", on)`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cd2757 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CScreenFilterSThingByPass@@QAE@AAVCScriptThing@@_N@Z
// Flags: /O2 /Oy /W3 /Os
// FableWin module 15 records the inline constructor. Its argument is a non-const reference.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"

namespace {
// Fidelity: a constructor has no address-of expression. Instantiate the shared
// definition out of line so the script caller can use this exact copy.
#pragma inline_depth(0)
void ReferenceBypass(CScriptThing& source, bool bypass)
{
    CScreenFilterSThingByPass value(source, bypass);
}
#pragma inline_depth()
}

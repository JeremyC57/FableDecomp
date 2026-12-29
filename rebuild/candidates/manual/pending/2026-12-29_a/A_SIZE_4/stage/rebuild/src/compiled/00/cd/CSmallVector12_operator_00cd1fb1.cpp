// CSmallVector<12-byte element>::operator[](unsigned long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD1FB1, oracle length 15 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated across byte-identical bodies and is NOT trusted;
// the class is modelled from the bytes only and the name below describes what the code does.
//
// Retail bytes:  mov eax,[esp+4] ; mov ecx,[ecx] ; lea eax,[eax+eax*2] ; lea eax,[ecx+eax*4] ; ret 4
// The container keeps its element pointer at +0x00 and the stride is 12 bytes (index*3*4), so the
// manifest's `CANavQuadTreeNode const**` element type (4 bytes) cannot be right for this body.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00e93eb0/respell/00cd1fb1 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??A?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEAAVCScriptThing@@I@Z
// Flags: /O2 /Oy /W3
// Four candle loops use the non-const script handle subscript.
// Size mode: 0x00CD1FB1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
template CScriptThing& std::vector<CScriptThing>::operator[](unsigned int);

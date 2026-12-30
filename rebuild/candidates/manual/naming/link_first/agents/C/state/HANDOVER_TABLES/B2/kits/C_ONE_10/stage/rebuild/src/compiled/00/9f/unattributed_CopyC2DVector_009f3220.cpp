// CSurface::GetNextValidDimensions(const C2DExtentsI&, const CPixelFormat&) -- a surface can have any size: the size itself
// Leaf: ?GetNextValidDimensions@CSurface@@SI?AVC2DExtentsI@@ABV2@ABVCPixelFormat@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F3220, oracle length 15 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
// The manifest label for this body is propagated across byte-identical bodies and is NOT trusted;
// the class is modelled from the bytes only and the name below describes what the code does.
//
// Retail bytes:  mov eax,ecx ; mov ecx,[edx] ; mov edx,[edx+4] ; mov [eax],ecx ; mov [eax+4],edx ; ret 4
// __fastcall returning an 8-byte struct: ecx is the hidden result slot, edx the source vector, and
// one 4-byte stack argument is accepted and ignored (`ret 4`). The result is the source, copied.
// Flags: /O2 /Oy /W3 /Oa
#include "fable_compiler.h"
#include "engine/C2DExtentsI.h"
#define FABLE_RETAIL_CSURFACE_GETNEXTVALIDDIMENSIONS_ONE
#include "engine/CSurface.h"

C2DExtentsI __fastcall CSurface::GetNextValidDimensions(const C2DExtentsI& size, const CPixelFormat& format)
{
    return size;
}

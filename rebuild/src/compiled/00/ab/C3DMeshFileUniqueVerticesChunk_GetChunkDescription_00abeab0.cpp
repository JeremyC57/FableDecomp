// C3DMeshFileUniqueVerticesChunk::GetChunkDescription() -- returns "Unique Vertex Information" as a CCharString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABEAB0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "Unique Vertex Information" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused. Naming: the manifest carries the real mangled PDB symbol for this body.
// Leaf: ?GetChunkDescription@C3DMeshFileUniqueVerticesChunk@@UBE?BVCCharString@@XZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C3DMeshFileUniqueVerticesChunk_Methods` replaced by the shared header
//   engine/C3DMeshFileUniqueVerticesChunk.h (declaration line 23, virtual, opt-in FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?GetChunkDescription@C3DMeshFileUniqueVerticesChunk_Methods@@QAE?AVCCharString@@XZ. Fields by offset: none.
#define FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK
#include "fable_string.h"

#include "engine/C3DMeshFileUniqueVerticesChunk.h"

const CCharString C3DMeshFileUniqueVerticesChunk::GetChunkDescription() const
{
    return CCharString("Unique Vertex Information", -1);
}
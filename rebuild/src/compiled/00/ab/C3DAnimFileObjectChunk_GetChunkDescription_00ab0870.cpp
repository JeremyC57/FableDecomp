// C3DAnimFileObjectChunk::GetChunkDescription() -- returns "Animated Object" as a CCharString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB0870, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "Animated Object" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused. Naming: the manifest carries the real mangled PDB symbol for this body.
// Leaf: ?GetChunkDescription@C3DAnimFileObjectChunk@@UBE?BVCCharString@@XZ
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `C3DAnimFileObjectChunk_Methods` replaced by the shared header
//   engine/C3DAnimFileObjectChunk.h (declaration line 19, virtual); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?GetChunkDescription@C3DAnimFileObjectChunk_Methods@@QAE?AVCCharString@@XZ. Fields by offset: none.
#include "fable_string.h"

#include "engine/C3DAnimFileObjectChunk.h"

const CCharString C3DAnimFileObjectChunk::GetChunkDescription() const
{
    return CCharString("Animated Object", -1);
}
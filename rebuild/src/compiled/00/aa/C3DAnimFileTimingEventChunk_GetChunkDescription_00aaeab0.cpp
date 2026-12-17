// C3DAnimFileTimingEventChunk::GetChunkDescription() const -- returns "Timing Event" as a CCharString
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAEAB0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13).
//
// Retail bytes:  push esi ; mov esi,[esp+8] ; push -1 ; push offset "Timing Event" ; mov ecx,esi ; call CCharString::CCharString(char*,long) ; mov eax,esi ; pop esi ; ret 4
// A CCharString returned by value: the hidden result slot (first stack argument) is constructed
// from the literal with length -1 (strlen) through the landed-trusted CCharString(char*, long)
// @ 0x0099EBF0 and its address is returned in eax; `this` is unused. Naming: the manifest carries the real mangled PDB symbol for this body.
// Leaf: ?GetChunkDescription@C3DAnimFileTimingEventChunk@@UBE?BVCCharString@@XZ
// Naming (PLAN5 agent A, E3): was a stand-in member (?GetChunkDescription@C3DAnimFileTimingEventChunk_Methods@@QAE?AVCCharString@@XZ); now the
// const virtual member (Ego_r.pdb / FableWin.pdb spelling, retail RTTI slot) on a minimal local polymorphic model of the retail class (no
// engine header for C3DAnimFileTimingEventChunk; the leaf touches no member or base).
#include "fable_string.h"

class C3DAnimFileTimingEventChunk { public:
    virtual const CCharString GetChunkDescription() const;
};

const CCharString C3DAnimFileTimingEventChunk::GetChunkDescription() const
{
    return CCharString("Timing Event", -1);
}

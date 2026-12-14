// CBankFile::GetEntrySymbol(unsigned long) const -- a copy of the entry's symbol string, or an empty string when the bank has no symbols
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC1D0, oracle length 57 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCharString::CCharString(const CCharString&) @ 0x0099EC30.
//
// Retail bytes:  mov eax,[ecx+8] ; cmp eax,[ecx+0Ch] ; push esi ; mov esi,[esp+8] ; jne S ; push -1 ; push offset "(Unknown)" ; mov ecx,esi ;
//                call CCharString(const char*, long) ; mov eax,esi ; pop esi ; ret 8 ; S: mov ecx,[ecx+8] ; mov edx,[esp+0Ch] ; lea eax,[ecx+edx*4] ;
//                push eax ; mov ecx,esi ; call CCharString(const CCharString&) ; mov eax,esi ; pop esi ; ret 8
// The string is returned through the hidden result pointer (a class with a user copy constructor),
// `ret 8` popping it and the index.  An empty Symbols array (first == last) yields the literal
// "(Unknown)" with the -1 length (the explicit two-argument constructor), otherwise element `index`
// of the 4-byte-element array is copy-constructed into the result.  The first pointer is re-read
// for the element (retail does not CSE it with the emptiness test), the mark of an element reached
// through the array's iterator object (`*(begin() + index)`) rather than a raw subscript.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Retail CBankFile layout (see the landed CBankFile::Align @ 0x009CBB90): in the shipped binary every
//   CArray / std::vector / map is 4 bytes smaller than in Ego_r.pdb (engine/CBankFile.h), so from +0x38
//   on each member sits 0x10 lower than the PDB offset.  The PDB member names are kept at their retail
//   offsets; the header itself cannot be included because its offsets disagree with the bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009cc1d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_SYMBOL_OWNER_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

CCharString CBankFile::GetEntrySymbol(unsigned long index) const
{
    if (Symbols.empty())
        return CCharString("(Unknown)", -1);
    return CCharString(*(Symbols.begin() + index));
}

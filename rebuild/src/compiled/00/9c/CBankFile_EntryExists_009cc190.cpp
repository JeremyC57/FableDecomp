// CBankFile::EntryExists(unsigned long) -- is entry `index` a live entry of the bank
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC190.
// Callees: CPackedUIntArray::operator[] @ 0x00A629F0.
//
// Retail bytes:  mov eax,[esp+4] ; test eax,eax ; je F ; cmp eax,[ecx+4] ; jae F ; mov edx,[ecx+6Ch] ; test edx,edx ; je R ; dec eax ; push eax ; add ecx,68h ; call operator[] ; neg eax ; sbb eax,eax ; neg eax ; ret 4 ; R: mov ecx,[ecx+20h] ; lea eax,[eax+eax*2] ; mov al,[ecx+eax*4+9] ; ret 4 ; F: xor al,al ; ret 4
// Index 0 is reserved and indices run up to Size (unsigned).  A bank whose validity flags were
// packed (PackedValid has data) answers from the packed array at index-1 (`!= 0` on a dword gives
// the neg/sbb/neg form), otherwise from the 1-based RuntimeData record's Valid byte, returned as is.
// Retail CBankFile layout (see the landed CBankFile::Align @ 0x009CBB90): in the shipped binary every
// CArray / std::vector / map is 4 bytes smaller than in Ego_r.pdb (engine/CBankFile.h), so from +0x38
// on each member sits 0x10 lower than the PDB offset.  The PDB member names are kept at their retail
// offsets; the header itself cannot be included because its offsets disagree with the bytes.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005a94bd/respell/009cc190 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Check a one-based bank index before reading a packed or explicit validity flag.
// Leaf: ?EntryExists@CBankFile@@QBE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

bool CBankFile::EntryExists(unsigned long index) const
{
    if (!index || index >= Size)
        return false;
    if (PackedValid.GetSize())
        return PackedValid[index-1] != 0;
    return RuntimeData[index].Valid;
}

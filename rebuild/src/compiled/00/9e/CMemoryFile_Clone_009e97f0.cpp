// Create_CMemoryFile(CMemoryFile*) -- factory: new CMemoryFile(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E97F0, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x24 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CMemoryFile::CMemoryFile ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CMemoryFile) = 0x24 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x009E99C0 on it with the
// argument, returning the new object (or null). One of 18 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF386 (2026-11-24): the copy constructor ??0CMemoryFile@@QAE@ABV0@@Z (Ego_r.pdb + FableWin.pdb; landed self 0x009E99C0): the source by reference.
//   Stand-in (owner rule 2026-11-05): Clone for CMemoryFile::Clone; RTTI vtable slot ?Clone@CMemoryFile@@UBEPAVCAFile@@XZ + PDB name set (egor/fablewin).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009e97f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Clone@CMemoryFile@@UBEPAVCAFile@@XZ
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CMemoryFile.h"

CAFile* CMemoryFile::Clone() const
{
    return new CMemoryFile(*this);
}

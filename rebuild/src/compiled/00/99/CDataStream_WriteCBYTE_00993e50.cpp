// CDataOutputStream::WriteUBYTE(unsigned char value) -- write the value's one byte through the virtual Write
// Leaf: ?WriteUBYTE@CDataOutputStream@@QAEXE@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993E50: `mov eax,[ecx] ; push 1 ; lea edx,[esp+8] ; push edx ; call [eax+10h] ; ret 4`.
// Identity: Ego_r.pdb 0x00AFBE90 / FableWin.pdb 0x03082760 ?WriteUBYTE@CDataOutputStream@@QAEXE@Z, the first 1-byte writer after WriteEBOOL
//   (0x00993E30) in both PDBs' member order, as engine/CDataOutputStream.h's FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEUBYTE names it; the table
//   binds this spelling to 0x00993E50 from the landed caller 0x00AAF650.
// Header port (NF550, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local CDataStream stand-in replaced by the shared
//   engine/CDataOutputStream.h (retail polymorphic class, Write slot 4 +0x10), as the landed sibling 0x00993E30. Was
//   ?WriteCBYTE@CDataStream@@QAEXD@Z.
// Pick-any form (NF535-1 / NF540-3, as NF548's 0x004A9210): the landed 0x00996BE0 already emits this PDB name pick-any from its row-local
//   inline WriteUBYTE (its copy reads EQ here), so a strong self would add a duplicate definer (NF530-6). The body is defined inline in the
//   row and emitted pick-any through an anonymous-namespace inline_depth(0) use. DEBT: that retail compiled WriteUBYTE inline is unproven.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEUBYTE
#include "engine/CDataOutputStream.h"

inline void CDataOutputStream::WriteUBYTE(unsigned char value)
{
    Write(&value, 1);
}

namespace {
#pragma inline_depth(0)
void UseWriteUBYTE(CDataOutputStream& stream)
{
    stream.WriteUBYTE(0);
}
#pragma inline_depth()
}

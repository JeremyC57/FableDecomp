// CBankFile::GetAlignment() const -- the bank's data alignment (Alignment +0x98)
// Leaf: ?GetAlignment@CBankFile@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CBB80: mov eax,[ecx+98h] ; ret.
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the free stand-in DrawGetEnvironment replaced by the
//   shared engine/CBankFile.h: the Ego_r.pdb / FableWin.pdb declaration under FABLE_RETAIL_CBANKFILE_GETALIGNMENT_DECL with
//   FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS (the opt-ins of the landed caller 0x00A39C70 CWADFile::GetAlignment) and the header's
//   Alignment +0x98 (asserted). Defined on the real class in the PDB spelling ?GetAlignment@CBankFile@@QBEKXZ, which the table already
//   binds to this address (witness 0x00A39C70). Was ?DrawGetEnvironment@@YIHPBE@Z.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_GETALIGNMENT_DECL
#include "engine/CBankFile.h"
unsigned long CBankFile::GetAlignment() const
{
    return Alignment;
}

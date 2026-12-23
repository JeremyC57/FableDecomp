// CFader::FadeIn() -- starts to fade in, unless the fader does so already or is at its full level
// Leaf: ?FadeIn@CFader@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25E00, 21 bytes. One reference, the tail jump of 0x00C12040, on the manager's reverb fader.
// Evidence: state 1 is the one in which CFader::Update 0x00C25F40 raises the level by the fade-in step, 3 is full; the twin 0x00C25EA0 starts the fade out.
//   The former name FreeBuffer(CBankFileAsyncData*) belongs to 0x009D5410.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
// CFader here is the libpk fader of libpk/CFader.h, not the script class of that name in the PDBs.
#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"

void CFader::FadeIn()
{
    if (m_state != 3 && m_state != 1)
        m_state = 1;
}

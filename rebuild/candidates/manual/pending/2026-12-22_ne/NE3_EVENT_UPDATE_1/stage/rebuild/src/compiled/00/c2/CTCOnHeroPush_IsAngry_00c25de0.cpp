// CFader::IsTailOver() -- true once the output has been silent for the tail wait time
// Leaf: ?IsTailOver@CFader@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25DE0, 22 bytes. One caller, 0x00C12040, on the sound-event manager's reverb fader.
// Evidence: +0x3C is the time CFader::Update 0x00C25F40 adds up while the output is zero; +0x40 is what CSoundEventManager::SetReverbTailWaitTimeMS
//   0x00C11710 (LHA::CEngine slot 32) stores. The former name CTCOnHeroPush::IsAngry was a propagated label.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
// CFader here is the libpk fader of libpk/CFader.h, not the script class of that name in the PDBs.
#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"

bool CFader::IsTailOver()
{
    return m_silentTime >= m_tailWaitTime;
}

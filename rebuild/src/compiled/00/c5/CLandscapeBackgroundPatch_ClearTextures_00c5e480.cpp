// CSalThread::~CSalThread() -- the out-of-line copy of the GameCODA thread wrapper's inline destructor: the class vftable, then Close()
//   (CloseHandle on a non-null thread handle, the handle cleared)
// Leaf: ??1CSalThread@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5E480, 32 bytes, thiscall.
// Identity (T3 nf404): the vftable stored is 0x012B90EC, the one ??0CSalOutputKS 0x00C5ED90 stores for m_threadNotify (??_7CSalThread@@6B@);
//   the original GameCODA 2.10 SDK CODAApi.lib Release/SalOutputKS.obj ??1CSalThread@@UAE@XZ (32 B) is this body, relocations masked
//   (engine/CSalOutputKS.h, NF404). Libpk / GameCODA has no PDB: the name is the SDK's (one source; descriptive).
//   The landed "CLandscapeBackgroundPatch_ClearTextures" stand-in and the catalog's "CVtable_012b90ec" label were made up.
// Callees: KERNEL32 CloseHandle (IAT 0x0143FE30).
// wfb1 (2026-12-01): was a free stand-in typing the vftable address as a number; now the engine header's inline destructor.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputKS.h"

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's COMDAT.
void DestroyCSalThread(CSalThread* thread)
{
    thread->CSalThread::~CSalThread();
}

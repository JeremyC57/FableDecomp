// CReverbDspProcessor::CReverbDspProcessor() -- base constructor of every reverb DSP part: vptr, then the shared DSP kernels (created for the first user, else one more reference)
// Leaf: ??0CReverbDspProcessor@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C74420, length 37 bytes. Callee: CreateProcessor 0x00C74360. Vftable 0x012BF050.
// Name: GameCODA 2.10 CODAApi.lib (ReverbDspModule.obj): the same instructions, with ??_7CReverbDspProcessor, m_pDSP (0x0143CCDC),
//   m_iDSP_ResourceCount (0x0143CCE0) and CreateProcessor in the same places. Was the stand-in class CVtable_012bf050 (CDspObject in other rows).
// Shape: the ops pointer test reads the static, the `inc dword ptr [count]` arm is the else; both arms return
//   `this`, so VC7.1 keeps two `mov eax,esi ; pop esi ; ret` epilogues.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"

CReverbDspProcessor::CReverbDspProcessor()
{
    if (!m_pDSP)
        CreateProcessor();
    else
        ++m_iDSP_ResourceCount;
}

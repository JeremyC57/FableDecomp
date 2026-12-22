// CReverbDspProcessor::~CReverbDspProcessor() -- base destructor: drops one reference on the shared DSP kernels and frees them with the last one
// Leaf: ??1CReverbDspProcessor@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C74450, length 39 bytes (+ int3 padding). Vftable 0x012BF050.
// Callee: CReverbFns::operator delete 0x00C763D0 (a `jmp` to CodaFree 0x00C3C370).
// Name: GameCODA 2.10 CODAApi.lib (ReverbDspModule.obj): the same instructions and references. Was the stand-in class CVtable_012bf050
//   (CDspObject in other rows).
// Shape: the body of DestroyProcessor 0x00C743F0, inlined; `if (--count == 0)` folds into `dec dword ptr [g] ; jne`; the pointer is cleared after the free.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"

CReverbDspProcessor::~CReverbDspProcessor()
{
    if (--m_iDSP_ResourceCount == 0) {
        delete m_pDSP;
        m_pDSP = 0;
    }
}

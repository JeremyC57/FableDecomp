// CReverbDspProcessor -- GameCODA's reverb base class: the shared DSP kernel object and its reference count (SDK 2.10 ReverbDspModule.obj)
// Leaf: ?CreateProcessor@CReverbDspProcessor@@AAE_NXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1): CreateProcessor 0x00C74360 (138 bytes, EH-framed; this row), the constructor 0x00C74420, the destructor 0x00C74450 and the
//   scalar deleting destructor 0x00C74480 come from this one translation unit, in the order of the SDK object.
// Names: GameCODA SDK 2.10 CODAApi.lib ReverbDspModule.obj; the bodies of 0x00C74420, 0x00C74450 and 0x00C74480 equal the SDK's byte for byte. This build has an
//   EH frame in CreateProcessor that the 2.10 release build does not have.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBFNSSSE_CTOR_DECL
#include "engine/CReverbDspProcessor.h"
#include "engine/CReverbFnsSSE.h"

extern bool g_bUseSimd;                                 // 0x0143BC7C (the SDK's CSalCpuInfo::m_bHasSSE)

bool CReverbDspProcessor::CreateProcessor()             // 0x00C74360
{
    CReverbFns* dsp;
    if (g_bUseSimd)
        dsp = new CReverbFnsSSE;
    else
        dsp = new CReverbFns;
    m_pDSP = dsp;
    if (!dsp)
        return false;
    m_iDSP_ResourceCount = 1;
    return true;
}

CReverbDspProcessor::CReverbDspProcessor()              // 0x00C74420
{
    if (!m_pDSP)
        CreateProcessor();
    else
        ++m_iDSP_ResourceCount;
}

CReverbDspProcessor::~CReverbDspProcessor()             // 0x00C74450
{
    if (--m_iDSP_ResourceCount == 0) {
        delete m_pDSP;
        m_pDSP = 0;
    }
}

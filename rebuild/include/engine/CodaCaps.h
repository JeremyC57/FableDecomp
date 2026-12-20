#ifndef FABLE_CODA_CAPS_H
#define FABLE_CODA_CAPS_H
#include "engine/CODA_PlatformTypes.h"
#ifdef FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define C_CAPS_REVERB (0x00000080)
#endif
#ifdef FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define C_CAPS_EAX (0x00002000)   /* CODA.h (SDK 2.10): EAX API support (hand4c w24, row 0x00C54C10) */
#endif
struct _CSWMIXERCAPS {
 unsigned int nSamplesPerSec;
 unsigned int nMinFrameSamples;
 unsigned int nFrameStepSamples;
 unsigned int nFrameSamples;
 unsigned int ffOutputFormat;
};
struct _CVOICECAPS {
 int nVoices;
 int nFreeVoices;
 unsigned int ffCaps;
 unsigned int ffFormats;
 unsigned int nMinSamplesPerSec;
 unsigned int nMaxSamplesPerSec;
};
struct _CCAPS {
 _CVOICECAPS HW2DVoice;
 _CVOICECAPS HW3DVoice;
 _CVOICECAPS SW2DVoice;
 _CVOICECAPS SW3DVoice;
 _CSWMIXERCAPS SWMixer;
 unsigned int ffSystem;
 unsigned int ffOutputConfig;
 int nSpeakers;
 unsigned int ffSpeakers;
 int nHWAllVoices;
 int nHWFreeVoices;
 int nSWAllVoices;
 int nSWFreeVoices;
 int nHWReverbs;
 CREFTIME RefTimeTicksPerSec;
};
extern _CCAPS g_SalCaps;
#ifdef FABLE_RETAIL_SAL_DEFAULTCAPS
// Retail opt-in (CX1_CODALISTCD_1; add-only, default off): the SDK 2.10 default capability record ?SAL_DefaultCaps@@3U_CCAPS@@B
// (CODAApi.lib SalContext.obj relocation target in ~CSalContext's restore copy; native 0x012B5AD8, copied over g_SalCaps by
// CSalContext::Release 0x00C4D1F0).
extern const _CCAPS SAL_DefaultCaps;
#endif
#endif

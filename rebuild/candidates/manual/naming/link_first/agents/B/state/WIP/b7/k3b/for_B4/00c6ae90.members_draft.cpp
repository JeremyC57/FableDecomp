// CVsyncCallbackTimer_00c6ae90::~CVsyncCallbackTimer_00c6ae90() -- destroys the DSP engine at +0x28c, then its destructor and that of the reverb constants at +0x234
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C6AE90, oracle length 90 bytes. Built under /EHsc.
// Leaf: ??1CVsyncCallbackTimer_00c6ae90@@QAE@XZ
// Flags: /EHsc
// Members: GameCODA SDK 2.10 (CODAApiDbg.lib type records), the shared headers. The class still has its descriptive name here.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#include "engine/CFloatReverbDspEngine.h"

struct CVsyncCallbackTimer_00c6ae90 {
    unsigned char         _pad[0x234];
    CFloatReverbConstants m_constants;     // +0x234
    unsigned char         _pad260[0x2c];
    CFloatReverbDspEngine m_engine;        // +0x28c
    ~CVsyncCallbackTimer_00c6ae90();
};

CVsyncCallbackTimer_00c6ae90::~CVsyncCallbackTimer_00c6ae90()
{
    m_engine.Destroy();                    // 0x00C6A3D0
}

// CSoundOutput00c6afc0::CSoundOutput00c6afc0() -- builds the reverb constants at +0x234, the parameter translator at +0x260 and the DSP engine at +0x28c, and clears the two sample counts
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C6AFC0, length 143 bytes.
// Leaf: ??0CSoundOutput00c6afc0@@QAE@XZ
// Flags: /EHsc
// Members: GameCODA SDK 2.10 (CODAApiDbg.lib type records), the shared headers. The bytes are those of the SDK's CFloatReverbEngine constructor; the class still has its
//   descriptive name here.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATDIFFUSER_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#include "engine/CFloatReverbDspEngine.h"

struct CSoundRecord00c77770 {                       // 0x2c bytes
    CSoundRecord00c77770();                         // 0x00C77770
    unsigned char _body[0x2c];
};

struct CSoundOutput00c6afc0 {
    unsigned char         _pad000[0x234];
    CFloatReverbConstants m_constants;              // +0x234
    CSoundRecord00c77770  m_record;                 // +0x260
    CFloatReverbDspEngine m_engine;                 // +0x28c
    long                  m_524;                    // +0x524
    long                  m_528;                    // +0x528
    CSoundOutput00c6afc0();
};

CSoundOutput00c6afc0::CSoundOutput00c6afc0()
    : m_524(0), m_528(0)
{
}

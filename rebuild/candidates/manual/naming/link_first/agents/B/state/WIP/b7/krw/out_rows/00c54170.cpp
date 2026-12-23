// Leaf: ?ChangeCameraAngle@CEngine2@@QAEXXZ
// CEngine::ChangeCameraAngle @ 0x00c54170
// Member: the DSP engine at +0x584 is GameCODA's CFloatReverbDspEngine (SDK 2.10); the class still has its placeholder name here.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#include "engine/CFloatReverbDspEngine.h"
struct CEngine2 { char pad[4]; char m_flag; char pad2[0x584-5]; CFloatReverbDspEngine m_engine; void ChangeCameraAngle(); };
void CEngine2::ChangeCameraAngle(){ m_engine.Destroy(); m_flag=0; }

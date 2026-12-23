#ifndef FABLE_CSAL_SW_REVERB_H
#define FABLE_CSAL_SW_REVERB_H
#include "engine/CSalOpenALReverb.h"
#ifdef FABLE_RETAIL_CSALSWREVERB_MEMBERS
#include "engine/CFloatReverbEngine.h"
#include "engine/CHLRvbParams.h"
class CSalMixer;
#ifdef FABLE_RETAIL_CHLRVBPARAMS_SETTERS
float __cdecl MillibelsToAmplitude_00c53b60(long millibels);   // 0x00C53B60, this unit's copy of the SDK's mBToLinear (0x00C77700)
#endif
#endif
// The software reverb of the GameCODA library, declared for CSalPlatform::CreateReverb 0x00C3E640, which allocates 0x824 bytes for it when the
// platform has no hardware device. Names: SDK 2.10 CODAApi.lib, ??0CSalSwReverb@@QAE@XZ and ??_7CSalSwReverb@@6B@.
// Retail: constructor 0x00C54090 (base constructor 0x00C6AD70, class table 0x012B89C8, member 0x00C6AFC0 at +0x2F8). The table has the eight
// slots of CSalBaseReverb; those that differ from the base table 0x012B95C4 are declared here. The members past the base are not modelled.
class CSalSwReverb:public CSalBaseReverb {
public:
 CSalSwReverb();                                    // 0x00C54090
 virtual ~CSalSwReverb();
 virtual int Create(CSalPlatform*);                 // slot 1 0x00C547A0
 virtual void Release();                            // slot 2 0x00C54170
 virtual bool IsSoftware()const;                    // slot 3 0x00C54100
 virtual void Update(const CCodaEnvironment*);      // slot 5 0x00C54190
 virtual void Process();                            // slot 6 0x00C546E0
private:
#ifdef FABLE_RETAIL_CSALSWREVERB_MEMBERS
 // Retail opt-in (the class's own rows): members and private functions of the SDK 2.10 type record (CODAApiDbg.lib SalSwReverb.obj). There the mix
 // buffer and the input flag are the class's own; retail has them in CSalBaseReverb, so the members start at +0x220 here.
 bool Initialize();                                 // 0x00C54510
 void SetLevel(const int iLevel) { if (m_params.iLevel != iLevel) { m_params.iLevel = iLevel; m_reverbParams.SetLevel(iLevel); } }
 void SetLevelHF(const int iLevelHF) { if (m_params.iLevelHF != iLevelHF) { m_params.iLevelHF = iLevelHF; m_reverbParams.SetLevelHF(iLevelHF); } }
 void SetLevelLF(const int iLevelLF) { if (m_params.iLevelLF != iLevelLF) { m_params.iLevelLF = iLevelLF; m_reverbParams.SetLevelLF(iLevelLF); } }
#ifdef FABLE_RETAIL_CHLRVBPARAMS_SETTERS
 void SetDecayTime(const float v) { if (m_params.fDecayTime != v) { m_params.fDecayTime = v; m_reverbParams.SetDecayTime(v); } }
 void SetDecayHFRatio(const float v) { if (m_params.fDecayHFRatio != v) { m_params.fDecayHFRatio = v; m_reverbParams.SetDecayHFRatio(v); } }
 void SetDecayLFRatio(const float v) { if (m_params.fDecayLFRatio != v) { m_params.fDecayLFRatio = v; m_reverbParams.SetDecayLFRatio(v); } }
 void SetReflectionsDelay(const float v) { if (m_params.fReflectionsDelay != v) { m_params.fReflectionsDelay = v; m_reverbParams.SetReflectionsDelay(v); } }
 void SetReverbDelay(const float v) { if (m_params.fReverbDelay != v) { m_params.fReverbDelay = v; m_reverbParams.SetReverbDelay(v); } }
 void SetSize(const float v) { if (m_params.fSize != v) { m_params.fSize = v; m_reverbParams.SetSize(v); } }
 void SetDiffusion(const float v) { if (m_params.fDiffusion != v) { m_params.fDiffusion = v; m_reverbParams.SetDiffusion(v); } }
 void SetDensity(const float v) { if (m_params.fDensity != v) { m_params.fDensity = v; m_reverbParams.SetDensity(v); } }
 void SetEchoTime(const float v) { if (m_params.fEchoTime != v) { m_params.fEchoTime = v; m_reverbParams.SetEchoTime(v); } }
 void SetEchoDepth(const float v) { if (m_params.fEchoDepth != v) { m_params.fEchoDepth = v; m_reverbParams.SetEchoDepth(v); } }
 void SetModulationTime(const float v) { if (m_params.fModulationTime != v) { m_params.fModulationTime = v; m_reverbParams.SetModulationTime(v); } }
 void SetModulationDepth(const float v) { if (m_params.fModulationDepth != v) { m_params.fModulationDepth = v; m_reverbParams.SetModulationDepth(v); } }
 void SetReflectionsLevel(const int v) { if (m_params.iReflections != v) { m_params.iReflections = v; m_reverbParams.SetReflectionsGain(MillibelsToAmplitude_00c53b60(v)); } }
 void SetReverbLevel(const int v) { if (m_params.iReverb != v) { m_params.iReverb = v; m_reverbParams.SetReverbGain(MillibelsToAmplitude_00c53b60(v)); } }
 void SetLFReference(const CUINT32 v) { if (m_params.uiLFReference != v) { m_params.uiLFReference = v; m_reverbParams.SetLFReference((float)v); } }
 void SetHFReference(const CUINT32 v) { m_reverbParams.SetHFReference((float)v); }
#endif
 void SetReflectionsPan(const CVECTOR* pvPan);      // 0x00C53D50
 void SetReverbPan(const CVECTOR* pvPan);           // 0x00C53E40
 CSalMixer* m_pSystemMixer;                         // +0x220
 CENVIRONMENT m_params;                             // +0x224
 CHLRvbParams m_reverbParams;                       // +0x290
 CFloatReverbEngine m_reverbEngine;                 // +0x2f8
#else
 unsigned char Opaque220[0x824-0x220];
#endif
};
FABLE_STATIC_ASSERT(sizeof(CSalSwReverb)==0x824);
#endif

#ifndef FABLE_CSALCPUINFO_H
#define FABLE_CSALCPUINFO_H
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
// SDK SalCpuInfo CodeView and release relocations; native globals143bc78/7a/7d.
class CSalCpuInfo {
public:
 CSalCpuInfo(){if(!m_bInitialized)Initialize();}
#ifdef FABLE_RETAIL_SAL_FRAME_FLOAT_TO_INT_PASS29
 static bool HasSSE(){return m_bHasSSE;}
#endif
 static bool HasMMX(){return m_bHasMMX;}
 static bool HasSSE2(){return m_bHasSSE2;}
private:
 static void Initialize();
 static bool m_bInitialized,m_bHasMMX,m_bHasSSE2;
#ifdef FABLE_RETAIL_SAL_FRAME_FLOAT_TO_INT_PASS29
 static bool m_bHasSSE;
#endif
#ifdef FABLE_RETAIL_CSALCPUINFO_DATA
 // Retail opt-in (row 0x00C52E40, default off): the other static data of the class, SDK 2.10 SalCpuInfo.obj, in the order of its block: Fable.exe 0x0143BC30..0x0143BC7F.
 static char m_name[48];                                                    // 0x0143BC30
 static const char* m_maker;                                                // 0x0143BC60
 static const char* m_model;                                                // 0x0143BC64
 static unsigned int m_features,m_speed,m_l2CacheSize,m_logicalProcessors;  // 0x0143BC68, 6C, 70, 74
 static bool m_bHasCMOV,m_bHasFXSR,m_bHasFPU,m_bHas3DNow;                   // 0x0143BC79, 7B, 7E, 7F
#endif
};
#endif
#endif

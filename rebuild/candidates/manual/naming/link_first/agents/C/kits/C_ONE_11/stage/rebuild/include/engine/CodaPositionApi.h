#ifndef FABLE_CODA_POSITION_API_H
#define FABLE_CODA_POSITION_API_H
#include "rebuild_abi.h"
#include "engine/CodaEnvironment.h"
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
#include "engine/CodaProcessingTypes.h"
#endif
#include "engine/CodaSourceTypes.h"
// GameCODA 2.10 public C API. The handle refers to an existing CODA source.
extern "C" void FABLE_STDCALL CODA_3DSourceSetPosition(CHANDLE source, const CVECTOR* position);
#ifdef FABLE_RETAIL_CCODA3DSOURCE_SETTERS
// Opt-in (rows 0x00C34050 / 0x00C34180): guarded so that the other includers' compiler label numbers stay as landed.
extern "C" void FABLE_STDCALL CODA_3DSourceSetMaxDistance(CHANDLE source, float maxDistance);                        // 0x00C34050
extern "C" void FABLE_STDCALL CODA_3DSourceSetConeAngles(CHANDLE source, unsigned int inner, unsigned int outer);   // 0x00C34180
#endif
extern "C" void FABLE_STDCALL CODA_Commit();
#ifdef FABLE_RETAIL_CODA_LISTENER_API_ONE
// Opt-in (rows 0x00C1C280, 0x00C271F0 and the functions themselves): more functions of the SDK 2.10 C API (CODA.h).
extern "C" void FABLE_STDCALL CODA_ListenerSetPosition(CHANDLE hListener, const CVECTOR* pvPosition);                         // 0x00C338C0
extern "C" void FABLE_STDCALL CODA_ListenerSetOrientation(CHANDLE hListener, const CVECTOR* pvFront, const CVECTOR* pvTop);   // 0x00C33920
extern "C" void FABLE_STDCALL CODA_3DSourceSetDistanceCallback(CHANDLE hSource, float (FABLE_STDCALL *pfnCallback)(void*, void*, float, unsigned int), unsigned int nData);   // 0x00C33F20
extern "C" void FABLE_STDCALL CODA_SourceSetPitch(CHANDLE hSource, float fPitch);                                            // 0x00C35B10
extern "C" void FABLE_STDCALL CODA_2DSourceSetPan(CHANDLE hSource, float fPan);                                              // 0x00C35F20
#endif
#ifdef FABLE_RETAIL_CODA_SOURCE_API
// Retail opt-in (rows 0x00C35AF0, 0x00C35B30, 0x00C35C30, 0x00C35C50 and their callers; default off): functions of the same C API that work on a source.
extern "C" void FABLE_STDCALL CODA_SourceSetGain(CHANDLE hSource, float fGain);                                  // 0x00C35AF0
extern "C" void FABLE_STDCALL CODA_SourceSetLevelEnvelope(CHANDLE hSource, const _CLEVELENVELOPE* pcEnvelope);   // 0x00C35B30
extern "C" void FABLE_STDCALL CODA_SourceStop(CHANDLE hSource, __int64 rtStop);                                  // 0x00C35C30
extern "C" void FABLE_STDCALL CODA_SourceReleaseEnvelopes(CHANDLE hSource, __int64 rtRelease);                   // 0x00C35C50
#endif
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
extern "C" int FABLE_STDCALL CODA_SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation);
#endif
#ifdef FABLE_RETAIL_CODA_API
// Retail opt-in (GEN_SDK_3; default off): the other functions of the SDK 2.10 C API (CODA.h) that the game calls. The handles are pointers to the library's objects.
#include "engine/CodaProcessingTypes.h"
struct _CCAPS;
struct _CRESOURCEDESC;
struct CPLATFORMDESC;
extern "C" CHANDLE FABLE_STDCALL CODA_Create(const _CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform);  // 0x00C334D0
extern "C" void FABLE_STDCALL CODA_DebugSetMessages(unsigned int ffMessages);                                  // 0x00C333E0
extern "C" void FABLE_STDCALL CODA_GetCaps(_CCAPS* pCaps);                                                     // 0x00C33400
extern "C" void FABLE_STDCALL CODA_GetPlatformDefaults(CPLATFORMDESC* pPlatform);                              // 0x00C33470
extern "C" void FABLE_STDCALL CODA_GetOutputConfig(COUTPUTCONFIG* pConfig, int* pSpeakerSeparation);           // 0x00C33590
extern "C" void FABLE_STDCALL CODA_SetCoordinateSystem(CCOORDINATES coords);                                   // 0x00C33600
extern "C" void FABLE_STDCALL CODA_SetMacroFXFactor(float fFactor);                                            // 0x00C33670
extern "C" void FABLE_STDCALL CODA_Process();                                                                  // 0x00C336A0
extern "C" void FABLE_STDCALL CODA_SetHeadroom(int nBits);                                                     // 0x00C336F0
extern "C" void FABLE_STDCALL CODA_HRTFFull();                                                                 // 0x00C33770
extern "C" CHANDLE FABLE_STDCALL CODA_ListenerCreate();                                                        // 0x00C33810
extern "C" void FABLE_STDCALL CODA_ListenerRelease(CHANDLE hListener);                                         // 0x00C33820
extern "C" CHANDLE FABLE_STDCALL CODA_3DSourceCreate(unsigned int ffCaps);                                     // 0x00C33DC0
extern "C" void FABLE_STDCALL CODA_SourceRelease(CHANDLE hSource);                                             // 0x00C35980
extern "C" CBOOL FABLE_STDCALL CODA_SourceSetBuffer(CHANDLE hSource, CHANDLE hBuffer);                         // 0x00C35990
extern "C" CHANDLE FABLE_STDCALL CODA_2DSourceCreate(unsigned int ffCaps);                                     // 0x00C35EC0
#endif
#endif

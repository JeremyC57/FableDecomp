# ed4.py: second set of opt-in declarations of the CODA kit (run once)
import os
os.chdir(os.environ['W']+'/rebuild/include/engine')
def sub(f,a,b):
    t=open(f,encoding='utf-8',newline='').read(); assert t.count(a)==1,(f,a,t.count(a)); nl='\r\n' if '\r\n' in t else '\n'
    open(f,'w',encoding='utf-8',newline='').write(t.replace(a,b.replace('\n',nl)))
sub('CodaProcessingTypes.h','CHRTFMODE;','''CHRTFMODE;
#if defined(FABLE_RETAIL_CODA_API) || defined(FABLE_RETAIL_CCODACONTEXT_SETTINGS)
typedef enum { C_COORDS_LHS, C_COORDS_RHS } CCOORDINATES;   // CODA.h (SDK 2.10)
#endif''')
t=open('CCodaContext.h',encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
a='#ifdef FABLE_RETAIL_CCODACONTEXT_SETTINGS'+nl+'typedef enum { C_COORDS_LHS, C_COORDS_RHS } CCOORDINATES;   // CODA.h (SDK 2.10)'+nl+'#endif'+nl
assert t.count(a)==1; t=t.replace(a,'')
a='#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG'+nl+'#include "engine/CodaProcessingTypes.h"'
assert t.count(a)==1; t=t.replace(a,'#if defined(FABLE_RETAIL_CODA_OUTPUT_CONFIG) || defined(FABLE_RETAIL_CCODACONTEXT_SETTINGS)'+nl+'#include "engine/CodaProcessingTypes.h"')
open('CCodaContext.h','w',encoding='utf-8',newline='').write(t)
t=open('CodaPositionApi.h',encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
assert t.count('FABLE_RETAIL_CODA_API')==0
i=t.rindex('#endif'); add='''#ifdef FABLE_RETAIL_CODA_API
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
'''.replace('\n',nl)
open('CodaPositionApi.h','w',encoding='utf-8',newline='').write(t[:i]+add+t[i:])

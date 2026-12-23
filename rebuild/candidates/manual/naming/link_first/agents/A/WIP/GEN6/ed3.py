# ed3.py: the edits of GEN_SDK_3 (run once on a clean text; asserts that every anchor is there once)
import sys,os,re
os.chdir(os.environ['W']+'/rebuild')
def ed(f,*p):
    t=open(f,encoding='utf-8').read()
    for a,b in p: assert t.count(a)==1,(f,a[:80],t.count(a)); t=t.replace(a,b)
    open(f,'w',encoding='utf-8').write(t)
ed('include/engine/CSalPlatform.h',(''' CREFTIME GetReferenceTime(){_LARGE_INTEGER time;''',''' #ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
 // Retail opt-in (GEN_SDK_3, rows 0x00C336F0 and 0x00C4D340; default off): SDK 2.10 ?SetHeadroom@CSalPlatform@@QAEXH@Z (SalContext.obj and
 // ApiGlobal.obj, pick-any: inline in the SDK header; retail has no copy of its own). Retail tests the output stream (+0x180), the SDK the mixer.
 void SetHeadroom(int headroom){if(m_pHw)m_pHw->SetHeadroom(headroom);if(m_pOutputStream)m_pMixer->SetHeadroom(headroom);}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE
 // Retail opt-in (GEN_SDK_3, rows 0x00C3FD20 and 0x00C3EC30; default off, declarations only; needs FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23):
 // SDK 2.10 ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z and ?CreateHw@ (private; an int in the SDK, a bool in this fork, as CreateSw).
 int Create(const CRESOURCEDESC*,const CPLATFORMDESC*);
private:
 bool CreateHw(const CRESOURCEDESC*,const CPLATFORMDESC*);
public:
#endif
 CREFTIME GetReferenceTime(){_LARGE_INTEGER time;'''.replace(''' #ifdef''','''#ifdef''',1)))
ed('include/engine/CSalPlatform.h',('''// Original Windows SDK union and API; no windows.h dependency.''','''#ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM   // the inline member uses both classes
#include "engine/CSalOpenAL.h"
#include "engine/CSalMixer.h"
#endif
// Original Windows SDK union and API; no windows.h dependency.'''))
ed('include/engine/CSalMixer.h',(''' virtual void Reset();virtual void MixFrameClear();
 virtual void MixFrame(const float*,int*);''','''#ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
 // Retail opt-in (GEN_SDK_3; default off): SDK 2.10 ?SetHeadroom@CSalMixer@@QAEXI@Z (pick-any: inline in the SDK header).
 void SetHeadroom(unsigned int headroomBits){m_headroomBits=headroomBits;Reset();}
#endif
 virtual void Reset();virtual void MixFrameClear();
 virtual void MixFrame(const float*,int*);'''))
ed('include/engine/CodaPlatformDesc.h',('''COUTPUTDEVICE SWOutputDevice;};
''','''COUTPUTDEVICE SWOutputDevice;};
#ifdef FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
// Retail opt-in (GEN_SDK_3; default off): SDK 2.10 CODAApi.lib SALApiWin32.obj _SAL_GetPlatformDefaults, retail 0x00C3E260.
extern "C" void __cdecl SAL_GetPlatformDefaults(CPLATFORMDESC* pPlatform);
#endif
'''))
ed('include/engine/CCodaContext.h',('''#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
    bool SetOutputConfig(''','''#ifdef FABLE_RETAIL_CCODACONTEXT_LISTENERS
    // Retail opt-in (GEN_SDK_3, rows 0x00C3DCD0, 0x00C3D660; default off): SDK 2.10 ?CreateListener@ and ?ReleaseListener@CCodaContext@@ (CodaContext.obj).
    CCodaListener* CreateListener();
    void ReleaseListener(CCodaListener* pListener);
#endif
#ifdef FABLE_RETAIL_CCODACONTEXT_SETTINGS
    // Retail opt-in (GEN_SDK_3, rows 0x00C3D310, 0x00C3D3E0; default off): SDK 2.10 ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z and
    // ?SetMacroFxFactor@CCodaContext@@QAEXM@Z (CodaContext.obj). The arguments of the enumeration: 0 C_COORDS_LHS, 1 C_COORDS_RHS (CODA.h).
    void SetCoords(CCOORDINATES coords);
    void SetMacroFxFactor(float fFactor);
#endif
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
    bool SetOutputConfig('''),('''class CSalPlatform;
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
class CCodaSource;''','''#ifdef FABLE_RETAIL_CCODACONTEXT_SETTINGS
typedef enum { C_COORDS_LHS, C_COORDS_RHS } CCOORDINATES;   // CODA.h (SDK 2.10)
#endif
class CSalPlatform;
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
class CCodaSource;'''))

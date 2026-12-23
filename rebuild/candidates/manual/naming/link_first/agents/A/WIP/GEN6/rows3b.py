# rows3b.py: GEN_SDK_3, the C API rows, the output-configuration rows (account B's drafts) and the callers
import os,re,glob,subprocess
os.chdir(os.environ['W']+'/rebuild'); C='src/compiled/'
def path(a): r=glob.glob(C+'*/*/*_%s.cpp'%a); assert len(r)==1,(a,r); return r[0]
def w(a,t): open(path(a),'w',encoding='utf-8').write(t)
f='include/engine/CSalPlatform.h'; t=open(f,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
if 'GETOUTPUTCONFIG' not in t:
    a='#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG'+nl+' int SetOutputConfig('; assert t.count(a)==1
    t=t.replace(a,('#ifdef FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG\n // Retail opt-in (rows 0x00C3EA60, 0x00C3EA80; default off): SDK 2.10 ?GetOutputConfig@CSalPlatform@@QAE?AW4COUTPUTCONFIG@@XZ and\n // ?GetSpeakerSeparation@CSalPlatform@@QBEHXZ (SalPlatform.obj).\n COUTPUTCONFIG GetOutputConfig();\n int GetSpeakerSeparation() const;\n#endif\n').replace('\n',nl)+a)
    i=t.index('class CSalPlatform'); i=t.rindex(nl,0,i)+len(nl) if False else i
    m=re.search(r'#define FABLE_CSALPLATFORM_H\s*?\r?\n|#define FABLE_CSAL_PLATFORM_H\s*?\r?\n',t); assert m,'guard'
    t=t[:m.end()]+('#ifdef FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG\n#include "engine/CodaProcessingTypes.h"\n#endif\n').replace('\n',nl)+t[m.end():]
    open(f,'w',encoding='utf-8',newline='').write(t)
SDK='GameCODA 2.10 SDK CODAApi.lib'
CTX='#define FABLE_RETAIL_CODA_API\n#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE\n'
INC='#include "engine/CCodaContext.h"\n#include "engine/CodaPositionApi.h"\n\n'
def thunk(a,ln,title,sym,obj,callee,body,extra='',who=''):
    w(a,f'''// {title}
// Leaf: {sym}
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ln}
// Name: {SDK}, {obj} {sym} (one source): {callee}{who}
{CTX}{extra}{INC}{body}''')
thunk('00c33600','10 bytes: `mov ecx,offset CODA ; jmp`.','CODA_SetCoordinateSystem(CCOORDINATES coords) -- the API entry for CCodaContext::SetCoords','_CODA_SetCoordinateSystem@4','ApiGlobal.obj','the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and\n//   ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z 0x00C3D310.','''extern "C" void FABLE_STDCALL CODA_SetCoordinateSystem(CCOORDINATES coords)
{
    CODA.SetCoords(coords);
}
''','#define FABLE_RETAIL_CCODACONTEXT_SETTINGS\n',' Its caller is CAudioResources::CAudioResources 0x00C1C700, with 0 (C_COORDS_LHS).')
thunk('00c33670','10 bytes: `mov ecx,offset CODA ; jmp`.','CODA_SetMacroFXFactor(float fFactor) -- the API entry for CCodaContext::SetMacroFxFactor','_CODA_SetMacroFXFactor@4','ApiGlobal.obj','the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and\n//   ?SetMacroFxFactor@CCodaContext@@QAEXM@Z 0x00C3D3E0.','''extern "C" void FABLE_STDCALL CODA_SetMacroFXFactor(float fFactor)
{
    CODA.SetMacroFxFactor(fFactor);
}
''','#define FABLE_RETAIL_CCODACONTEXT_SETTINGS\n',' Its caller is CAudioResources::CAudioResources 0x00C1C700, with 0.0f.')
thunk('00c33810','10 bytes: `mov ecx,offset CODA ; jmp`.','CODA_ListenerCreate() -- the API entry for CCodaContext::CreateListener','_CODA_ListenerCreate@0','ApiListener.obj','the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and\n//   ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ 0x00C3DCD0.','''extern "C" CHANDLE FABLE_STDCALL CODA_ListenerCreate()
{
    return CODA.CreateListener();
}
''','#define FABLE_RETAIL_CCODACONTEXT_LISTENERS\n',' Its caller is CAudioResources::CAudioResources 0x00C1C700.')
thunk('00c33820','10 bytes: `mov ecx,offset CODA ; jmp`.','CODA_ListenerRelease(CHANDLE hListener) -- the API entry for CCodaContext::ReleaseListener','_CODA_ListenerRelease@4','ApiListener.obj','the same tail call on ?CODA@@3VCCodaContext@@A 0x0143BB58 and\n//   ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z 0x00C3D660; the SDK first asks the handle for its kind (IsListener), a query the game\'s\n//   library does not have (its class tables lack the slot).','''extern "C" void FABLE_STDCALL CODA_ListenerRelease(CHANDLE hListener)
{
    CODA.ReleaseListener((CCodaListener*)hListener);
}
''','#define FABLE_RETAIL_CCODACONTEXT_LISTENERS\n',' Its caller is CAudioResources::~CAudioResources 0x00C1C230.')
thunk('00c35980','10 bytes: `mov ecx,offset CODA ; jmp`.','CODA_SourceRelease(CHANDLE hSource) -- the API entry for CCodaContext::ReleaseSource','_CODA_SourceRelease@4','ApiSource.obj','the same tail call on ?CODA@@3VCCodaContext@@A 0x0143BB58 and\n//   ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z 0x00C3D610; the SDK first asks the handle for its kind (IsSource), a query the game\'s\n//   library does not have (its class tables lack the slot).','''extern "C" void FABLE_STDCALL CODA_SourceRelease(CHANDLE hSource)
{
    CODA.ReleaseSource((CCodaSource*)hSource);
}
''','#define FABLE_RETAIL_CCODACONTEXT_CREATE3D\n',' Its callers are the sound players 0x00C27A60 and 0x00C49650.')
w('00c336a0',f'''// CODA_Process() -- the API entry for CCodaContext::Process
// Leaf: _CODA_Process@0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C336A0, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: {SDK}, ApiGlobal.obj _CODA_Process@0 (one source): the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and ?Process@CCodaContext@@QAEXXZ
//   0x00C3D470. Its caller is the sound thread's step 0x00C1C110.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_Process()
{{
    CODA.Process();
}}
''')
w('00c336f0',f'''// CODA_SetHeadroom(int nBits) -- hand the headroom to the hardware layer, when there is one, and to the mixer, when the software layer has an output stream
// Leaf: _CODA_SetHeadroom@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C336F0, 57 bytes, __stdcall `ret 4`. Its caller is CAudioResources::SetHeadroomBits 0x00C1BED0.
// Name: {SDK}, ApiGlobal.obj _CODA_SetHeadroom@4 (one source): CSalPlatform::SetHeadroom, expanded in line, on the platform of CODA
//   0x0143BB58 (m_pSal, +4). The SDK's version tests the mixer pointer, the game's the output stream, as in CSalContext::Create 0x00C4D340.
// Slots: 7 of the hardware layer (SetHeadroom), 1 of the mixer (Reset).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SetHeadroom(int nBits)
{{
    CODA.GetSal().SetHeadroom(nBits);
}}
''')
def src(a,n,nn,mask,maskc,ln,fn,ret):
    w(a,f'''// CODA_{n}SourceCreate(unsigned int ffCaps) -- check the capability flags of a {n} source (error -3 for an unknown bit, for C_CAPS 0x2000 with 0x80 and for 0x2000 with 0x1000), then create it
// Leaf: _CODA_{n}SourceCreate@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, {ln} bytes, __stdcall `ret 4`.
// Name: {SDK}, Api{n}Source.obj _CODA_{n}SourceCreate@4 (one source): the same tests and calls on ?CODA@@3VCCodaContext@@A 0x0143BB58:
//   ?SetError@CCodaContext@@QAEXH@Z 0x00C3D090 and {fn}.
// Shape: `ffCaps & 0x2000` is computed once into esi and used again by the third test; bit 7 is tested as `test bl,bl ; jns`.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" CHANDLE FABLE_STDCALL CODA_{n}SourceCreate(unsigned int ffCaps)
{{
    if (ffCaps & {mask})
        CODA.SetError(-3);
    if ((ffCaps & 0x2000) && (ffCaps & 0x80))
        CODA.SetError(-3);
    if ((ffCaps & 0x2000) && (ffCaps & 0x1000))
        CODA.SetError(-3);
    return CODA.Create{n}Source(ffCaps);
}}
''')
def ln(a):
    import sys; sys.path[:0]=[os.environ['L']]; import pe
    return pe.fn(int(a,16))
src('00c33dc0','3D','',"0xFE0FC000",'',89,'?Create3DSource@CCodaContext@@QAEPAVCCoda3DSource@@I@Z 0x00C3DB80','')
src('00c35ec0','2D','',"0xFFF8C000",'',89,'?Create2DSource@CCodaContext@@QAEPAVCCoda2DSource@@I@Z 0x00C3DA60','')
w('00c33770',re.sub(r'\?InitTimerGlobals@@YAXXZ','_CODA_HRTFFull@0',open(path('00c33770'),encoding='utf-8').read()))
# account B's drafts
H='rebuild/candidates/manual/naming/link_first/agents/B/handover/CODA_OUTPUTCONFIG/'
for a in '00c33590 00c3ea60 00c3ea80 00c59960 00c599c0'.split():
    w(a,subprocess.run(['git','show','origin/FullDecomp:'+H+a+'.cpp'],capture_output=True,check=True,cwd=os.environ['W']).stdout.decode())
t=open(path('00c33590'),encoding='utf-8').read(); t=t.replace('#define FABLE_RETAIL_CODA_OUTPUT_CONFIG\n','#define FABLE_RETAIL_CODA_API\n',1); w('00c33590',t)
t=open(path('00c599c0'),encoding='utf-8').read(); w('00c599c0',t.replace('57.29578f','57.295776f'))   # the literal of the landed text: the exe has 42652EE0

# rows3e.py: GEN_SDK_3, the last rows and the callers of the C API
import os; exec(open(os.environ['L']+'/rows3d.py').read().split('# ---- g_SalCaps')[0])
A='#define FABLE_RETAIL_CODA_API\n'; AI='#include "engine/CodaPositionApi.h"   // the CODA C API\n'
def top(t,x): import re; i=re.search(r'^[^/\n]',t,re.M).start(); return t[:i]+x+t[i:]
def w(a,t): open(path(a),'w',encoding='utf-8').write(t)
ed('00c43a10',('extern unsigned long g_audioDirtyFlags;             // 0x0143BBFC\n\n',''),('m_dirtyFlags |= g_audioDirtyFlags;','m_dirtyFlags |= CODA.GetUpdate();'),('global g_audioDirtyFlags 0x0143BBFC','CODA.m_ffUpdate 0x0143BB58 + 0xA4'),
   ('#include "engine/CCodaSource.h"\n','#include "engine/CCodaSource.h"\n'+INC),before='#define FABLE_RETAIL_CSALSW_UPDATE_PASS30\n',add=P+'#define FABLE_RETAIL_CCODACONTEXT_GETUPDATE\n')
w('00c33770','''// CODA_HRTFFull() -- the GameCODA call that links the full HRTF filter set into the title: sets the HRTF mode and points both filter libraries, speakers and headphones, at the filter table
// Leaf: _CODA_HRTFFull@0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33770, 26 bytes, `ret`. Its caller is CreateCodaContext 0x00C1C1A0.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiHrtfFullHQ.obj (one source). Its four functions _CODA_HRTFFull@0, _CODA_HRTFFullHighQuality@0, _CODA_HRTFHorizontal@0
//   and _CODA_HRTFHorizontalHighQuality@0 all set g_HRTFMode = 1, g_pFilterLib and g_pFilterLibHeadphones. Retail keeps one;
//   the first fits best because the stored mode is HRTF_FULL (1). No PDB has any of them.
// Data: three separate C globals of Filter3d.obj (0x0143BC18, 0x0143BC1C, 0x0143BC20) and the table 0x01443000 (_PDATA). The SDK object has
//   one table per library (filter44, filter44h); retail stores one address twice.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_HRTFFull()
{
    g_HRTFMode = HRTF_FULL;
    g_pFilterLib = filter44;
    g_pFilterLibHeadphones = filter44;
}
''')
w('00c35990','''// CODA_SourceSetBuffer(CHANDLE hSource, CHANDLE hBuffer) -- give a source its buffer, or none: refuses (error -6, returns 0) a remote buffer that is locked and still in use
// Leaf: _CODA_SourceSetBuffer@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35990, 79 bytes, __stdcall `ret 8`. Its caller is 0x00C271F0 (call at 0x00C274BE).
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiSource.obj _CODA_SourceSetBuffer@8 (one source): the same test of bits 2 and 3 of the buffer's word +0x2C and of its
//   word +0x0C, the same error -6 through ?SetError@CCodaContext@@QAEXH@Z 0x00C3D090 on ?CODA@@3VCCodaContext@@A 0x0143BB58, the same call of
//   ?SetBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@@Z 0x00C43E20. The SDK first asks both handles for their kind, a query the game's library does not have.
// Shape: a null buffer skips the checks (the setter gets `xor esi,esi`); the flag bits come through inline
//   `(m_flags >> n) & 1` accessors (`mov edx,eax ; shr edx,2 ; test dl,1` -- 1-bit fields give `test al,4`);
//   `set ? 1 : 0` gives the `neg al ; sbb ; neg` tail. The checked local is assigned in both arms of the
//   if/else, which gives retail's fall-through null arm with the checks moved to the end.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#include "engine/CCodaContext.h"   // CODA 0x0143BB58
#include "engine/CCodaSource.h"
#include "engine/CodaPositionApi.h"

struct CBufferState {                        // the words of a CSalBuffer that the check reads
    unsigned char _pad00[0x0c];
    long          m_uiRefCount;              // +0x0C
    unsigned char _pad10[0x2c - 0x10];
    unsigned long m_flags;                   // +0x2C
    bool IsRemote() const { return (m_flags >> 2) & 1; }
    bool IsLocked() const { return (m_flags >> 3) & 1; }
};

extern "C" CBOOL FABLE_STDCALL CODA_SourceSetBuffer(CHANDLE hSource, CHANDLE hBuffer)
{
    CBufferState* checked;
    if (hBuffer == 0) {
        checked = 0;
    } else {
        checked = (CBufferState*)hBuffer;
        if (checked->IsRemote() && checked->IsLocked() && checked->m_uiRefCount) {
            CODA.SetError(-6);
            return 0;
        }
    }
    return ((CCodaSource*)hSource)->SetBuffer((CSalBuffer*)checked) ? 1 : 0;
}
''')
w('00c1c1a0','''// CreateCodaContext(void* hWnd, unsigned long) -- start the GameCODA library: the full HRTF filters, the default platform description with a mixer frame of 80 ms, no hardware acceleration asked for and the window hWnd; returns the context or 0
// Leaf: ?CreateCodaContext@@YIPAXPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C1A0, 100 bytes, a __fastcall free function (plain `ret`; edx is not read). Its only caller is the sound
//   system's factory 0x00C096E0, which passes two words of its setup and builds the sound system when the result is not 0.
// Name: descriptive (libpk has no PDB and no RTTI): what the body does, which is to call CODA_Create. Was StartTimer, and LookupSteeringWorldEntry
//   in the caller; the calls and the two records show neither a timer nor an entry.
// Callees (GameCODA 2.10 SDK names): CODA_HRTFFull 0x00C33770, CODA_GetCaps 0x00C33400, CODA_GetPlatformDefaults 0x00C33470, CODA_DebugSetMessages
//   0x00C333E0, CODA_Create 0x00C334D0.
// Shape: bDisableHWAcceleration is stored before CODA_GetPlatformDefaults fills the record, which then clears it again (retail's own order).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CodaPlatformDesc.h"
#include "engine/CodaCaps.h"
#include "engine/CodaPositionApi.h"

CHANDLE __fastcall CreateCodaContext(void* hWnd, unsigned long)
{
    CODA_HRTFFull();
    _CCAPS caps;
    CODA_GetCaps(&caps);
    CPLATFORMDESC platform;
    platform.bDisableHWAcceleration = 1;
    CODA_GetPlatformDefaults(&platform);
    platform.nSWMixFrameSamples = caps.SWMixer.nSamplesPerSec * 80 / 1000;
    platform.hWnd = hWnd;
    CODA_DebugSetMessages(0);
    return CODA_Create(0, &platform);
}
''')
ed('00c096e0',('CSteeringWorldEntry* __fastcall LookupSteeringWorldEntry(void* worldKey, void* entryKey);   // 0x00C1C1A0','void* __fastcall CreateCodaContext(void* hWnd, unsigned long);   // 0x00C1C1A0'),
   ('LookupSteeringWorldEntry(setup->Long24, setup->Long2C)','(CSteeringWorldEntry*)CreateCodaContext(setup->Long24, (unsigned long)setup->Long2C)'),
   ('the __fastcall lookup 0x00C1C1A0 taking','CreateCodaContext 0x00C1C1A0 (__fastcall) taking'),
   ('its landed spelling LookupSteeringWorldEntry / CSteeringWorldEntry is the earlier landing\'s,\n//   kept here)','the result is the CODA context, still handed on as a CSteeringWorldEntry*)'))
t=ed('00c1c700',('void __stdcall QueryDevice(long* type, long* detail);        // 0x00C33590\nvoid __stdcall SetStreamFlags(long flags);                   // 0x00C33600\nvoid __stdcall GetDefaultSettings(CDefaultSettings* out);    // 0x00C33400\n#define FABLE_RETAIL_CODA_OUTPUT_CONFIG\n#include "engine/CodaPositionApi.h"                 // 0x00C335C0\nvoid __stdcall SetCallback(void* callback);                  // 0x00C33670\nvoid* __stdcall CreateVoice();                               // 0x00C33810\n',
    '#define FABLE_RETAIL_CODA_API\n#define FABLE_RETAIL_CODA_OUTPUT_CONFIG\n#include "engine/CodaCaps.h"\n#include "engine/CodaPositionApi.h"   // the CODA C API\n'),
   ('struct CDefaultSettings {\n    unsigned long Words[0x28];              // 0xA0 bytes\n};\n\n',''),
   ('''    long type, detail;
    QueryDevice(&type, &detail);
    if (type == 1 || type == 2 || type == 4)
''','''    COUTPUTCONFIG config;
    int speakerSeparation;
    CODA_GetOutputConfig(&config, &speakerSeparation);
    if (config == C_OUTPUT_HEADPHONES || config == C_OUTPUT_MONO || config == C_OUTPUT_STEREO)
'''),
   ('''    SetStreamFlags(0);
    CDefaultSettings settings;
    GetDefaultSettings(&settings);
    GetDefaultSettings(&settings);
''','''    CODA_SetCoordinateSystem(C_COORDS_LHS);
    _CCAPS caps;
    CODA_GetCaps(&caps);
    CODA_GetCaps(&caps);
'''),('SetCallback(0);','CODA_SetMacroFXFactor(0.0f);'),('m_pVoice = CreateVoice();','m_pVoice = CODA_ListenerCreate();'))
import re
t=re.sub(r'// Callees \(the library\'s.*?\n(?=// Shape)','''// Callees (GameCODA 2.10 SDK names): CODA_GetOutputConfig 0x00C33590, CODA_SetCoordinateSystem 0x00C33600 (0), CODA_GetCaps 0x00C33400 (twice into the
//   same block), CODA_SetOutputConfig 0x00C335C0 (1, 0), CODA_SetMacroFXFactor 0x00C33670 (0.0f), CODA_ListenerCreate 0x00C33810, then the no-op member
//   0x00C1C220.
''',t,flags=re.S); t=t.replace('flags device types 1/2/4 as hardware','turns the source positions on for the headphone, mono and stereo outputs'); w('00c1c700',t)
t=ed('00c1c110',('extern "C" void Flush_00c336a0();          // 0x00C336A0 (C linkage: cannot throw under /EHsc)\n',A+AI),('Flush_00c336a0();','CODA_Process();'),('a C-linkage flush (@ 0x00C336A0,','CODA_Process (0x00C336A0,')); 
ed('00c1bed0',('void __stdcall AudioSystem_SetListenerTarget(void* constraint);   // 0x00C336F0\n',A+AI),('AudioSystem_SetListenerTarget(reinterpret_cast<void*>(bits));','CODA_SetHeadroom(bits);'),
   ('// Vendor naming wave V1 (one address, one name): 0x00C336F0 ?AudioSystem_SetListenerTarget@@YGXPAX@Z (was ?NotifyGlobalManager_00c336f0@@YGXPAX@Z)\n',''),('the `__stdcall` setter @ 0x00C336F0 (landed spelling kept, a pointer parameter; the bits pass through a cast, same bytes; F-NFB20-1)','CODA_SetHeadroom 0x00C336F0 (GameCODA 2.10 SDK)'))
t=head('00c1c230'); t=re.sub(r'void __stdcall CUnprovenForwarder_00c33820\(void\* resource\);[^\n]*\n',A+AI,t); t=re.sub(r'; 0x00C33820 \?CUnprovenForwarder_00c33820@@YGXPAX@Z \(was [^)]*\)','; 0x00C33820 _CODA_ListenerRelease@4 (the same SDK)',t).replace('CUnprovenForwarder_00c33820(m_pVoice)','CODA_ListenerRelease(m_pVoice)'); assert 'Forwarder' not in t,t; w('00c1c230',t)
ed('00c27a60',('void __stdcall FreeBlockC_00c35980(void* block);  // 0x00C35980\n',''),('FreeBlockC_00c35980(m_pSource)','CODA_SourceRelease(m_pSource)'),('#include "libpk/PKCProtectionInstance.h"\n',AI+'#include "libpk/PKCProtectionInstance.h"\n'),before='#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23\n',add=A)
ed('00c49650',('extern "C" void __stdcall DestroySource_00c49650(void* source);             // 0x00C35980\n',''),('DestroySource_00c49650(m_pSource)','CODA_SourceRelease(m_pSource)'),('#include "libpk/PKCProtectionInstance.h"\n',AI+'#include "libpk/PKCProtectionInstance.h"\n'),before='#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23\n',add=A)
ed('00c49820',('extern "C" void* __stdcall CreateSource_00c35ec0(unsigned long flags);         // 0x00C35EC0\n',''),('CreateSource_00c35ec0(0x10003)','CODA_2DSourceCreate(0x10003)'),('#include "libpk/PKCProtectionInstance.h"\n',AI+'#include "libpk/PKCProtectionInstance.h"\n'),before='#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23\n',add=A)
t=head('00c271f0'); 
for n in 'AudioSystem_SetModeFlags AudioSystem_SetOutputFlags AudioObject_SetSource'.split(): t,k=re.subn(r'(?:CODASource\*|long) __stdcall '+n+r'\([^\n]*\n','',t); assert k==1,n
t=t.replace('m_pSource = AudioSystem_SetModeFlags(','m_pSource = (CODASource*)CODA_3DSourceCreate(').replace('m_pSource = AudioSystem_SetOutputFlags(','m_pSource = (CODASource*)CODA_2DSourceCreate(').replace('AudioObject_SetSource(m_pSource','CODA_SourceSetBuffer(m_pSource').replace('#include "engine/CodaPositionApi.h"\n',A+'#include "engine/CodaPositionApi.h"\n'); w('00c271f0',t)
print(len(re.findall('AudioSystem_|AudioObject_',t)))

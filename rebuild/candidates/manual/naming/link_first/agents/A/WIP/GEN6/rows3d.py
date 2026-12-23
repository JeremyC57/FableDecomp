# rows3d.py: GEN_SDK_3, the rows that name a part of g_SalCaps or of CODA, or CODA itself by a made-up name; edits from HEAD's text
import os,re,glob,subprocess
os.chdir(os.environ['W']+'/rebuild'); C='src/compiled/'
def path(a): r=glob.glob(C+'*/*/*_%s.cpp'%a); assert len(r)==1,(a,r); return r[0]
def head(a): return subprocess.run(['git','show','HEAD:rebuild/'+path(a)],capture_output=True,check=True).stdout.decode()
INC='#include "engine/CCodaContext.h"   // CODA 0x0143BB58\n'; P='#define FABLE_RETAIL_PASS22_CCODA3D_CREATE\n'
CAPS='#include "engine/CodaCaps.h"   // g_SalCaps 0x0139C988\n'
def ed(a,*subs,before=None,add=''):
    t=head(a)
    for x in subs:
        o,n=x[0],x[1]; k=t.count(o); want=x[2] if len(x)>2 else 1
        assert k==want or want==-1 and k,(a,o,k); t=t.replace(o,n)
    if before is not None:
        assert t.count(before)==1,(a,before,t.count(before)); t=t.replace(before,add+before)
    open(path(a),'w',encoding='utf-8').write(t); return t
def dropctx(a,t,name):   # the row's own CCodaContext model and its stand-in object
    t2,n=re.subn(r'class CCodaContext \{ public:\n    void SetError\(int a0\);[^\n]*\n\};\n(?:struct|class) \w+ \{\n\};\n\n?extern \w+ '+name+r';[^\n]*\n',P+INC,t); assert n==1,(a,n)
    k=t2.count('((CCodaContext*)&'+name+')->SetError('); assert k; t2=t2.replace('((CCodaContext*)&'+name+')->SetError(','CODA.SetError('); assert name+')' not in t2.split('#include',1)[1]
    open(path(a),'w',encoding='utf-8').write(t2)
# ---- g_SalCaps
ed('00c3f110',('extern unsigned CurrentSetting;extern void*Device;\n',''),('CurrentSetting=setting;','g_SalCaps.nSpeakers=setting;'),('CreateSecondary(Device)','CreateSecondary((void*)g_SalCaps.SWMixer.nFrameSamples)'),('Create(setting,Device)','Create(setting,(void*)g_SalCaps.SWMixer.nFrameSamples)'),before='namespace X_00c3f110{\n',add=CAPS)
G='extern unsigned int g_UnprovenAudioCount_0139C9FC;extern CUnprovenAudioConfiguration24 g_UnprovenAudioConfig_0139C988,g_UnprovenAudioConfig_0139C9A0,g_UnprovenAudioConfig_0139C9B8,g_UnprovenAudioConfig_0139C9D0;\n'
K='const CUnprovenAudioConfiguration24*'
for a,h,s in ('00c418c0','HW3DVoice','SW3DVoice'),('00c448a0','HW2DVoice','SW2DVoice'):
    x,y=('0139C9A0','0139C9D0') if h=='HW3DVoice' else ('0139C988','0139C9B8')
    ed(a,(G,CAPS),('(source,g_UnprovenAudioCount_0139C9FC,&g_UnprovenAudioConfig_%s,&g_UnprovenAudioConfig_%s,output)'%(x,y),'(source,g_SalCaps.ffSystem,(CUnprovenAudioConfiguration24*)&g_SalCaps.%s,(CUnprovenAudioConfiguration24*)&g_SalCaps.%s,output)'%(h,s)))
ed('00c43910',('extern SVoiceCaps g_voiceCaps[4];           // 0x0139C988: 2D/3D hardware, 2D/3D software\nextern unsigned long g_audioFlags;          // 0x0139C9FC\n',CAPS),
   ('CanAcquireVoice(buffer, g_audioFlags, Is3D() ? &g_voiceCaps[1] : &g_voiceCaps[0],\n                           Is3D() ? &g_voiceCaps[3] : &g_voiceCaps[2])','CanAcquireVoice(buffer, g_SalCaps.ffSystem, (const SVoiceCaps*)(Is3D() ? &g_SalCaps.HW3DVoice : &g_SalCaps.HW2DVoice),\n                           (const SVoiceCaps*)(Is3D() ? &g_SalCaps.SW3DVoice : &g_SalCaps.SW2DVoice))'))
t=ed('00c449c0',('''struct SVoiceCaps {
    unsigned long m_id;                     // +0x00
    unsigned long m_available;              // +0x04 (-1: unlimited)
    unsigned long m_objectCaps;             // +0x08
    unsigned long m_formatCaps;             // +0x0c
    unsigned long m_words[2];               // +0x10
};
extern SVoiceCaps g_voiceCaps[4];           // 0x0139C988: 2D/3D hardware, 2D/3D software
''',CAPS),('extern CVoiceManager* g_pVoiceManager;      // 0x0143BB5C\n',''),('g_pVoiceManager->Allocate','((CVoiceManager&)CODA.GetSal()).Allocate'),
   ('(!g_voiceCaps[0].m_available || (caps & ~g_voiceCaps[0].m_objectCaps)) && g_voiceCaps[2].m_available == -1','(!g_SalCaps.HW2DVoice.nFreeVoices || (caps & ~g_SalCaps.HW2DVoice.ffCaps)) && g_SalCaps.SW2DVoice.nFreeVoices == -1'),('g_pVoiceManager 0x0143BB5C)','the platform of CODA, 0x0143BB58 + 4)')); dropctx('00c449c0',t,'g_audioSystem')
ed('00c448d0',('extern long g_speakerCount;                 // 0x0139CA04\nextern unsigned long g_speakerMask;         // 0x0139CA08\n',CAPS),('g_speakerCount','g_SalCaps.nSpeakers',-1),('g_speakerMask','g_SalCaps.ffSpeakers',-1))
for a in '00c5b250 00c71f10 00c720c0 00c72130 00c72200'.split():
    t=head(a); t=re.sub(r'extern __int64 g_AudioClockRate; *// 0x0139CA20[^\n]*\n','#include "engine/CodaCaps.h"   // g_SalCaps 0x0139C988 (RefTimeTicksPerSec 0x0139CA20)\n',t)
    t=t.replace('(stand-in spelling ?g_AudioClockRate@@3_JA of the landed rows)','(g_SalCaps.RefTimeTicksPerSec)').replace('Global g_AudioClockRate 0x0139CA20 (__int64)','Global g_SalCaps.RefTimeTicksPerSec 0x0139CA20 (__int64)').replace('g_AudioClockRate','g_SalCaps.RefTimeTicksPerSec'); open(path(a),'w',encoding='utf-8').write(t)
# ---- parts of CODA
for a in '00c43570 00c43890 00c43980 00c43b30'.split():
    t=ed(a,('extern CVoiceManager* g_pVoiceManager;      // 0x0143BB5C\n',''))
    t=re.sub(r'(\(|on )g_pVoiceManager\s*(\n// +)?0x0143BB5C',lambda m:m[1]+'the platform of CODA,'+(m[2] or ' ')+'0x0143BB58 + 4',t)
    t=t.replace('g_pVoiceManager->','((CVoiceManager&)CODA.GetSal()).').replace('manager = g_pVoiceManager','manager = (CVoiceManager*)&CODA.GetSal()'); assert 'g_pVoiceManager' not in t,(a,t[t.index('g_pVoiceManager')-80:][:200])
    i=re.search(r'^[^/\n]',t,re.M).start(); open(path(a),'w',encoding='utf-8').write(t[:i]+P+INC+t[i:])
ed('00c3c450',('extern CNotificationManager* g_pNotificationManager;       // 0x0143BB5C\n\n',P+INC),('g_pNotificationManager->Unregister(this)','((CNotificationManager&)CODA.GetSal()).Unregister(this)'),('the manager at 0x0143BB5C (','the platform object of CODA, 0x0143BB58 + 4 ('))
ed('00c52980',('extern CHardwareEAX* g_pHardwareEAX;                // 0x0143BB5C\n',''),('g_pHardwareEAX->SetProperty','((CHardwareEAX&)CODA.GetSal()).SetProperty'),('on the pointer 0x0143BB5C (landed','on the platform of CODA, 0x0143BB58 + 4 (landed'))
E3='#define FABLE_RETAIL_CSALSW3D_CALCPARAMS\n'
ed('00c54f30',('extern CEAXManager* g_pEAXManager;                 // 0x0143BB70\n',INC),('g_pEAXManager && g_pEAXManager->m_version == 1','CODA.GetEAX() && ((CEAXManager*)CODA.GetEAX())->m_version == 1'),('and g_pEAXManager 0x0143BB70\n//   (EAX version +0xE8), as the landed rows spell them','; the EAX object is\n//   CODA.m_EAX, 0x0143BB58 + 0x18 (EAX version +0xE8)'),before='#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS\n',add=P+E3)
ed('00c59820',('extern CEAXManager* g_pEAXManager;                  // 0x0143BB70\n',INC),('return g_pEAXManager->GetVoiceProperty','return ((CEAXManager*)CODA.GetEAX())->GetVoiceProperty'),('its landed self, and ?g_pEAXManager@@3PAVCEAXManager@@A), through row-local\n//   views: their respell','its landed self), through a row-local\n//   view on CODA.m_EAX (0x0143BB58 + 0x18): its respell'),('both still on the landed stand-in spellings this row binds today','still on the landed stand-in spelling this row binds today'),before='#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS\n',add=P+E3)
# ---- CODA by a made-up name
for a,n in ('00c43390','g_audioSystem'),('00c44360','g_ErrorState'),('00c44460','g_audioSystem'),('00c35a10','g_audioSystem'):
    dropctx(a,head(a),n)
t=head('00c3cd00'); t=t.replace('object\n//          @ 0x0143BC00','object\n//          @ 0x0143BC00')
dropctx('00c3cd00',t,'g_resultLog_0143bb58')

"""mk.py: one try per row: its own class out, the shared header in"""
import re
D='SCRATCH/lanes/CD2/n3/'
VD='#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS\n#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR\n#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23\n#define FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR\n#include "libpk/PKCDefaultFileManager.h"\n'
SW='#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33\n#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG\n#define FABLE_RETAIL_STATE_OWNER_PASS33\n#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33\n#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33\n#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33\n#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33\n#define FABLE_RETAIL_EVENT_RESUME_PASS33\n#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32\n#define FABLE_RETAIL_CSOUNDEVENTGROUP\n#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23\n#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23\n'
H={'00c10c90':(['CSoundEvent','CSoundEventManager','CSoundEventSet'],SW+'#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES\n#include "libpk/CSoundEventGroup.h"\n#include "libpk/CSoundEventManager.h"\n'),
 '00c12300':(['CPanel'],'#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33\n#include "libpk/CCodaPlayback.h"\n'),'00c14dd0':(['CNavigatorSwitch'],'#include "libpk/CResourceVisitors.h"\n'),
 '00c1a510':(['PKCDefaultFileManager'],VD),'00c1ac40':(['PKCDefaultFileManager'],VD),'00c22080':(['CStreamBuffer'],'#include "libpk/CAudioFormat.h"\n#include "libpk/CStreamBuffer.h"\n')}
for r,(cl,inc) in H.items():
    t=open(D+f'src/{r}.cpp').read()
    for c in cl:
        t,n=re.subn(r'(?ms)^(?:struct|class) %s\b[^;{\n]*\{(?:[^\n]*\};[^\n]*\n|.*?^\};[^\n]*\n)'%c,'<HDR>' if c==cl[0] else '',t,count=1); assert n==1,(r,c)
    if r=='00c10c90': t=t.replace('struct CSoundEventManager;\n','').replace('struct CPhysicalPlayer;\n','')
    if r=='00c10c90': t=t.replace('m_eventSet','m_events')
    if r=='00c22080': t=t.replace('<HDR>','').replace('#include "libpk/CSoundEventGroup.h"\n',inc+'#include "libpk/CSoundEventGroup.h"\n')
    else: t=t.replace('<HDR>',inc)
    open(D+f'hc/{r}.cpp','w').write(t)

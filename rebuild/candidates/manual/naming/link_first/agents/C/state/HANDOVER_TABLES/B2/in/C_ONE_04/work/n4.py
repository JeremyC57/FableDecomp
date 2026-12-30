"""n4.py: real tries: shared headers for local classes and enums of the prepared texts that stood at HEAD under another name (last script on the texts; runs n1, n2, n3 before)"""
from n3 import *
ES=re.compile(r'(?m)^enum EScriptActiveStatus \{ \};[^\n]*$')
for a in ('00cd237a','00cd283c','00cd2c3a','00cd2d37','00cd3640'): X(a,) ; p=ST+src(a); t=text(p).replace('\r',''); t,k=ES.subn('#include "engine/EScriptActiveStatus.h"',t); assert k==1,a; open(p,'w',encoding='latin1',newline='').write(t)
for a in ('00d6b240','00d701c0','00d7f880'):
    p=ST+src(a); t=text(p).replace('\r',''); t,k=re.subn(r'(?m)^enum EScriptAIPriority \{[^\n]*\};[^\n]*$','#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE\n#include "engine/EScriptAIPriority.h"',t); assert k==1,a
    t=t.replace('(EScriptAIPriority)4','SCRIPT_AI_PRIORITY_HIGHEST').replace('(EScriptAIPriority)3','SCRIPT_AI_PRIORITY_HIGH').replace('(EScriptAIPriority)2','SCRIPT_AI_PRIORITY_MEDIUM'); assert '(EScriptAIPriority)' not in t,a; open(p,'w',encoding='latin1',newline='').write(t)
SE='''#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundPosition.h"
'''
def code(a,new):
    """everything from the first line of code on"""
    p=ST+src(a); E0(a) if a not in W_ else None; t=text(p).replace('\r',''); t=ALL.sub(lambda m:new,t,1); open(p,'w',encoding='latin1',newline='').write(t)
for a,sig,call,bit in (('00c20c50','SetUserPitch(float pitch)','SetUserPitch(pitch)',1),('00c20c80','SetUserGain(float gain)','SetUserGain(gain)',2),('00c20e50','Set3DPosition(const CSoundPosition& position)','Set3DPosition(position)',6),('00c20eb0','Set2DPosition(float pan)','Set2DPosition(pan)',4)):
    code(a,SE+'''
void CSoundEvent::%s
{
    CheckState(-1);
    if (PositionHolder.%s)
        Dirty |= %d;
}
'''%(sig,call,bit))
code('00c25cb0','''#define FABLE_RETAIL_CSAMPLEREF_GETSAMPLE
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include <stddef.h>
#include "libpk/CSampleRef.h"
#include "libpk/CCustomDriver.h"

void CSampleRef::Release()
{
    Key1 = 0;
    Key2 = 0;
    Key3 = 0;
    Sample->Release();
    Sample = 0;
}
''')
code('00c19610','''#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#define FABLE_RETAIL_PKCTRALLOCATOR_FREEANDCLEAR_ONE
#include "libpk/PKCTRRedblackTree.h"

void PKCTRAllocator::FreeAndClear(PKCTRRedblackNode** node)
{
    Free(*node);
    *node = 0;
}
''')
AE='''#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
'''
code('00c61be0',AE+'''#define FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL
#include "libpk/CAmbientEvent.h"

void CPKArray::Add(unsigned long key)
{
    Data[Count] = key;
    ++Count;
}
''')
code('00c40e20','''#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CSalOpenALReverb.h"

void CCodaEnvironment::Process()
{
    m_pReverb->Process();
}
''')
code('00bc9d60','''#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR
#include "engine/CEngineTreeFiler.h"

struct CStringOwner_00bc9d60 {
    CEngineTreeFilerBase m_string;                 // +0x0
    CStringOwner_00bc9d60();
};

CStringOwner_00bc9d60::CStringOwner_00bc9d60()
    : m_string()
{
}
''')
p=ST+src('00c56ec0'); t=text(p).replace('\r',''); i=t.index('typedef struct _GUID {'); j=t.index('} GUID;\n')+8; t=t[:i]+'#include "engine/Win32Types.h"\n'+t[j:]; open(p,'w',encoding='latin1',newline='').write(t)
code('00e32fe0','''#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_ArcheryCompetitionScript.h"
#include "engine/CGameScriptInterfaceBase.h"

void NScript::CV_ArcheryCompetitionScript::UpdateGameScore()
{
    Game->UpdateQuestInfoCounter(ArcheryGameScoreInfoID, Score, -1);
}
''')
p=ST+src('00cb5180'); t=text(p).replace('\r',''); i=t.index('struct HWND__ { int unused; };'); j=t.index('};\n',t.index('struct CompStringAttribute {'))+3
t=t[:i]+'''#include "engine/ImeUiInputContext.h"                // the Win32 types and the class of the font
struct HINSTANCE__;   typedef HINSTANCE__* HMODULE;
typedef int (__stdcall* FARPROC)();
struct tagCANDIDATELIST;   typedef tagCANDIDATELIST* LPCANDIDATELIST;
'''+t[j:]; open(p,'w',encoding='latin1',newline='').write(t)
for a in ('00cbc2b0','00cbbe50'):
    p=ST+src(a); t=text(p).replace('\r','')
    t,k=re.subn(r'(?ms)^template <> class CKeyPairCompareLess<.*?^\};[^\n]*\n','',t); assert k==1
    t,k=re.subn(r'(?ms)^namespace std \{ template <> struct pair<.*?^\}; \}[^\n]*\n','',t); assert k==1
    t=t.replace('template <class K, class V> class CKeyPairCompareLess;\n','#include "engine/CVectorMap.h"\n\n').replace('template <class _T1, class _T2> struct pair;\n','')
    open(p,'w',encoding='latin1',newline='').write(re.sub(r'\n{3,}','\n\n',t))
X('00c40e20',('// CScriptThing::Process() -- forward to the +0x7c object\'s virtual slot 6','// CCodaEnvironment::Process() -- let the reverb of this environment process a frame (virtual slot 6)'),('The manifest class is propagated: an\n// audio-library object with a polymorphic member at +0x7c; `this` is modelled locally.','Name: SDK 2.10 of CODA.'))
X('00c25cb0',('// Callees: CSoundSample::Release() @','// Callees: CSample::Release() @'))
X('00c61be0',('// CPKArray::Add(long)','// CPKArray::Add(unsigned long)'))

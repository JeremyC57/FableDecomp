"""n1.py: hand texts of the write list, from the prepared texts (texts/) or HEAD's, on the shared headers"""
import re,sys
from rel import *
ST='w/C_ONE_04/'
def E(a,*subs,head=False):
    p='texts/'+src(a); t=text(p if os.path.exists(p) and not head else W+src(a)); 
    for o,n in subs:
        if hasattr(o,'sub'): t,k=o.subn(lambda m:n,t); assert k,(a,o.pattern[:60])
        else: assert o in t,(a,o[:80]); t=t.replace(o,n)
    q=ST+src(a); os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def B(a,b): return re.compile(re.escape(a)+r'.*?'+re.escape(b),re.S)          # from a up to and with b
E('00aa0fa0',('#include "engine/CMatrix3x4.h"\n','#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG\n#include "engine/CMatrix3x4.h"\n'))
E('00aa2110',('#include "engine/CMatrix3x4.h"\n','#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG\n#include "engine/CMatrix3x4.h"\n'))
E('00bdc150',(B('class CLandscapeBackgroundTreeNode {','};'),'''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_ISATFULLDETAIL
#include "engine/CLandscapeBackgroundTreeNode.h"
'''))
E('00c2a210',(B('class CSemaphore {','};'),'#include "libpk/CSemaphore.h"\n'))
E('00c31970',(re.compile(r'struct IDataStream;.*',re.S),'''#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS
#include "engine/PKSerialiseCParser.h"

PKSerialiseCParser::PKSerialiseCParser(IDataStream* reader)
    : pReader(reader), pWriter(0)
{
}
'''))
E('00c334f0',(re.compile(r'struct CCodaObject \{[^\n]*\n'),'''#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#include "engine/CCodaContext.h"
'''),('static_cast<CCodaObject*>','static_cast<CCodaContext*>'))
E('00c37970',(B('class CAmbientSource {','};'),'#define FABLE_RETAIL_CAMBIENTSOURCE_UPDATE_ONE\n#include "libpk/CAmbientSource.h"'),(re.compile(r'(?m)^class CAmbientSource;[^\n]*\n'),''))
E('00c3d090',(re.compile(r'(?m)^typedef void \(__stdcall\* TAudioErrorCallback.*',re.S),'''#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#include "engine/CCodaContext.h"

extern int CODA_Error;                         // 0x0143BB48

void CCodaContext::SetError(int error)
{
    if (CODA_Error == 0) {
        CODA_Error = error;
        if (m_pfnErrorCallback)
            m_pfnErrorCallback(error);
    }
}
'''))
E('00c438f0',(re.compile(r'class CCharString;.*',re.S),'''#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#include "engine/CCodaSource.h"
#include "engine/CSalVoice.h"

void CCodaSource::SetPlayCursor(unsigned int cbPlayCursor)
{
    m_cbPlayCursor = cbPlayCursor;
    if (m_pVoice)
        m_pVoice->SetPlayCursor(cbPlayCursor);
}
'''))
E('00c44ab0',(B('struct CAudioParamBlock {','};'),'#define FABLE_RETAIL_AMBIENT_GAIN_PASS33\n#include "libpk/CAudioParamBlock.h"\n'))
E('00c62320',(re.compile(r'class CAmbientTrigger \{.*',re.S),'''#define FABLE_RETAIL_CAMBIENTTRIGGER_CTOR_ONE
#include "libpk/CAmbientTrigger.h"

CAmbientTrigger::CAmbientTrigger(unsigned long soundId)
    : m_soundId(soundId), m_time(0), m_handle(-1)
{
    m_offset[0] = 0.0f;
    m_offset[1] = 0.0f;
    m_offset[2] = 0.0f;
}
'''))
E('00c77780',(re.compile(r'class CFloatReverbConstants;.*',re.S),'''#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#include "engine/CFloatReverbParameterTranslator.h"

void CFloatReverbParameterTranslator::Create(CFloatReverbConstants* pConstants)
{
    m_pReverbConstants = pConstants;
}
'''))
E('00ca8090',(re.compile(r'struct IPin;.*',re.S),'''#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#include "engine/CBasePin.h"

long CBasePin::CompleteConnect(IPin*)
{
    return 0;                                     // NOERROR
}
'''))
E('00c5ab50',(re.compile(r'(?m)^struct _CMULTIFUNCLFO \{.*?(?=^void CSalSwBaseVoice::)',re.S|re.M),'''#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalSwBaseVoice.h"

'''))
E('00c59890',(re.compile(r'(?m)^struct _CLEVELENVELOPE \{.*?(?=^void CSalBaseVoice::)',re.S|re.M),'''#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalBaseVoice.h"

'''))
E('009d52d0')
E('00c62150')
E('00c30840')
E('00c3e760')
E('00c3e890')
E('00bf67f0')
E('00c1efc0')
for l in ('00cb7d60','00cbbe50','00cbc2b0','00cd3604','00d15170','00d18c50','00d9e9e0','00d9ecf0','00df2090','00e76040','00f079d0'): E(l)
RCS='''#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILE_ALIGN
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_BANK_WAIT_PASS33
#define FABLE_RETAIL_CBANKFILEASYNC_POOLALLOCFLAGS_ONE
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CMemoryAllocator.h"

'''
E('009d52d0',(re.compile(r'(?m)^#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL.*?(?=^bool CBankFileAsyncData::)',re.S|re.M),RCS),('lock(BankFile->CriticalSection','lock(BankFile.CriticalSection'),('lock.Locked','lock.IsLocked()'),('&MovableResource','this'),('BankFile->Align','BankFile.Align'))
E('00c62150',(re.compile(r'(?m)^class CHandleTable;.*',re.S|re.M),'''#include "libpk/CAmbientTrigger.h"
#include "libpk/CAmbientSource.h"
@@'''))
E('00c26280',(B('class CStreamBuffer {','};'),'''#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CSTREAMBUFFER_COVERS_ONE
#include "libpk/CAudioFormat.h"
#include "libpk/CStreamBuffer.h"
'''),('m_val','(unsigned long)m_users'),('long size','long users'),('(unsigned int)size','(unsigned long)users'))
E('00c438f0',(re.compile(r'class CCharString;.*',re.S),'''#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CCODASOURCE_SETPLAYCURSOR_ONE
#include "engine/CCodaSource.h"
#include "engine/CSalVoice.h"

void CCodaSource::SetPlayCursor(unsigned int cbPlayCursor)
{
    m_cbPlayCursor = cbPlayCursor;
    CSalVoice* voice = m_pVoice;
    if (voice)
        voice->SetPlayCursor(cbPlayCursor);
}
'''))
E('00c30840',(re.compile(r'(?m)^extern char\* _afxPchNil;.*',re.S|re.M),'''#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
#include "libpk/CLoadLog.h"

CString& CLoadLog::AddError()
{
    CLoadMessage* message = new CLoadMessage(true);
    m_messages.Add(message);
    Valid = false;
    return message->Text;
}
'''))
SAL='''#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
%s#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalOutputKS.h"
#include "engine/CSalOpenAL.h"
'''
E('00c3e760',(re.compile(r'(?m)^struct COutput_00c3e760 \{.*?(?=^static bool)',re.S|re.M),SAL%'#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX\n#define FABLE_RETAIL_CSALBASEREVERB_CLEAR_ONE\n'+'\n'),(re.compile(r'(?m)^struct CSalPlatform \{.*',re.S|re.M),'''
bool CSalPlatform::ReadyToProcess()
{
    if (m_pOutputStream) {
        s_audioActive_0143bc14 = m_pOutputStream->FrameIsReady();
        if (m_pReverbOutputStream)
            s_audioActive_0143bc14 = s_audioActive_0143bc14 && m_pReverbOutputStream->FrameIsReady();
        if (s_audioActive_0143bc14) {
            m_pMixer->MixFrameClear();
            if (m_pReverb)
                m_pReverb->Clear();
        }
    } else
        s_audioActive_0143bc14 = !s_audioActive_0143bc14;
    if (s_audioActive_0143bc14 && m_pHw)
        m_pHw->ProcessStart();
    return s_audioActive_0143bc14;
}
'''))
E('00c3e890',(re.compile(r'(?m)^struct SAudioBlockDesc \{.*',re.S|re.M),SAL%''+'''#include "engine/CSalSwBaseVoice.h"                 // _CBUFFERDESC

int CSalPlatform::ProcessOutput()
{
    _CBUFFERDESC desc;
    if (m_pHw)
        m_pHw->ProcessEnd();
    if (!m_pOutputStream)
        return 0;
    if (m_pfnSwMixPreLimiterCallback) {
        desc.ffFormat = 32;
        desc.nChannels = m_nSWOutputChannels;
        desc.nSamplesPerSec = 44100;
        desc.cbSize = m_nSWOutputChannels << 8;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = m_pMixer->GetMixBufs();
        m_pfnSwMixPreLimiterCallback(&desc, 0);
    }
    short* block = (short*)m_pOutputStream->FrameLock();
    switch (m_nSWOutputChannels) {
    case 6:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        m_pMixer->GetFrame(block + 2, 4);
        m_pMixer->GetFrame(block + 3, 5);
        m_pMixer->GetFrame(block + 4, 2);
        m_pMixer->GetFrame(block + 5, 3);
        break;
    case 4:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        m_pMixer->GetFrame(block + 2, 2);
        m_pMixer->GetFrame(block + 3, 3);
        break;
    case 2:
        m_pMixer->GetFrame(block, 0);
        m_pMixer->GetFrame(block + 1, 1);
        break;
    case 1:
        m_pMixer->GetFrame(block, 0);
        break;
    }
    if (m_pfnSwMixOutputCallback) {
        desc.ffFormat = 1;
        desc.nChannels = m_nSWOutputChannels;
        desc.nSamplesPerSec = 44100;
        desc.cbSize = m_nSWOutputChannels << 8;
        desc.cbLoopStart = 0;
        desc.cbLoopEnd = 0;
        desc.pvData = block;
        m_pfnSwMixOutputCallback(&desc, 1);
    }
    m_pOutputStream->FrameUnlock(block);
    if (m_pReverbOutputStream && m_pReverb) {
        short* reverb = (short*)m_pReverbOutputStream->FrameLock();
        m_pReverb->GetFrame(reverb);
        m_pReverbOutputStream->FrameUnlock(reverb);
    }
    return 0;
}
'''))
def ren(a,L):
    p=ST+src(a); t=text(p)
    for o,n in L: assert re.search(r'\b%s\b'%o,t),(a,o); t=re.sub(r'\b%s\b'%o,n,t)
    open(p,'w',encoding='latin1',newline='').write(t)
ren('00c59890',[('m_flags','m_ffStatus'),('m_vibratoCounter','m_nPitchLFOFrames'),('m_vibratoPeriod','m_nPitchLFOFrameCount'),('m_pitchScale','m_fPitchLFOPitch'),('m_vibratoUp','m_fPitchLFODeltaUp'),('m_vibratoDown','m_fPitchLFODeltaDown'),('depth','fPitchModulation')])
ren('00c5ab50',[('m_flags','m_ffStatus'),('m_modulationCounter','m_nMultiLFOFrames'),('m_modulationPeriod','m_nMultiLFOFrameCount'),('m_modulationScale','m_fMultiLFOPitch'),('m_modulationUp','m_fMultiLFOPitchDeltaUp'),('m_modulationDown','m_fMultiLFOPitchDeltaDown'),
 ('m_levelScale','m_fMultiLFOGain'),('m_levelUp','m_fMultiLFOGainDeltaUp'),('m_levelDown','m_fMultiLFOGainDeltaDown'),('m_thirdScale','m_fMultiLFOCutoff'),('m_thirdUp','m_fMultiLFOCutoffDeltaUp'),('m_thirdDown','m_fMultiLFOCutoffDeltaDown'),('pitchDepth','fPitchModulation'),('levelDepth','iLevelModulation'),('thirdDepth','fFilterCutOff')])
E('00c1efc0',(re.compile(r'(?m)^struct CFactoryTarget \{.*',re.S|re.M),'''#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_CTORS
#include "libpk/CItem.h"

struct CFactory {
    static CItem* __fastcall Create(unsigned long type, CItem* source);
};

CItem* __fastcall CFactory::Create(unsigned long type, CItem* source)
{
    CItem* item = 0;
    switch (type) {
    case 0x10101:
        item = new CKeyedItem(source->GetKey());
        break;
    case 0x20101:
        item = new CKeyedRowItem(source->GetKey());
        break;
    case 0x10201:
        item = new CKeyedListItem(source->GetKey());
        break;
    case 0x20201:
        item = new CKeyedTableItem(source->GetKey());
        break;
    case 0x10102:
        item = new CHashedItem(source->GetHash());
        break;
    case 0x20102:
        item = new CHashedRowItem(source->GetHash());
        break;
    case 0x10202:
        item = new CHashedListItem(source->GetHash());
        break;
    case 0x20202:
        item = new CHashedTableItem(source->GetHash());
        break;
    case 0x10103:
        item = new CNamedItem(source->GetName(), source->GetHash());
        break;
    case 0x20103:
        item = new CNamedRowItem(source->GetName(), source->GetHash());
        break;
    case 0x10203:
        item = new CNamedListItem(source->GetName(), source->GetHash());
        break;
    case 0x20203:
        item = new CNamedTableItem(source->GetName(), source->GetHash());
        break;
    }
    item->GetTable()->CopyFrom(*source->GetTable());
    return item;
}
'''))
E('00c62150',(re.compile(r'(?m)^class CHandleTable;.*',re.S|re.M),'''#include "libpk/CAmbientTrigger.h"
#include "libpk/CGridCursor.h"
#include "libpk/CAmbientSource.h"

CHandleTable* CAmbientChannel::GetHandleTable(CAmbientSource* source)
{
    return reinterpret_cast<CHandleTable*>((*source->m_pOwner->m_ppBank)->Holder->Listener);
}
'''))
E('00bf67f0',(re.compile(r'(?m)^#include "engine/CLandscapeBackgroundPatch.h".*',re.S|re.M),'''#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_INVALIDATEEDGE_ONE
#define FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS_ONE
#include "engine/CLandscapeBackgroundTreeNode.h"

void CLandscapeBackgroundTreeNode::InvalidateEdge(long x, long y, long length, LANDSCAPE_EDGE_STRIP_SIDE side)
{
    if (side == LANDSCAPE_EDGE_STRIP_SIDE_LEFT || side == LANDSCAPE_EDGE_STRIP_SIDE_RIGHT) {
        if (x < PeekWorldX() || x > Width + PeekWorldX())
            return;
        if (y + length <= PeekWorldY() || y >= Height + PeekWorldY())
            return;
        if (SubNode)
            SubNode->InvalidateEdge(x, y, length, side);
        TesselationValid = false;
    } else {
        if (y < PeekWorldY() || y > Height + PeekWorldY())
            return;
        if (x + length <= PeekWorldX() || x >= Width + PeekWorldX())
            return;
        if (SubNode)
            SubNode->InvalidateEdge(x, y, length, side);
        TesselationValid = false;
    }
}
'''))
NS='''#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
'''
NI='''#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
'''
TH='''inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
'''
ALL=re.compile(r'(?m)^(?!//|\s*$).*',re.S|re.M)                                     # from the first line of code on
E('00d9e9e0',(ALL,NS+'#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n'+NI+'''#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_MinionCampScript.h"
#include "engine/fable_script_def_global.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8

'''+TH+'''
void NScript::CQ_MinionCampScript::CBriarRose::Init()
{
    Game->ModifyThingHealth(Me, 10000.0f, false);
    Game->SetThingHasInformation(Me, true, false, false);
    Game->SetIsPushableByHero(Me, false);
    Game->EntitySetTargetable(Me, false);
    NumHitsBetweenForcePushes = pGlobalScriptDef->MCNumHitsBetweenForcePushes;
    ParentClass.BriarState = BriarRoseState();
    pDSTGame->SetTimer(SpeechTimer.TimerIndex, 0);
}
'''))
E('00d9ecf0',(ALL,NS+'#define FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONGUARD\n'+NI+'''#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_MinionCampScript.h"

'''+TH+'''
void NScript::CQ_MinionCampScript::CMC_MinionGuard::SetTarget(const CScriptThing& target)
{
    Game->GiveThingBestEnemyTarget(Me, target);
    Target = target;
}
'''))
E('00df2090',(ALL,NS+NI+'''#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SummoningTheShipScript.h"

void NScript::CQ_SummoningTheShipScript::CSTS_BriarRose::FollowHero(bool follow)
{
    if (follow) {
        Game->ClearThingBestEnemyTarget(Me);
        Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
    } else {
        Game->EntityStopFollowing(Me);
    }
}
'''))
E('00f079d0',(ALL,NS+'#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN\n#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_BANDITALLY\n'+NI+'''#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_AmbushTradersScript::CAT_BanditAlly::SwitchBanditAllegience()
{
    Game->ClearThingHasInformation(Me);
    Game->EntityUnsetThingAsAllyOfThing(Me, Game->GetHero());
    Game->EntityUnsetThingAsAllyOfThing(Game->GetHero(), Me);
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsEnemyOfThing(Game->GetHero(), Me);
    Game->RemoveQuestInfoElement(BanditHealthBarID);
    Game->EntityStopFollowing(Me);
    Game->EntitySetAsAllowedToFollowHero(Me, false);
}
'''))
t=text('texts/'+src('00e76040')); body=t[t.index('void CV_ExposeMayorScript::GossipSetup()'):].replace('void CV_','void NScript::CV_').replace('GameScriptInterface->','Game->')
E('00e76040',(ALL,NS+NI+'''#include "engine/CV_ExposeMayorScript.h"
#include "engine/CGameScriptInterface.h"

'''+body))
E('00cb7d60',(ALL,'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"

bool CScriptBase::IsEntityScriptBound(const CCharString& name) const
{
    return EntityScriptBindings.Find(name) != EntityScriptBindings.end();
}
'''))
PB=(re.compile(r'(?m)^namespace NScript \{ class CRuntimeScriptedEntityPersist[^\n]*\n',re.M),'#include "engine/CRuntimeScriptedEntityPersist.h"\n')
E('00cbbe50',PB,(re.compile(r'(?m)^class CCharString \{.*?^\};[^\n]*\n',re.S|re.M),''),(re.compile(r'    unsigned __int64 m_key;.*?\n\}; \}',re.S),'''    unsigned __int64 first;                                   // +0x00
    NScript::CRuntimeScriptedEntityPersist::CPersistInfo second;   // +0x08
    pair(const pair& o) : first(o.first), second(o.second) { }
}; }'''))
E('00cbc2b0',PB)
E('00cd3604',(B('class CScriptGameResourceObjectScriptedThingBase {','};'),'''#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"'''))
for a in ('00d15170','00d18c50'): E(a,*([(re.compile(r'(?m)^inline void\* operator new[^\n]*\n'),'')] if a=='00d18c50' else []),(re.compile(r'(?m)^class CCharString \{.*?^using NScript::CQ_BountyHuntScript;',re.S|re.M),NS+NI+'#include "engine/CQ_BountyHuntScript.h"\nusing NScript::CQ_BountyHuntScript;'))

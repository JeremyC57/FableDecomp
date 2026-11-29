#define FABLE_RETAIL_CANIMATETHING_CTOR_PASS26
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#define FABLE_RETAIL_CTCSOUNDPLAYER_CTOR_PASS23
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CMAINGAMECOMPONENTINIT_INLINE_CTOR_DTOR
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// 006e3b90 CTCTalk::Update
// Leaf: ?Update@CTCTalk@@QAEXAAVCAnimateThing@@ABVCAnimateThingUpdate@@@Z
// Flags: none
// Inline-budget: the native 310-byte CAnimInit growth path expands both range copies.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_CTCTALK_ANIM_RESERVE_CONST_PASS31
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_TALK_UPDATE_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_UPDATE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CTCTALK_LIPSYNC
#define FABLE_RETAIL_CTCBASE_PEEKSAMPLEBANK
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_CLIPSYNCPHONEME_GETSYMBOL_INLINE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#include "engine/CThing.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCTalk.h"
#include "engine/CLipSyncFrameData.h"
#include "engine/CAnimateThing.h"
#include "engine/GFGetTime.h"

void CTCTalk::Update(CAnimateThing& anim, const CAnimateThingUpdate& anim_update)
{
    if (SpeechSample <= 0)
        return;
    CLipSyncFrameData frame_data;
    if (SampleLoadedTime < 0.0f) {
        const CTCSoundPlayer* sound_player;
        if (!GetParentThing().PeekTC(&sound_player) || !(SampleID > 0) ||
            sound_player->IsAttachedSoundLoadedAndPlaying(SampleID) ||
            CMainGameComponent::Get()->GetCurrentServerFrame() - SampleStartedFrame >
                CMainGameComponent::GetConstantFPS() * 10000.0f)
            SampleLoadedTime = (float)GFGetTime();
    } else {
        bool have_frame = false;
        if (UseLipSynching)
            have_frame = GetCurrentLipSyncFrameData(frame_data);

        if (have_frame) {
            std::vector<CAnimInit> phoneme_anims;
            phoneme_anims.reserve(frame_data.GetPhonemeCount());
            for (unsigned long i = 0; i < frame_data.GetPhonemeCount(); ++i) {
                const CLipSyncPhoneme& phoneme = frame_data.GetPhoneme(i);
                const long index = GetPhonemeAnim(phoneme.GetSymbol());
                if (index > 0) {
                    CAnimInit init;
                    init.Init(19, 0, index, ANIM_UPDATE_NONE, false, 0, 102);
                    init.LastAlpha = init.Alpha = phoneme.GetWeight();
                    init.Frame = CAnimFrameInfo(1.0f);
                    CAnimSet* old_anim = anim.GetCombinationAnimFromTypeAndIndex(19,index);
                    if (old_anim) init.LastAlpha = old_anim->GetLastAlpha();
                    phoneme_anims.push_back(init);
                }
            }
            anim.RemoveCombinationAnimsOfType(19);
            const CAnimInit* first = phoneme_anims.begin();
            const unsigned long count = phoneme_anims.size();
            for (unsigned long i = 0; i < count; ++i) {
                LipSynching = true;
                anim.AddCombinationAnim(first[i], 0, 0, true, false);
            }
        } else if (LipSynching) {
            std::vector<CAnimSet*> remaining;
            anim.GetAllCombinationAnimsFromType(19, remaining);
            unsigned long count = remaining.size();
            for (unsigned long i = 0; i < remaining.size(); ++i) {
                if (remaining[i]->GetAlpha() == 0.0f) {
                    anim.RemoveCombinationAnim(remaining[i]);
                    --count;
                } else {
                    remaining[i]->SetAlpha(0.0f);
                }
            }
            if (count == 0) {
                LipSynching = false;
                SpeechSample = 0;
                MimeStartTime = 0.0f;
            }
        }
    }
}

#include "engine/CAnimateThingUpdate.h"
#include "engine/CLipSyncSampleData.h"
#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"

static int sample, started, mode, gotFrame, lookups, added, removed, fades, polled;
static unsigned long sampleId;
static float when, mime;
static bool syncing, useLip, attached, playing;
static int serverFrame, existing, oldMask;
static long *probeSample; static float *probeWhen,*probeMime; static bool *probeLip;
static unsigned lastCount, codes[16]; static float weights[16],lastWeights[16];
static CAnimSet sets[3];
class ParentFixture : public CThing {
public:
    void Prepare(CTCBase* sound) {
        memset(&UsingComponents,0,sizeof(UsingComponents)); Components.clear();
        if(sound) { const ETCInterfaceType id=CTCSoundPlayer::StatGetInterfaceType();
            UsingComponents._M_w[id/32] |= 1UL<<(id%32);
            Components.push_back(std::pair<ETCInterfaceType,CTCBase*>(id,sound)); }
    }
};
class TalkingFixture : public CTCTalk {
public:
    TalkingFixture(CThing& thing):CTCTalk(thing) {}
    ETCInterfaceType GetInterfaceType()const{return TCI_TALK;}
    CCharString GetClassTypeName()const{abort();}
};
class SoundFixture : public CTCSoundPlayer {
public:
    SoundFixture(CThing& thing):CTCSoundPlayer(thing) {}
    ETCInterfaceType GetInterfaceType()const{return CTCSoundPlayer::StatGetInterfaceType();}
    CCharString GetClassTypeName()const{abort();}
};
CTCBase::CTCBase(CThing& thing):ParentThing(&thing) {}
CTCBase::~CTCBase(){}
CTCSoundPlayer::CTCSoundPlayer(CThing& thing):CTCBase(thing) {}
CTCTalk::CTCTalk(CThing& thing):CTCBase(thing),SpeechSample(sample),SampleStartedFrame(started),
    MimeStartTime(mime),SampleLoadedTime(when),SampleID(sampleId),LipSynching(syncing),UseLipSynching(useLip) {
    probeSample=&SpeechSample;probeWhen=&SampleLoadedTime;probeMime=&MimeStartTime;probeLip=&LipSynching;
}
bool CTCSoundPlayer::IsAttachedSoundLoadedAndPlaying(unsigned long id) const { if(id!=sampleId)abort();++polled;return playing; }
static const float now=16.0f;
double FABLE_FASTCALL GFGetTime() {return now;}
long CMainGameComponent::GetCurrentServerFrame()const{return serverFrame;}
CMainGameComponent* CMainGameComponent::PMainGameComponent=0;
long CMainGameComponent::ConstantFPS=1;
CGame::CGame() {}
CGame::~CGame() {}
CGameComponent::CGameComponent(CGame& game):Game(game) {}
CGameComponent::~CGameComponent() {}
CMainGameComponent::CMainGameComponent(CGame& game,const CMainGameComponentInit&):CGameComponent(game){PMainGameComponent=this;}
CMainGameComponent::~CMainGameComponent(){PMainGameComponent=0;}
CInitBaseClass::CInitBaseClass():Valid(false) {}
CInitBaseClass::~CInitBaseClass() {}
void CGameComponent::SetQuit() { abort(); }
void CGameComponent::Init() { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
bool CMainGameComponent::OnPostDeviceReset() { abort(); }
void CMainGameComponent::OnPreDeviceReset() { abort(); }
void CMainGameComponent::ChangeTextureColourDepth(long) { abort(); }
bool CMainGameComponent::Run(CGameComponent**) { abort(); }
CWideString::CWideString() {}
CWideString::~CWideString() {}
CCharString::CCharString():PStringData(0) {}
CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) {}
CCharString::~CCharString() {}
CLipSyncPhoneme::CLipSyncPhoneme(const CCharString& s,unsigned long id,float w):Symbol(s),ID(id),Weight(w) {}
void CLipSyncSampleData::GetFrameInterpolate(CLipSyncFrameData& frame,float)const {
    for(int i=0;i<mode;++i) frame.AddPhoneme(CLipSyncPhoneme(CCharString(),i,0.25f*(i+1)));
}
bool CTCTalk::GetCurrentLipSyncFrameData(CLipSyncFrameData& frame) {
    ++gotFrame;
    if(mode<0)return false;
    CLipSyncSampleData data;
    data.GetFrameInterpolate(frame,0);
    return true;
}
unsigned long CTCTalk::GetPhonemeAnim(const CCharString&)const {return ++lookups==2?0:lookups;}
void CAnimInit::Init(unsigned char ty,unsigned long tf,long id,EAnimUpdateMode m,bool loop,unsigned long flags,long pri) {
    Type=ty;TypeFlags=tf;Anim=id;UpdateMode=m;Looping=loop;Flags=flags;Priority=pri;Speed=0;Alpha=LastAlpha=0;
}
CAnimSet* CAnimateThing::GetCombinationAnimFromTypeAndIndex(long type,long index) {
    if(type!=19||index<1||index>3)abort();
    if(!(oldMask&(1<<(index-1))))return 0;
    sets[index-1].LastAlpha=0.125f*index;
    return sets+index-1;
}
CAnimateThing::CAnimateThing(CThing& t):ParentThing(t) {}
void CAnimateThing::RemoveCombinationAnimsOfType(long type) {if(type!=19)abort();++removed;}
void CAnimateThing::AddCombinationAnim(const CAnimInit& init,long a,long b,bool c,bool e) {
    if(a||b||!c||e||init.Type!=19||init.Priority!=102||init.Frame.Current!=1||init.Frame.Last!=1||
       init.TypeFlags!=0||init.Flags!=0||init.Looping||init.UpdateMode!=ANIM_UPDATE_NONE||added>=3)abort();
    codes[added]=init.Anim;weights[added]=init.Alpha;lastWeights[added]=init.LastAlpha;++added;
}
void CAnimateThing::GetAllCombinationAnimsFromType(long type,std::vector<CAnimSet*>& all) {
    if(type!=19)abort();
    for(int i=0;i<existing;++i){sets[i].CurrentAlpha=(oldMask&(1<<i))?0.5f:0.0f;all.push_back(sets+i);}
}
void CAnimateThing::RemoveCombinationAnim(const CAnimSet* s) {
    if(s<sets||s>=sets+existing||s->GetAlpha()!=0.0f)abort();++removed;
}
void CAnimSet::SetAlpha(float a) {if(a!=0.0f||!(CurrentAlpha>0.0f))abort();++fades;LastAlpha=CurrentAlpha;CurrentAlpha=a;}
int main() {
    CGame game; CMainGameComponentInit init; CMainGameComponent mainComponent(game,init);
    ParentFixture parent;SoundFixture sound(parent);CAnimateThing anim(parent);CAnimateThingUpdate update;
    for(int flag=0;flag<128;++flag) for(mode=-1;mode<=3;++mode) for(existing=0;existing<=3;++existing) for(oldMask=0;oldMask<8;++oldMask) {
        sample=(flag&1)?7:0;useLip=(flag&2)!=0;syncing=(flag&4)!=0;when=(flag&8)?-1.0f:4.0f;
        attached=(flag&16)!=0;playing=(flag&32)!=0;sampleId=(flag&64)?42:0;started=0;serverFrame=(oldMask&1)?10001:10000;
        mime=2.0f;gotFrame=lookups=added=removed=fades=polled=0;parent.Prepare(attached?&sound:0);
        TalkingFixture talk(parent);talk.Update(anim,update);
        int nAdd=0,nRemove=0,nFade=0,read=0,queried=0;
        bool active=syncing;float time=when,mimeAfter=mime;long sampleAfter=sample;
        if(sample && when<0.0f) {
            queried=attached&&sampleId;
            if(!attached||!sampleId||playing||serverFrame>10000)time=now;
        } else if(sample) {
            read=useLip;
            if(useLip&&mode>=0){nRemove=1;
                for(int i=0;i<mode;++i)if(i!=1){if(codes[nAdd]!=(unsigned)i+1||weights[nAdd]!=0.25f*(i+1)||
                    lastWeights[nAdd]!=((oldMask&(1<<i))?0.125f*(i+1):0.25f*(i+1)))return 1;++nAdd;active=true;}
            } else if(active){for(int i=0;i<existing;++i)if(oldMask&(1<<i))++nFade;else ++nRemove;
                if(!nFade){active=false;sampleAfter=0;mimeAfter=0;}}
        }
        if(polled!=queried||gotFrame!=read||added!=nAdd||removed!=nRemove||fades!=nFade||*probeSample!=sampleAfter||
            *probeMime!=mimeAfter||*probeWhen!=time||*probeLip!=active)return 2;
    }
    puts("006e3b90_TEST PASS");return 0;
}

void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::Validate(CCharString &) const { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::Copy(CTCBase const &) { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::FrameUpdate() { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CClass::Save(CCharString&) {abort();}
CBaseIntelligentPointer::CBaseIntelligentPointer() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
C3DAnimationBlendState::C3DAnimationBlendState():Data(0) {}
C3DAnimationBlendState::~C3DAnimationBlendState() {}
CAnimateThing::CCompleteAnimation::CCompleteAnimation() {}
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
// 006e5a00 CScriptConversation::FrameUpdate
// Leaf: ?FrameUpdate@CScriptConversation@@QAEXXZ
// Flags: none
#define FABLE_RETAIL_SCRIPT_CONVERSATION_PARTICIPANTS_INLINE_PASS31
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CSCRIPTCONVERSATIONMANAGER_REMOVECONVERSATION
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CSUBTITLERENDERER_CLICKPAST
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_READ_PASS26
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_SPEECHSAMPLEPLAYING
#define FABLE_RETAIL_CTCTALK_CONVERSATION
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CMAINGAMECOMPONENTINIT_INLINE_CTOR_DTOR
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_CTOR_DECL
#define FABLE_RETAIL_CMAINGAMECOMPONENT_MAINFONT
#define FABLE_RETAIL_REGION_DRAW_PASS29
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ORIGINAL_CASTTOBASE_PASS22
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CScriptConversationManager.h"
#include "engine/CMainGameComponent.h"
#undef FABLE_RETAIL_REGION_DRAW_PASS29
#include "engine/CWorld.h"
#include "engine/CThingManager.h"
#include "engine/CPlayerGui.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundBank.h"
#include "engine/CLipSyncDataBank.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "engine/CTCTalk.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCLook.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatToLongCeil.h"

void CScriptConversation::FrameUpdate()
{
    if (!IsValid()) {
        Manager->RemoveConversation(ConversationIndex, false);
        return;
    }
    if (!PlayDuringCutScenes) {
        bool in_cutscene = CMainGameComponent::Get()->GetWorld().GetThingManager().IsNonScriptedEntitesPauseMode();
        if (in_cutscene) {
            if (CurrentLine != -1) {
                CThing* ptalker = GetCurrentSpeaker();
                if (ptalker && !ptalker->IsDead()) {
                    CTCTalk* ptc_talk;
                    if (ptalker->GetTC(TCI_TALK, &ptc_talk))
                        ptc_talk->StopCurrentSpeech();
                }
            }
            Manager->RemoveConversation(ConversationIndex, false);
            return;
        }
    }
    bool decrement_frame_counter = true;
    if (CurrentLine != -1 && !StartedCurrentLineSpeech) {
        CThing* ptalker = GetCurrentSpeaker();
        const CTCTalk* ptc_talk;
        if (ptalker->PeekTC(TCI_TALK, &ptc_talk)) {
            StartedCurrentLineSpeech = !ptc_talk->IsSpeechSamplePlaying() || ptc_talk->IsSpeechSampleLoadedAndPlaying();
            decrement_frame_counter = StartedCurrentLineSpeech;
        } else {
            decrement_frame_counter = false;
        }
    }
    if (decrement_frame_counter) {
        --FramesLeftBeforeNewLine;
        if (CurrentLine > -1 && Conversation[CurrentLine].ShowSubtitle)
            CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(true);
    }
    bool ready_for_next_line = CurrentLine == -1;
    if (!ready_for_next_line) {
        CThing* ptalker = GetCurrentSpeaker();
        ready_for_next_line = FramesLeftBeforeNewLine <= 0;
        if (ready_for_next_line) {
            CTCTargetingBase* ptc_talker_targeting;
            if (ptalker->GetTC(TCI_TARGETING, &ptc_talker_targeting))
                ptc_talker_targeting->SetPScriptOverrideInterestingThing(0);
            CThing* ptalked_to = GetCurrentListener();
            if (ptalked_to && !ptalked_to->IsDead()) {
                CTCTargetingBase* ptc_talked_to_targeting;
                if (ptalked_to->GetTC(TCI_TARGETING, &ptc_talked_to_targeting))
                    ptc_talked_to_targeting->SetPScriptOverrideInterestingThing(0);
            }
        }
    }
    if (ready_for_next_line) {
        ++CurrentLine;
        if (static_cast<unsigned>(CurrentLine) < Conversation.size()) {
            CThing* ptalker = GetCurrentSpeaker();
            StartedCurrentLineSpeech = true;
            float speech_duration = 2.5f;
            const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
            unsigned long text_index = text_bank.FindIndexBySymbolCRC(Conversation[CurrentLine].LineToSay.GetCRC());
            if (text_index > 0) {
                if (text_bank.GetEntryDataType(text_index) == 1) {
                    const CArray<long>& group_entries = text_bank.GetPGroupEntry(text_index, true)->GetTextEntries();
                    long random_index = GFRandom(group_entries.size(), CMainGameComponent::Get()->PeekWorld().GetWorldSeed());
                    text_index = group_entries[random_index];
                }
                CIVCountedPointer<const NGameText::CTextEntry> ptext_entry = text_bank.GetPTextEntry(text_index, true);
                if (!ptext_entry.IsNull()) {
                    CASoundBank* bank = PSoundManager->GetPSoundBank(ptext_entry->GetSpeechBank());
                    if (bank) {
                        CCharString symbol = "SND_" + ptext_entry->GetSoundName();
                        long index = bank->GetSoundIndexFromSymbol(symbol);
                        if (index > 0) {
                            const CLipSyncDataBank* lips = PSoundManager->GetPLipSyncBank(*bank);
                            if (lips) {
                                const CLipSyncDataBankEntry* entry = lips->PeekLipSyncInfo(index);
                                if (entry) speech_duration = entry->GetDuration();
                            }
                            CTCTalk* ptc_talk;
                            if (ptalker->GetTC(TCI_TALK, &ptc_talk)) {
                                ptc_talk->PlaySpeech(*bank, index, false, ptext_entry->GetNarrator(),
                                    static_cast<NSpeechGainManager::EDialogueLayer>(1), SoundIn2D, true);
                                StartedCurrentLineSpeech = !ptc_talk->IsSpeechSamplePlaying() || ptc_talk->IsSpeechSampleLoadedAndPlaying();
                            }
                        }
                    }
                    if (Conversation[CurrentLine].ShowSubtitle) {
                        CWideString text_of_message = ptext_entry->GetText();
                        CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(),
                            text_of_message, 2, speech_duration, false, true);
                        CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(false);
                    }
                }
                FramesLeftBeforeNewLine = GFFloatToLongCeil((speech_duration + 0.5f) * CMainGameComponent::GetConstantFPS());
            } else {
                CTCTalk* ptc_talk;
                if (ptalker->GetTC(TCI_TALK, &ptc_talk)) ptc_talk->PlayRandomLipMovement();
                if (Conversation[CurrentLine].ShowSubtitle) {
                    CConversationLine* first = Conversation.begin();
                    CWideString text_of_message = L"(HC)" + first[CurrentLine].LineToSay.ToWideString();
                    CPlayerGui::Get().GetSubtitleRenderer().SetText(CMainGameComponent::Get()->PeekCutSceneMainFont(),
                        text_of_message, 2, 2.5f, false, true);
                }
                FramesLeftBeforeNewLine = GFFloatToLongCeil(2.5f * CMainGameComponent::GetConstantFPS());
            }
            CThing* plistener = GetCurrentListener();
            if (plistener && !plistener->IsDead() && ptalker != plistener) {
                CTCTargetingBase* ptc_talker_targeting;
                CTCTargetingBase* ptc_listener_targeting;
                if (ptalker->GetTC(TCI_TARGETING, &ptc_talker_targeting))
                    ptc_talker_targeting->SetPScriptOverrideInterestingThing(plistener);
                if (plistener->GetTC(TCI_TARGETING, &ptc_listener_targeting))
                    ptc_listener_targeting->SetPScriptOverrideInterestingThing(ptalker);
            }
        } else {
            Manager->RemoveConversation(ConversationIndex, false);
            return;
        }
    }
    CThing* ptalker = GetCurrentSpeaker();
    CTCLook* ptc_talker_look;
    if (ptalker->GetTC(TCI_LOOK, &ptc_talker_look)) ptc_talker_look->TrackNearestInterestingThing(true);
    CThing* plistener = GetCurrentListener();
    if (plistener && !plistener->IsDead()) {
        CTCLook* ptc_listener_look;
        if (plistener->GetTC(TCI_LOOK, &ptc_listener_look)) ptc_listener_look->TrackNearestInterestingThing(true);
    }
}

#include <string.h>
bool CScriptConversation::IsValid() const {
    if (PeopleInConversation.empty()) return false;
    for (unsigned i=0; i<PeopleInConversation.size(); ++i) {
        const CIntelligentPointer<CThing>& person=PeopleInConversation[i];
        if (!person.Get() || person->IsDead()) return false;
    }
    return true;
}

#include <stdio.h>
#include <wchar.h>
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CFileInformation.h"
#include "engine/CRightHandedSet.h"
#include "engine/ECollideType.h"
#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"
#include "engine/CFontBank.h"
#include "engine/CDateAndTime.h"
#include "engine/CCamera.h"
#include <stdlib.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) { abort(); }
CCharString::CCharString():PStringData(0) {}
CCharString::~CCharString() {}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) {}
class Participant : public CThing {
public:
    void SetDeceased(bool value) { Dead=value; }
    void ClearComponents() { memset(&UsingComponents,0,sizeof(UsingComponents)); Components.clear(); }
    void Attach(ETCInterfaceType id, CTCBase* component) {
        UsingComponents._M_w[id/32] |= 1UL << (id%32);
        Components.push_back(std::pair<ETCInterfaceType,CTCBase*>(id,component));
    }
};
static CBaseObject* values[3];
static const CBaseIntelligentPointer* slots[3];
static unsigned count, lookups;
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++lookups;
    for (unsigned n=0;n<count;++n) if (slots[n]==this) return values[n];
    abort();
}
CBaseIntelligentPointer::CBaseIntelligentPointer() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}


#include "engine/CGameDefinitionManager.h"
#include "engine/CWorldMap.h"
#include "engine/CPlayerManager.h"
#include "engine/CNavigatorManager.h"
static CThingManager* sceneThings;
static CWorldMap* sceneMap;
CThingManager::CThingManager(const CMainGameComponent& c,const CGameDefinitionManager& defs,CWorld& w,CPlayerManager& p,CNavigatorManager& nav,unsigned long* seed,unsigned long paused,unsigned long,unsigned long)
    :CClassFactory(0),Component(c),DefinitionManager(defs),World(w),WorldMap(*sceneMap),WorldSeed(seed),PlayerManager(p),NavigationManager(nav),NonScriptedEntitesPauseMode(paused!=0) {}
CThingManager::~CThingManager() {}
CClassFactory::CClassFactory(unsigned char) {}
static NGameText::CDataBank *fixtureBank;
static CFontBank *fixtureFont;
static CWorld *fixtureWorld;
static NGameText::CTextEntry *fixtureEntry;
static NGameText::CGroupEntry *fixtureGroup;
static CASoundBank *fixtureSounds;
static CLipSyncDataBank *fixtureLips;
static CLipSyncDataBankEntry *fixtureClip;
static CTCTalk *fixtureTalk;
static int textMode, subtitles, speech, randomLips, groups, records, targets, looks, stops;
static bool timerBefore, playing, loaded, hasEntry, hasBank, hasLips, hasClip, desiredStereo;
static long soundIndex;
static float lastDuration;
static unsigned long testSeed;
static CCPPointerInfo bankCount(1,0,0),fontCount(1,0,0);
CGame::CGame() {}
CGame::~CGame() {}
CGameComponent::CGameComponent(CGame& g):Game(g) {}
CGameComponent::~CGameComponent() {}
CMainGameComponent::CMainGameComponent(CGame& g,const CMainGameComponentInit&):CGameComponent(g),PWorld(fixtureWorld) {
    PMainGameComponent=this;
    PTextBank.ShareData(fixtureBank,&bankCount);
    PCutSceneMainFont.ShareData(fixtureFont,&fontCount);
}
CMainGameComponent::~CMainGameComponent(){ PMainGameComponent=0; }
template<class T> boost::scoped_ptr<T>::~scoped_ptr() {}
template<> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::~CTBaseSingletonNoDefaultAlloc() {}
NGameText::CDataBank::CDataBank() {}
NGameText::CDataBank::~CDataBank() {}
CTCBase::CTCBase(CThing& thing):ParentThing(&thing) {}
CTCTalk::CTCTalk(CThing& thing):CTCBase(thing) {}
CTCTargetingBase::CTCTargetingBase(CThing& thing):CTCBase(thing) {}
CTCLook::CTCLook(CThing& thing):CTCBase(thing) {}
class Talking : public CTCTalk {
public:
    Talking(CThing& thing):CTCTalk(thing) {}
    ETCInterfaceType GetInterfaceType() const {return TCI_TALK;}
    CCharString GetClassTypeName() const {abort();}
};
class Targeting : public CTCTargetingBase {
public:
    Targeting(CThing& thing):CTCTargetingBase(thing) {}
    CCharString GetClassTypeName() const {abort();}
};
class Looking : public CTCLook {
public:
    Looking(CThing& thing):CTCLook(thing) {}
    CCharString GetClassTypeName() const {abort();}
};
class SampleBank : public CASoundBank {
public:
    void Open(const CWideString&) {abort();}
    void Close() {abort();}
    void SetBinaryLocation(const CWideString&) {abort();}
    CCountedPointer<const CASoundBankSoundData> GetSoundData(long,bool) const {abort();}
    bool IsSoundDataLoaded(long,bool) const {abort();}
    float GetSoundDuration(long) const {abort();}
    void SetAtmosVolume(float) {abort();}
    void SetAsAtmosBank() {abort();}
};
class Mixer : public CASoundManager {public:
    void PlayMusic(const CWideString&,unsigned long,unsigned long,float,float,long){abort();}
    void InitAtmos(CAtmosMap*,float,float,long){abort();}
    bool AddAtmos2Map(const CCharString&,long,float,float,float){abort();}
    bool NewChannel(const CCharString&,const CCharString&,long,long,float){abort();}
    bool SetChannelGain(const CCharString&,const CCharString&,float,float){abort();}

    long GetBlockValue(const C2DCoordI& block) {abort();}
    float GetBlockHeight(const C2DCoordI& block) {abort();}
    CASoundBank* CreateSoundBank(const CWideString& fileName) {abort();}
    void SetEnableAtmos(bool enable) {abort();}
    CASoundEmitter* Create3DEmitter(const C3DVector& position) {abort();}
    void DestroyPEmitter(CASoundEmitter* emitter) {abort();}
    void SetOutputConfigurationToHeadphones(bool headphones) {abort();}
    bool IsOutputConfigurationSetToHeadphones() {abort();}
    CASoundEmitter& Get2DEmitter() {abort();}
    unsigned long GetNoFreeEmitters() const {abort();}
    CASoundReceiver& GetReceiver() {abort();}
    void StopSound(unsigned long sampleID) {abort();}
    bool IsSoundPlaying(unsigned long sampleID) const {abort();}
    void StopAllSounds() {abort();}
    void StopMusic(unsigned long fadeOutMS) {abort();}
    void SetOutputPCMBufferCount(unsigned long count) {abort();}
    void SetOutputPCMBufferSampleSize(unsigned long size) {abort();}
    void SetOutputPCMPreloadBufferCount(unsigned long count) {abort();}
    void SetDiskByteGranularity(unsigned long granularity) {abort();}
    void SetDiskFrontBufferCount(unsigned long count) {abort();}
    void SetDiskBackBufferCount(unsigned long count) {abort();}
    void SetAtmosMapBlendTime(float time) {abort();}
    void SetDistanceModelRolloff(float rolloff) {abort();}
    void SetAtmosSFXDampingDistance(float distance) {abort();}
    void SetAtmosSFXDampingWeight(float weight) {abort();}
    void SetReverbParameters(const CReverbParameters& parameters) {abort();}
    void SetReverbLevel(float level, float time) {abort();}
    void SetReverbTailWaitTimeMS(float time) {abort();}
    void SetReverbFadeUpTimeMS(float time) {abort();}
    void SetReverbFadeDownTimeMS(float time) {abort();}
    void SetHRTFHemisphereMirroring(bool mirroring) {abort();}
    void SetMonitorAllowedPostStopTailDurationMS(unsigned long duration) {abort();}
    bool NewAtmos(const CCharString& name, long groupMask) {abort();}
    void DeleteAllAtmoses() {abort();}
    void StopAllAtmos() {abort();}
    void SendLibCommand(const CCharString& command) {abort();}
    void SetPlatform2DGain(float gain) {abort();}
    void SetPitchFader(unsigned long groupMask, float pitch) {abort();}
    void SetGainFader(unsigned long groupMask, float gain, float fadeTime) {abort();}
    float GetGainFader(unsigned long groupMask) {abort();}
    float GetInstantGainFader(unsigned long groupMask) {abort();}
    bool GetMusicOffset(float& offset) {abort();}
    void FreezeAtmosMaps(bool freeze) {abort();}
    bool ExtractMetaData(const CWideString& fileName, long flags) {abort();}
};
static int removes;
static CScriptConversationManager* expected_manager;
static long expected_index;
CScriptConversationManager::CScriptConversationManager() {}
void CScriptConversationManager::RemoveConversation(long index, bool immediate) {
    if (this != expected_manager || index != expected_index || immediate) abort();
    ++removes;
}
CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
long CMainGameComponent::ConstantFPS = 30;

template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass(new CPlayerGui());
CASoundManager* PSoundManager = 0;
unsigned long CCharString::GetCRC() const { return 823; }
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long) const { return textMode ? 19 : 0; }
unsigned long CBankFile::GetEntryDataType(unsigned long) const { return textMode==2 ? 1 : 0; }
CIVCountedPointer<const NGameText::CGroupEntry> NGameText::CDataBank::GetPGroupEntry(unsigned long id,bool load) const { if(id!=19 || !load)abort();++groups;CIVCountedPointer<const CGroupEntry> out;out.Reset(fixtureGroup);return out; }
CIVCountedPointer<const NGameText::CTextEntry> NGameText::CDataBank::GetPTextEntry(unsigned long id,bool load) const { if(id!=(textMode==2?345U:19U) || !load)abort();++records;CIVCountedPointer<const CTextEntry> out;out.Reset(hasEntry?fixtureEntry:0);return out; }
unsigned long* CWorld::GetWorldSeed() const { return &testSeed; }
unsigned long FABLE_FASTCALL GFRandom(unsigned long range,unsigned long* seed) { if(range!=2 || seed!=&testSeed)abort();return 1; }
CASoundBank* CASoundManager::GetPSoundBank(const CCharString& symbol) const { if(&symbol!=&fixtureEntry->SpeechBank || this!=PSoundManager)abort();return hasBank?fixtureSounds:0; }
const CLipSyncDataBank* CASoundManager::GetPLipSyncBank(const CASoundBank& bank) const { if(&bank!=fixtureSounds)abort();return hasLips?fixtureLips:0; }
const CLipSyncDataBankEntry* CLipSyncDataBank::PeekLipSyncInfo(unsigned long index) const { if(index!=(unsigned long)soundIndex || this!=fixtureLips)abort();return hasClip?fixtureClip:0; }
long CASoundBank::GetSoundIndexFromSymbol(const CCharString&) const { if(this!=fixtureSounds)abort();return soundIndex; }
CTCTalk::ESpeechPlaybackResult CTCTalk::PlaySpeech(CASoundBank& bank,long index,bool first,const CCharString& narrator,NSpeechGainManager::EDialogueLayer layer,bool stereo,bool last) { if(this!=fixtureTalk || &bank!=fixtureSounds || index!=soundIndex || first || &narrator!=&fixtureEntry->Narrator || (int)layer!=1 || stereo!=desiredStereo || !last)abort();++speech;return static_cast<ESpeechPlaybackResult>(0); }
bool CTCTalk::IsSpeechSampleLoadedAndPlaying() const { return loaded; }
bool CTCTalk::IsSpeechSamplePlaying() const { return playing; }
void CTCTalk::StopCurrentSpeech() { ++stops; }
void CTCTalk::PlayRandomLipMovement() { ++randomLips; }
void CTCTargetingBase::SetPScriptOverrideInterestingThing(CThing*) { ++targets; }
bool CTCLook::TrackNearestInterestingThing(bool) { ++looks;return true; }
CWideString::CWideString():PStringData(0) {}
CWideString::~CWideString() {}
CWideString::CWideString(const CWideString& text):PStringData(text.PStringData) {}
CWideString CCharString::ToWideString() const { return CWideString(); }
CWideString NGameText::CTextEntry::GetText() const { if(this!=fixtureEntry)abort();return CWideString(); }
CCharString FABLE_FASTCALL operator+(const char* prefix,const CCharString& symbol) { if(strcmp(prefix,"SND_") || &symbol!=&fixtureEntry->SoundName)abort();return CCharString(); }
CWideString FABLE_FASTCALL operator+(const wchar_t* prefix,const CWideString&) { if(wcscmp(prefix,L"(HC)"))abort();return CWideString(); }
void CSubtitleRenderer::SetText(const CFontBank& font,const CWideString&,unsigned long flags,float seconds,bool click,bool pause) { if(&font!=fixtureFont || flags!=2 || click || !pause)abort();++subtitles;lastDuration=seconds; }
static void Advanced();
int main() {
    Participant people[3];
    for(unsigned n=0;n<3;++n)people[n].ClearComponents();
    CScriptConversationManager manager;
    expected_manager = &manager;
    for(count=0;count<=3;++count) {
        CScriptConversation c;
        c.Manager = &manager;
        expected_index = c.ConversationIndex = 92+count;
        c.SoundIn2D = false;
        c.PlayDuringCutScenes = true;
        CIntelligentPointer<CThing> ptr;
        for(unsigned n=0;n<count;++n)c.PeopleInConversation.push_back(ptr);
        for(unsigned n=0;n<count;++n)slots[n]=&c.PeopleInConversation[n];
        unsigned combinations=1;
        for(unsigned n=0;n<count;++n)combinations*=3;
        CScriptConversation::CConversationLine line;
        line.PersonSpeaking=0;line.PersonSpokenTo=-1;line.ShowSubtitle=false;
        c.Conversation.push_back(line);
        for(unsigned i=0;i<combinations;++i) {
            bool valid = count>0;
            unsigned code=i;
            for(unsigned n=0;n<count;++n){
                unsigned state=code%3;code/=3;values[n]=state?&people[n]:0;
                people[n].SetDeceased(state==1);if(state!=2) valid=false;
            }
            for(int started=0;started<2;++started)
                for(int frames=-1;frames<=3;++frames)
                    for(int listener=-1;listener<(int)count;++listener){
                        c.CurrentLine=0;c.FramesLeftBeforeNewLine=frames;
                        c.Conversation[0].PersonSpokenTo=listener;
                        c.StartedCurrentLineSpeech=started!=0;removes=0;
                        int remaining=frames-(valid && started?1:0);
                        c.FrameUpdate();
                        if(c.FramesLeftBeforeNewLine!=remaining ||
                            c.CurrentLine!=(valid && remaining<=0?1:0) ||
                            removes!=(!valid || remaining<=0?1:0) ||
                            c.StartedCurrentLineSpeech!=(started!=0))abort();
                    }
        }
    }
    Advanced();
    puts("006e5a00_TEST PASS");
    return 0;
}

void CIVCountedPointeeBase::Delete() const { if(this!=fixtureEntry && this!=fixtureGroup)abort(); }
static void Advanced() {
    CWorld world;fixtureWorld=&world;
    NGameText::CDataBank bank;fixtureBank=&bank;
    CFontBank font;fixtureFont=&font;
    CGame game;CMainGameComponentInit init;CMainGameComponent gameComponent(game,init);
    NGameText::CTextEntry entry;fixtureEntry=&entry;
    NGameText::CGroupEntry group;fixtureGroup=&group;
    group.Entries.push_back(123);group.Entries.push_back(345);
    Mixer mixer;PSoundManager=&mixer;SampleBank sounds;fixtureSounds=&sounds;
    CLipSyncDataBank lips;fixtureLips=&lips;
    static CLipSyncDataBankEntry clip;fixtureClip=&clip;
    Participant speaker,listener; speaker.SetDeceased(false);listener.SetDeceased(false);
    Talking talk(speaker);fixtureTalk=&talk;
    Targeting left(speaker),right(listener);Looking speakerLook(speaker),listenerLook(listener);
    CScriptConversation c;CScriptConversationManager mgr;c.Manager=expected_manager=&mgr;c.ConversationIndex=expected_index=159;
    c.PlayDuringCutScenes=true;
    CIntelligentPointer<CThing> ptr;c.PeopleInConversation.push_back(ptr);c.PeopleInConversation.push_back(ptr);
    count=2;slots[0]=&c.PeopleInConversation[0];slots[1]=&c.PeopleInConversation[1];values[0]=&speaker;values[1]=&listener;
    CScriptConversation::CConversationLine line;line.PersonSpeaking=0;line.PersonSpokenTo=1;line.ShowSubtitle=false;c.Conversation.push_back(line);
    CWorldMap map;sceneMap=&map;CGameDefinitionManager defs;CPlayerManager players;CNavigatorManager nav;
    CThingManager active(gameComponent,defs,world,players,nav,&testSeed,0,0,0);
    CThingManager paused(gameComponent,defs,world,players,nav,&testSeed,1,0,0);
    for(int m=0;m<8;++m) {
        speaker.ClearComponents();listener.ClearComponents();
        if(m&2){speaker.Attach(TCI_TARGETING,&left);listener.Attach(TCI_TARGETING,&right);}
        if(m&1)speaker.Attach(TCI_TALK,&talk);
        if(m&4){speaker.Attach(TCI_LOOK,&speakerLook);listener.Attach(TCI_LOOK,&listenerLook);}
        for (int allow=0; allow<2; ++allow)
            for (int pause=0;pause<2;++pause)
                for(int sound=0;sound<4;++sound)
                    for(int who=-1;who<=1;++who)
                        for(int caption=0;caption<2;++caption) {
                            sceneThings=pause?&paused:&active;
                            c.PlayDuringCutScenes=allow!=0;c.CurrentLine=0;c.FramesLeftBeforeNewLine=9;
                            c.StartedCurrentLineSpeech=false;c.Conversation[0].PersonSpokenTo=who;
                            c.Conversation[0].ShowSubtitle=caption!=0;
                            CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(false);
                            playing=(sound&1)!=0;loaded=(sound&2)!=0;removes=stops=looks=0;
                            c.FrameUpdate();
                            bool removed=pause && !allow;
                            bool started=!removed && (m&1) && (!playing || loaded);
                            if(removes!=(removed?1:0) || stops!=(removed && (m&1)?1:0) ||
                               c.FramesLeftBeforeNewLine!=9-(started?1:0) || c.CurrentLine!=0 ||
                               c.StartedCurrentLineSpeech!=started || CPlayerGui::Get().GetSubtitleRenderer().UpdateTimer!=(started && caption) ||
                               looks!=(!removed && (m&4)?1+(who>=0):0)) abort();
                        }
        c.Conversation[0].PersonSpokenTo=1;c.PlayDuringCutScenes=true;
        for(textMode=0;textMode<3;++textMode) for(unsigned flags=0;flags<256;++flags) {
            hasEntry=(flags&1)!=0;hasBank=(flags&2)!=0;hasLips=(flags&4)!=0;hasClip=(flags&8)!=0;
            playing=(flags&16)!=0;loaded=(flags&32)!=0;desiredStereo=(flags&64)!=0;
            bool sub=(flags&128)!=0;soundIndex=(flags%3==0)?0:17;
            bool speaks=textMode && hasEntry && hasBank && soundIndex>0 && (m&1);
            bool shortClip=textMode && hasEntry && hasBank && soundIndex>0 && hasClip && hasLips;
            float duration=shortClip?clip.GetDuration():2.5f;
            c.CurrentLine=-1;c.FramesLeftBeforeNewLine=17;c.StartedCurrentLineSpeech=false;c.SoundIn2D=desiredStereo;
            c.Conversation[0].ShowSubtitle=sub;entry.IVRefCount=2;group.IVRefCount=2;
            CPlayerGui::Get().GetSubtitleRenderer().SetAsUpdatingTimer(true);
            speech=randomLips=subtitles=groups=records=targets=looks=stops=removes=0;
            c.FrameUpdate();
            if(c.CurrentLine!=0 || c.FramesLeftBeforeNewLine!=static_cast<long>(ceil((duration+(textMode?0.5:0.0))*30.0)) ||
               c.StartedCurrentLineSpeech!=(speaks?(!playing||loaded):true) || speech!=(int)speaks ||
               randomLips!=(!textMode && (m&1)?1:0) || subtitles!=(sub && (!textMode || hasEntry)?1:0) ||
               (subtitles && lastDuration!=duration) || groups!=(textMode==2) || records!=(textMode!=0) ||
               targets!=(m&2?2:0) || looks!=(m&4?2:0) || stops || removes ||
               entry.IVRefCount!=(textMode && hasEntry?1UL:2UL) || group.IVRefCount!=(textMode==2?1UL:2UL))abort();
        }
    }
}


CInitBaseClass::CInitBaseClass() : Valid(false) {}
CInitBaseClass::~CInitBaseClass() {}
void CGameComponent::SetQuit() { abort(); }
void CGameComponent::Init() { abort(); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
bool CMainGameComponent::OnPostDeviceReset() { abort(); }
void CMainGameComponent::OnPreDeviceReset() { abort(); }
void CMainGameComponent::ChangeTextureColourDepth(long) { abort(); }
bool CMainGameComponent::Run(CGameComponent * *) { abort(); }
CCharString CBankFile::GetEnumerationType(unsigned long) const { abort(); }
CDateAndTime CBankFile::GetLastModifiedTime(CCharString const &) { abort(); }
bool CBankFile::IsDiskFile(unsigned long,unsigned long) { abort(); }
void CBankFile::PrepareDataForInclusion(unsigned long,CArray<CCharString> const &,unsigned long,CCountedPointer<CBankStateBlock>,CDataOutputStream &,CDataOutputStream &) { abort(); }
void CBankFile::NotifyPostEntriesLoaded() { abort(); }
void CBankFile::NotifyEntryRemoved(unsigned long) { abort(); }
void CBankFile::NotifyEntryUpdated(unsigned long,unsigned long,CArray<char> const &) { abort(); }
void CBankFile::NotifyEntryAdded(unsigned long,unsigned long,CArray<char> const &) { abort(); }
void CBankFile::NotifyBankOpened() { abort(); }
void CBankFile::NotifyBankSize(unsigned long,CArray<CBankFileDataTypeCount> const &) { abort(); }
unsigned long CBankFile::AdjustUpdateEntries() { abort(); }
unsigned long NGameText::CDataBank::GetDataFormatVersion() { abort(); }
void CBankFile::Update() { abort(); }
void CBankFile::AddEntryMultipleFiles(CCharString const &,unsigned long,CArray<CCharString> const &,CCountedPointer<CBankStateBlock>) { abort(); }
void CBankFileAsync::Close() { abort(); }
void CBankFileAsync::OpenFileReadWrite(CWideString const &,unsigned long,unsigned long) { abort(); }
bool CBankFileAsync::OpenFileReadOnly(CWideString const &,unsigned long) { abort(); }
void CBankFileAsync::OpenReadWrite(CCharString const &,unsigned long,unsigned long) { abort(); }
bool CBankFileAsync::OpenReadOnly(CCharString const &,unsigned long) { abort(); }
CBankFileAsync::~CBankFileAsync() {}
void CBankFile::Close() { abort(); }
void CBankFile::OpenFileReadWrite(CWideString const &,unsigned long,unsigned long) { abort(); }
bool CBankFile::OpenFileReadOnly(CWideString const &,unsigned long) { abort(); }
void CBankFile::OpenReadWrite(CCharString const &,unsigned long,unsigned long) { abort(); }
bool CBankFile::OpenReadOnly(CCharString const &,unsigned long) { abort(); }
CBankFile::~CBankFile() {}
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
CTCBase::~CTCBase() {}
void CTCTargetingBase::UpdateNearestInterestingThing() { abort(); }
bool CTCTargetingBase::IsTargetedThingInRange(unsigned long) const { abort(); }
bool CTCTargetingBase::GetTargetedPos(C3DVector &,float) const { abort(); }
CThing * CTCTargetingBase::GetPTargetLockedThing() const { abort(); }
CThing * CTCTargetingBase::GetPProjectileTargetedThing() const { abort(); }
void CTCTargetingBase::SetPTargetedThing(CThing *) { abort(); }
CThing * CTCTargetingBase::GetPTargetedThing() const { abort(); }
CThingCreatureBase * CTCTargetingBase::GetPBestCreatureForInteractionType(ECreatureInteractionType) const { abort(); }
CThingCreatureBase * CTCTargetingBase::GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType,float,float) const { abort(); }
CThing * CTCTargetingBase::GetPBestThingForProjectileTargetingLock() const { abort(); }
CThingCreatureBase * CTCTargetingBase::GetPBestEnemyCreatureForAttack() const { abort(); }
CThing * CTCTargetingBase::GetPBestThingForMeleeAttack() const { abort(); }
ETCInterfaceType CTCTargetingBase::GetInterfaceType() const { abort(); }
void CTCTargetingBase::BulletTimeFrameUpdate() { abort(); }
void CTCTargetingBase::OnInitialActivate() { abort(); }
CTCTargetingBase::~CTCTargetingBase() {}
bool NGraphicAppearance::CAGraphicAppearanceComponent::IsAppearanceSentEveryRenderFrame() { abort(); }
void NGraphicAppearance::CAGraphicAppearanceComponent::GetTexturesUsed(std::vector<long,std::allocator<long> > &) const { abort(); }
void NGraphicAppearance::CAGraphicAppearanceComponent::GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const { abort(); }
void CTCLook::OnAppearanceClear() { abort(); }
bool CTCLook::OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &,NGraphicAppearance::CGraphicAppearanceDrawInfo const &) { abort(); }
CCharString CTCLook::GetClassTypeName() const { abort(); }
ETCInterfaceType CTCLook::GetInterfaceType() const { abort(); }
void CTCLook::FrameUpdate() { abort(); }
bool CTCLook::HasFrameUpdate() const { abort(); }
void CTCLook::OnInitialActivate() { abort(); }
void CTCLook::OnCreate() { abort(); }
NGraphicAppearance::CAGraphicAppearanceComponent::CAGraphicAppearanceComponent() {}
CTCLook::~CTCLook() {}
CWorld::~CWorld() {}
CIDrawEnvironment const * CWorld::DrawGetEnvironment() const { abort(); }
CIDrawWorldMap const * CWorld::DrawGetWorldMap() const { abort(); }
CProceduralTexture const * CWorld::DrawGetProceduralTexture() const { abort(); }
CWorldMap const & CWorld::PeekWorldMap() const { abort(); }
CWorldMap & CWorld::GetWorldMap() { abort(); }
void CWorld::PreparePrimitivesForEngine(CEnginePrimitivePrepareInfo const &) { abort(); }
void CWorld::Uninitialise() { abort(); }
void CWorld::Init() { abort(); }
C3DVector CWorld::GetGameLODCentre() const { abort(); }
void CWorld::PostInit(CDisplayEngine &) { abort(); }
CCamera CWorld::GetCurrentRenderCamera() const { abort(); }
CCamera CWorld::GetCurrentRenderCamera(CInterpolationInfo const &) const { abort(); }
CThingManager const & CWorld::PeekThingManager() const { abort(); }
CThingManager & CWorld::GetThingManager() { return *sceneThings; }
void CWorld::LoadWorldFromFile(CAFile &,long) { abort(); }
void CWorld::PostLoadInit() { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::UnloadResource() { abort(); }
CResource::CResource() { IVRefCount=1; }
CResource::~CResource() {}
void CASoundManager::SetHeadroomBits(unsigned long) { abort(); }
void CASoundManager::SetHeadRelativePosition(C3DVector const &) { abort(); }
bool CASoundManager::GetExclusiveMode() const { abort(); }
void CASoundManager::SetExclusiveMode(bool) { abort(); }
bool CASoundManager::CanAllocateEmitter() { abort(); }
void CASoundManager::Update() { abort(); }
CASoundManager::~CASoundManager() {}
CASoundBank::~CASoundBank() {}
bool CASoundBank::IsCriteriaRegistered(const CCharString&) const {abort();}
bool CASoundBank::IsAtmosBank() const {abort();}
CIDrawWorld::~CIDrawWorld() {}

NGraphicAppearance::CAGraphicAppearanceComponent::~CAGraphicAppearanceComponent() {}

void CThingManager::OnDeleteClass(CClass &) { abort(); }
void CThingManager::OnCreateClass(CClass &) { abort(); }
void CClassFactory::AddNewClassType(CClassTypeInit const &) { abort(); }
CClassFactory::~CClassFactory() {}
void CClassFactory::OnDeleteClass(CClass &) { abort(); }
void CClassFactory::OnCreateClass(CClass &) { abort(); }
CGameDefinitionManager::~CGameDefinitionManager() {}
CGameDefinitionManager::CGameDefinitionManager() {}

void CGameDefinitionManager::InitAndCompile() { abort(); }
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
CDefinitionManager::~CDefinitionManager() {}
CResourceList::~CResourceList() {}
CFailedAllocationHandler::~CFailedAllocationHandler() {}
#include <stdio.h>
#include <string.h>
#include <assert.h>

struct GuildInput {
    unsigned char empty, delay, map, alive, inventory, owned, has_def, kind, health, hero, sound, speech, lips, text, refs;
};
struct GuildResult {
    long end, delay, graphic;
    unsigned long trace;
    GuildResult() : end(0), delay(0), graphic(0), trace(1) {}
    void Event(unsigned int n) { trace=trace*11+n; }
    bool operator==(const GuildResult& other) const {
        return end==other.end && delay==other.delay && graphic==other.graphic && trace==other.trace;
    }
};
static GuildResult ExpectedGuild(const GuildInput& q) {
    GuildResult r;
    r.delay=q.delay;
    if (q.empty) return r;
    if (!q.delay) {
        r.delay=110;
        if (q.map==2 && q.alive && q.sound) r.Event(1);
    }
    if (r.delay>=50 || !q.alive || (q.inventory && q.has_def && !q.owned)) return r;
    if ((q.kind==1 && q.health>=10) || (q.kind==2 && q.health>=5)) { r.Event(7); return r; }
    if (q.hero==2) r.Event(2);
    r.Event(3); r.graphic=7;
    bool sample=q.sound && q.speech>=5;
    if (sample) r.Event(4);
    if (q.sound && q.speech>=3 && q.refs==1) r.Event(5);
    if (!(q.sound && q.speech==6)) r.Event(q.text==2?8:6);
    r.Event(7); r.end=(sample && q.lips==2)?125:200; r.delay=0;
    return r;
}
static unsigned int RandGuild(unsigned int& state) { state=state*1664525u+1013904223u; return state>>12; }
static GuildInput GenerateGuild(unsigned int& seed) {
    GuildInput q;
    static const unsigned char delay[]={0,5,49,50,51,12,12,12};
    static const unsigned char health[]={0,4,5,8,10,12};
    q.empty=RandGuild(seed)%19==0; q.delay=delay[RandGuild(seed)%8]; q.map=RandGuild(seed)%3; q.alive=RandGuild(seed)%11!=0;
    q.inventory=RandGuild(seed)%2; q.owned=RandGuild(seed)%2; q.has_def=RandGuild(seed)%2;
    q.kind=RandGuild(seed)%4; q.health=health[RandGuild(seed)%6]; q.hero=RandGuild(seed)%3; q.sound=RandGuild(seed)%2;
    q.speech=RandGuild(seed)%7; q.lips=RandGuild(seed)%3; q.text=RandGuild(seed)%3; q.refs=1+RandGuild(seed)%2;
    return q;
}

#if defined(_MSC_VER) && defined(_M_IX86)
// 0064a9c8 NPlayerGui::CDrawGuildSeal::DisplayNextMessage
// Leaf: ?DisplayNextMessage@CDrawGuildSeal@NPlayerGui@@QAEXXZ
// Flags: none
#ifdef _MSC_VER
#pragma optimize("y",off)
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_ADD_COPY_RHS_X_PASS23
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_CRIME_CTOR
#define FABLE_RETAIL_C2DBOXF_CORNERS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_INCLUDE_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_NPLAYERGUI_ANCHORS
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISCHILD
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_CWORLD_UPDATEINPUT
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_NOINLINE_COMPARE_ZERO
#define FABLE_RETAIL_GUILDSEAL_DEQUE_POP_PASS30
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#define FABLE_RETAIL_CBASICSTRING_CHAR_COMPARE_MINIMAP_PASS26
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26
#define FABLE_RETAIL_GUILDSEAL_STL_OWNERS_PASS30
#define FABLE_RETAIL_DISPLAYNEXTMESSAGE_PASS30
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_BANKSAMPLE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_NGAMETEXT_TEXTENTRY_SPEECH
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_TEXT_EQ
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(strcmp)
#endif
#include "fable_string.h"
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s",off)
#pragma optimize("ty",on)
#endif
#include "stlport/fable_thing_bitset.h"
#ifdef _MSC_VER
#pragma optimize("y",off)
#pragma optimize("s",on)
#endif
#include "engine/EEnginePrimitiveType.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#include "engine/CIEngine.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventory.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/ThingAlive.h"
#include "engine/NPlayerGui_Graphics.h"

#include "engine/CMainGameComponent.h"
#include "engine/CTCHero.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CASoundManager.h"
#include "engine/CASoundBank.h"
#include "engine/CLipSyncDataBank.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "engine/CSoundPair.h"
#include "engine/CSoundInit.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CGameScriptInterface.h"

// Descriptive: 0129D25C is the read-only failed sample ID. This spelling is already bound by 006D1E30.
extern const unsigned long INVALID_SAMPLE_ID;

// Inline-budget: 0064AB72, 0064AB96 and 0064AD65 expand the public string comparisons. 004115A0 remains out of line.
#ifdef _MSC_VER
#pragma optimize("y",off)
#pragma optimize("s",on)
#endif
void NPlayerGui::CDrawGuildSeal::DisplayNextMessage()
{
    CurrentMessageEndFrame = 0;
    if (Messages.empty()) return;
    if (!NextMessageDelayEndFrame) {
        NextMessageDelayEndFrame = CWorld::GetFrame() + CMainGameComponent::GetConstantFPS() * 2;
        const CPlayerGuiDef& gui_def = CPlayerGui::PeekGuiDef();
        std::map<CCharString,long>::const_iterator it = gui_def.ScriptSprites.find("HUD_ORB_QUEST_CORE");
        if (it != gui_def.ScriptSprites.end() && it->second == Messages.front().second) {
            CThingPlayerCreature* phero = GetPlayer().GetPControlledCreature();
            CTCSoundPlayer* ptc_sound_player;
            if (IS_THING_ALIVE(phero) && phero->GetTC(&ptc_sound_player))
                ptc_sound_player->PlayAttachedCriteria("OBJECTIVE_UPDATE", true, false, false, -1);
        }
    }
    if (CWorld::GetFrame() <= NextMessageDelayEndFrame) return;
    CThingPlayerCreature* phero = GetPlayer().GetPControlledCreature();
    if (!IS_THING_ALIVE(phero)) return;
    CTCInventory* ptc_inventory;
    if (phero->GetTC(&ptc_inventory)) {
        long def_index = World.PeekDefinitionManager().GetDefGlobalIndexFromName("OBJECT_GUILD_SEAL_1");
        if (def_index > 0 && ptc_inventory->GetNumberOfItemsOfTypeInInventory(def_index) <= 0) return;
    }
    if (Messages.front().first == "TEXT_QST_080_HEALTH_LOW") {
        if (phero->GetHealth() >= 10.0f) { Messages.pop(); return; }
    } else if (Messages.front().first == "TEXT_QST_080_HEALTH_CRIT") {
        if (phero->GetHealth() >= 5.0f) { Messages.pop(); return; }
    }
    CTCHero* ptc_hero = 0;
    if (phero->GetTC(&ptc_hero) && ptc_hero)
        ptc_hero->GiveTutorialForCategory((ETutorialCategory)20, false);
    SetLevelUpGraphic(Messages.front().second);
    SetEnabled(true);
    float speech_duration = 5.0f;
    bool speech_played = false;
    const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
    CTCSoundPlayer* ptc_sound_player;
    if (phero->GetTC(&ptc_sound_player)) {
        unsigned long index = text_bank.FindIndexBySymbolCRC(Messages.front().first.GetCRC());
        if (index > 0 && text_bank.GetTextInfo(index)) {
            CIVCountedPointer<const NGameText::CTextEntry> entry = text_bank.GetPTextEntry(index, true);
            if (!entry.IsNull()) {
                CASoundBank* bank = PSoundManager->GetPSoundBank(entry->SpeechBank);
                if (bank) {
                    long sound_index = bank->GetSoundIndexFromSymbol("SND_" + entry->SoundName);
                    if (sound_index > 0) {
                        const CLipSyncDataBank* lip_bank = PSoundManager->GetPLipSyncBank(*bank);
                        if (lip_bank) {
                            const CLipSyncDataBankEntry* info = lip_bank->PeekLipSyncInfo(sound_index);
                            if (info) speech_duration = info->GetDuration();
                        }
                        if (ptc_sound_player->PlayAttachedSample(*bank, CSoundPair(sound_index),
                                CSoundInit(), true, false, false) != INVALID_SAMPLE_ID)
                            speech_played = true;
                    }
                }
            }
        }
    }
    if (!speech_played) {
        CWideString text = text_bank.GetTextBySymbol(Messages.front().first);
        if (text == L"") text = Messages.front().first.ToWideString();
        World.GetGameScriptInterface().AddScreenMessage(text.ToCharString(), (ETextGroupSelectionMethod)0);
    }
    CurrentMessageEndFrame = (long)(CWorld::GetFrame() + speech_duration * CMainGameComponent::GetConstantFPS());
    NextMessageDelayEndFrame = 0;
    Messages.pop();
}

#include <string.h>
namespace {
template<class T> struct Image {
    union { double align; unsigned char bytes[sizeof(T)]; };
    T& Ref() {return *reinterpret_cast<T*>(bytes);}
    void Ptr(unsigned off,const void* p) { memcpy(bytes+off,&p,sizeof(p)); }
    void Word(unsigned off,long n) { memcpy(bytes+off,&n,4); }
    long LongAt(unsigned off) const { long n; memcpy(&n,bytes+off,4);return n; }
};
Image<NPlayerGui::CDrawGuildSeal> panel;
Image<CPlayerGuiDef> guiDef;
Image<CMainGameComponent> mainComp;
Image<CPlayerManager> mgr; Image<CPlayer> player; Image<CThingPlayerCreature> creature;
Image<CWorld> world; Image<CGameDefinitionManager> definitions; Image<NGameText::CDataBank> textBank;
Image<CTCHero> hero; Image<CTCSoundPlayer> sounds; Image<CTCInventory> inventory;
Image<CASoundManager> soundMgr; Image<CASoundBank> soundBank;
Image<CLipSyncDataBank> lipBank; Image<CLipSyncDataBankEntry> lipInfo; Image<NGameText::CTextEntry> entry;

typedef std::pair<CCharString,long> Msg;
Image<Msg> message[3]; Image<CCharStringData> msgText, temporary, speechText;
Image<CWideStringData> wide,fallback; Image<CGameScriptInterface> script;
Image<std::_Rb_tree_node<std::pair<const CCharString,long> > > node,head;
struct MapEntry { int key; CTCBase* value; } component[5];
void* scriptSlots[113]; void* releaseSlots[2];
const char* words[]={ "", "TEXT_QST_080_HEALTH_LOW", "TEXT_QST_080_HEALTH_CRIT", "OTHER" };
static GuildInput scenario;
static GuildResult actual;
struct Recorder {
    void Screen(const CCharString& s,ETextGroupSelectionMethod mode) { assert((int)mode==0); const CCharStringData* data = 0;
        const char* chars = 0;
        memcpy(&data, &s, sizeof data); assert(data);
        memcpy(&chars, data, sizeof chars); assert(chars);
        if (strcmp(chars,"LOCALIZED")==0) actual.Event(8);
        else {assert(strcmp(chars,"SYMBOL")==0);actual.Event(6);} }
    void ReleaseEntry() { actual.Event(5); }
};
template<class M> void Slot(void** table,int at,M member) {
    assert(sizeof(member)==sizeof(void*));memcpy(table+at,&member,sizeof(void*));
}
void Data(Image<CCharStringData>& data,const char* chars) {
    data.Ptr(0,chars);data.Word(4,(long)strlen(chars));data.Word(8,(long)strlen(chars)+1);
}
int countComponents;
void Component(int k,CTCBase* ptr) {
    creature.bytes[0x20+k/8]|=static_cast<unsigned char>(1u<<(k%8));
    component[countComponents].key=k;component[countComponents++].value=ptr;
}
GuildResult RunGuild(const GuildInput& q) {
    scenario=q;actual=GuildResult();
    panel.Ptr(8,&mgr.Ref());panel.Ptr(12,&world.Ref());world.Ptr(0x10,&definitions.Ref());world.Ptr(0x38,&script.Ref());script.Ptr(0,scriptSlots);Slot(scriptSlots,112,&Recorder::Screen);
    mainComp.Ptr(0x14,&textBank.Ref());entry.Word(4,q.refs);entry.Ptr(0,releaseSlots);Slot(releaseSlots,1,&Recorder::ReleaseEntry);
    float h=(float)q.health;memcpy(creature.bytes+0xb4,&h,4);float duration=2.5f;memcpy(lipInfo.bytes+4,&duration,4);
    panel.Word(0x5c,0);panel.Word(0x60,937);panel.Word(0x64,q.delay);
    panel.Ptr(0x68,message);panel.Ptr(0x70,message+3);panel.Ptr(0x78,message+!q.empty);
    message[0].Ptr(0,q.kind ? &msgText.Ref() : 0);message[0].Word(4,7);Data(msgText,words[q.kind]);
    node.Word(20,q.map==1?8:7);guiDef.Ptr(0x934,&head.Ref());
    countComponents=0;memset(creature.bytes+0x20,0,36);
    if(q.sound) Component(16,&sounds.Ref());if(q.inventory) Component(17,&inventory.Ref());
    if(q.hero) Component(41,q.hero==2?&hero.Ref():0);
    creature.Ptr(0x44,component);creature.Ptr(0x48,component+countComponents);creature.Ptr(0x4c,component+4);
    panel.Ref().DisplayNextMessage();
    if(panel.LongAt(0x68)!=(long)message) actual.Event(7);
    actual.end=panel.LongAt(0x60);actual.delay=panel.LongAt(0x64);actual.graphic=panel.LongAt(0x5c);return actual;
}
}
CMainGameComponent* CMainGameComponent::PMainGameComponent=&mainComp.Ref();
long CMainGameComponent::ConstantFPS=30;
const unsigned long INVALID_SAMPLE_ID=~0UL;
CASoundManager* PSoundManager=&soundMgr.Ref();
long FABLE_FASTCALL CWorld::GetFrame(){return 50;}
CPlayer& CPlayerManager::GetMainPlayer(){return player.Ref();}
CThingPlayerCreature* CPlayer::GetPControlledCreature()const{return scenario.alive?&creature.Ref():0;}
const CPlayerGuiDef& FABLE_FASTCALL CPlayerGui::PeekGuiDef(){return guiDef.Ref();}
CCharString::CCharString():PStringData(0){}
CCharString::CCharString(const CCharString& arg):PStringData(arg.PStringData){}
CCharString::CCharString(const char* s,long n):PStringData(0){assert(n==-1);Data(temporary,s);PStringData=&temporary.Ref();}
CCharString::~CCharString(){}
CWideString::CWideString():PStringData(0){}
CWideString::CWideString(const CWideString& arg):PStringData(arg.PStringData){}
CWideString::~CWideString(){}
const CWideString& CWideString::operator=(const CWideString& arg){PStringData=arg.PStringData;return *this;}
CWideString CCharString::ToWideString()const{assert(this==(CCharString*)message);CWideString result;CWideStringData* selected=&fallback.Ref();memcpy(&result,&selected,sizeof selected);return result;}
CCharString CWideString::ToCharString()const{assert(PStringData==&wide.Ref()||PStringData==&fallback.Ref());return CCharString(PStringData==&wide.Ref()?"LOCALIZED":"SYMBOL");}
CCharString FABLE_FASTCALL operator+(const char* p,const CCharString& s){assert(strcmp(p,"SND_")==0);return CCharString();}
unsigned long CCharString::GetCRC()const {assert(this==(CCharString*)message);return 0xbeef;}
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&)const{return scenario.has_def?3:0;}
long NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long d)const{assert(d==3);return (long)scenario.owned;}
bool CTCHero::GiveTutorialForCategory(ETutorialCategory c,bool f){assert((int)c==20&&!f);actual.Event(2);return true;}
void NPlayerGui::CDrawGuildSeal::SetEnabled(bool b){assert(b);actual.Event(3);}
unsigned long CTCSoundPlayer::PlayAttachedCriteria(const CCharString&,bool a,bool b,bool c,long value){assert(a&&!b&&!c&&value==-1);actual.Event(1);return 1;}
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long v) const {assert(v==0xbeef);return scenario.speech==0?0:4;}
const NGameText::CDataBankTextEntry* NGameText::CDataBank::GetTextInfo(unsigned long k)const{assert(k==4);return scenario.speech==1?0:reinterpret_cast<const NGameText::CDataBankTextEntry*>(&textBank.Ref());}
CIVCountedPointer<const NGameText::CTextEntry> NGameText::CDataBank::GetPTextEntry(unsigned long k,bool f)const {
    assert(k==4&&f);CIVCountedPointer<const CTextEntry> r;const CTextEntry* v=scenario.speech==2?0:&entry.Ref();
    memcpy(&r,&v,sizeof v);return r;
}
CASoundBank* CASoundManager::GetPSoundBank(const CCharString&)const {return scenario.speech==3?0:&soundBank.Ref();}
long CASoundBank::GetSoundIndexFromSymbol(const CCharString&)const{return scenario.speech==4?0:6;}
const CLipSyncDataBank* CASoundManager::GetPLipSyncBank(const CASoundBank& b)const{assert(&b==&soundBank.Ref());return scenario.lips?&lipBank.Ref():0;}
const CLipSyncDataBankEntry* CLipSyncDataBank::PeekLipSyncInfo(unsigned long i)const{assert(i==6);return scenario.lips==1?0:&lipInfo.Ref();}
CSoundInit::CSoundInit(){}
unsigned long CTCSoundPlayer::PlayAttachedSample(CASoundBank& b,const CSoundPair& p,const CSoundInit&,bool attach,bool x,bool y) {
    assert(&b==&soundBank.Ref()&&p.FirstSound==6&&p.LastSound==6&&attach&&!x&&!y);
    actual.Event(4);return scenario.speech==5?INVALID_SAMPLE_ID:9;
}
const CWideString NGameText::CDataBank::GetTextBySymbol(const CCharString&)const{
    CWideString s;if(scenario.text){CWideStringData* w=&wide.Ref();memcpy(&s,&w,sizeof w);}return s;
}
namespace std {
template<class K,class V,class KeyOfValue,class C,class A>
template<class Key> _Rb_tree_node<V>* _Rb_tree<K,V,KeyOfValue,C,A>::_M_find(const Key&)const{
    return reinterpret_cast<_Rb_tree_node<V>*>(scenario.map?&node.Ref():&head.Ref());
}
template<class T,class A> void deque<T,A>::_M_pop_front_aux(){assert(false);}
template<> bool operator==(const basic_string<unsigned short,char_traits<unsigned short>,allocator<unsigned short> >&,const unsigned short* s) {assert(!*s);return scenario.text==1;}
}

#endif
int main() {
 unsigned int seed=0x64a9c8u, totals[8]={0};
 for(unsigned int i=0;i<8192;++i) {
    GuildInput q=GenerateGuild(seed); GuildResult expected=ExpectedGuild(q);
#if defined(_MSC_VER) && defined(_M_IX86)
    if (!(RunGuild(q)==expected)) { printf("failed case %u\n",i); return 1; }
#endif
    totals[i/1024]=totals[i/1024]*31u+(unsigned int)expected.trace+expected.end*19u+expected.graphic*7u+expected.delay;
 }
 const unsigned int golden[8]={1255431351u,2228781281u,2863698745u,889345762u,207694368u,55710039u,2914911098u,306888125u}; for(unsigned int j=0;j<8;++j) if(totals[j]!=golden[j]) return 1;
 puts("0064a9c8_TEST PASS");return 0;
}

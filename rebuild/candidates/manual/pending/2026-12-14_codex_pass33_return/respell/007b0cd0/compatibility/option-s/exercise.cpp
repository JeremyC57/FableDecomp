#define LIVE
#define REAL_FRAME
#define REAL_END
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

class CThing;
class CPlayer;
class CThingPlayerCreature;
class CPlayerGui;
class CBaseObject;
class CMessageEvent;
class CFishingRodDef;
enum EPlayerMode{Fishing=29};
enum EFishingStage {First=0,Last=5};
enum EMiniGameType{Mini=1};
enum ETutorialCategory{Learn=36};
enum EMessageEventType{Finished=63};
struct Pair{int key;void* value;};
struct Thing {
    unsigned char prefix[32];
    unsigned bits[9];
    Pair *first,*last,*limit;
    unsigned flags;
    unsigned char pad[61];
    unsigned char dead;
    Pair services[6];
    void add(unsigned k,void* p) {
        assert(last<limit && (last==first || last[-1].key<int(k)));
        bits[k/32]|=1u<<(k%32);
        last->key=k;last->value=p;++last;
    }
    void reset(){
        memset(this,0,sizeof *this);
        first=last=services;limit=first+6;
    }
};
struct Rod{
    unsigned pad[10];
    float strain,step,pullStep,lengthStrain,maxDistance;
};
struct Definition {
    unsigned pad[17];
    long level;
    float slow,normal,fast,fastest;
    float weather[3];
    float wait,randomWait,window;
    long hooks,randomHooks;
};
struct FishDef {
    unsigned vptr,refs,pad[14];
    float pull,randomPull,pause,randomPause;
};
struct Fish {
    unsigned base[3];
    FishDef* def;
    float length,weight,speed;
};
struct Experience{unsigned base[3];long level;};
static Thing hero,fish;
static Definition def;
static FishDef settings;
static Fish stats;
static Experience xp;
static Rod rod;
static unsigned frame,seed,worldReads,playerReads,drops,stops[3],nStopped,played,rumble,taught,shows,hides,scored,finished,messages,modeRemoved,regionReads;
static bool caught,absent,noRod;
static const char *lastSound,*lastText,*button1,*button2;
static int region,sound,board;
class CCharString {
public:
    const char* s;
    CCharString(const char* q,long n=-1):s(q){assert(n==-1);}
    ~CCharString(){++drops;}
    bool operator!=(const CCharString& q)const{return strcmp(s,q.s)!=0;}
    bool operator!=(const char* q)const{return strcmp(s,q)!=0;}
    const CCharString& operator=(const CCharString& q){s=q.s;return *this;}
    const CCharString& operator=(const char* q){s=q;return *this;}
};
class CWideString {
public:
    const char* text;
    CWideString(const char* p):text(p){}
    ~CWideString(){}
};
static void words(CCharString& a,CCharString& b){
    CCharString x("a");
    CWideString w("b");
    a=b;a="x";assert(a!=b && a!="y");
}
namespace NGameText {
class CDataBank {
public:
    const CWideString GetTextBySymbol(const CCharString& s)const{return CWideString(s.s);}
};
}
static NGameText::CDataBank bank;
class CMainGameComponent {
protected:
    static long ConstantFPS;
    static CMainGameComponent* PMainGameComponent;
public:
    unsigned char prefix[20];
    NGameText::CDataBank* data;
};
long CMainGameComponent::ConstantFPS=20;
static CMainGameComponent game;
CMainGameComponent* CMainGameComponent::PMainGameComponent=&game;
class CSubtitleRenderer {
public:
    unsigned char bytes[0x120];
    void SetButton1OverrideText(const CCharString& text){button1=text.s;}
    void SetButton2OverrideText(const CCharString& text){button2=text.s;}
};
namespace NPlayerGui {
class CDrawQuestInfo {
public:
    unsigned prefix[15];
    long current;
    unsigned reserved[6];
    void* head;
#ifdef LIVE
    void DisplayMiniGameInfo(bool,EMiniGameType,long);
    void RemoveElement(long id){assert(id==111);++hides;}
    long AddMiniGameBar(EMiniGameType type,long data){assert(type==Mini && !data);++shows;return 111;}
#else
    void DisplayMiniGameInfo(bool show,EMiniGameType type,long data){
        assert(type==Mini && !data);
        if(show)++shows;else ++hides;
        current=show?111:0;
    }
#endif
};
}
typedef NPlayerGui::CDrawQuestInfo Quest;
static Quest quest;
class CPlayerGui {
public:
    unsigned pad[6];
    CSubtitleRenderer subtitle;
    unsigned reserve[36];
    Quest* display;
};
static CPlayerGui gui;
template<class T>class CCountedPointer {public:T* pointer;void* info;};
template<class T>class CTBaseSingletonNoDefaultAlloc{
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui,0};
class CBaseIntelligentPointer {
public:
    unsigned pad;
    void* object;
    CBaseObject* GetPItem()const{return (CBaseObject*)object;}
};
class CPlayer {
public:
    unsigned prefix[13];
    CBaseIntelligentPointer character;
    CThingPlayerCreature* GetPControlledCreature()const{return absent?0:(CThingPlayerCreature*)&hero;}
    void RemoveMode(EPlayerMode mode){assert(mode==Fishing);++modeRemoved;}
};
static CPlayer player;
class CThing {
public:
    CPlayer& GetPlayer(){return player;}
    long GetJoystickDeviceNumber()const{return 0;}
};
class CPlayerManager{
public:
    CPlayer& GetMainPlayer(){++playerReads;return player;}
    const CPlayer& GetMainPlayer()const{++playerReads;return player;}
    void guard(){GetMainPlayer();((const CPlayerManager*)this)->GetMainPlayer();}
};
static CPlayerManager manager;
class C3DVector {public:float x,y,z;};
class CMessageEventManager{
public:
    CMessageEvent* AddMessage(EMessageEventType event,unsigned long fps,const C3DVector& p,CThing* a,CThing* b,float x,float y,long data){
        assert(event==Finished && fps==20 && !p.x && !p.y && !p.z && !a && !b && !x && !y);
        assert(!data || data==reinterpret_cast<long>(&fish));
        ++messages;++finished;caught=data!=0;return 0;
    }
};
static CMessageEventManager events;
class CWorld {
public:
    unsigned pad[24];
    CMessageEventManager* queue;
    unsigned long* GetWorldSeed()const{return (unsigned long*)&seed;}
    static long __fastcall GetFrame(){return frame;}
};
static CWorld world;
class CTCBase {
protected:
    CWorld& GetWorld()const{++worldReads;return world;}
    CPlayerManager& GetPlayerManager(){return manager;}
    const CPlayerManager& PeekPlayerManager()const{return manager;}
public:
    void guard(){GetWorld();GetPlayerManager();PeekPlayerManager();}
};
class CTCSoundPlayer{
public:
    unsigned long PlayAttachedCriteria(const CCharString& s,bool a,bool b,bool c,long id){
        assert((void*)this==&sound && !a && !b && !c && id==-1);
        ++played;lastSound=s.s;return 500+played;
    }
    void StopAttachedSound(unsigned long id){assert((void*)this==&sound && id && nStopped<3);stops[nStopped++]=id;}
};
class CTCHeroOnlineScoreboard {
public:
    enum EOnlineScoreboardActivity{FishWeight=7};
    void UpdateScoreForActivity(EOnlineScoreboardActivity k,float weight,bool flag){
        assert((void*)this==&board && k==FishWeight && weight==stats.weight && !flag);++scored;
    }
};
class CTCHero{
public:
    bool GiveTutorialForCategory(ETutorialCategory category,bool force){assert(category==Learn && !force);++taught;return true;}
};
class CTCRegionDisplay{
public:
    void SetCurrentAreaName(const CWideString& name,float time,bool a,bool b,bool c){
        assert((void*)this==&region && time==-1 && !a && !b && c);lastText=name.text;++regionReads;
    }
};
class Joystick {
public:
    struct Rumble{float level,smooth,attack,decay;bool cumulative;};
    virtual void a0(){}virtual void a1(){}virtual void a2(){}virtual void a3(){}
    virtual void a4(){}virtual void a5(){}virtual void a6(){}virtual void a7(){}
    virtual void a8(){}virtual void a9(){}virtual void a10(){}virtual void a11(){}
    virtual void a12(){}virtual void a13(){}virtual void a14(){}virtual void a15(){}virtual void a16(){}
    virtual void vibrate(long type,const Rumble& args,bool replace){
        assert(type==4 && !replace && !args.cumulative);
        if(args.level==0.35f)assert(args.smooth==0.75f && args.attack==0 && args.decay==def.window);
        else assert(args.level==0.75f && args.smooth==0.25f && args.attack==0.1f && args.decay==0.1f);
        ++rumble;
    }
};
static Joystick joystick;
static CCountedPointer<Joystick> stick={&joystick,0};
class CInputManager {
public:
    unsigned pad[11];
    CCountedPointer<Joystick>* first;
};
static CInputManager input;
CInputManager* GPInputManager=&input;
inline unsigned long __fastcall GFRandom(unsigned long x,unsigned long* p){assert(p==(unsigned long*)&seed && x);return *p%x;}
inline long __fastcall GFROR13(unsigned long x){return (x>>13)|(x<<19);}
class CTCFishing {
public:
    virtual void FrameUpdate();
    Thing* parent;
    unsigned flags;
    CBaseIntelligentPointer fishPtr;
    long stage;
    bool ready;
    long until,presses;
    bool pressed;
    long lastPressed;
    float distance,maximum,strain;
    long reelEnd;
    bool pulling;
    long score;
    const char* text;
    long timer;
    bool shown;
    long started;
    unsigned long reel,escape;
    long weight;
    Definition* data;
    const CFishingRodDef* GetPFishingRodDef()const{return noRod?0:(const CFishingRodDef*)&rod;}
    void state(EFishingStage value){SetStage(value);}
protected:
    void SetStage(EFishingStage value);
#ifdef REAL_END
    void FinishFishing(bool caughtFish);
#else
    void FinishFishing(bool caughtFish){caught=caughtFish;++finished;}
#endif
public:
    void end(bool success){FinishFishing(success);}
};
static void reset(CTCFishing* q,unsigned i,bool play){
    memset(q,0,sizeof *q);
    absent=noRod=caught=false;
    frame=500;seed=i%9;
    worldReads=playerReads=drops=nStopped=played=rumble=taught=shows=hides=scored=finished=messages=modeRemoved=regionReads=0;
    lastText=lastSound=button1=button2=0;
    hero.reset();fish.reset();
    if(play)hero.add(16,&sound);
    hero.add(41,&hero);
    hero.add(104,&xp);
    hero.add(142,&region);
    hero.add(269,&board);
    fish.add(220,&stats);
    gui.display=&quest;quest.current=111;
    gui.subtitle.bytes[0xe0]=1;
    gui.subtitle.bytes[0xe5]=0;
    game.data=&bank;input.first=&stick;
    world.queue=&events;
    player.character.object=&hero;
    q->parent=&hero;q->fishPtr.object=&fish;q->data=&def;q->text="";
    settings.refs=1;stats.def=&settings;stats.weight=float(i+1);stats.speed=10.0f;
    settings.pull=2;settings.pause=3;settings.randomPull=settings.randomPause=4;
    def.wait=3;def.randomWait=5;def.window=1;def.hooks=4;def.randomHooks=3;
    def.level=20;def.fastest=1;def.fast=2;def.normal=3;def.slow=4;
    xp.level=10;
    rod.maxDistance=20;rod.lengthStrain=10;rod.strain=0.5f;
    q->distance=10;q->strain=3;q->reelEnd=frame;q->lastPressed=frame;
}
int main(){
    assert(&hero.dead - (unsigned char*)&hero == 0x91);
    assert(sizeof(CTCFishing)==100 && sizeof(Thing)>=146 && sizeof(CPlayerGui)==460);
    assert(&words && &CBaseIntelligentPointer::GetPItem);
    assert(&CPlayer::GetPControlledCreature && &CPlayer::RemoveMode && &CPlayerManager::guard && &CThing::GetPlayer);
    assert(&CMessageEventManager::AddMessage && &CTCBase::guard);
    assert(&CTCHeroOnlineScoreboard::UpdateScoreForActivity && &CTCSoundPlayer::StopAttachedSound);
    assert(&CSubtitleRenderer::SetButton1OverrideText && &CSubtitleRenderer::SetButton2OverrideText);
    assert(&CTCHero::GiveTutorialForCategory && &CTCSoundPlayer::PlayAttachedCriteria);
    assert(&CTCFishing::GetPFishingRodDef && &CTCFishing::end && &CThing::GetJoystickDeviceNumber);
    assert(&GFRandom && &GFROR13 && &CWorld::GetFrame && &CWorld::GetWorldSeed);
    assert(&NGameText::CDataBank::GetTextBySymbol && &CTCRegionDisplay::SetCurrentAreaName);
#ifdef LIVE
    assert(&Quest::AddMiniGameBar && &Quest::RemoveElement);
#else
    assert(&Quest::DisplayMiniGameInfo);
#endif
    void* sentinel[2]={sentinel,sentinel};quest.head=sentinel;
    unsigned storage[25];
    CTCFishing* q=(CTCFishing*)storage;
    for(unsigned i=0;i<16384;++i){
        reset(q,i,false);
        unsigned old=i%6,next=i/6%6;
        q->stage=old;
        q->ready=(i&64)!=0;
        q->until=135;
        q->state((EFishingStage)next);
        assert(q->stage==long(next) && q->ready==bool(old==next && (i&64)) && q->until==135);

#ifdef REAL_END
        bool play=(i&1)!=0;
        reset(q,i,play);
        bool success=(i&2)!=0;
        absent=(i&4)!=0;hero.dead=(i&8)!=0;
        q->stage=i%6;q->ready=true;
        unsigned first=q->reel=(i&16)?i+91:0;
        unsigned last=q->escape=(i&32)?i+35:0;
        q->end(success);
        if(absent || hero.dead){
            assert(!finished && !nStopped && !drops && !hides && !scored && q->ready && q->stage==long(i%6));
            assert(q->reel==first && q->escape==last && gui.subtitle.bytes[0xe0]);
        }else{
            assert(hides==1 && !shows && !quest.current && !gui.subtitle.bytes[0xe0]);
            assert(button1 && !*button1 && button2 && !*button2 && drops==2);
            assert(!q->stage && q->ready==(i%6==0) && scored==unsigned(success));
            assert(caught==success && finished==1 && messages==1 && modeRemoved==1);
            if(play){
                assert(nStopped==unsigned(!!first+!!last) && !q->reel && !q->escape);
                if(first)assert(stops[0]==first);
                if(last)assert(stops[nStopped-1]==last);
            }else assert(!nStopped && q->reel==first && q->escape==last);
        }
#endif
#ifdef REAL_FRAME
        bool audio=(i&32)!=0;
        reset(q,i,audio);
        unsigned j=i%32;
        q->stage=4;q->ready=true;
        switch(j){
        case 0:q->stage=0;q->pressed=true;break;
        case 1:case 2:q->stage=1;q->ready=false;q->shown=j==2;break;
        case 3:case 4:q->stage=1;gui.subtitle.bytes[0xe5]=(j==3);break;
        case 5:q->stage=2;q->ready=false;quest.current=0;break;
        case 6:case 7:q->stage=2;q->until=frame+j-6;break;
        case 8:q->stage=3;q->ready=false;break;
        case 9:case 10:case 11:q->stage=3;q->presses=j==9?0:1;q->until=frame+(j!=10);break;
        case 12:q->ready=false;q->escape=12;q->reel=14;q->pulling=true;break;
        case 13:q->reelEnd=frame-1;q->reel=42;break;
        case 14:q->reelEnd=frame-1;q->pulling=true;q->escape=35;break;
        case 15:q->pressed=true;break;
        case 16:q->pulling=true;break;
        case 17:q->strain=0.25f;q->lastPressed=frame-11;q->reel=28;break;
        case 18:q->distance=20;break;
        case 19:q->strain=11;break;
        case 20:case 21:case 22:case 23:case 24:
            q->distance=0;q->started=frame-20*(j-19);q->score=(i&64)?19:0;break;
        case 25:q->strain=9;break;
        case 26:q->distance=18;break;
        case 27:q->distance=2;break;
        case 28:q->timer=1;break;
        case 29:q->stage=5;break;
        case 30:noRod=true;break;
        case 31:q->text="old";break;
        }
        q->CTCFishing::FrameUpdate();
        assert(settings.refs==1);
        if(j)assert(!q->pressed);
        switch(j) {
        case 0:assert(!playerReads && q->pressed);break;
        case 1:case 2:assert(q->ready && q->shown && taught==unsigned(j==1));break;
        case 3:case 4:assert(q->stage==long(j-2) && q->ready==(j==3));break;
        case 5:assert(q->ready && !q->strain && q->until==long(frame+50+20*(seed%5)));
            assert(shows==1 && quest.current==111 && !strcmp(button2,"TEXT_GUI_FISHING_STOP"));break;
        case 6:case 7:assert(q->stage==long(9-j) && q->ready==(j==7));break;
        case 8:assert(q->ready && q->presses==long(4+seed%3) && q->until==long(frame+20) && rumble==1);
            assert(gui.subtitle.bytes[0x78]==255 && played==unsigned(audio) && !strcmp(button1,"TEXT_GUI_FISHING_PRESS"));break;
        case 9:assert(q->stage==4 && !q->ready && q->started==long(frame));break;
        case 10:assert(q->stage==2 && !q->ready && gui.subtitle.bytes[0x78]==128);break;
        case 11:assert(q->stage==3 && q->ready);break;
        case 12:assert(q->ready && !q->escape && !q->reel && !q->pulling);
            assert(q->maximum==q->distance && q->distance==float(seed%5+5) && q->reelEnd==long(frame));break;
        case 13:case 14:
            assert(q->pulling==(j==13) && q->reelEnd==long(frame-1+20*((j==13?2:3)+seed%4)));
            assert(nStopped==unsigned(audio) && (!audio || stops[0]==unsigned(j==13?42:35)));break;
        case 15:assert(q->reel==(audio?501u:0u) && (!audio || !strcmp(lastSound,"FISHING_REEL_IN")));break;
        case 16:assert(q->distance==10.5f && rumble==1 && gui.subtitle.bytes[0x78]==128);break;
        case 17:assert(!q->strain && nStopped==unsigned(audio));break;
        case 18:case 19:case 29:case 30:
            assert(finished==1 && caught==(j==29) && regionReads==1);
            assert(!strcmp(lastText,j==29?"TEXT_GUI_FISHING_CAUGHT":j==19?"TEXT_GUI_FISHING_STRAIN_HIGH":"TEXT_GUI_FISHING_GOT_AWAY"));
#ifdef LIVE
            assert(!q->stage && !q->ready && hides==1 && messages==1 && scored==unsigned(j==29));
#endif
            break;
        case 20:case 21:case 22:case 23:case 24:
            assert(q->stage==5 && !q->ready && xp.level==(i&64?11:10) && q->score==long(25-j)-(i&64?1:0));break;
        case 25:case 26:case 27:
            assert(q->timer==10 && regionReads==1 && !strcmp(lastText,q->text));
            assert(!strcmp(lastText,j==25?"TEXT_GUI_FISHING_LINE_STRAIN":j==26?"TEXT_GUI_FISHING_GET_AWAY":"TEXT_GUI_FISHING_NEARLY_THERE"));break;
        case 28:assert(!q->timer && !regionReads);break;
        case 31:assert(!q->timer && !*q->text && regionReads==1);break;
        }
#endif
    }
    puts("007b0cd0_GROUP PASS 16384");
    return 0;
}

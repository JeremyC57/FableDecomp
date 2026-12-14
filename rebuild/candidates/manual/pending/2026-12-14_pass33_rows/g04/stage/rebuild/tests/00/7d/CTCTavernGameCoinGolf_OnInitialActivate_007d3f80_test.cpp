#ifdef FABLE_TEST_WITH_GOLF_CREATION
#define FABLE_TEST_WITH_GOLF_ACTIVATION
#endif
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
#define FABLE_TEST_WITH_GOLF_PLACEMENT
#endif
#ifdef FABLE_TEST_WITH_GOLF_PLACEMENT
#define FABLE_TEST_WITH_GOLF_COIN_STORAGE
#endif
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
#define FABLE_TEST_WITH_GOLF_OBSTACLES
#endif
#ifdef FABLE_TEST_WITH_GOLF_OBSTACLES
#define FABLE_TEST_WITH_GOLF_COURSES
#endif
#ifdef FABLE_TEST_WITH_GOLF_COURSES
#define FABLE_TEST_WITH_GOLF_DEFINITIONS
#include <math.h>
#endif
#ifdef FABLE_TEST_WITH_GOLF_DEFINITIONS
#define FABLE_TEST_WITH_GOLF_BASES
#endif
#ifndef FABLE_GOLF_MODEL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_TEST_GOLF_DECLARATIONS
#include "007d3f80.cpp"
// Controllers: CGameDefinitionManager::Get (0x0044C6B0) and CDefinitionManager::GetPDefFromGlobalIndex (0x009ADA10) are landed rows; the
//   row object no longer carries copies of them, so the test links these plain copies of their bodies.
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get() { return *PClass; }
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    LoadDef(index);
    return InstantiatedDefs[index]->PDef;
}
#include <stdio.h>
#include <excpt.h>
#include <stdlib.h>
#include <string.h>
struct Memory { unsigned long word[128]; };
struct Record { void* object; unsigned refs; };
struct Node { Node* next; Node* previous; void* vtable; Record* handle; };
struct Pair { long key; void* value; };
static bool present=true,faultRun=false;static unsigned successes=0,faults=0;
static Memory game,parent,physics,owner,base,definition,manager,entry,piece,children[4],bodies[4];
static Record records[5];static Node nodes[6];static Pair ownerInterface,childInterface[4];
static unsigned flags,mode,steps,accesses,queries,names,loads,lookups,positionCalls,spawns,placements;
static void* physicsVtable[73];static void* definitionVtable[15];static void* entries[4];static long subdefIndex=1;
static C3DVector initial(10,20,30),up(0,0,1),forward(0,1,0),spawnPosition(0,0,0),spawnLocal(0,0,0);
static C3DVector basis[2];
template<class T> static T& at(void* object,unsigned off){return *reinterpret_cast<T*>(static_cast<unsigned char*>(object)+off);}
static void check(bool ok,int line){if(!ok){printf("case %u mode %u line %d\n",flags,mode,line);exit(1);}}
#define CHECK(x) check((x),__LINE__)
static bool equal(const C3DVector& a,const C3DVector& b){return a.X==b.X&&a.Y==b.Y&&a.Z==b.Z;}
static const char* text(const CCharString& s){
#ifdef FABLE_TEST_WITH_GOLF_BASES
    const void* data=*reinterpret_cast<const void* const*>(&s);
    return data?*static_cast<const char* const*>(data):"";
#else
    return *reinterpret_cast<const char* const*>(&s);
#endif
}
#ifndef FABLE_TEST_WITH_GOLF_BASES
inline CCharString::CCharString(const char* s,long n){CHECK(n==-1);at<const char*>(this,0)=s;++names;}
inline CCharString::~CCharString(){CHECK(names>0);--names;}
#endif
#ifndef FABLE_TEST_WITH_GOLF_ACTIVATION
inline void CTCTavernGame::OnInitialActivate(){CHECK(this==reinterpret_cast<CTCTavernGame*>(&game) && steps==0);++steps;}
#endif
#ifndef FABLE_TEST_WITH_GOLF_OBSTACLES
inline void CTCTavernGameCoinBase::FindObstacles(){CHECK(this==reinterpret_cast<CTCTavernGameCoinBase*>(&game)&&steps==1);++steps;}
#endif
#ifndef FABLE_TEST_WITH_GOLF_COURSES
inline void CTCTavernGameCoinGolf::EnableCourse(long i){CHECK(this==reinterpret_cast<CTCTavernGameCoinGolf*>(&game)&&!i&&steps==2);++steps;}
#endif
#ifndef FABLE_TEST_WITH_GOLF_CREATION
inline CThingObject* CTCTavernGame::CreateGamePiece(long i){
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    CHECK(steps==0);
#elif defined(FABLE_TEST_WITH_GOLF_OBSTACLES)
    CHECK(steps==1);
#else
    CHECK(steps==2);
#endif
    CHECK(this==reinterpret_cast<CTCTavernGame*>(&game)&&i==12);++spawns;return reinterpret_cast<CThingObject*>(&piece);}
#endif
#ifndef FABLE_TEST_WITH_GOLF_PLACEMENT
inline void __fastcall CTCTavernGame::PositionMesh(CThing* t,const C3DVector& pos,const CRightHandedSet& rh,const C3DVector& local,float f,float u){
    CHECK(t==reinterpret_cast<CThing*>(&piece)&&!f&&!u && &rh==&at<CRightHandedSet>(&game,0x118));
    spawnPosition=pos;spawnLocal=local;++placements;
}
#endif
#ifndef FABLE_TEST_WITH_GOLF_BASES
inline const C3DVector& CThing::GetPos()const{CHECK(this==reinterpret_cast<const CThing*>(&parent));++positionCalls;return initial;}
#endif
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;
struct ManagerFixture: CGameDefinitionManager {
    void loadGolfEntry(){LoadDef(1);}
    static void setManager(void* value) { *reinterpret_cast<void**>(&PClass)=value; }
};
#ifndef FABLE_TEST_WITH_GOLF_DEFINITIONS
inline long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& s) const {
    CHECK(this==reinterpret_cast<CDefinitionManager*>(&manager)&&queries<3);
    static const char* ids[]={"COIN_GOLF_START_MARKER","COIN_GOLF_GOAL_MARKER","COIN_GOLF_GOAL_OBJECT"};
    CHECK(!strcmp(text(s),ids[queries]));return 10+queries++;
}
inline void CDefinitionManager::LoadDef(unsigned long i)const{CHECK(this==reinterpret_cast<CDefinitionManager*>(&manager)&&i==1);++loads;}
#else
struct GolfNameEntry { unsigned long crc; long index; };
static GolfNameEntry golfNames[3];
static void initializeGolfNames(){
    const char* labels[]={"COIN_GOLF_START_MARKER","COIN_GOLF_GOAL_MARKER","COIN_GOLF_GOAL_OBJECT"};
    for(unsigned i=0;i<3;++i){
        unsigned long crc=0;
        for(const char* p=labels[i];*p;++p){crc^=static_cast<unsigned char>(*p);for(unsigned k=0;k<8;++k)crc=crc&1?(crc>>1)^0xedb88320UL:crc>>1;}
        unsigned pos=i;while(pos && golfNames[pos-1].crc>crc){golfNames[pos]=golfNames[pos-1];--pos;}
        golfNames[pos].crc=crc;golfNames[pos].index=10+i;
    }
    at<GolfNameEntry*>(&manager,0x68)=golfNames;at<GolfNameEntry*>(&manager,0x6c)=golfNames+3;
    at<GolfNameEntry*>(&manager,0x70)=golfNames+3;
    for(unsigned j=0;j<3;++j){CCharString name(labels[j],-1);CHECK(reinterpret_cast<CDefinitionManager*>(&manager)->GetDefGlobalIndexFromName(name)==10+long(j));}
    CCharString missing("MISSING_COURSE_MARKER",-1);CHECK(!reinterpret_cast<CDefinitionManager*>(&manager)->GetDefGlobalIndexFromName(missing));
}
#endif
static unsigned golfObstacleChecks;
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
static Memory obstacleDef,obstacleEntry;
static const long obstacleDefIndex=2;
static unsigned golfStoredCoins,golfCoinBuffers;
#endif
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
static Memory tavernDef,tavernEntry;
static long tavernIndex=3;
static unsigned baseDefReads,fontsLoaded;
extern "C" void golfFontData();
extern "C" void golfFontsInstalled(void*);
#endif
static const void* __fastcall getSub(void* self,void*,const CCharString& s){
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    if(!strcmp(text(s),"CTavernGameDef")){CHECK(self==&base);++baseDefReads;return &tavernIndex;}
#endif
#ifdef FABLE_TEST_WITH_GOLF_OBSTACLES
    if(!strcmp(text(s),"CCoinGameObstacleDef")){CHECK(self==&base);++golfObstacleChecks;
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
        if(flags&128)return &obstacleDefIndex;
#endif
        return 0;}
#endif
    CHECK(self==&base&&!strcmp(text(s),"CTavernGameCoinGolfDef"));++lookups;return present?&subdefIndex:0;}
static const CRightHandedSet& __fastcall getOrientation(void* self,void*){CHECK(self==&physics);return *reinterpret_cast<CRightHandedSet*>(basis);}
static C2DVector project(C3DVector point,C3DVector origin){
    const float x=point.X-origin.X,y=point.Y-origin.Y,z=point.Z-origin.Z;
    return C2DVector(x*(forward.Y*up.Z-forward.Z*up.Y)+y*(forward.Z*up.X-forward.X*up.Z)+z*(forward.X*up.Y-forward.Y*up.X),x*forward.X+y*forward.Y+z*forward.Z);
}
struct NativeFault {unsigned code,flags;void* nested;void* instruction;unsigned count;unsigned parameters[15];};
struct ExceptionInfo {NativeFault* record;void* context;};
static bool expectedRead(const ExceptionInfo* info){const NativeFault& fault=*info->record;return fault.code==0xc0000005u&&fault.count>=2&&fault.parameters[0]==0 && fault.parameters[1]==0x54;}
static bool missingGoal(){__try {reinterpret_cast<CTCTavernGameCoinGolf*>(&game)->CTCTavernGameCoinGolf::OnInitialActivate();return false;}__except(expectedRead(reinterpret_cast<const ExceptionInfo*>(GetExceptionInformation()))){++faults;return true;}}
#ifdef FABLE_TEST_WITH_GOLF_COURSES
extern "C" void exerciseGolfAppearance();
#endif
static void sanityGolfServices(){
#ifdef FABLE_TEST_WITH_GOLF_COURSES
    exerciseGolfAppearance();
#endif
    CTCTavernGameCoinGolf& golf=*reinterpret_cast<CTCTavernGameCoinGolf*>(&game);
    steps=0;
#ifndef FABLE_TEST_WITH_GOLF_ACTIVATION
    golf.CTCTavernGame::OnInitialActivate();
#endif
#ifndef FABLE_TEST_WITH_GOLF_OBSTACLES
    golf.FindObstacles();
#endif
#ifndef FABLE_TEST_WITH_GOLF_CREATION
    CHECK(golf.CreateGamePiece(12)==reinterpret_cast<CThingObject*>(&piece));
#endif
#ifdef FABLE_TEST_WITH_GOLF_PLACEMENT
    golf.PositionMesh(0,initial,at<CRightHandedSet>(&game,0x118),initial,0,0);
#else
    golf.PositionMesh(reinterpret_cast<CThing*>(&piece),initial,at<CRightHandedSet>(&game,0x118),initial,0,0);
#endif
#ifndef FABLE_TEST_WITH_GOLF_COURSES
    golf.EnableCourse(0);
    CHECK(steps==3);
#endif
#ifndef FABLE_TEST_WITH_GOLF_BASES
    CHECK(&reinterpret_cast<CThing*>(&parent)->GetPos()==&initial);
#endif
#ifndef FABLE_TEST_WITH_GOLF_DEFINITIONS
    ManagerFixture& dm=*reinterpret_cast<ManagerFixture*>(&manager);dm.loadGolfEntry();CCharString n("COIN_GOLF_START_MARKER",-1);CHECK(dm.GetDefGlobalIndexFromName(n)==10);
#else
    initializeGolfNames();
#endif
}
#ifdef FABLE_TEST_WITH_GOLF_COURSES
static unsigned skippedCourses,enabledCourses;
static void setupPlayableCourse(){
    at<long>(&definition,0x50)=(flags&0x100)?3:0;
    at<float>(&game,0x148)=-3.f;at<float>(&game,0x14c)=-3.f;
}
static void checkPlayableCourse(const C2DVector& start){
    if(!(flags&0x100)){CHECK(at<float>(&game,0x148)==-3.f && at<float>(&game,0x14c)==-3.f);++skippedCourses;return;}
    double bearing=atan2(double(start.X),double(start.Y))*0.15915494f;
    if(bearing<0)bearing+=1;
    CHECK(fabs(at<float>(&game,0x148)-bearing)<0.00001 && at<float>(&game,0x14c)==0.45f);++enabledCourses;
}
#endif
#ifdef FABLE_TEST_WITH_GOLF_PLACEMENT
extern "C" void resetGolfUpdateList();
extern "C" bool checkGolfUpdateList(void*);
static Memory piecePhysics;
static Pair pieceInterface;
static void* pieceMethods[29],*piecePhysicsMethods[76];
static C3DVector expectedPiecePosition;
static unsigned movedPieces,resetPieces,queuedPieces;
static bool __fastcall canDrawPiece(void* p,void*){CHECK(p==&piece);return (mode&1)!=0;}
#ifdef FABLE_TEST_WITH_GOLF_CREATION
static unsigned entitySteps;
#endif
static void __fastcall makePieceDrawable(void* p,void*,bool value){
#ifdef FABLE_TEST_WITH_GOLF_CREATION
    if(!value){CHECK(p==&piece && entitySteps==5);++entitySteps;return;}
#endif
    CHECK(p==&piece && value && checkGolfUpdateList(&piece));++placements;}
static void __fastcall pieceQueued(void* p,void*){CHECK(p==&piecePhysics);++queuedPieces;}
static void checkPiecePosition(void* p,const C3DVector& pos,bool reset){
    CHECK(p==&piecePhysics && reset==!(mode&1));
    CHECK(fabs(pos.X-expectedPiecePosition.X)<0.001 && fabs(pos.Y-expectedPiecePosition.Y)<0.001 && fabs(pos.Z-expectedPiecePosition.Z)<0.001);
    if(reset)++resetPieces;else ++movedPieces;
}
static void __fastcall movePiece(void* p,void*,const C3DVector& vec){checkPiecePosition(p,vec,false);}
static void __fastcall resetPiece(void* p,void*,const C3DVector& vec){checkPiecePosition(p,vec,true);}
static void checkPieceBasis(void* p,const CRightHandedSet& rhs,bool reset){
    CHECK(p==&piecePhysics && reset==!(mode&1));const C3DVector* axes=reinterpret_cast<const C3DVector*>(&rhs);
    CHECK(equal(axes[0],up) && equal(axes[1],forward));
}
static void __fastcall orientPiece(void* p,void*,const CRightHandedSet& rhs){checkPieceBasis(p,rhs,false);}
static void __fastcall resetPieceOrientation(void* p,void*,const CRightHandedSet& rhs){checkPieceBasis(p,rhs,true);}
static void setupGolfPiece(const C3DVector& board,const C2DVector& goal){
    memset(&piece,0,sizeof(piece));memset(&piecePhysics,0,sizeof(piecePhysics));resetGolfUpdateList();
    pieceMethods[27]=reinterpret_cast<void*>(&canDrawPiece);pieceMethods[28]=reinterpret_cast<void*>(&makePieceDrawable);
    piecePhysicsMethods[30]=reinterpret_cast<void*>(&movePiece);piecePhysicsMethods[31]=reinterpret_cast<void*>(&resetPiece);
    piecePhysicsMethods[32]=reinterpret_cast<void*>(&resetPieceOrientation);piecePhysicsMethods[75]=reinterpret_cast<void*>(&orientPiece);piecePhysicsMethods[46]=reinterpret_cast<void*>(&pieceQueued);
    at<void*>(&piece,0)=pieceMethods;at<void*>(&piecePhysics,0)=piecePhysicsMethods;at<void*>(&piecePhysics,4)=&piece;
    pieceInterface.key=2;pieceInterface.value=&piecePhysics;at<unsigned>(&piece,0x20)=4;at<Pair*>(&piece,0x44)=&pieceInterface;at<Pair*>(&piece,0x48)=&pieceInterface+1;at<void*>(&piece,0x60)=&piecePhysics;
    C3DVector right(forward.Y*up.Z-forward.Z*up.Y,forward.Z*up.X-forward.X*up.Z,forward.X*up.Y-forward.Y*up.X);
    expectedPiecePosition=C3DVector(board.X+right.X*goal.X+forward.X*goal.Y+up.X*.002f,board.Y+right.Y*goal.X+forward.Y*goal.Y+up.Y*.002f,board.Z+right.Z*goal.X+forward.Z*goal.Y+up.Z*.002f);
}
#endif

#ifdef FABLE_TEST_WITH_GOLF_CREATION
static Memory createdComp,ownedComp,navComp;
static Pair pieceInterfaces[4];
static Record ownerRecord;
static unsigned createdEntities;
extern "C" void golfPlayer(unsigned number);
extern "C" void* createGolfEntity(long index,const C3DVector& location,long number,const CRightHandedSet* rhs,unsigned long createFlags,const CCharString& name){
    CHECK(!entitySteps && index==12 && number==long(1+mode) && !createFlags && !*text(name) && equal(location,initial));
    const C3DVector* axes=reinterpret_cast<const C3DVector*>(rhs);CHECK(rhs && equal(axes[0],C3DVector(0,0,1)) && equal(axes[1],C3DVector(0,1,0)));
    ++entitySteps;++spawns;return &piece;
}
extern "C" void* addGolfComponent(void* target,const CCharString& name,bool construct,const void* args){
    CHECK(target==&piece && !construct && !args);
    if(entitySteps==2){CHECK(!strcmp(text(name),"CTCCreatedEntity"));++entitySteps;return &createdComp;}
    CHECK(entitySteps==3 && !strcmp(text(name),"CTCOwnedEntity") && at<Record*>(&createdComp,16)==&ownerRecord);++entitySteps;return &ownedComp;
}
extern "C" void setGolfOwner(void* component,void* thing){
    CHECK(component==&ownedComp && thing==&parent && entitySteps==4);++entitySteps;
}
static void __fastcall disableGolfPhysics(void* p,void*,bool enabled){CHECK(p==&piecePhysics && !enabled && entitySteps==1);++entitySteps;}
static void setupCreatedEntity(){
    memset(&createdComp,0,sizeof(createdComp));memset(&ownedComp,0,sizeof(ownedComp));memset(&navComp,0,sizeof(navComp));
    ownerRecord.object=&parent;ownerRecord.refs=9;at<Record*>(&parent,4)=&ownerRecord;entitySteps=0;golfPlayer(1+mode);
    at<unsigned>(&piece,0x24)=(1UL<<(0x32-32))|(1UL<<(0x33-32));at<unsigned>(&piece,0x28)=1UL<<(0x5b-64);
    const int keys[4]={2,0x32,0x33,0x5b};void* values[4]={&piecePhysics,&createdComp,&ownedComp,&navComp};
    for(int i=0;i<4;++i){pieceInterfaces[i].key=keys[i];pieceInterfaces[i].value=values[i];}
    at<Pair*>(&piece,0x44)=pieceInterfaces;at<Pair*>(&piece,0x48)=pieceInterfaces+4;piecePhysicsMethods[36]=reinterpret_cast<void*>(&disableGolfPhysics);
}
static void checkCreatedEntity(bool made){
    if(!made){CHECK(entitySteps==0 && ownerRecord.refs==9);return;}
    CHECK(entitySteps==6 && (at<unsigned char>(&piece,0x91)&2) && (at<unsigned char>(&navComp,0x59)&2) && ownerRecord.refs==10);
    reinterpret_cast<CBaseIntelligentPointer*>(static_cast<void*>(reinterpret_cast<char*>(&createdComp)+12))->CBaseIntelligentPointer::~CBaseIntelligentPointer();
    CHECK(ownerRecord.refs==9);++createdEntities;
}
#endif

static void run(){
    memset(&game,0,sizeof(game));steps=queries=names=loads=lookups=positionCalls=spawns=placements=accesses=0;
    at<C3DVector>(&physics,12)=initial;
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
    entries[2]=&obstacleEntry;at<void*>(&obstacleEntry,12)=&obstacleDef;at<unsigned>(&obstacleDef,4)=7;at<float>(&obstacleDef,0x28)=2.375f;
#endif
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    entries[3]=&tavernEntry;at<void*>(&tavernEntry,12)=&tavernDef;at<unsigned>(&tavernDef,4)=11;
    at<long>(&tavernDef,0x11c)=0;at<long>(&tavernDef,0x120)=6;at<long>(&tavernDef,0x124)=13;
    at<bool>(&game,0x20)=at<bool>(&game,0x29)=at<bool>(&game,0xa1)=at<bool>(&game,0xe9)=true;
    at<long>(&game,0xc0)=31;at<long>(&game,0x34)=5;baseDefReads=0;golfFontData();
#endif
    const bool hasOwner=(flags&1)!=0;
    at<void*>(&game,4)=&parent;at<void*>(&parent,0x70)=&base;at<void*>(&parent,0x60)=&physics;at<void*>(&physics,0)=physicsVtable;
    at<void*>(&base,0)=definitionVtable;at<void*>(&base,0x1c)=&manager;at<void*>(&manager,0xa4)=entries;
    entries[1]=&entry;at<void*>(&entry,12)=&definition;at<unsigned>(&definition,4)=9;at<float>(&definition,0x54)=4.25f;
    ownerInterface.key=33;ownerInterface.value=&owner;at<Pair*>(&parent,0x44)=&ownerInterface;at<Pair*>(&parent,0x48)=&ownerInterface+(hasOwner?1:0);at<unsigned>(&parent,0x24)=hasOwner?2:0;
    at<Node*>(&owner,12)=nodes;nodes[0].next=nodes+1;nodes[0].previous=nodes+5;
    for(int n=1;n<6;++n){nodes[n].previous=nodes+n-1;nodes[n].next=n==5?nodes:nodes+n+1;}
    nodes[1].handle=(mode&1)?records+4:0;records[4].object=0;records[4].refs=3;
    up=mode&2?C3DVector(0,1,0):C3DVector(0,0,1);forward=mode&1?C3DVector(1,0,0):mode&2?C3DVector(0,0,1):C3DVector(0,1,0);basis[0]=up;basis[1]=forward;
    C3DVector board=initial;C2DVector start(-1,-2),goal(-3,-4);int goalIndex=-1;
    for(int i=0;i<4;++i){
        bool live=(flags&(2u<<i))!=0;long id=9+((flags>>(5+2*i))&3);Memory& child=children[i];
        at<void*>(&child,0x70)=&base;at<void*>(&child,0x60)=bodies+i;
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
        at<Record*>(&child,4)=records+i;
#endif
        records[i].object=&child;records[i].refs=4;nodes[i+2].handle=records+i;at<unsigned char>(&child,0x91)=live?0:1;at<unsigned short>(&child,0x8c)=static_cast<unsigned short>(id);
        childInterface[i].key=2;childInterface[i].value=bodies+i;at<unsigned>(&child,0x20)=4;at<Pair*>(&child,0x44)=childInterface+i;at<Pair*>(&child,0x48)=childInterface+i+1;
        C3DVector p(float(i+12),float(2*i+25),float(3*i+34));at<C3DVector>(bodies+i,12)=p;
        if(hasOwner&&live&&id==10){start=project(p,board);board.Z=p.Z;}if(hasOwner&&live&&id==11&&goalIndex<0)goalIndex=i;
    }
    if(goalIndex>=0)goal=project(at<C3DVector>(bodies+goalIndex,12),board);
    at<C2DVector>(&game,0x168)=C2DVector(-1,-2);at<C2DVector>(&game,0x170)=C2DVector(-3,-4);at<float>(&game,0x178)=-2;
#ifdef FABLE_TEST_WITH_GOLF_COURSES
    setupPlayableCourse();
#ifdef FABLE_TEST_WITH_GOLF_PLACEMENT
    setupGolfPiece(board,goal);
#ifdef FABLE_TEST_WITH_GOLF_CREATION
    setupCreatedEntity();
#endif
#endif
#endif
    if(faultRun!=(!present&&goalIndex>=0))return;
    if(faultRun){CHECK(missingGoal());return;}
    reinterpret_cast<CTCTavernGameCoinGolf*>(&game)->CTCTavernGameCoinGolf::OnInitialActivate();++successes;
#ifndef FABLE_TEST_WITH_GOLF_BASES
    CHECK(positionCalls==2);
#endif
#ifndef FABLE_TEST_WITH_GOLF_DEFINITIONS
    CHECK(loads==unsigned(present) && queries==(hasOwner?3u:0u));
#endif
#ifdef FABLE_TEST_WITH_GOLF_COURSES
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    CHECK(steps==0);
#elif defined(FABLE_TEST_WITH_GOLF_OBSTACLES)
    CHECK(steps==1);
#else
    CHECK(steps==2);
#endif
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    CHECK(baseDefReads==1 && at<unsigned>(&tavernDef,4)==11);
    CHECK(!at<bool>(&game,0x20)&&!at<bool>(&game,0x29)&&!at<bool>(&game,0xa1)&&!at<bool>(&game,0xe9)&&!at<long>(&game,0xc0)&&!at<long>(&game,0x34));
    golfFontsInstalled(&game);fontsLoaded+=3;
#endif
    CHECK(lookups==2 && names==0);checkPlayableCourse(start);
#else
    CHECK(steps==3 && lookups==1 && names==0);
#endif
    CHECK(equal(at<C3DVector>(&game,0x10c),board)&&equal(at<C3DVector>(&game,0x154),board));
    CHECK(at<float>(&game,0x168)==start.X&&at<float>(&game,0x16c)==start.Y&&at<float>(&game,0x170)==goal.X&&at<float>(&game,0x174)==goal.Y);
#ifdef FABLE_TEST_WITH_GOLF_CREATION
    checkCreatedEntity(goalIndex>=0);
#endif
    CHECK(spawns==unsigned(goalIndex>=0)&&placements==spawns&&at<float>(&game,0x178)==(goalIndex>=0?4.25f:-2.f));
#ifndef FABLE_TEST_WITH_GOLF_PLACEMENT
    if(goalIndex>=0)CHECK(equal(spawnPosition,board)&&equal(spawnLocal,C3DVector(goal.X,goal.Y,.002f)));
#endif
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
    unsigned char* first=at<unsigned char*>(&game,0xfc);unsigned char* last=at<unsigned char*>(&game,0x100);unsigned char* coin=first;
    if(first)++golfCoinBuffers;
    for(int k=0;k<4;++k){
        if(!(hasOwner && (flags&128) && (flags&(2u<<k))))continue;
        CHECK(coin && coin<last && records[k].refs==5 && at<Record*>(coin,0x29)==records+k);
        C2DVector expected=project(at<C3DVector>(bodies+k,12),initial);
        CHECK(at<float>(coin,4)==expected.X && at<float>(coin,8)==expected.Y && at<float>(coin,0x30)==2.375f);
        CHECK(!at<unsigned char>(coin,0x24) && !at<unsigned>(coin,0x34) && at<unsigned>(coin,0x38)==0xffffffffu);
        reinterpret_cast<CBaseIntelligentPointer*>(coin+0x25)->CBaseIntelligentPointer::~CBaseIntelligentPointer();
        ++golfStoredCoins;coin+=0x3c;
    }
    CHECK(coin==last && at<unsigned>(&obstacleDef,4)==7);free(first);
#endif
    CHECK(at<unsigned>(&definition,4)==9);for(int i=0;i<4;++i)CHECK(records[i].refs==4);
    CHECK(records[4].refs==((mode&1)&&hasOwner?2u:3u));
}
int main(int argc,char**){sanityGolfServices();faultRun=argc>1;ManagerFixture::setManager(&manager);definitionVtable[14]=reinterpret_cast<void*>(&getSub);physicsVtable[72]=reinterpret_cast<void*>(&getOrientation);
    for(unsigned availability=0;availability<2;++availability){present=availability!=0;
#ifdef FABLE_TEST_WITH_GOLF_COURSES
    if(!present && !faultRun)continue;
#endif
        for(mode=0;mode<4;++mode)for(flags=0;flags<8192;++flags){if(faultRun&&faults==256)break;run();}}
    if(faultRun){CHECK(faults==256);printf("%u missing-definition goal markers raised the original read at +0x54\n",faults);}
#ifdef FABLE_TEST_WITH_GOLF_COURSES
    else {CHECK(successes==32768 && enabledCourses && skippedCourses);printf("%u courses enabled, %u skipped, %u loaded-definition golf cases\n",enabledCourses,skippedCourses,successes);}
#else
    else {CHECK(successes>32768);printf("%u native golf course, marker, camera, projection, missing definition and refcount cases\n",successes);}
#endif
#ifdef FABLE_TEST_WITH_GOLF_OBSTACLES
    if(!faultRun){CHECK(golfObstacleChecks!=0);printf("%u live obstacle definition queries\n",golfObstacleChecks);}
#endif
#ifdef FABLE_TEST_WITH_GOLF_COIN_STORAGE
    if(!faultRun){CHECK(golfStoredCoins!=0 && golfCoinBuffers!=0);printf("%u actual inserted obstacle coins in %u allocated vectors\n",golfStoredCoins,golfCoinBuffers);}
#endif
#ifdef FABLE_TEST_WITH_GOLF_PLACEMENT
    if(!faultRun){CHECK(movedPieces && resetPieces && queuedPieces==movedPieces+resetPieces);printf("%u moved game pieces, %u resets, %u update-list insertions\n",movedPieces,resetPieces,queuedPieces);}
#endif
#ifdef FABLE_TEST_WITH_GOLF_ACTIVATION
    if(!faultRun){CHECK(fontsLoaded==32768*3);printf("%u original activation font lookups and assignments\n",fontsLoaded);}
#endif
#ifdef FABLE_TEST_WITH_GOLF_CREATION
    if(!faultRun){CHECK(createdEntities==6780);printf("%u owned game pieces created and deactivated\n",createdEntities);}
#endif
    puts("007d3f80_TEST PASS");return 0;
}

#endif

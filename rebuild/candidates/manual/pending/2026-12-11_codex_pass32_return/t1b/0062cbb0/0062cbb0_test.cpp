#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
static void ck(bool v){if(!v)std::exit(1);}
struct C3DVector{float X,Y,Z;C3DVector(float x=0,float y=0,float z=0):X(x),Y(y),Z(z){}int ToC2DCoordI()const{return (int)X;}};
struct C2DBoxI {C2DBoxI(int x,int n){ck(x==2 && n==2);}};
struct Scenario{bool deadHero,noHero,empty,noCreature,deadSpawn,hasNav,nearby;int kills,finds,indexCalls,posCalls,randCalls,reset,spawn,asked,filter;};static Scenario* run;
struct Physics{void ResetPosition(const C3DVector& v){ck(v.X==12 && v.Y==6 && v.Z==4);++run->reset;}};
struct CTCCreatureNavigation {
 bool GetNearbyWanderPosition(const C3DVector& base,float range,C3DVector& pos,bool b)const{ck(base.X==7 && !b && range>0.8f && range<1.0f);++run->asked;pos=C3DVector(12,6,4);return run->nearby;}
};
static Physics physics;static CTCCreatureNavigation nav;
struct CThingAICreatureInit{};
struct CThingAICreature{
 C3DVector pos;bool dead;CThingAICreature(float x=0,float z=0):pos(x,0,z),dead(false){}
 const C3DVector& GetPos(){++run->posCalls;return pos;}void Kill(bool b){ck(b);++run->kills;}
 bool IsDead()const{return dead;}bool PeekTC(const CTCCreatureNavigation** out){*out=run->hasNav?&nav:0;return *out!=0;}
 Physics* GetPhysicsTC(){return &physics;}
 static CThingAICreature* Create(long d,const C3DVector& p,long mode,const CThingAICreatureInit&){static CThingAICreature creature(7);
  ck(d==44 && p.X==9 && mode==4);++run->spawn;creature.dead=run->deadSpawn;return run->noCreature?0:&creature;}
};
struct CThingMarker{C3DVector p;CThingMarker(int id):p((float)id){}const C3DVector& GetPos(){return p;}};
struct CThingPlayerCreature{C3DVector p;CThingPlayerCreature():p(2){}const C3DVector& GetPos(){return p;}bool IsDead()const{return run->deadHero;}};
template<class T>static bool IS_THING_ALIVE(T p){return p && !p->IsDead();}
struct Player{CThingPlayerCreature* GetPControlledCreature(){static CThingPlayerCreature p;return run->noHero?0:&p;}};
struct Players{Player& GetMainPlayer(){static Player p;return p;}};
struct Definitions{long GetDefGlobalIndexFromName(const char* name){ck(!std::strcmp(name,"CREATURE_HORNET_01"));return 44;}};
struct CThingFilter_None{};
struct CThingFilter_HasScriptName{CThingFilter_HasScriptName(const char* n){ck(!std::strcmp(n,"ArenaSpawn"));++run->filter;}};
struct Search{
 template<class T>void GetAllThings(const CThingFilter_None&,std::vector<T*>& list){static CThingAICreature a(1,7),b(1,95);list.push_back(&a);list.push_back(&b);}
 template<class T>void GetAllThings(const CThingFilter_HasScriptName&,std::vector<T*>& list){static CThingMarker a(3),b(9);if(!run->empty){list.push_back(&a);list.push_back(&b);}++run->finds;}
};
static unsigned long seed;static long GFRandom(long n,unsigned long* p){ck(n==2 && p==&seed);++run->indexCalls;return 1;}
static float GFFloatRandom(float range,unsigned long* p){ck(range==1.0f-0.8f && p==&seed);++run->randCalls;return range/2;}
struct CGameEvent{};static bool GDummyBool;
struct CWorld{Players* PlayerManager;Definitions* DefinitionManager;unsigned long* GetWorldSeed(){return &seed;}
 Search& GetThingSearchTools(){static Search search;return search;}void EATempWorldEventForWhateverYouWant(const CGameEvent* event);};
void CWorld::EATempWorldEventForWhateverYouWant(const CGameEvent* event)
{
    if (GDummyBool) {
        std::vector<CThingAICreature*> aithings;
        GetThingSearchTools().GetAllThings<CThingAICreature>(CThingFilter_None(), aithings);
        for (std::vector<CThingAICreature*>::iterator it = aithings.begin(); it != aithings.end(); ++it) {
            CThingAICreature* ai = *it;
            if (ai->GetPos().Z < 90.0) {
                long a = 0;
            }
            ai->Kill(true);
        }
    }
    CThingPlayerCreature* player_creature = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(player_creature)) {
        C2DBoxI area(player_creature->GetPos().ToC2DCoordI(), 2);
        std::vector<CThingMarker*> things;
        GetThingSearchTools().GetAllThings<CThingMarker>(CThingFilter_HasScriptName("ArenaSpawn"), things);
        long things_size = things.size();
        if (things_size != 0) {
            long index = GFRandom(things_size, GetWorldSeed());
            C3DVector create_pos = things[index]->GetPos();
            long def_index = DefinitionManager->GetDefGlobalIndexFromName("CREATURE_HORNET_01");
            CThingAICreature* creature = CThingAICreature::Create(def_index, create_pos, 4, CThingAICreatureInit());
            if (IS_THING_ALIVE(creature)) {
                const CTCCreatureNavigation* ptc_navigation;
                if (creature->PeekTC(&ptc_navigation)) {
                    const float MINIMUM_DISTANCE_TO_KEEP_FROM_POS = 0.8f;
                    float range = MINIMUM_DISTANCE_TO_KEEP_FROM_POS;
                    float distance_to_keep_within = 1.0f;
                    if (MINIMUM_DISTANCE_TO_KEEP_FROM_POS < distance_to_keep_within)
                        range += GFFloatRandom(distance_to_keep_within - MINIMUM_DISTANCE_TO_KEEP_FROM_POS, GetWorldSeed());
                    C3DVector nearby_pos;
                    if (ptc_navigation->GetNearbyWanderPosition(creature->GetPos(), range, nearby_pos, false))
                        creature->GetPhysicsTC()->ResetPosition(nearby_pos);
                }
            }
        }
    }
}
int main(){
    for(int mask=0;mask<256;++mask){
        Scenario r={0};run=&r;GDummyBool=(mask&1)!=0;r.deadHero=(mask&2)!=0;r.noHero=(mask&4)!=0;r.empty=(mask&8)!=0;r.noCreature=(mask&16)!=0;r.deadSpawn=(mask&32)!=0;r.hasNav=(mask&64)!=0;r.nearby=(mask&128)!=0;
        Players players;Definitions defs;CWorld world={&players,&defs};CGameEvent event;world.EATempWorldEventForWhateverYouWant(&event);
        int hero=!r.noHero && !r.deadHero;int spawn=hero && !r.empty;int queried=spawn && !r.noCreature && !r.deadSpawn && r.hasNav;
        ck(r.kills==(GDummyBool?2:0) && r.filter==hero && r.finds==hero && r.indexCalls==spawn && r.spawn==spawn && r.asked==queried && r.randCalls==queried && r.reset==(queried && r.nearby));
    }
    std::puts("0062cbb0_TEST PASS");return 0;
}

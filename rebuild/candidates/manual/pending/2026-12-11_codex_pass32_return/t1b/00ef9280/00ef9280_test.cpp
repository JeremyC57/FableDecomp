#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
struct TRetVoid { void Return() {} };
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_HIGHEST=4 };
const char* ids[]={"", "fireh","summoner","jim","bob","my_generator","pinky","perky","hero","bandit0","bandit1"};
struct Config {
    int frames, stop, misses, banditsAt, bandits, busy, startFailures;
    Config():frames(8),stop(-1),misses(0),banditsAt(3),bandits(2),busy(0),startFailures(0){}
};
struct Run {
    Config c; int frame,checks,handles,resources,starts,orbs,combos,depletions,flourish,projectile,heroQueries,scans,targets,questCount,validMoves;
    int attempts[8]; std::vector<int> events; bool terminated;
    Run(const Config& cfg):c(cfg),frame(0),checks(0),handles(0),resources(0),starts(0),orbs(0),combos(0),depletions(0),flourish(0),projectile(0),heroQueries(0),scans(0),targets(0),questCount(0),validMoves(0),terminated(false){std::memset(attempts,0,sizeof(attempts));}
    void note(int n){events.push_back(n);}
};
Run* state;
struct Vector {};
struct CScriptThing {
    const Vector& GetPos() const { assert(false); static Vector v; return v; }
    int id;
    CScriptThing():id(0){++state->handles;}
    explicit CScriptThing(int val):id(val){++state->handles;}
    CScriptThing(const CScriptThing& o):id(o.id){++state->handles;}
    ~CScriptThing(){--state->handles;}
    CScriptThing& operator=(const CScriptThing& o){id=o.id;return *this;}
    bool IsAlive() const {state->note(100+id);return id!=0;}
    bool MsgIsHitByWithFlourish(const char* hero) const {assert(id==3 && !std::strcmp(hero,"SCRIPT_NAME_HERO"));state->note(200);++state->flourish;return (state->frame & 1)!=0;}
    bool MsgIsHitByWithProjectileWeapon(const char* hero,float& pwr) const {assert(id==3 && pwr==0.0f && !std::strcmp(hero,"SCRIPT_NAME_HERO"));pwr=2.5f;state->note(201);++state->projectile;return (state->frame & 1)==0;}
    bool MsgPerformedFlourish() const {assert(id==8);state->note(202);++state->heroQueries;return true;}
    bool MsgPerformedSuccessfulFlourish() const {assert(id==8);state->note(203);++state->heroQueries;return false;}
};
struct CScriptGameResourceObjectScriptedThingBase{
    bool valid;CScriptGameResourceObjectScriptedThingBase():valid(false){assert(!state->resources);++state->resources;}
    ~CScriptGameResourceObjectScriptedThingBase(){assert(state->resources==1);--state->resources;}
    bool IsValid()const{return valid;}
    bool IsPerformingScriptTask()const{assert(valid);state->note(204);return (state->frame%(state->c.busy+1))!=0;}
    void SummonerLightningOrbAttackTarget(const CScriptThing& t){assert(valid&&t.id==1);state->note(205);++state->orbs;}
};
struct GameFixture {
    CScriptThing hero;
    GameFixture():hero(8){}
    void CameraUseCameraPoint(const char*,int,int,float,int,int){ assert(false); }
    void CameraUseCameraPoint(const char*,const CScriptThing&,float,int,int){ assert(false); }
    void CreatePhysicalBarrier(float,const Vector&,const Vector*,const char*){ assert(false); }
    void CreateExplosion(const char*,const Vector&,int,const char*){ assert(false); }
    void PostAddScriptedEntities(){ assert(false); }
    void EntitySetFacingAngle(const CScriptThing&,float,bool){ assert(false); }
    void ActivateQuest(const char* s){assert(!std::strcmp(s,state->questCount ? "bandit_level_cutscene":"guy_script"));state->note(206+state->questCount);++state->questCount;}
    void NewScriptFrame(){state->note(208);++state->frame;assert(state->frame<=state->c.frames);}
    CScriptThing GetThingWithScriptName(const char* name){for(int i=1;i<=7;++i)if(!std::strcmp(name,ids[i])){state->note(220+i);int n=state->attempts[i]++;return CScriptThing(n>=state->c.misses?i:0);}assert(false);return CScriptThing();}
    bool StartScriptingEntity(const CScriptThing& s,CScriptGameResourceObjectScriptedThingBase& h,EScriptAIPriority p){assert(s.id==2&&!h.valid&&p==SCRIPT_AI_PRIORITY_HIGHEST);state->note(209);return h.valid=++state->starts>state->c.startFailures;}
    const CScriptThing& GetHero(){state->note(210);return hero;}
    void EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing& t,bool b){assert(t.id==4&&b);state->note(211);++state->combos;}
    bool CreatureGeneratorIsDepleted(const CScriptThing& t){assert(t.id==5);state->note(212);++state->depletions;return (state->frame & 1)!=0;}
    void GetAllThingsWithScriptName(const char* n,std::vector<CScriptThing>& v){assert(!std::strcmp(n,"dan_bandit") && v.empty());state->note(213);++state->scans;if(state->frame>=state->c.banditsAt)for(int i=0;i<state->c.bandits;++i)v.push_back(CScriptThing(9+i));}
    void GiveThingBestEnemyTarget(const CScriptThing& b,const CScriptThing& h){assert(b.id==9+state->targets && h.id==8);state->note(240+b.id);++state->targets;}
};
template <class T> struct CEntityScriptBinding {
    template <class Proc> CEntityScriptBinding(const char*,T*,Proc,int){ assert(false); }
};
namespace NScript { struct Cjoss_test_scriptsScript {
    GameFixture& Game;explicit Cjoss_test_scriptsScript(GameFixture& g):Game(g){}
    bool IsActiveThreadTerminating(){int prev=state->checks++;state->note(99);state->terminated = state->frame>=state->c.frames || prev==state->c.stop;return state->terminated;}
    struct CSCRIPT_NAME_HERO { static void Alloc(){ assert(false); } };
    void AddEntityScriptBinding(CEntityScriptBinding<Cjoss_test_scriptsScript>*){ assert(false); }
    void PostAddScriptedEntities(){ assert(false); }
    void Main();
};}
#define FABLE_JOSS_TEST_DOUBLES
#include "00ef9280.cpp"
#undef FABLE_JOSS_TEST_DOUBLES

Run execute(const Config& c){Run r(c);state=&r;{GameFixture g;NScript::Cjoss_test_scriptsScript s(g);s.Main();}assert(!r.handles&&!r.resources&&r.terminated&&r.questCount==2);assert(r.flourish==r.projectile);return r;}
int main(){int cases=0;
 for(int misses=0;misses<3;++misses)for(int bandits=0;bandits<3;++bandits)for(int busy=0;busy<3;++busy)for(int fail=0;fail<3;++fail){
  Config c;c.misses=misses;c.bandits=bandits;c.busy=busy;c.startFailures=fail;
  Run full=execute(c);++cases;assert(full.frame==c.frames&&full.targets==bandits&&full.heroQueries==2*c.frames);
  for(int i=1;i<=7;++i)assert(full.attempts[i]==misses+1);
  assert(full.combos==full.depletions);assert(full.scans==(bandits?c.banditsAt+1:c.frames));assert(full.combos==c.frames-misses-1&&full.flourish==full.combos);
  for(int i=0;i<full.checks;++i){c.stop=i;Run partial=execute(c);++cases;assert(partial.checks==i+1&&partial.events.size()<=full.events.size());for(unsigned j=0;j<partial.events.size();++j)assert(partial.events[j]==full.events[j]);}
 }
 std::printf("%d cases\n00ef9280_TEST PASS\n",cases);return 0;
}

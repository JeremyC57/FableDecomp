// Behaviour test for 0x006B97E0 CFactionManager::CFactionManager(const CWorld&): the ctor body over self-contained models of
// the definition manager, faction defs, CVectorMap (Insert then Update sorts), CFaction relation sets and the CRC.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
unsigned long g_CRCTable[256];
class CCRC {public:static unsigned long Calc(unsigned long seed,const void* data,unsigned long n){
 const unsigned char* p=static_cast<const unsigned char*>(data);for(unsigned long i=0;i<n;++i)seed=g_CRCTable[p[i]^(seed&0xff)]^(seed>>8);return seed;}};
class CCharString {public:std::string Text;CCharString(){}CCharString(const char* s,long=-1):Text(s){}
 bool operator<(const CCharString& o)const{return Text<o.Text;}bool operator==(const CCharString& o)const{return Text==o.Text;}
 unsigned long GetCRC()const{return CCRC::Calc(0,Text.c_str(),(unsigned long)Text.size());}};
class CDefString {public:CCharString S;operator CCharString()const{return S;}unsigned long GetCRC()const{return S.GetCRC();}};
class CFactionDef {public:CDefString Name;std::vector<CCharString> AlliedFactions,EnemyFactions;CDefString GetInstantiationName()const{return Name;}};
template<class T>class CDefPointer {public:const T* P;CDefPointer():P(0){}const T* operator->()const{return P;}};
class CGameDefinitionManager {public:std::vector<CFactionDef> Defs;mutable int GetDefCalls;   // class index c -> global index 100+c
 CGameDefinitionManager():GetDefCalls(0){}
 long GetNoInstantiatedDefsOfType(const CCharString& t)const{assert(t.Text=="FACTION");return (long)Defs.size();}
 long GetGlobalIndexFromClassIndex(const CCharString& t,long c)const{assert(t.Text=="FACTION");return 100+c;}
 bool GetDef(long g,CDefPointer<const CFactionDef>* p)const{++GetDefCalls;assert(g>100&&g<100+(long)Defs.size());p->P=&Defs[g-100];return true;}};
class CWorld {public:CGameDefinitionManager DM;const CGameDefinitionManager& PeekDefinitionManager()const{return DM;}};
class CFaction {public:CCharString Name;std::set<CCharString> AlliedFactions,EnemyFactions;CFaction(const CCharString& n):Name(n){}
 void SetAsAlliedWithFaction(const CFaction& f){EnemyFactions.erase(f.Name);AlliedFactions.insert(f.Name);}
 void SetAsEnemyOfFaction(const CFaction& f){AlliedFactions.erase(f.Name);EnemyFactions.insert(f.Name);}};
template<class T>class CCountedPointer {public:T* Data;CCountedPointer(T* p=0):Data(p){}T& operator*()const{return *Data;}};
template<class K,class V>class CVectorMap {public:typedef std::pair<K,V> value_type;typedef value_type* iterator;std::vector<value_type> Data;bool Dirty;
 CVectorMap():Dirty(false){}
 void Insert(const K& k,const V& v){Data.push_back(value_type(k,v));Dirty=true;}
 static bool Less(const value_type& a,const value_type& b){return a.first<b.first;}
 void Update(){if(Dirty)std::sort(Data.begin(),Data.end(),Less);Dirty=false;}
 iterator end(){return Data.empty()?0:&Data[0]+Data.size();}
 iterator Find(const K& k){for(size_t i=0;i<Data.size();++i)if(Data[i].first==k)return &Data[i];return end();}};
class CFactionManager {public:CVectorMap<unsigned long,CCountedPointer<CFaction> > Factions;CFactionManager(const CWorld& world);};
CFactionManager::CFactionManager(const CWorld& world)
{
    const CGameDefinitionManager& definition_manager=world.PeekDefinitionManager();
    long number_of_factions=definition_manager.GetNoInstantiatedDefsOfType("FACTION");
    for(long c1=1;c1<number_of_factions;++c1){
        long global_index=definition_manager.GetGlobalIndexFromClassIndex("FACTION",c1);
        CDefPointer<const CFactionDef> pfaction_def;
        definition_manager.GetDef(global_index,&pfaction_def);
        CDefString name=pfaction_def->GetInstantiationName();
        Factions.Insert(name.GetCRC(),CCountedPointer<CFaction>(new CFaction(name)));
    }
    Factions.Update();
    for(long c1=1;c1<number_of_factions;++c1){
        long global_index=definition_manager.GetGlobalIndexFromClassIndex("FACTION",c1);
        CDefPointer<const CFactionDef> pfaction_def;
        definition_manager.GetDef(global_index,&pfaction_def);
        CCharString name=pfaction_def->GetInstantiationName();
        CFaction& faction=*Factions.Find(name.GetCRC())->second;
        for(long c2=0;c2<(long)pfaction_def->AlliedFactions.size();++c2){
            CVectorMap<unsigned long,CCountedPointer<CFaction> >::iterator allied_faction=Factions.Find(pfaction_def->AlliedFactions[c2].GetCRC());
            if(allied_faction!=Factions.end())faction.SetAsAlliedWithFaction(*allied_faction->second);
        }
        for(long c2=0;c2<(long)pfaction_def->EnemyFactions.size();++c2){
            CVectorMap<unsigned long,CCountedPointer<CFaction> >::iterator enemy_faction=Factions.Find(pfaction_def->EnemyFactions[c2].GetCRC());
            if(enemy_faction!=Factions.end())faction.SetAsEnemyOfFaction(*enemy_faction->second);
        }
    }
}
static CFactionDef def(const char* n,const char* a1,const char* a2,const char* e1){CFactionDef d;d.Name.S=CCharString(n);
 if(*a1)d.AlliedFactions.push_back(CCharString(a1));if(*a2)d.AlliedFactions.push_back(CCharString(a2));if(*e1)d.EnemyFactions.push_back(CCharString(e1));return d;}
static CFaction& get(CFactionManager& m,const char* n){CVectorMap<unsigned long,CCountedPointer<CFaction> >::iterator it=m.Factions.Find(CCharString(n).GetCRC());assert(it!=m.Factions.end());return *it->second;}
int main(){
 for(unsigned long n=0;n<256;++n){unsigned long c=n;for(int b=0;b<8;++b)c=(c&1)?0xedb88320UL^(c>>1):c>>1;g_CRCTable[n]=c;}
 assert(CCRC::Calc(0,"123456789",9)==0x2dfd2d88UL);
 {CWorld w;CFactionManager m(w);assert(m.Factions.Data.empty()&&w.DM.GetDefCalls==0);}           // no defs
 {CWorld w;w.DM.Defs.push_back(def("NONE","","",""));CFactionManager m(w);assert(m.Factions.Data.empty());}   // class index 0 skipped
 CWorld w;w.DM.Defs.push_back(def("NONE","","",""));
 w.DM.Defs.push_back(def("GOOD","TOWN","MISSING","EVIL"));
 w.DM.Defs.push_back(def("EVIL","","","GOOD"));
 w.DM.Defs.push_back(def("TOWN","GOOD","","EVIL"));
 w.DM.Defs.push_back(def("FICKLE","GOOD","","GOOD"));   // allied then enemy: enemy wins
 CFactionManager m(w);
 assert(m.Factions.Data.size()==4&&!m.Factions.Dirty&&w.DM.GetDefCalls==8);
 for(size_t i=1;i<m.Factions.Data.size();++i)assert(m.Factions.Data[i-1].first<m.Factions.Data[i].first);
 assert(m.Factions.Find(CCharString("NONE").GetCRC())==m.Factions.end());
 CFaction& good=get(m,"GOOD");CFaction& evil=get(m,"EVIL");CFaction& town=get(m,"TOWN");CFaction& fickle=get(m,"FICKLE");
 assert(good.Name.Text=="GOOD"&&good.AlliedFactions.size()==1&&good.AlliedFactions.count(CCharString("TOWN"))&&good.EnemyFactions.size()==1&&good.EnemyFactions.count(CCharString("EVIL")));
 assert(evil.AlliedFactions.empty()&&evil.EnemyFactions.size()==1&&evil.EnemyFactions.count(CCharString("GOOD")));
 assert(town.AlliedFactions.count(CCharString("GOOD"))&&town.EnemyFactions.count(CCharString("EVIL")));
 assert(fickle.AlliedFactions.empty()&&fickle.EnemyFactions.size()==1&&fickle.EnemyFactions.count(CCharString("GOOD")));
 puts("006b97e0_TEST PASS");return 0;
}
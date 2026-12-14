#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstring>
#include <cstdio>
class CScriptThing { public: void** table; };
struct Text { const char* chars;unsigned length; };
class CCharString { public: Text* data; };
class CGameScriptInterface {
public: unsigned words[20];
    virtual bool IsWearingClothingItem(const CScriptThing&,const CCharString&)const;
};
enum EHeroAttachableAppearanceModifierType { HAIR,HORNS,CLOTHING };
class CTCHeroAttachableAppearanceModifiers {
public: unsigned words[18];
    bool IsWearingAppearanceModifier(long,EHeroAttachableAppearanceModifierType)const;
};
struct Entry { long type;CTCHeroAttachableAppearanceModifiers* mod; };
struct Modifier { long index;bool rendered;char pad[3]; };
template<class T> struct Range {T* first;T* last;T* capacity;};
struct Thing { unsigned words[40]; };
class CDefinitionManager { public: unsigned words[56];long GetDefGlobalIndexFromName(const CCharString&)const; };
static unsigned char gameStorage[84];static CDefinitionManager manager;
static Thing thing,firstThing;static CScriptThing script;
static CTCHeroAttachableAppearanceModifiers mods;
static Range<Modifier> groups[3];static Modifier items[3][4];
static Text text={"coat",4};static CCharString name={&text};
static long index;static unsigned reads,lookups,searches,mode;
static Thing* __fastcall getThing(CScriptThing* self,void*) {
    assert(self==&script && reads<2);++reads;
    return reads==1?(mode==0?0:&firstThing):&thing;
}
#ifndef FABLE_TEST_WITH_SCRIPT_OWNERS
inline long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& n) const {
    assert(this==&manager && &n==&name);++lookups;return index;
}
inline bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long id,EHeroAttachableAppearanceModifierType type)const {
    assert(this==&mods && id==index && type==CLOTHING);++searches;
    for(Modifier* m=groups[type].first;m!=groups[type].last;++m)if(m->index==id)return true;
    return false;
}
#else
struct IdRecord {unsigned key;long value;};
static IdRecord records[1];
extern const unsigned long CRC32TAB[256]={0};
extern const char g_emptyLiteral_0129aaf4[]="";
class CSymbolMap {public:bool FindSymbol(const CCharString&,long&)const;};
bool CSymbolMap::FindSymbol(const CCharString&,long&)const{assert(false);return false;}
#endif
int main() {
    static void* table[12];table[11]=(void*)&getThing;script.table=table;
    CGameScriptInterface& game=*reinterpret_cast<CGameScriptInterface*>(gameStorage);
    *reinterpret_cast<CDefinitionManager**>(gameStorage+0x10)=&manager;
    Range<Range<Modifier> >& outer=*reinterpret_cast<Range<Range<Modifier> >*>(mods.words+12);
    outer.first=groups;outer.last=outer.capacity=groups+3;
    for(unsigned c=0;c<3;++c){groups[c].first=items[c];groups[c].last=groups[c].capacity=items[c];}
#ifndef FABLE_TEST_WITH_SCRIPT_OWNERS
    assert(manager.GetDefGlobalIndexFromName(name)==0 && !mods.IsWearingAppearanceModifier(0,CLOTHING));
#endif
    unsigned hits=0,negative=0,alive=0;
    for(unsigned i=0;i<12288;++i) {
        mode=i%5;index=long(i/5%9)-3;reads=lookups=searches=0;
        memset(&firstThing,0,sizeof firstThing);memset(&thing,0,sizeof thing);
        *((unsigned char*)&firstThing+0x91)=mode==1?1:0;
        unsigned n=i/7%4;Entry entries[4]={{1,0},{45,0},{94,&mods},{99,0}};
        if(mode>=3)thing.words[8+94/32]|=1ul<<(94%32);
        Range<Entry>& e=*reinterpret_cast<Range<Entry>*>(thing.words+0x44/4);
        e.first=entries+(i%3);e.last=e.capacity=entries+4;
        bool expected=false;
        for(unsigned c=0;c<3;++c) {
            for(unsigned k=0;k<4;++k){items[c][k].index=long((i/17+7*k+2*c)%9)-3;items[c][k].rendered=(k%2)!=0;}
            groups[c].last=items[c]+(c==2?n:4);groups[c].capacity=items[c]+4;
        }
        if(mode>=3 && index>0)for(unsigned k=0;k<n;++k)expected|=items[2][k].index==index;
#ifdef FABLE_TEST_WITH_SCRIPT_OWNERS
        records[0].key=0;records[0].value=index;
        Range<IdRecord>& crcMap=*reinterpret_cast<Range<IdRecord>*>(manager.words+0x68/4);
        crcMap.first=records;crcMap.last=crcMap.capacity=records+1;
#endif
        bool got=game.CGameScriptInterface::IsWearingClothingItem(script,name);
        assert(got==expected && reads==(mode<2?1:2));
#ifndef FABLE_TEST_WITH_SCRIPT_OWNERS
        assert(lookups==(mode>=3) && searches==(mode>=3 && index>0));
#endif
        hits+=got;negative+=mode>=3&&!got;alive+=mode>=2;
    }
    assert(hits && negative && alive);
    printf("0089b2b0_TEST PASS 12288 script queries, %u equipped and %u live queries rejected\n",hits,negative);
}

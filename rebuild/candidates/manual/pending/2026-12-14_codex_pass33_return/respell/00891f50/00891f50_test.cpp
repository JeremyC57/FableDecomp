#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>

class CPlayerGui { public: unsigned long words[0x380/4]; };
static CPlayerGui gui;
static unsigned long drawers[4][0x180/4];
template<class T> class CCountedPointer {public:T* item; void* info;};
template<class T> class CTBaseSingletonNoDefaultAlloc {
    static CCountedPointer<T> PClass;
};
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass={&gui,0};
static void* expected;
static void setGui(unsigned sample)
{
    unsigned i=(sample^(sample>>4))%4;
    gui.words[0x160/4]=reinterpret_cast<unsigned long>(drawers[i]);
    expected=drawers[i]+0x28/4;
}

class CThing { public: long value; };
class CCharString { public: long id; };
static int step;
static bool alive;
static CThing entity;
static CCharString symbol;
class CScriptThing;
class ScriptProbe {
public:
#define DUMMY(n) virtual void unused##n() { assert(false); }
#define TEN(n) DUMMY(n##0) DUMMY(n##1) DUMMY(n##2) DUMMY(n##3) DUMMY(n##4) DUMMY(n##5) DUMMY(n##6) DUMMY(n##7) DUMMY(n##8) DUMMY(n##9)
    TEN(0) DUMMY(10)
    virtual CThing* GetPThing() const { assert(step++==2);return &entity; }
    DUMMY(12) DUMMY(13) DUMMY(14) DUMMY(15) DUMMY(16) DUMMY(17) DUMMY(18) DUMMY(19)
    TEN(2) TEN(3) TEN(4) TEN(5) TEN(6)
    DUMMY(70) DUMMY(71) DUMMY(72) DUMMY(73) DUMMY(74)
    virtual bool IsAlive() const { assert(step++==0); return alive; }
};
class CGameScriptInterface {
public:
    virtual void MiniMapAddMarker(const CScriptThing&,const CCharString&) const;
    long GetScriptSpriteBySymbol(const CCharString&) const;
};
static unsigned long storage[8];
static CGameScriptInterface& scripts=*reinterpret_cast<CGameScriptInterface*>(storage);
long CGameScriptInterface::GetScriptSpriteBySymbol(const CCharString& key) const
{
    assert(this==&scripts && &key==&symbol && step++==1);
    return key.id;
}
class CMiniMapDisplay {
public: void AddMarker(const CThing&, long);
};
void CMiniMapDisplay::AddMarker(const CThing& target, long id)
{
    assert(this==expected && &target==&entity && symbol.id==id && step++==3);
}
int main()
{
    ScriptProbe probe;
    const CScriptThing& thing=*reinterpret_cast<const CScriptThing*>(&probe);
    for(unsigned i=0;i<8192;++i) {
        setGui(i);
        step=0;
        alive=(i&1)!=0;
        symbol.id=long(i%19)-6;
        scripts.CGameScriptInterface::MiniMapAddMarker(thing,symbol);
        assert(step==(!alive?1:symbol.id>0?4:2));
    }
    std::puts("00891f50_TEST PASS 8192 dead, missing and positive script sprite cases");
    return 0;
}

#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
static int strings;
class CCharString {
public:
#ifdef FABLE_TEST_STRING_GROUP
    CCharString(const char*,long);
    ~CCharString();
    const char* GetAsCharArray() const;
    static long live() { return NoStrings; }
protected:
    static long NoStrings;
    void* data;
#else
    const char* text;
    CCharString(const char* t,long n):text(t) { assert(n==-1); ++strings; }
    ~CCharString() { --strings; }
    const char* GetAsCharArray() const { return text; }
    static long live() { return strings; }
#endif
};
static unsigned phase, scenario;
static bool testing;
class C3DVector { public: float x,y,z; };
class CRightHandedSet { public: C3DVector up,forward; };
class CThingPlayerCreatureInit {};
static C3DVector position;
static CThingPlayerCreatureInit initial;
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable() { if(testing) { assert(phase==6); ++phase; } }
};
class CTCParamsBase { class Header : public CBaseClassNonCopyable {} header; };
class CTCParamsPhysicsBase : public CTCParamsBase {
public:
    C3DVector pos;
    CRightHandedSet rhs;
    CTCParamsPhysicsBase(const C3DVector& p,const CRightHandedSet& r):pos(p),rhs(r) {
        if(testing) { assert(phase==4 && &p==&position && !CCharString::live()); ++phase; }
    }
};
class CTCPhysicsBase {
public:
    virtual ~CTCPhysicsBase() {}
    virtual void OnSerialise() { assert(false); }
    virtual void OnRemove() { assert(false); }
    virtual void ConstructFromParams(const CTCParamsBase& params) {
        const CTCParamsPhysicsBase& p=static_cast<const CTCParamsPhysicsBase&>(params);
        assert(phase==5 && !memcmp(&position,&p.pos,sizeof position));
        assert(!p.rhs.up.x && !p.rhs.up.y && p.rhs.up.z==1);
        assert(!p.rhs.forward.x && p.rhs.forward.y==1 && !p.rhs.forward.z);
        ++phase;
    }
};
static CTCPhysicsBase physics;
static unsigned storage[0x208/4];
class CThing {
protected:
    static void* __fastcall operator new(unsigned n,bool flag) {
        assert(!phase && n==sizeof storage && !flag);
        ++phase;
        return (scenario&1)?storage:0;
    }
public:
    unsigned before[24];
    CTCPhysicsBase* part;
    bool DoActivationSequence() {
        assert(phase==7 && !CCharString::live() && part==&physics);
        ++phase;
        return !!(scenario&4);
    }
};
class CThingPlayerCreature : public CThing {
    unsigned after[105];
protected:
    bool ConstructFromParams(long index,const C3DVector& p,long number,const CThingPlayerCreatureInit& init) {
        assert(phase==2 && index==long(scenario)-1024 && number==long(scenario%8));
        assert(&p==&position && &init==&initial);
        ++phase;
        return !!(scenario&2);
    }
public:
    CThingPlayerCreature() { assert(phase==1); ++phase; part=&physics; }
    static CThingPlayerCreature* __fastcall Create(long,const C3DVector&,long,const CThingPlayerCreatureInit&);
    static void warm() {
        scenario=1;
        CThingPlayerCreature* p=new(false) CThingPlayerCreature;
        p->ConstructFromParams(-1023,position,1,initial);
        phase=7;
        p->DoActivationSequence();
        p->~CThingPlayerCreature();
        CRightHandedSet sample={0};
        CTCParamsPhysicsBase tmp(position,sample);
    }
};
namespace NProgressDisplay {
inline void __fastcall DisplayProgress(const CCharString& text,float value,bool a,bool b) {
    assert((phase==3 || phase==8) && CCharString::live()==1 && value==-1 && !a && !b);
    assert(!strcmp(text.GetAsCharArray(),phase==3?"CThingPlayerCreature::Create 1":"CThingPlayerCreature::Create 2"));
    ++phase;
}
}
int main() {
    assert(sizeof(CTCParamsPhysicsBase)==40 && sizeof(CThingPlayerCreature)==sizeof storage);
    CThingPlayerCreature::warm();
    phase=3;
    NProgressDisplay::DisplayProgress(CCharString("CThingPlayerCreature::Create 1",-1),-1,false,false);
    testing=true;
    for(scenario=0;scenario<4096;++scenario) {
        position.x=float(scenario); position.y=-position.x; position.z=24.75f;
        phase=0;
        CThingPlayerCreature* p=CThingPlayerCreature::Create(long(scenario)-1024,position,scenario%8,initial);
        assert(phase==((scenario&1)?((scenario&2)?9:3):1));
        assert(static_cast<void*>(p)==((scenario&7)==7?storage:0) && !CCharString::live());
        if(scenario&1) reinterpret_cast<CThingPlayerCreature*>(storage)->~CThingPlayerCreature();
    }
    puts("006ac910_TEST PASS 4096");
    return 0;
}

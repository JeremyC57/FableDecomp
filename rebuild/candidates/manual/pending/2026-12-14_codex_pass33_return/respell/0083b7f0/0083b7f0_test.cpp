#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
static unsigned phase, scenario;
static bool testing;
class C3DVector { public: float x,y,z; };
class CRightHandedSet { public: C3DVector up,forward; };

static C3DVector position;

#ifdef FABLE_TEST_STRING_GROUP
class CTCParamsBase { unsigned header; };
#else
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable() { if(testing) { assert(phase==5); ++phase; } }
};
class CTCParamsBase { class Header : public CBaseClassNonCopyable {} header; };

#endif
class CTCParamsPhysicsBase : public CTCParamsBase {
public:
    C3DVector pos;
    CRightHandedSet rhs;
    CTCParamsPhysicsBase(const C3DVector& p,const CRightHandedSet& r):pos(p),rhs(r) {
        if(testing) { assert(phase==3 && &p==&position); ++phase; }
    }
};
class CTCPhysicsBase {
public:
    virtual ~CTCPhysicsBase() {}
    virtual void OnSerialise() { assert(false); }
    virtual void OnRemove() { assert(false); }
    virtual void ConstructFromParams(const CTCParamsBase& params) {
        const CTCParamsPhysicsBase& p=static_cast<const CTCParamsPhysicsBase&>(params);
        assert(phase==4 && !memcmp(&position,&p.pos,sizeof position));
        assert(!p.rhs.up.x && !p.rhs.up.y && p.rhs.up.z==1);
        assert(!p.rhs.forward.x && p.rhs.forward.y==1 && !p.rhs.forward.z);
        ++phase;
    }
};
static CTCPhysicsBase physics;
static unsigned storage[0xe0/4];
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
        #ifdef FABLE_TEST_STRING_GROUP
        assert(phase==5 && part==&physics);
#else
        assert(phase==6 && part==&physics);
#endif
        ++phase;
        return !!(scenario&4);
    }
};
class CThingVillage : public CThing {
    unsigned after[31];
protected:
    bool ConstructFromParams(long index,const C3DVector& p,long number) {
        assert(phase==2 && index==long(scenario)-1024 && number==long(scenario%8));
        assert(&p==&position);
        ++phase;
        return !!(scenario&2);
    }
public:
    CThingVillage() { assert(phase==1); ++phase; part=&physics; }
    static CThingVillage* __fastcall Create(long,const C3DVector&,long);
    static void warm() {
        scenario=1;
        CThingVillage* p=new(false) CThingVillage;
        p->ConstructFromParams(-1023,position,1);
        #ifdef FABLE_TEST_STRING_GROUP
        phase=5;
#else
        phase=6;
#endif
        p->DoActivationSequence();
        p->~CThingVillage();
        CRightHandedSet sample={0};
        CTCParamsPhysicsBase tmp(position,sample);
    }
};
int main() {
    assert(sizeof(CTCParamsPhysicsBase)==40 && sizeof(CThingVillage)==sizeof storage);
    CThingVillage::warm();
    testing=true;
    for(scenario=0;scenario<4096;++scenario) {
        position.x=float(scenario); position.y=-position.x; position.z=24.75f;
        phase=0;
        CThingVillage* p=CThingVillage::Create(long(scenario)-1024,position,scenario%8);
        #ifdef FABLE_TEST_STRING_GROUP
        assert(phase==((scenario&1)?((scenario&2)?6:3):1));
#else
        assert(phase==((scenario&1)?((scenario&2)?7:3):1));
#endif
        assert(static_cast<void*>(p)==((scenario&7)==7?storage:0));
        if(scenario&1) reinterpret_cast<CThingVillage*>(storage)->~CThingVillage();
    }
    puts("0083b7f0_TEST PASS 4096");
    return 0;
}

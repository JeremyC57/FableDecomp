#define TEST_BANK
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
static int strings;
class CCharString {
public:
#ifdef FABLE_TEST_STRING_GROUP
    CCharString(const char*,long);
    CCharString(const CCharString&);
    ~CCharString();
    const char* GetAsCharArray() const;
    static long live() { return NoStrings; }
protected:
    static long NoStrings;
    void* data;
#else
    const char* text;
    CCharString(const char* t,long n):text(t) { assert(n==-1); ++strings; }
    CCharString(const CCharString& other):text(other.text) { ++strings; }
    ~CCharString() { --strings; }
    const char* GetAsCharArray() const { return text; }
    static long live() { return strings; }
#endif
};
class CBankFile {
public:
    unsigned prefix[2];
    CCharString *begin,*end,*limit;
#if defined(FABLE_TEST_STRING_GROUP) || defined(TEST_BANK)
    CCharString GetEntrySymbol(unsigned long index) const;
#else
    CCharString GetEntrySymbol(unsigned long index) const {
        assert(index==1);
        return begin==end?CCharString("(Unknown)",-1):CCharString(begin[index]);
    }
#endif
};
#ifdef TEST_BANK
int main() {
    {
        CCharString data[]={CCharString("Apple",-1),CCharString("Bread",-1),CCharString("Coin",-1)};
        CBankFile bank;
        bank.limit=data+3;
        { CCharString copy(data[1]); assert(copy.GetAsCharArray()==data[1].GetAsCharArray()); }
        for(unsigned i=0;i<4096;++i) {
            bank.begin=(i&1)?data:0;
            bank.end=(i&2)?bank.begin:bank.begin?bank.limit:0;
            unsigned index=bank.begin==bank.end?~0u:i%3;
            CCharString result=bank.GetEntrySymbol(index);
            assert(CCharString::live()==4);
            assert(!strcmp(result.GetAsCharArray(),bank.begin==bank.end?"(Unknown)":data[index].GetAsCharArray()));
            if(bank.begin!=bank.end) assert(result.GetAsCharArray()==data[index].GetAsCharArray());
        }
    }
    assert(CCharString::live()==0);
    puts("009cc1d0_TEST PASS 4096");
}
#else
class C3DVector { public: float x,y,z; };
class C3DAnimationInfo {
public:
    unsigned header;
    CBankFile* bank;
    unsigned index;
};
static C3DAnimationInfo record;
static unsigned queries,delays,movements,lookups;
static long animation,waitTime;
static bool present;
class CMeshDataBank : public CBankFile {
public:
    const C3DAnimationInfo* PeekAnimation(unsigned long index) const {
        assert(index==static_cast<unsigned long>(animation+1) && this==record.bank);
        ++lookups;
        return present?&record:0;
    }
};
class CWorld { public: unsigned pre[15]; CMeshDataBank* bank; };
static CWorld scene;
class CBaseObject {};
class CThing : public CBaseObject {
protected:
    const CWorld& PeekWorld() const { return scene; }
};
class CThingCreatureBase : public CThing {
public:
    C3DVector GetAnimMovementVector(long index) const {
        assert(index==animation);
        ++movements;
        C3DVector m={12,-24,48}; return m;
    }
    void warm() { PeekWorld().bank->PeekAnimation(animation+1); GetAnimMovementVector(animation); }
};
class CBaseObjectPointer { public: CBaseObject* object; unsigned long refcount; };
class CBaseIntelligentPointer {
public:
    unsigned header;
    CBaseObjectPointer* data;
#ifdef FABLE_TEST_STRING_GROUP
    CBaseObject* GetPItem() const;
#else
    CBaseObject* GetPItem() const { return data->object; }
#endif
};
class CCreatureActionBase {
public:
    virtual ~CCreatureActionBase() {}
    virtual void Validate() { assert(false); }
    virtual void EditUpdate(float) { assert(false); }
    virtual void PerformAction() { assert(false); }
    virtual void FinishAction() { assert(false); }
    virtual bool IsPlayingAnimation() const { assert(false); return false; }
    virtual long GetAnimDelayTime() const { assert(queries==1); ++delays; return waitTime; }
    virtual long GetAnimationIndex() const { return animation+queries++; }
    unsigned misc;
    CBaseIntelligentPointer creature;
    long total;
    unsigned other[13];
    long start,pause,timer;
    C3DVector step;
    void run() { CCreatureActionBase::InitialiseActionMovement(); }
protected:
    virtual void InitialiseActionMovement();
};
int main() {
    {
        CCharString data[]={CCharString("Idle",-1),CCharString("Jump",-1)};
        CMeshDataBank bank;
        record.bank=&bank; record.index=1;
        scene.bank=&bank;
        bank.begin=data; bank.limit=bank.end=data+2;
        CThingCreatureBase creature;
        CBaseObjectPointer ptr={&creature,3};
        CCreatureActionBase action;
        action.creature.data=&ptr;
        assert(action.creature.GetPItem()==&creature);
        assert((char*)&action.step-(char*)&action==0x54);
        creature.warm();
        bank.GetEntrySymbol(1);
        for(unsigned i=0;i<4096;++i) {
            queries=delays=movements=lookups=0;
            present=!!(i&1);
            bank.end=(i&2)?bank.begin:bank.limit;
            animation=long(i)-2048;
            waitTime=i%13;
            action.start=i%11;
            long duration=(i&4)?0:(i&8)?-4:2;
            action.total=duration+action.start+waitTime;
            action.step.x=action.step.y=action.step.z=79;
            action.run();
            float x=duration?12.0f/duration:0.0f;
            assert(action.step.x==x && action.step.y==-2*x && action.step.z==4*x);
            assert(queries==(duration?1u:2u) && delays==1 && movements==1 && lookups==!duration);
            assert(CCharString::live()==2 && action.creature.data==&ptr);
            assert(ptr.refcount==3 && ptr.object==&creature);
        }
    }
    assert(CCharString::live()==0);
    puts("00692c80_TEST PASS 4096");
}
#endif

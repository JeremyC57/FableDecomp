#define FABLE_TEST_STRING_GROUP
#define FIXTURE_NONCOPYABLE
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
#if defined(FABLE_TEST_STRING_GROUP)
#define LIVE_SINGLE
#define LIVE_DUAL
#define LIVE_CREATE
#define LIVE_ONCREATE
#define LIVE_RESET
#define LIVE_DELETE
#endif
static unsigned cleaned,phase,queries,created,scans,clears,attached,kills;
static bool loading,available,forced;
static long mapNumber;
class C3DVector { public: float x,y,z; };
class CRightHandedSet { public: C3DVector up,forward; };
extern const CRightHandedSet g_IdentityRHSet={{0,0,1},{0,1,0}};
bool g_bParticlesEnabled;
static C3DVector position={-31,17,12};
static void axesCheck(const CRightHandedSet& axes) {
    assert(!memcmp(&axes,&g_IdentityRHSet,sizeof axes));
}
#ifndef FABLE_TEST_STRING_GROUP
class CBaseClass { public: CBaseClass() {} virtual ~CBaseClass() {} };
#endif
namespace NParticleEngine {
#ifndef FABLE_TEST_STRING_GROUP
template<class K,class V> class CParticleUpdateParameters : public CBaseClass {
#else
template<class K,class V> class CParticleUpdateParameters {
#endif
public:
    unsigned maps[8];
#ifdef FABLE_TEST_STRING_GROUP
    virtual ~CParticleUpdateParameters();
#else
    virtual ~CParticleUpdateParameters() { ++cleaned; }
#endif
};
class CParticleEmitter {};
static CParticleEmitter emitter;
class CParticleEmitterManager {
public:
    CParticleEmitter* CreateEmitter(long id,const C3DVector& p,bool f,const CRightHandedSet& axes) {
        axesCheck(axes);
        assert(id==29 && &p==&position && f==forced && clears==1);
        ++created;
        return available?&emitter:0;
    }
    CParticleEmitter* CreateInterpolatedEmitter(long start,long end,float blend,const C3DVector& p,
                                               const CRightHandedSet& axes,bool f) {
        axesCheck(axes);
        assert(start==3 && end==-9 && blend==0.375f && &p==&position && f==forced && phase==3);
        ++created;
        return available?&emitter:0;
    }
};
inline CParticleEmitterManager& __fastcall GetParticleEmitterManager() {
    static CParticleEmitterManager m;
    return m;
}
}
struct CountInfo { unsigned count; void (__fastcall *release)(void*); void* data; };
template<class T> class CCountedPointer {
public:
    T* data;
    CountInfo* info;
#ifdef LIVE_RESET
    void Reset(T*);
#else
    void Reset(T* p) {
        if(info && !--info->count) { info->release(info->data); delete info; }
        data=p; info=0;
        if(p) {
            info=new CountInfo;
            info->count=1; info->data=p; info->release=DeleteData;
        }
    }
#endif
#ifdef LIVE_DELETE
    static void __fastcall DeleteData(void*);
#else
    static void __fastcall DeleteData(void* p) { delete static_cast<T*>(p); }
#endif
};
class CThing;
class CTCDParticleEmitter {
public:
    class CParticleCreationParameters {
    public:
        bool blendMode,disabled,updated,always;
        long start,end;
        float blend;
        CRightHandedSet axes;
        NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> params;
#ifdef LIVE_SINGLE
        CParticleCreationParameters(long,const CRightHandedSet&);
#else
        CParticleCreationParameters(long a,const CRightHandedSet& r):blendMode(false),disabled(false),
            updated(false),always(false),start(a),end(0),blend(0),axes(r) {}
#endif
#ifdef LIVE_DUAL
        CParticleCreationParameters(long,long,float,const CRightHandedSet&);
#else
        CParticleCreationParameters(long a,long b,float c,const CRightHandedSet& r):blendMode(true),
            disabled(false),updated(false),always(false),start(a),end(b),blend(c),axes(r) {}
#endif
    };
    typedef CCountedPointer<CParticleCreationParameters> Handle;
#ifdef LIVE_ONCREATE
    virtual void OnCreate();
#else
    virtual void OnCreate() { assert(false); }
#endif
    static CThing* __fastcall Create(long,long,float,const C3DVector&,bool);
    CThing* parent;
    unsigned other[2];
    long id;
    unsigned gap[9];
    long frames;
    Handle handle;
    unsigned flags;
    void warmCalls() { ClearAttachments(); SetPEmitter(&NParticleEngine::emitter); }
protected:
    void ClearAttachments() { ++clears; }
private:
    void SetPEmitter(NParticleEngine::CParticleEmitter* p) {
        assert(p==&NParticleEngine::emitter && !handle.data);
        ++attached;
    }
};
typedef CTCDParticleEmitter::CParticleCreationParameters Params;
typedef CTCDParticleEmitter::Handle Handle;
static void verify(const Params& p,long a,long b,float c,bool blend) {
    assert(p.start==a && p.end==b && p.blend==c && p.blendMode==blend);
    assert(!p.disabled && !p.updated && !p.always);
    axesCheck(p.axes);
    if(blend) {
#ifdef LIVE_DUAL
        for(int i=0;i<8;++i) if(i%4!=3) assert(!p.params.maps[i]);
        assert(!(p.params.maps[3]&0xff00) && !(p.params.maps[7]&0xff00));
#endif
    } else {
#ifdef LIVE_SINGLE
        for(int i=0;i<8;++i) if(i%4!=3) assert(!p.params.maps[i]);
        assert(!(p.params.maps[3]&0xff00) && !(p.params.maps[7]&0xff00));
#endif
    }
}
static void recordTests() {
#ifndef FABLE_TEST_STRING_GROUP
    CBaseClass root;
#endif
    assert(sizeof(Params)==76 && sizeof(Handle)==8);
    for(unsigned i=0;i<2048;++i) {
        long a=long(i)-1000;
        cleaned=0;
#if defined(LIVE_SINGLE) && !defined(LIVE_DUAL)
        Params* one=new Params(a,g_IdentityRHSet);
        Params* two=new Params(-a,g_IdentityRHSet);
        verify(*one,a,0,0,false);
        verify(*two,-a,0,0,false);
#elif defined(LIVE_DUAL) && !defined(LIVE_SINGLE)
        Params* one=new Params(a,a,-0.25f,g_IdentityRHSet);
        Params* two=new Params(a,-a,0.375f,g_IdentityRHSet);
        verify(*one,a,a,-0.25f,true);
        verify(*two,a,-a,0.375f,true);
#else
        Params* one=new Params(a,g_IdentityRHSet);
        Params* two=new Params(a,-a,0.375f,g_IdentityRHSet);
        verify(*one,a,0,0,false);
        verify(*two,a,-a,0.375f,true);
#endif
        Handle h={0,0};
        h.Reset(one);
        assert(h.data==one && h.info->count==1 && h.info->data==one && h.info->release==Handle::DeleteData);
        Handle copy=h;
        ++copy.info->count;
        h.Reset(two);
        assert(copy.info->count==1 && copy.data==one && h.info->count==1);
        assert(copy.data->start==a);
        copy.Reset(0);
        h.Reset(0);
        assert(!h.data && !h.info && !copy.info && !copy.data);
        Handle::DeleteData(0);
#ifndef FABLE_TEST_STRING_GROUP
        assert(cleaned==2);
#endif
    }
}
#if defined(LIVE_CREATE) || defined(LIVE_ONCREATE)
static CTCDParticleEmitter driver;
class CWorldMap {
public:
    virtual void Destroy() {} virtual void Load() {} virtual void Unload() {}
    virtual void Update() {} virtual void Start() {} virtual void Stop() {}
    virtual void Move() {} virtual void Prepare() {} virtual void Draw() {}
    virtual void Init() {} virtual void PostInit() {} virtual void Save() {}
    virtual void Lookup() {} virtual void Remove() {} virtual void End() {} virtual void Begin() {}
    virtual long GetMapNumberAt(const C3DVector& p) const { assert(&p==&position); return mapNumber; }
    bool IsLoadingAnyMap() const { ++queries; return loading; }
};
static CWorldMap maps;
class CWorld {
public:
    virtual void Destroy() {} virtual void PostLoadInit() {} virtual void LoadWorldFromFile() {}
    virtual void GetThingManager() {} virtual void PeekThingManager() {} virtual void GetCamera() {}
    virtual void GetCurrentRenderCamera() {} virtual void PostInit() {} virtual void GetGameLODCentre() {}
    virtual void Init() {} virtual void Uninitialise() {} virtual void Prepare() {} virtual void GetWorldMap() {}
    virtual const CWorldMap& PeekWorldMap() const { return maps; }
};
class CThingManager { public: unsigned pre[10]; CWorldMap* map; };
static CThingManager things;
class CMainGameComponent {
public:
    unsigned header[9];
    CWorld* world;
protected:
    static CMainGameComponent* PMainGameComponent;
    static long ConstantFPS;
};
static CMainGameComponent component;
CMainGameComponent* CMainGameComponent::PMainGameComponent=&component;
long CMainGameComponent::ConstantFPS=32;
class CDefinitionManager {
public:
    long GetDefGlobalIndexFromName(const CCharString& s) const {
        assert(!strcmp(s.GetAsCharArray(),"PARTICLE_EMITTER_NORMAL") && CCharString::live()==1);
        return 7;
    }
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get() { static CGameDefinitionManager instance; return instance; }
};
#if !defined(FABLE_TEST_STRING_GROUP) || defined(FIXTURE_NONCOPYABLE)
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable() {}
};
class CTCParamsBase { class Header : public CBaseClassNonCopyable {} header; };
#else
class CTCParamsBase { unsigned header; };
#endif
class CTCParamsPhysicsBase : public CTCParamsBase {
public:
    C3DVector pos;
    CRightHandedSet rhs;
    CTCParamsPhysicsBase(const C3DVector& p,const CRightHandedSet& r):pos(p),rhs(r) { axesCheck(rhs); }
};
class CTCPhysicsBase {
public:
    virtual ~CTCPhysicsBase() {}
    virtual void OnSerialise() { assert(false); }
    virtual void OnRemove() { assert(false); }
    virtual void ConstructFromParams(const CTCParamsBase& params) {
        const CTCParamsPhysicsBase& p=static_cast<const CTCParamsPhysicsBase&>(params);
        assert(phase==1 && !memcmp(&p.pos,&position,sizeof position)); axesCheck(p.rhs);
        ++phase;
    }
};
static CTCPhysicsBase physics;
class CThing {
    static CThingManager* PCurrentThingManager;
public:
    unsigned prefix[10],components,gap[12];
    CTCDParticleEmitter* part;
    CTCPhysicsBase* body;
    static CThing* __fastcall Create(long id,long player,long map,bool flag) {
        assert(id==7 && player==4 && map==mapNumber && flag && !CCharString::live());
        ++phase; return driver.parent;
    }
    void Kill(bool now) { assert(!now); ++kills; }
    bool DoActivationSequence() { assert(phase==2 && !driver.id); ++phase; return true; }
    const C3DVector& GetPos() const { return position; }
    void SetThingScanInclusion(bool enabled) { assert(!enabled); ++scans; }
};
CThingManager* CThing::PCurrentThingManager=&things;
static void lifecycle() {
    CThing thing;
    CWorld world;
    component.world=&world; things.map=&maps;
    thing.components=0x800; thing.part=&driver; thing.body=&physics;
    driver.parent=&thing;
    assert((char*)&driver.flags-(char*)&driver==68 && (char*)&thing.body-(char*)&thing==96);
    driver.warmCalls();
    NParticleEngine::CParticleEmitterManager& mgr=NParticleEngine::GetParticleEmitterManager();
    mgr.CreateEmitter(29,thing.GetPos(),false,g_IdentityRHSet);
    thing.SetThingScanInclusion(false);
#ifdef LIVE_CREATE
    maps.IsLoadingAnyMap();
    CGameDefinitionManager::Get().GetDefGlobalIndexFromName(CCharString("PARTICLE_EMITTER_NORMAL",-1));
    CThing::Create(7,4,mapNumber,true);
    CTCParamsPhysicsBase sample(position,g_IdentityRHSet);
    phase=2;
    thing.DoActivationSequence(); thing.Kill(false);
    mgr.CreateInterpolatedEmitter(3,-9,0.375f,position,g_IdentityRHSet,false);
#endif
    for(unsigned i=0;i<4096;++i) {
        phase=queries=created=scans=clears=attached=kills=0;
        loading=!!(i&1); available=!!(i&2); bool request=!!(i&4);
        g_bParticlesEnabled=!!(i&8);
        mapNumber=long(i%5)-1;
        driver.flags=0xf8 | (request?2:0) | ((i&16)?4:0);
        driver.id=(i&32)?29:0; driver.frames=-1;
#ifdef LIVE_ONCREATE
        forced=request;
        driver.CTCDParticleEmitter::OnCreate();
        bool trySingle=g_bParticlesEnabled && driver.id!=0;
        assert(clears==1 && scans==!(i&16) && created==unsigned(trySingle) && attached==(trySingle && available));
        assert((driver.flags&1)==(trySingle && !available));
        if(trySingle && !available) {
            assert(driver.frames==28 && driver.handle.info->count==1);
            verify(*driver.handle.data,29,0,0,false);
            driver.handle.Reset(0);
        } else assert(!driver.handle.data && driver.frames==-1);
#endif
#ifdef LIVE_CREATE
        phase=queries=created=attached=kills=0;
        driver.flags=0xfe; driver.id=72; driver.frames=-1;
        forced=request || loading;
        CThing* result=CTCDParticleEmitter::Create(3,-9,0.375f,position,request);
        bool active=mapNumber>0;
        assert(!CCharString::live() && queries==!request && phase==(active?3u:0u));
        assert(result==(active && (!forced || available)?&thing:0));
        assert(created==unsigned(active) && attached==(active && available) && kills==(active && !available && forced));
        if(active) {
            assert(driver.id==0 && (driver.flags&0xfe)==(forced?0xfa:0xf8));
            if(!forced && !available) {
                assert(driver.frames==28 && (driver.flags&1) && driver.handle.info->count==1);
                verify(*driver.handle.data,3,-9,0.375f,true);
                driver.handle.Reset(0);
            } else assert(!driver.handle.data && driver.frames==-1);
        }
#endif
    }
}
#endif
int main() {
    recordTests();
#if defined(LIVE_CREATE) || defined(LIVE_ONCREATE)
    lifecycle();
#endif
    puts("group_TEST PASS");
}

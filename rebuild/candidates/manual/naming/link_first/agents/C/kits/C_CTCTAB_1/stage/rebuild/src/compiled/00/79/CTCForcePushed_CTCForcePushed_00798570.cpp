// CTCForcePushed::CTCForcePushed(CThing& parent) -- constructor: CTCBase, empty pusher/particle pointers, not initialised, no def, no emitters; a live AI-creature owner has its animation suspended; then load SPECIAL_ABILITIES_FORCE_PUSH_DEF
// Leaf: ??0CTCForcePushed@@QAE@AAVCThing@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00798570, length 170 bytes (+ int3 padding). `ret 4`; vtable 0x0126C09C.
//         Ego_r.pdb: `??0CTCForcePushed@@QAE@AAVCThing@@@Z`.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800; CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x2,
//          CIntelligentPointer<CThing> vtable 0x01238C6C); CThingAICreature::SuspendAI(bool, long) @ 0x00833A10;
//          CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0; CGameDefinitionManager::Get @ 0x0044C6B0
//          (__fastcall, twice); CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long) const @ 0x009AD390;
//          CDefinitionManager::GetDef<CSpecialAbilitiesForcePushDef>(long, CDefPointer<const ..>*) const @ 0x00798C10.
// Shape: the members with inline ctors follow the vtable store in declaration order (one eax zero for the flag, the def
//        pointer and the STLport vector); the constant 1 lives in ebx (dead-bit test, AI-class compare, both `true`/`1`
//        pushes); the def name is a named CCharString in its own block, homed in the dead `parent` slot.
// Layout: Ego_r.pdb CTCForcePushed matches retail up to PDef +0x40; Emitters_created is a 12-byte STLport vector at +0x44;
//         retail CThing ThingClass +0x10 (1 = AI creature), Dead +0x91 bit 0.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;
class CBaseObject;
class CTCBase;

class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length);     // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};

template <class T> struct SRetailAllocProxy {       // STLport _STLP_alloc_proxy
    T* _M_data;
    SRetailAllocProxy(T* data) : _M_data(data) {}
};
template <class T> struct CRetailVector {           // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    SRetailAllocProxy<T> _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
};

class CSpecialAbilitiesForcePushDef {
public:
    virtual void v00();
    long RefCount;                                  // +0x04
    unsigned char _pad08[0x98 - 0x08];
    CRetailVector<float> TimeDelayBetweenCastsSec;  // +0x98
};

template<class T> class CDefPointer {
public:
    T* Object;
    CDefPointer() : Object(0) {}
    T* operator->() const { return Object; }
};

class CDefinitionManager {
public:
    long GetGlobalIndexFromClassIndex(const CCharString& className, long classIndex) const;   // 0x009AD390
    template<class T> bool GetDef(long index, CDefPointer<const T>* out) const;            // 0x00798C10 for the force-push def
};
class CGameDefinitionManager : public CDefinitionManager {
public:
    static CGameDefinitionManager& __fastcall Get();                                     // 0x0044C6B0
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CThing {
public:
    unsigned char _pad00[0x10];
    unsigned char ThingClass;                       // +0x10 (1: AI creature)
    unsigned char _pad11[0x20 - 0x11];
    unsigned char _pad20[0x91 - 0x20];
    unsigned char m_flags91;                        // +0x91 bit 0: dead
};
class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
class CThingAnimatable : public CThing {
};


class CTCForcePushed : public CTCBase {   // vtable 0x0126C09C
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCForcePushed();   // 0x00798620, called by the deleting destructor 0x00798CC0
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
public:
    CIntelligentPointer<CThing> PThingCausingForcePush;     // +0x0C
    CIntelligentPointer<CThing> PParticle;          // +0x14
    float PositionForcePushStarted[3];              // +0x1C C3DVector
    float DistanceBeingPushed;                      // +0x28
    float DirectionBeingPushed[3];                  // +0x2C C3DVector
    float DistanceMovingPerFrame;                   // +0x38
    bool Initialised;                               // +0x3C
    bool StartedMoving;                             // +0x3D
    CDefPointer<const CSpecialAbilitiesForcePushDef> PDef;  // +0x40
    CRetailVector<CThing*> Emitters_created;        // +0x44
    CTCForcePushed(CThing& parent);
};

CTCForcePushed::CTCForcePushed(CThing& parent)
    : CTCBase(parent), Initialised(false)
{
    if (ParentThing && !(ParentThing->m_flags91 & 1) && ParentThing->ThingClass == 1)
        ((CThingAICreature*)(((CThingAnimatable*)ParentThing)))->SuspendAI(true, 0);
    long index;
    {
        CCharString name("SPECIAL_ABILITIES_FORCE_PUSH_DEF", -1);
        index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(name, 1);
    }
    CGameDefinitionManager::Get().GetDef(index, &PDef);
}
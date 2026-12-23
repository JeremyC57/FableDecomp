// NUISystem::CMovie::CMovie(CIEngine&, long) -- build the movie component: draggable base, primitive handle, movie name and playback info, remember the engine, then read the def
// Leaf: ??0CMovie@NUISystem@@QAE@AAVCIEngine@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005482D0, 120 bytes (+ int3 padding; `ret 8`).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, CBaseClass::CBaseClass() @ 0x0099A2D0,
//   CWideString::CWideString() @ 0x0099AED0 (manifest label "CCharString" is a byte twin), CXMVPlaybackInfo::CXMVPlaybackInfo() @ 0x009BC7D0,
//   NUISystem::CMovie::GetDataFromDef() @ 0x00547C10. Vtables 0x0124881C / 0x012487F4 / 0x012487EC (CMovie at +0, +4, +0x18),
//   CEnginePrimitiveHandle 0x0122F598; the engine reference is kept in the class static PEngine 0x013B8AB8 (as FreeTextures 0x00547B90).
// Retail layout: Ego_r.pdb minus 0x30 (the retail CChangingStateComponent is 0x15C bytes): Playing +0x15c, Handle +0x160, Width +0x168,
//   Height +0x16c, PositionIsCenter +0x170, Movie +0x174, Playback +0x178, Angle +0x190, AttempToPlay +0x194.
// Shape: three vtable stores, then the members in declaration order: the Playing flag, the handle (out-of-line CBaseClass ctor,
//   its own vtable and the null Data), the string and playback ctors, the AttempToPlay flag; the engine store and the def read
//   are the constructor body.
class CIEngine;

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#pragma optimize("t",on)
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("",on)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CEnginePersistentPrimitiveBase;
class CIVCountedPointer {
public:
    CEnginePersistentPrimitiveBase* Object;
    CIVCountedPointer() : Object(0) { }
};
class CEnginePrimitiveHandle : public CBaseClass { // vtable 0x0122F598
public:
    CIVCountedPointer Data;                        // +0x04
    virtual void v001();
    CEnginePrimitiveHandle() { }
};
class CWideString { public:
    void* PStringData;
    CWideString();                                 // 0x0099AED0
};
class CXMVPlaybackInfo { public:
    unsigned char _data[0x18];
    CXMVPlaybackInfo();                            // 0x009BC7D0
};

namespace NUISystem {
struct CComponentInterface {
    virtual void v000();
};
struct CDrawableInterface {
    virtual void v000();
    unsigned char _pad04[0x10];
};
struct CDraggableInterface {
    virtual void v000();
};
class CChangingStateComponent : public CComponentInterface, public CDrawableInterface, public CDraggableInterface { public:
    unsigned char _pad1c[0x15c - 0x1c];
    CChangingStateComponent(long id);                       // 0x0052CC50
    CChangingStateComponent(const CChangingStateComponent& other);   // 0x0052CCA0
};
class CMovie : public CChangingStateComponent { public:
    bool                   Playing;                // +0x15c
    CEnginePrimitiveHandle Handle;                 // +0x160
    unsigned long          Width;                  // +0x168
    unsigned long          Height;                 // +0x16c
    bool                   PositionIsCenter;       // +0x170
    CWideString            Movie;                  // +0x174
    CXMVPlaybackInfo       Playback;               // +0x178
    float                  Angle;                  // +0x190
    bool                   AttempToPlay;           // +0x194
    static CIEngine*       PEngine;                // 0x013B8AB8
    CMovie(CIEngine& engine, long id);
    CMovie(const CMovie& other);
    virtual void v000();
    void GetDataFromDef();                         // 0x00547C10
};
CMovie::CMovie(CIEngine& engine, long id)
    : CChangingStateComponent(id), Playing(false), AttempToPlay(false)
{
    PEngine = &engine;
    GetDataFromDef();
}
}
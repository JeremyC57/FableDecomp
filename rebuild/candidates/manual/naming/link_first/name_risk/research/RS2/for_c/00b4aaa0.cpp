// CEnginePrimitiveRenderer2D::~CEnginePrimitiveRenderer2D() -- clear primitive chains, release counted managers, then the manager array and CEngineComponent state; retail 0x00b4aaa0 is 272 bytes.
// Leaf: ??1CEnginePrimitiveRenderer2D@@UAE@XZ
// Name fix (PLAN3 S2_CPL, Ego_r.pdb + FableWin.pdb ?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z, as 0x00B94B50 binds it):
//   0x00B8FEE0 is the static __fastcall member CEngineInternalPrimitiveBase::ClearPrimitiveList, declared by engine/CEngineInternalPrimitiveBase.h under FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST (was a free-function stand-in) (same code: ecx = the first primitive).
// Retail calls: ClearPrimitiveList @ 0x00B8FEE0; CCPPointerInfo::DeleteFunc and operator delete @ 0x00BFE9BC; _Destroy_range @ 0x00B38930; free @ 0x00BFEA14; CEngineComponent::~CEngineComponent @ 0x00B59730.
// The real generated donor headers are included as *_PDB names. Their CArray footprint is 0x10 bytes, but retail stores its three native pointers at +0x0c..+0x14 (0x0c bytes), moving manager pairs/list heads four bytes earlier. The class below is this explicit retail projection. The renderer and component use genuine virtual destructors; VC7.1 supplies the destructor-phase vptr stores.
#include <stddef.h>

#define CEnginePrimitiveRenderer2D CEnginePrimitiveRenderer2D_PDB
#include "engine/CEnginePrimitiveRenderer2D.h"
#undef CEnginePrimitiveRenderer2D

#define CEngineComponent CEngineComponent_PDB
#include "engine/CEngineComponent.h"
#undef CEngineComponent

#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST
#include "engine/CEngineInternalPrimitiveBase.h"
class CCharString; class CEngineComponentLoadNewSceneParams; class CEngineComponentParams; class CEngineComponentRenderParams;

class CEnginePrimitiveManager;
class CEngineComponent;
class CEnginePrimitiveManager2DStaticMeshes;
class CEnginePrimitiveManager2DAnimatedMeshes;
class CEnginePrimitiveManager2DSprites;
class CEnginePrimitive2DViewportManager;
class CEnginePrimitiveManager2DParticleGroup;

class CCPPointerInfo { public:
    unsigned int RefCount;
    void (FABLE_FASTCALL *DeleteFunc)(void*);
    void* Data;
};

extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)

template<class T> class CCountedPointer { public:
    T* Data;
    CCPPointerInfo* Info;

    ~CCountedPointer()
    {
        if (Info != 0) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                operator delete(Info);
            }
        }
        Data = 0;
        Info = 0;
    }
};


namespace std {
struct __false_type {};
template <class _ForwardIterator>
void __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x00B38930 (std::__destroy_aux<CCountedPointer<CEnginePrimitiveManager>*>)
}

struct CManagerPointerArray {
    CCountedPointer<CEnginePrimitiveManager>* Start;
    CCountedPointer<CEnginePrimitiveManager>* Finish;
    CCountedPointer<CEnginePrimitiveManager>* EndOfStorage;

    ~CManagerPointerArray()
    {
        std::__false_type tag;
        std::__destroy_aux(Start, Finish, tag);
        if (Start != 0)
            free(Start);
    }
};

class CEngineComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CEngineComponent();
    virtual void FrameStart(const CEngineComponentParams &);
    virtual void FrameEnd(const CEngineComponentParams &);
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams &);
    virtual void Render(const CEngineComponentRenderParams &);
    virtual void PreLayerRender(const CEngineComponentRenderParams &);
    virtual void PostLayerRender(const CEngineComponentRenderParams &);
    virtual void WorldFrameUpdate(bool);
    virtual void PausedWorldFrameUpdate();
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const = 0;
    virtual void OnReleaseDefaultPoolResources();
    virtual bool OnRestoreDefaultPoolResources();
 public:
    void** GlobalPointerAddress;
    bool RenderEnabled;
    unsigned char KeepAlive;
    unsigned char Padding[2];
};

class CEnginePrimitiveRenderer2D : public CEngineComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CEnginePrimitiveRenderer2D();
    virtual void FrameStart(const CEngineComponentParams &);
    virtual void FrameEnd(const CEngineComponentParams &);
    virtual void Render(const CEngineComponentRenderParams &);
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const;
 public:
    CManagerPointerArray PrimitiveManagers;                     // native +0x0c, extent 0x0c
    CCountedPointer<CEnginePrimitiveManager2DStaticMeshes> StaticMesh2DManager; // +0x18
    CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes> AnimatedMesh2DManager; // +0x20
    CCountedPointer<CEnginePrimitiveManager2DSprites> Sprite2DManager; // +0x28
    CCountedPointer<CEnginePrimitive2DViewportManager> Viewport2DManager; // +0x30
    CCountedPointer<CEnginePrimitiveManager2DParticleGroup> Particle2DManager; // +0x38
    CEngineInternalPrimitiveBase* First2DPrim;                  // native +0x40
    CEngineInternalPrimitiveBase* First2DDisplacementPrim;       // native +0x44

};

#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CCPPointerInfo) == 0x0c);
FABLE_STATIC_ASSERT(sizeof(CEngineComponent) == 0x0c);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveRenderer2D, PrimitiveManagers) == 0x0c);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveRenderer2D, StaticMesh2DManager) == 0x18);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveRenderer2D, Particle2DManager) == 0x38);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveRenderer2D, First2DPrim) == 0x40);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitiveRenderer2D, First2DDisplacementPrim) == 0x44);
#endif

CEnginePrimitiveRenderer2D::~CEnginePrimitiveRenderer2D()
{
    CEngineInternalPrimitiveBase::ClearPrimitiveList(First2DPrim);
    CEngineInternalPrimitiveBase::ClearPrimitiveList(First2DDisplacementPrim);
}
// CEnginePrimitiveManagerWeatherMask::CEnginePrimitiveManagerWeatherMask(void*) -- base CEnginePrimitiveManager(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6A30, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CEnginePrimitiveManager::CEnginePrimitiveManager ; mov dword ptr [esi],offset CEnginePrimitiveManagerWeatherMask::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x00BACDB0; the compiler then stores this class's vtable (0x012A5780, named
// through rtti-vtables.tsv) and returns `this`. One of 12 bodies of this shape.
// Leaf: ??0CEnginePrimitiveManagerWeatherMask@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// Name fix (PLAN3 S2_PMC, Ego_r.pdb / FableWin.pdb): this constructor and its base constructor CEnginePrimitiveManager 0x00BACDB0 take the scene list as
//   `CArray<CEngineScene*>&` (both PDB sets for both); the row passed a stand-in pointer of the same width, so the bytes are unchanged.

template <class T> class CArray;                  // engine/CArray.h (forward declaration only): the scene list the PDB constructors take
class CEngineScene;
class C3DVector;
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveBase;
class CEngineSubPrimitiveChain;
enum EEnginePrimitiveType;
enum EEngineRenderLayer;
enum ERenderPassType;
enum ERendered;
enum ESubPrimitiveType;
namespace NEngineShadowRenderer { class CShadowSceneContext; }
class CEnginePrimitiveManager { public:
    virtual ~CEnginePrimitiveManager() { }                                                        // slot 0  0x00BACDE0
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType) = 0;   // slot 1
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const = 0;                      // slot 2
    virtual void FrameStart();                                                                 // slot 3  0x00BACD90
    virtual void FrameEnd();                                                                   // slot 4  0x00BACDA0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType);               // slot 5  0x00B4A450
    virtual void RenderBoundingVolume(CEngineSubPrimitiveBase &);                              // slot 6  0x00B4A460
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &) = 0; // slot 7
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &);           // slot 8  0x00B38810
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase &, const C3DVector &, unsigned long); // slot 9  0x00B38820
    virtual void Render2DPrimitive(CEngineInternalPrimitiveBase &, CEngineSubPrimitiveChain &, ESubPrimitiveType); // slot 10  0x00B38830
    virtual void RenderNonsortedPrimitives();                                                  // slot 11  0x00B38840
    virtual void AddStaticShadowData(CEngineInternalPrimitiveBase &, NEngineShadowRenderer::CShadowSceneContext &); // slot 12  0x00B38850
public:
    
    CEnginePrimitiveManager(CArray<CEngineScene*>& argument);            // 0x00BACDB0
};

class CEnginePrimitiveManagerWeatherMask : public CEnginePrimitiveManager { public:
    virtual ~CEnginePrimitiveManagerWeatherMask() { }                                             // slot 0  0x00BB6CC0
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType);       // slot 1  0x00BB6A50
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const;                          // slot 2  0x00BB6BE0
    virtual void RenderSubPrimitive(CEngineSubPrimitiveBase &, ERenderPassType);               // slot 5  0x00BB6B50
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &); // slot 7  0x00BB6AB0
public:
    
    CEnginePrimitiveManagerWeatherMask(CArray<CEngineScene*>& argument);
};

CEnginePrimitiveManagerWeatherMask::CEnginePrimitiveManagerWeatherMask(CArray<CEngineScene*>& argument)
    : CEnginePrimitiveManager(argument)
{
}
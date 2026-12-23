// Leaf: ??0CEnginePrimitiveGroupManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z
// CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(void*) -- base CEnginePrimitiveManagerOcclusionBase(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC61F0, oracle length 25 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase ; mov dword ptr [esi],offset CEnginePrimitiveGroupManager::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x00B90270; the compiler then stores this class's vtable (0x012A66AC, named
// through rtti-vtables.tsv) and returns `this`. One of 12 bodies of this shape.

// NF83 (round 7, q11043 binder + own leaf): both constructors take the scene array by reference as both PDBs spell them
//   (??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z, ??0CEnginePrimitiveGroupManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z);
//   in-place parameter edit of the pre-existing local models (engine/CArray.h for the type).
#include "engine/CArray.h"
class CEngineScene;
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
class C3DVector;
class CEngineInternalPrimitiveBase;
class CEnginePrimitiveTypeList;
class CEngineSubPrimitiveChain;
enum EEnginePrimitiveType;
enum EEngineRenderLayer;
enum ERendered;

class CEnginePrimitiveGroupManager : public CEnginePrimitiveManagerOcclusionBase { public:
    virtual ~CEnginePrimitiveGroupManager() { }                                                   // slot 0  0x00BC67B0
    virtual CEngineInternalPrimitiveBase *CreateInternalPrimitive(EEnginePrimitiveType);       // slot 1  0x00BC64F0
    virtual void GetSupportedTypes(CEnginePrimitiveTypeList &) const;                          // slot 2  0x00BC6540
    virtual ERendered RenderPrimitive(CEngineInternalPrimitiveBase &, EEngineRenderLayer, CEngineSubPrimitiveChain &); // slot 7  0x00BC6340
    virtual ERendered RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase &);           // slot 8  0x00BC6210
    virtual bool PreloadPrimitive(CEngineInternalPrimitiveBase &, const C3DVector &, unsigned long); // slot 9  0x00BC6270
public:
    
    CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes);
};

CEnginePrimitiveGroupManager::CEnginePrimitiveGroupManager(CArray<CEngineScene*>& scenes)
    : CEnginePrimitiveManagerOcclusionBase(scenes)
{
}
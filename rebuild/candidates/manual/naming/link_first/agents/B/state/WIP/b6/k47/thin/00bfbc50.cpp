// CLocalDetailPrimitiveRepeatedMesh::`scalar deleting destructor'(unsigned int flags) -- the virtual destructor, then (bit 0) the class operator delete: the block goes back to the landscape memory manager
// Leaf: ??_GCLocalDetailPrimitiveRepeatedMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFBC50, 38 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): slot 0 of vtable 0x012A82AC (rtti-vtables: CLocalDetailPrimitiveRepeatedMesh; RTTI bases CLocalDetailPrimitiveBase : CMovableResource); the destructor it calls,
//   0x00BFAAE0, is the landed ~CLocalDetailPrimitiveRepeatedMesh; FableWin.pdb ??1CLocalDetailPrimitiveRepeatedMesh@@UAE@XZ (virtual) and the class's own
//   ??3CLocalDetailPrimitiveRepeatedMesh@@SIXPAX@Z (static __fastcall operator delete).
// Callees: CLocalDetailPrimitiveRepeatedMesh::~CLocalDetailPrimitiveRepeatedMesh() 0x00BFAAE0, CEngineLandscapeMemoryManager::FreeVirtual(void*) 0x00BD9B90 on the manager at +0x6B0
//   of the engine global 0x01436EA8.
// Shape (family K057, representative 0x00BDF9B0): the landed CLandscapeBackgroundSubNodeSplitBranch ??_G 0x00BF8D10 with the
//   destructor out of line; the class operator delete inlines to `mov eax,[global] ; mov ecx,[eax+6B0h] ; push esi ; call`.
//   The engine global keeps the landed name and stand-in type g_pLandscapeRenderer (was the stand-in g_pEngine_01436ea8 / SEngine_01436ea8) (descriptive).
class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block);                       // 0x00BD9B90
};
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"   // the empty ~CMovableResource is inline: ??_GCLocalDetailPrimitiveBase here equals 0x00BDF720
class CEngineCamera;
class CDataInputStream;
class CLocalDetailObjectCollectionType;
enum LOCAL_DETAIL_PRIMITIVE_TYPE { };

class CLocalDetailPrimitiveBase : public CMovableResource {      // RTTI base (members not touched here)
public:
    virtual void RelocateData(long, void*, void*, long);     // slot 1  0x00BDF700
    virtual bool CanRelocateData(long) const;                // slot 2  0x00BF9A80
    virtual void RenderUpdate(const CEngineCamera&, bool, unsigned long, const CLocalDetailObjectCollectionType*, float);   // slot 4  0x00BDF6D0
    virtual void AddObjectsToPrimitiveRenderer() = 0;        // slot 5
    virtual bool NeedsRenderUpdate();                        // slot 6  0x00BDF6E0
    virtual void OnPostRelocation();                         // slot 7  0x00BDF6F0
    virtual bool Load(CDataInputStream&) = 0;                // slot 8
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const = 0; // slot 9
};
class CLocalDetailPrimitiveRepeatedMesh : public CLocalDetailPrimitiveBase {
public:
    CLocalDetailPrimitiveRepeatedMesh() { }                                          // model device: emits the vtable (and ??_G) in this file
    virtual ~CLocalDetailPrimitiveRepeatedMesh();                                    // 0x00BFAAE0
    virtual void RelocateData(long, void*, void*, long);     // slot 1  0x00BF9CC0
    virtual void AddObjectsToPrimitiveRenderer();            // slot 5  0x00BFABA0
    virtual void OnPostRelocation();                         // slot 7  0x00BF9B40
    virtual bool Load(CDataInputStream&);                    // slot 8  0x00BFA2A0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;     // slot 9  0x00BFBB90
    static void __fastcall operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
};
inline void* operator new(unsigned int, void* where) { return where; }
CLocalDetailPrimitiveRepeatedMesh* Construct_00bfbc50(void* where) { return new (where) CLocalDetailPrimitiveRepeatedMesh; }   // not part of the retail body
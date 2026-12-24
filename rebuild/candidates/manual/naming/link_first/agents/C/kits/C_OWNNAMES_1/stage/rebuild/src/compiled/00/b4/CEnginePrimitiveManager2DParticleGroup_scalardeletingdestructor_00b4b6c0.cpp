// CEnginePrimitiveManager2DParticleGroup::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: ??_GCEnginePrimitiveManager2DParticleGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B4B6C0, 30 bytes. Callees: ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Identity: slot 0 of the class table 0x012A22D0 in Fable.exe, whose type descriptor names this class; the name is in FableWin.pdb.
// Unit: the compiler generates this function beside the class table, and it has no text of its own. The helper below runs the inline constructor of the shared header, which stores the table,
//   so this unit emits both. The unit of the CEnginePrimitiveRenderer2D constructor 0x00B4AC10, which makes the object in retail, is not used: it also defines AddPrimitiveManager 0x00B4ABB0.
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_MANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_GETSUPPORTEDTYPES_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_RENDERPRIMITIVE_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_VIRTUALS
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#include "engine/CEnginePrimitiveManager2DParticleGroup.h"
namespace {
// Fidelity: scaffolding, not retail. Makes one manager, so that this unit has the class table and with it the function above. Never called.
CEnginePrimitiveManager2DParticleGroup* MakeManager(CArray<CEngineScene*>& scenes)
{
    return new CEnginePrimitiveManager2DParticleGroup(scenes);
}
}

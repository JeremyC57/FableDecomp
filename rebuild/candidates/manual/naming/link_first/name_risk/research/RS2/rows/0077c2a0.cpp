// NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::`scalar deleting destructor'(unsigned int) -- this class's two vtables (primary 0x0126AE04, CAGraphicAppearanceComponent-side 0x0126ADEC at +0xc); unless the owner thing is dead (bit 0 of +0x91) the component unregisters itself from the owner's CTCGraphicAppearance (+0x64); the CAGraphicAppearanceComponent vtable, ~CTCBase, and operator delete for flag bit 0
// Leaf: ??_GCTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077C2A0, length 76 bytes (manifest label "CTCGraphicAppearanceStaticMesh::`vector_deleting_destructor'"
// is propagated across the three byte-identical graphic-appearance component bodies 0x0077BD20 / 0x0077C2A0 / 0x0077C7E0; the vtable stores name the class).
// Callees: NGraphicAppearance::CTCGraphicAppearance::UnregisterComponent @ 0x004C0000 (takes the CAGraphicAppearanceComponent
// subobject: `push edi` = this+0xc), CTCBase::~CTCBase @ 0x00686830 (manifest "~CChunkedFileChunk" is propagated), operator delete @ 0x00BFE9BC.
// Shape: CTCBase (vptr, ParentThing +4, two bools +8/+9) is the primary base, CAGraphicAppearanceComponent (vptr only, vtable
// 0x0125A170) the secondary one at +0xc. The derived destructor must be `__forceinline virtual` and the TU must instantiate the
// class through `new T(thing)` (an inline constructor), else VC7.1 emits the ??_G as `call ??1 ; delete`. The secondary base's
// destructor is inline and empty, so only its vtable store survives (after the unregister call, before ~CTCBase).
// Local models: no engine headers exist for these classes; CThing is reduced to the two members the body reads;
// engine/CTCBase.h is a flattened POD (vptr as a data member), so the polymorphic CTCBase is modelled locally.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CCharString; enum ETCInterfaceType;
namespace NGraphicAppearance { class CGraphicAppearanceDrawInfo; class CMeshInfo; class CTCGraphicAppearance; }
void __cdecl operator delete(void* block);                  // 0x00BFE9BC
struct CPrimitive;

namespace NGraphicAppearance {
class CAGraphicAppearanceComponent;
class CTCGraphicAppearance { public:
    void UnregisterComponent(CAGraphicAppearanceComponent& component);   // 0x004C0000
};
}

#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"


namespace NGraphicAppearance {
class CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &) = 0;
    virtual void OnAppearanceClear() = 0;
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
    virtual void GetTexturesUsed(std::vector<long,std::allocator<long> > &) const;
    virtual bool IsAppearanceSentEveryRenderFrame();
 public:                       // vtable 0x0125A170
    ~CAGraphicAppearanceComponent() { }
};

struct CTCGraphicAppearanceStaticMeshFadeOutOnProximity : CTCBase, CAGraphicAppearanceComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    FABLE_FORCEINLINE virtual ~CTCGraphicAppearanceStaticMeshFadeOutOnProximity()
    {
        if (!ParentThing->IsDead())
            ParentThing->GetTCGraphicAppearance()->UnregisterComponent(*this);
    }
    virtual void OnAppearanceClear();
    virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance &, const NGraphicAppearance::CGraphicAppearanceDrawInfo &);
    virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > &) const;
   // vtables 0x0126AE04 / 0x0126ADEC
    CPrimitive* PrimHandle;                                 // +0x10
    CTCGraphicAppearanceStaticMeshFadeOutOnProximity(CThing* thing) : CTCBase(*thing), PrimHandle(0) { }
};
}

// The factory only exists to instantiate the class (and with it the deleting destructor) in this TU.
CTCBase* MakeFadeOutMesh(CThing* thing)
{
    return new NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity(thing);
}
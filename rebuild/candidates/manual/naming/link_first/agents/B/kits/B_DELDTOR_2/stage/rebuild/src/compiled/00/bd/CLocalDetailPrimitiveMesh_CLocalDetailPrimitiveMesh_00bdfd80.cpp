// CLocalDetailPrimitiveMesh::~CLocalDetailPrimitiveMesh() -- destroy the mesh's CEnginePrimitiveHandle member (+0x6c: tell the primitive it is losing its last handle, drop the counted Data pointer, CBaseClass base), then the CMovableResource base's inline destructor stores its vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDFD80, length 105 bytes.
// Leaf: ??1CLocalDetailPrimitiveMesh@@UAE@XZ
// Naming (NF455, r454b): the destructor is virtual, ??1CLocalDetailPrimitiveMesh@@UAE@XZ as both PDB name sets spell it (was ??1CLocalDetailPrimitiveMesh@@QAE@XZ); the class stays
//   `__declspec(novtable)` here, so the TU emits no vftable or deleting destructor for it and the object is unchanged.
// Callees: the primitive's virtual slot 3 (+0x0C, with the handle) and slot 1 (+0x04, Destroy on the last
//          reference), CBaseClass::~CBaseClass @ 0x0099A2E0. Vtables: 0x0122F598 CEnginePrimitiveHandle,
//          0x0129B860 CMovableResource.
// Shape: the handle model of the landed 0x004C4160 (forceinline handle / counted-pointer destructors, IsUnique,
// `Data = 0` releasing then storing zero twice, the member destructor releasing again); the mesh class is
// `__declspec(novtable)` with an empty destructor, so only the base's inline destructor stores a vtable (after
// the members are destroyed).
// Model (2026-12-22, kit B_DELDTOR_2): CEnginePrimitiveHandle has one virtual, the destructor, as the table 0x0122F598 (the made-up v001 is gone), and CMovableResource is the shared class.
#include "fable_compiler.h"
class CEnginePrimitiveHandle;

class CEnginePersistentPrimitiveBase {
public:
    virtual void v000();
    virtual void Destroy();                                          // slot 1 (+0x04)
    virtual void v002();
    virtual void OnLastHandleReleased(CEnginePrimitiveHandle* handle); // slot 3 (+0x0C)
    long RefCount;                                                   // +0x04
    void Release()
    {
        if (--RefCount == 0)
            Destroy();
    }
};

class CIVCountedPointer {
public:
    CEnginePersistentPrimitiveBase* Object;
    CEnginePersistentPrimitiveBase* operator->() const { return Object; }
    bool IsUnique() const { return Object != 0 && Object->RefCount == 1; }
    FABLE_FORCEINLINE ~CIVCountedPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
    FABLE_FORCEINLINE CIVCountedPointer& operator=(int)
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
        Object = 0;
        return *this;
    }
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

class CEnginePrimitiveHandle : public CBaseClass { // vtable 0x0122F598
public:
    CIVCountedPointer Data;                        // +0x04
    FABLE_FORCEINLINE ~CEnginePrimitiveHandle()
    {
        if (Data.IsUnique())
            Data->OnLastHandleReleased(this);
        Data = 0;
    }
};

#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"                      // vtable 0x0129B860; inline empty virtual destructor in slot 0, RelocateData pure
struct __declspec(novtable) CLocalDetailPrimitiveMesh : CMovableResource {
    unsigned char          _pad04[0x68];
    CEnginePrimitiveHandle m_handle;               // +0x6c
    virtual ~CLocalDetailPrimitiveMesh();
};

CLocalDetailPrimitiveMesh::~CLocalDetailPrimitiveMesh()
{
}
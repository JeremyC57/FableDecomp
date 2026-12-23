// CGameCameraBase::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x01264A8C), the two list members at +0xac / +0xa8 destroyed (~_List_base<C3DVector> 0x0048CA60), the CAIGameCameraBase base's inline destructor stores its vtable (0x0125C1F4), then free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FE780, length 64 bytes.
// Leaf: ??_GCGameCameraBase@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x01264A8C) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
#include "fable_compiler.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE   // ~_List_base declared only
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CAIGameCameraBase { public:                         // vtable 0x0125C1F4
    virtual void v00();
    unsigned char _body[0xa4];
    ~CAIGameCameraBase() { }                       // inline: the vtable store
};
struct CGameCameraBase : CAIGameCameraBase {              // vtable 0x01264A8C
    std::list<C3DVector> m_lista8;                 // +0xa8
    std::list<C3DVector> m_listac;                 // +0xac
    FABLE_FORCEINLINE virtual ~CGameCameraBase() { }
};

void* MakeOne_006fe780()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CGameCameraBase;
}
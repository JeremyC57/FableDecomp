// NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid, NCameraModes::CPhysicsCoordRigid>::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x01276AEC), the raw buffer at +0x10 freed (`operator delete`), the async data member at +0xc discarded (0x00850530, `__fastcall`), the NCameraModes::CSubComponentBase base's inline destructor stores its vtable (0x012758F4), then free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085CA40, length 64 bytes.
// Leaf: ??_GCPhysicsLeaf_0085ca40@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x01276AEC) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
// Naming (wfr3 C06 u28): the member at +0xc is boost::scoped_ptr<NCameraModes::CPhysicsForceModelBase> (the shared boost/scoped_ptr.h,
//   FABLE_RETAIL_SCOPED_PTR: one T* member, the destructor declared out of line); its destructor 0x00850530 is
//   ??1?$scoped_ptr@VCPhysicsForceModelBase@NCameraModes@@@boost@@QAE@XZ (the target's own self), was the stand-in __fastcall
//   DiscardAsyncData_00850530 under a forceinline CAsyncData_00850530 destructor. Both take the member in ecx: same bytes.
#include "fable_compiler.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
namespace NCameraModes {
class CPhysicsForceModelBase;
class CSubComponentBase { public:                        // vtable 0x012758F4
    virtual void v00();
    ~CSubComponentBase() { }                       // inline: the vtable store
};
}
struct CPhysicsLeaf_0085ca40 : NCameraModes::CSubComponentBase {              // vtable 0x01276AEC
    long                 m_4;
    long                 m_8;
    boost::scoped_ptr<NCameraModes::CPhysicsForceModelBase> m_asyncData;   // +0x0c (destructor 0x00850530)
    char*                m_pBuffer;                // +0x10
    FABLE_FORCEINLINE virtual ~CPhysicsLeaf_0085ca40()
    {
        delete m_pBuffer;
    }
};

void* MakeOne_0085ca40()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CPhysicsLeaf_0085ca40;
}
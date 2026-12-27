// NCameraModes::CPhysicsLeaf<NCameraModes::CPhysicsTargetModelGoTo, NCameraModes::CPhysicsForceModelRigid, NCameraModes::CPhysicsCoordRigid>::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x01276AEC), the raw buffer at +0x10 freed (`operator delete`), the async data member at +0xc discarded (0x00850530, `__fastcall`), the NCameraModes::CSubComponentBase base's inline destructor stores its vtable (0x012758F4), then free for flag bit 0
// Leaf: ??_G?$CPhysicsLeaf@VCPhysicsTargetModelGoTo@NCameraModes@@VCPhysicsForceModelRigid@2@VCPhysicsCoordRigid@2@@NCameraModes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085CA40, length 64 bytes.
// The chunk label is propagated; the vtable (0x01276AEC) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
// Naming (wfr3 C06 u28): the member at +0xc is boost::scoped_ptr<NCameraModes::CPhysicsForceModelBase> (the shared boost/scoped_ptr.h,
//   FABLE_RETAIL_SCOPED_PTR: one T* member, the destructor declared out of line); its destructor 0x00850530 is
//   ??1?$scoped_ptr@VCPhysicsForceModelBase@NCameraModes@@@boost@@QAE@XZ (the target's own self), was the stand-in __fastcall
//   DiscardAsyncData_00850530 under a forceinline CAsyncData_00850530 destructor. Both take the member in ecx: same bytes.
// TU: thin row of 0x0085C950, whose object makes this function. No code of its own.
#include "../src/compiled/00/85/NCameraModesCPhysicsLeafNCameraModesCPhysicsTargetModelGoToNCameraModesCPhysicsF_CPhysicsLeaf_0085c950.cpp"

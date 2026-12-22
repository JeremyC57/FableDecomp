// std::vector<CInputEventPackage >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCInputEventPackage@@V?$allocator@VCInputEventPackage@@@std@@@std@@IAEXPAVCInputEventPackage@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F6ED0, 228 bytes (240 with padding), thiscall, `ret 14h`.
// Callees: 0x00BFEA0E malloc / 0x00BFEA14 free (STLport's malloc allocator: `n != 0 ? malloc(n * 48) : 0`, `if (p) free(p)`),
//   0x009F6C00 __uninitialized_copy<CInputEventPackage*> (__fastcall first/last, result + tag on the stack; landed as
//   global_UninitCopyRecord48), 0x009F69B0 the CInputEventPackage copy constructor (the n == 1 placement construct, null-tested;
//   landed under the propagated name CDefWithRecords_009f69b0::operator=), 0x009F6C90 __uninitialized_fill_n<CInputEventPackage*>
//   (landed std_uninitializedfilln), 0x009F6E00 __destroy_aux<CInputEventPackage*> (landed Destroy_009f6e00, the _M_clear destroy).
// Caller: vector<CInputEventPackage>::push_back @ 0x009F6FE0 (landed; the LoadedEventPackages vector of CInputManager).
//   The chunk label "Vector_InsertElementRange" is descriptive.
// Layout: Ego_r.pdb CInputEventPackage (0x30 bytes): Events vector<CInputEvent> +0x00 (retail 12-byte vector), TimeStamp +0x0C,
//   Checksum +0x10, MousePos +0x20, JoystickPos +0x28.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CINPUTEVENT_COPY
#define FABLE_RETAIL_CINPUTEVENTPACKAGE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CInputEventPackage.h"
#include "stlport/fable_containers.h"
template void std::vector<CInputEventPackage >::_M_insert_overflow(CInputEventPackage*, const CInputEventPackage&, const std::__false_type&, unsigned int, bool);

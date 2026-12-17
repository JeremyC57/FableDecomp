// std::__uninitialized_copy(std::pair<CCharString, C3DHelperPoint >* first, std::pair<CCharString, C3DHelperPoint >* last, std::pair<CCharString, C3DHelperPoint >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@VC3DHelperPoint@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VC3DHelperPoint@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6ED80, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00a71fc0 (its own std spelling names vector<std::pair<CCharString, C3DHelperPoint > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<CCharString, C3DHelperPoint >
//   (K / V from engine/C3DHelperPoint.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?UninitCopy_SNamedRecord14_00a6ed80@@YIPAUSNamedRecord14@@PBU1@0PAU1@ABU__false_type@@@Z; its notes (pre-port, local models):
//   _global::UninitCopy_SNamedRecord14_00a6ed80(const SNamedRecord14* first, const SNamedRecord14* last, SNamedRecord14* result, const __false_type&) -- STLport __uninitialized_copy over 20-byte {CCharString, 12-byte record, word} records: placement copy-construct, return the advanced result
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6ED80, length 96 bytes, `ret 8`.
//   Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
//   Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` (`__fastcall`: first in ecx, last in
//   edx -- spilled to the frame word and reloaded after the call -- result + the tag reference on the stack). Placement new
//   (null test on the destination) of the pair's implicit copy constructor: the out-of-line CCharString copy
//   (`push ebx ; mov ecx,ebp ; call`), the 12-byte value at +4 through its memberwise USER copy constructor -- the
//   strength-reduced src+0xC/dst+0xC pointers address that record's last word -- then the word at +0x10. Same data as
//   0x0088ABC0 but the record sits before the word, which moves the pointers from +0x10 to +0xC. Advanced result returned.
//   Label correction: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` is propagated; the 20-byte element
//   is not named by a landed relative -- descriptive names.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "rebuild_abi.h"
#include "engine/C3DHelperPoint.h"
#include "stlport/fable_containers.h"

class CCharString {
public:
    CCharString(const CCharString& other);                       // 0x0099EC30 ??0CCharString@@QAE@ABV0@@Z
    ~CCharString();                                              // 0x0099EAE0 ??1CCharString@@QAE@XZ
    const CCharString& operator=(const CCharString& other);      // 0x0099EFB0 ??4CCharString@@QAEABV0@ABV0@@Z
    class CCharStringData* PStringData;                          // +0x00 (Ego_r.pdb, 4 bytes; local model as landed 0x006D3770)
};
typedef std::pair<CCharString, C3DHelperPoint > Elem;
template Elem* __fastcall std::__uninitialized_copy<Elem*, Elem*>(Elem*, Elem*, Elem*, const std::__false_type&);

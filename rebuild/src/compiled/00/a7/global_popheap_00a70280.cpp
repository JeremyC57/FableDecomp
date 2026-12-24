// _global::__pop_heap(SDummyPair* first, SDummyPair* last, SDummyPair* result, SDummyPair value, CCompareString comp, long*) -- SGI pop_heap core for a heap of (name, C3DDummyObject) pairs: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@V?$CCompareString@VC3DDummyObject@@@@H@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@00U10@V?$CCompareString@VC3DDummyObject@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A70280, length 116 bytes (`ret 44h`: result, the 0x38-byte value,
// the comparator and the distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CBlendedEnvironmentTheme::CBlendedEnvironmentTheme" is propagated and wrong;
// the callee 0x00A6FB40 carries the manifest name
// `_Adjust_heap<std::pair<CCharString,C3DDummyObject>*,int,std::pair<CCharString,C3DDummyObject>,CCompareString<C3DDummyObject>>`,
// so this is the matching __pop_heap of the same instantiation.
// Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0, CCharString::CCharString(const CCharString&)
// @ 0x0099EC30, __adjust_heap @ 0x00A6FB40, CCharString::~CCharString @ 0x0099EAE0.
// Element: pair<CCharString, C3DDummyObject>, 0x38 bytes (Ego_r.pdb C3DDummyObject: CMatrix3x4 Transform +0x00,
// BoneIndex +0x30, a 0x34-byte POD).
// Shape: the pair's IMPLICIT assignment and copy constructor are inlined: the name through the out-of-line
// CCharString members, the dummy object as a 13-dword `rep movsd` block; the element count is the reciprocal
// multiply by 0x92492493 with `sar edx,5` (divide by 56); the by-value `value` parameter is destroyed by this callee
// at the end (only its CCharString has a destructor).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29                 // CCharString::FastCompare declared
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32              // CCompareString
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33                     // its pair overload, through CCharString::FastCompare 0x009E6530
#define FABLE_RETAIL_STLP_HEAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
#include "engine/CSymbolMap.h"
typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void __fastcall std::__pop_heap(Entry*, Entry*, Entry*, Entry, Compare, int*);

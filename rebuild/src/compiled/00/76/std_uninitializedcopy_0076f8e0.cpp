// std::__uninitialized_copy(const SKeyedRecord18* first, const SKeyedRecord18* last, SKeyedRecord18* result, const __false_type&) -- 24-byte {key, two words + C3DVector} records: copy the key, then the record memberwise, return the end
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076F8E0, length 75 bytes, `ret 8`.
// Element: 24 bytes = a key dword +0 and a 20-byte record +4 (two dwords, then a C3DVector at +0xC) whose memberwise
// user copy constructor holds the C3DVector (itself memberwise): VC7.1 keeps the second src/dst pointer pair at
// &vector + 8 = +0x14 (`lea edi,[eax+14h] ; lea esi,[ecx+14h]`) and copies +4..+0x14 relative to it. A flat
// five-word record puts the pair at +0xC instead (graded). The record's class is not established: descriptive names.
// Callers: 0x0076FB00 (vector copy constructor).
// Byte twin: 0x0076F780 (separate COMDAT copy; distinct element namespace keeps one symbol per address).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` from a /Gr TU (`__fastcall`: first
// in ecx, last in edx, result and the empty tag reference on the stack, `ret 8`): `for (; first != last; ++first,
// ++cur) _Construct(&*cur, *first);` -- a bottom-tested loop behind the `first == last` test, the placement new
// null-tests the destination, the advanced result is returned in eax.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 8`, the element stride and the placement null test name this body.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/0076f8e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_copy@PBU?$pair@VC3DVector@@V1@@std@@PAU12@@std@@YIPAU?$pair@VC3DVector@@V1@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Descriptive: one-source:caller. The frozen pair-vector copy constructor at 0076fb00 calls the typed 75-byte STLport copy.
// Flags: /Gr /O2 /Oy
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
typedef std::vector<std::pair<C3DVector,C3DVector> > PointPairs;
typedef std::pair<C3DVector,C3DVector> PointPair;
typedef std::vector<PointPairs> Trails;
template PointPair* FABLE_FASTCALL std::__uninitialized_copy(const PointPair*,const PointPair*,PointPair*,const std::__false_type&);

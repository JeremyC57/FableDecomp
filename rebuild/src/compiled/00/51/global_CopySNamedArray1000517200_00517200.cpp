// std::__copy(CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* first, CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* last, CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* result, const random_access_iterator_tag&, int*) -- STLport random-access __copy over the sea-body descriptions: counted forward assignment of 16-byte elements (Identifier through CCharString::operator=, Maps through vector<long>::operator=), returns the advanced result
// Leaf: ??$__copy@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@H@std@@YIPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00517200, 65 bytes, /Gr-style __fastcall (first in ecx, last in edx; result, the tag
//   reference and the null distance pointer on the stack), `ret 0Ch`.
// Identity: STLport 4.6 _algobase.h __copy<_Tp*, _Tp*, int>(.., const random_access_iterator_tag&, int*) for
//   _Tp = CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc (Ego_r.pdb struct {CCharString Identifier +0; CArray<long> Maps +4}; retail 16
//   bytes, the 12-byte STLport vector). Evidence: the element's implicit operator= is the two out-of-line calls CCharString::operator=
//   0x0099EFB0 (+0) and vector<long>::operator= 0x00454886 (+4) with a 0x10 stride; its callers erase a vector of that element: CWorldMap::
//   BuildStaticMapGenerationVisibilityInfo(CStaticMapGenerationVisibiilityInfo&) 0x00507070 (Ego_r + FableWin; 0x00507095: the argument's
//   +0x0C..+0x10 vector = SeaBodies at +0x10 in Ego_r's 16-byte-vector layout, i.e. the second CArray, cleared) followed by
//   __destroy_aux<CSeaBodyDesc*> 0x00519EB0 (landed, bound ??$__destroy_aux@PAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@...); the
//   same erase / destroy pair at 0x0051B7F8 / 0x0051B809 and 0x0051BF54 (vector<CSeaBodyDesc> members).
// Naming (NFB12 vlong, account B's acctB_b12b13 line 4): was the made-up Copy_SNamedArray10_00517200 over an unnamed {CCharString,
//   SArray0C_00454886} element; now the STLport instance on the shared headers (stlport/fable_containers.h random-access __copy, engine/CArray.h,
//   fable_string.h), so the element copy binds vector<long>::operator= (the self of 0x00454886, FABLE_RETAIL_STLP_VECTOR_ASSIGN: declared
//   out of line) and CCharString::operator=. Descriptive-by-library (STLport instances are in neither PDB; FableWin / Ego_r hold the
//   Dinkumware _Copy_backward of the same element). The class has no engine header: declared here from Ego_r.pdb (struct_layouts_egor.tsv),
//   as the landed CArray<CSeaBodyDesc>::push_back 0x0051C800.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
class CStaticMapGenerationVisibiilityInfo {
public:
    struct CSeaBodyDesc {                                 // Ego_r.pdb (struct, 20 bytes); retail 16 bytes
        CCharString Identifier;                           // +0x00
        CArray<long> Maps;                                // +0x04
    };
};
namespace std {
template CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* FABLE_FASTCALL __copy<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, int>(
    CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, const random_access_iterator_tag&, int*);
}

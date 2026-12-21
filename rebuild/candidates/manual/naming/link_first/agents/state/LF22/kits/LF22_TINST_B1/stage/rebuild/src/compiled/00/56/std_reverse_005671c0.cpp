// void __fastcall std::__reverse<struct std::pair<float, class CWideString> *>(struct std::pair<float, class CWideString> *, struct std::pair<float, class CWideString> *, struct std::random_access_itera
// Leaf: ??$__reverse@PAU?$pair@MVCWideString@@@std@@@std@@YIXPAU?$pair@MVCWideString@@@0@0ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005671C0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00563480 (CTCHeroOnlineScoreboard::DownloadScoreboardForSelectedClan) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__reverse@PAU?$pair@JVCWideString@@@std@@@std@@YIXPAU?$pair@JVCWideString@@@0@0ABUrandom_access_iterator_ta....
// Model: the caller 0x00563480's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PASS22_CCHARSTRING_GETASCHARARRAY_ORIGINAL_IFELSE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_STRING_SCOREBOARD
#define FABLE_RETAIL_STLP_STRING_FIND
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_EXPLODE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_PASS22_SCOREBOARD_COPY_BACKWARD_ORIGINAL
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ORIGINAL_ALIASES_PASS22
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_NETWORK
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_SCOREBOARD
#define FABLE_RETAIL_LHHTTP2_DOCUMENT
#include "engine/CTCHeroOnlineScoreboard.h"
#include "stlport/fable_string_bodies.h"
void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*) throw();
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);
float FABLE_FASTCALL GFCharStringToFloat(const CCharString&);
#pragma auto_inline(off)
namespace std {
template<> void vector<pair<float,CWideString> >::push_back(const pair<float,CWideString>& x)
{
    if(this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish,x);
        ++this->_M_finish;
    }
    else
        _M_insert_overflow(this->_M_finish,x,_IsPODType(),1UL,true);
}
}
#pragma auto_inline(on)
namespace std {
template<class I,class J> inline void iter_swap(I a,J b) { swap(*a,*b); }
template<class R> inline void FABLE_FASTCALL __reverse(R first,R last,const random_access_iterator_tag&) {
    for(;first<last;++first) iter_swap(first,--last);
}
template<class R> inline void reverse(R first,R last) { __reverse(first,last,random_access_iterator_tag()); }
}
template void __fastcall std::__reverse<std::pair<float, CWideString> *>(std::pair<float, CWideString> *, std::pair<float, CWideString> *, std::random_access_iterator_tag const &);

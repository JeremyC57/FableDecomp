// public: struct std::pair<long, class CIntelligentPointer<class CThing>> * __thiscall CVectorMap<long, class CIntelligentPointer<class CThing>, class CKeyPairCompareLess<long, class CIntelligentPointer
// Leaf: ?UpperBound@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008146A0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x00813D00 (CTCBoastingPodium::FrameUpdate) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UpperBound_CVectorMap_008146a0@CVectorMap_008146a0@@QAEPAUSEntry@@ABJ@Z.
// Model: the caller 0x00813D00's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_PODIUM
#define FABLE_RETAIL_CTCBOASTINGPOSITION_PODIUM
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBoastingPosition.h"
#include "engine/CTCBoastingPodium.h"
#include "engine/CQuestManager.h"
#include "engine/CWorld.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",off)
#endif
namespace std {
template<> void vector<long>::push_back(const long& x)
{
    if(this->_M_finish!=this->_M_end_of_storage._M_data){
        _Construct(this->_M_finish,x);++this->_M_finish;
    }else _M_insert_overflow(this->_M_finish,x,_IsPODType(),1,true);
}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
template std::pair<long, CIntelligentPointer<CThing> > * CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::UpperBound(long const &);

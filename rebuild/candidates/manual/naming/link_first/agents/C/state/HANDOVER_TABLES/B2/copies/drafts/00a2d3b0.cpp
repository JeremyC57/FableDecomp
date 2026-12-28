// std::vector::_M_insert_overflow(Element* position,const Element& value,const __false_type&,unsigned int count,bool atEnd) -- Reallocate and copy string-bearing elements with their lifetimes.
// Leaf: ?_M_insert_overflow@?$vector@VCLipSyncEntry@CMeshDataBank@@V?$allocator@VCLipSyncEntry@CMeshDataBank@@@std@@@std@@IAEXPAVCLipSyncEntry@CMeshDataBank@@ABV34@ABU__false_type@2@I_N@Z
// Identity: Own CMeshDataBank::InitialiseEntry00a276d0 adds PhonemeName/AnimationIndex through map00a2e290 into LipSyncAnimations+968, then push_back00a2d8b0; original nested class V and PDB fields; helpers00a2a350/00a2a390.
// Layout: vector12, original element8; actual CCharString pointer with external copy0099ec30 and destructor0099eae0. CMeshDataBank is only a nested type scope, never an owner instance.
// Name: protected (IAE), the STLport access and the spelling the naming work wants.
// Body: the shared vector model of stlport/fable_containers.h, as the home rows of its two helpers use it.
// Inline-budget: FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N (shared header) -- retail calls both helpers; they were noinline in the local model too
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
class CCharStringData;class CCharString{public:CCharStringData* PStringData;CCharString();CCharString(const CCharString&);~CCharString();};
class CMeshDataBank{public:class CLipSyncEntry{public:CCharString PhonemeName;unsigned long AnimationIndex;};};
typedef CMeshDataBank::CLipSyncEntry Element;
template void std::vector<Element>::_M_insert_overflow(Element*,const Element&,const std::__false_type&,unsigned int,bool);

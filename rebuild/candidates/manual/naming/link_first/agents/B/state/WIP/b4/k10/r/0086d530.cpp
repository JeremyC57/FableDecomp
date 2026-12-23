// Leaf: ??$__uninitialized_copy@PAV?$CVectorMap@
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> TMap;
typedef TMap TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);

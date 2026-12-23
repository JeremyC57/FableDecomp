// Leaf: ??$__uninitialized_copy@
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TElement;
template TElement* __fastcall std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);

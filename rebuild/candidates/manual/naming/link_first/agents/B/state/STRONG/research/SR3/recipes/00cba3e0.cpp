// Leaf: ??$__uninitialized_copy@
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);

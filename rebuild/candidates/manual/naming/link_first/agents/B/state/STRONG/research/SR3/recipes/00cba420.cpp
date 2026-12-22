// Leaf: ??$__uninitialized_fill_n@
// Flags: /Gr
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TElement;
template TElement* std::__uninitialized_fill_n<TElement*,unsigned int,TElement>(TElement*, unsigned int, const TElement&, const std::__false_type&);

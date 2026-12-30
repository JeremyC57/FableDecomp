// the base destructor of the list of strike events -- clear(), then the end node goes
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@V?$allocator@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@@std@@@std@@QAE@XZ
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (dtor) says what the body does. descriptive_names.tsv basis generated:link-only:template=_List_base::~_List_base; later evidence replaces it.
//   The body is an instance of _List_base<T>::~_List_base (masked bytes equal to its named rows); T not determinable.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062E820.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOMBATACTIONBASE_STRIKEEVENT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CCombatActionBase.h"
#include "stlport/fable_containers.h"
typedef CCountedPointer<CCombatActionBase::CStrikeEvent> TElem;
template std::_List_base<TElem, std::allocator<TElem> >::~_List_base();

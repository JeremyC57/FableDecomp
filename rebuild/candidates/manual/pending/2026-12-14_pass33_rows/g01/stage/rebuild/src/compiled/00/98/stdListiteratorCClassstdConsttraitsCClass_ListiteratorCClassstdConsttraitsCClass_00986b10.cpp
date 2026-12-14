// Leaf: ??0?$_List_iterator@PAVCClass@@U?$_Const_traits@PAVCClass@@@std@@@std@@QAE@ABU?$_List_iterator@PAVCClass@@U?$_Nonconst_traits@PAVCClass@@@std@@@1@@Z
// Flags: /O2 /Oy /W3
// Inferred: the next two methods dereference payload +8 and advance via the
// first node link. Both search templates below use PeekClassList() const.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CClass;
namespace std {
typedef _List_iterator<CClass*,_Const_traits<CClass*> > ClassCursor;
template ClassCursor::_List_iterator(const ClassCursor::iterator&);
template ClassCursor::reference ClassCursor::operator*() const;
template ClassCursor& ClassCursor::operator++();
}

// std::_List_base<CIntelligentPointer<CThing> >: the constructor 0x004B8920 as a declaration only.
// STLport's constructor of list expands it or calls it, by the setting of the file. A row that is compiled for size and ends with #pragma optimize("", on) would get
// it expanded; Fable.exe calls it (0x004DEFFA and 0x004DF011 in CTCKraken::CTCKraken). The name is STLport's; the PDB builds have no _List_base.
// Include it after stlport/fable_containers.h and engine/CIntelligentPointer.h, before the first list of this type.
#ifndef FABLE_STLPORT_FABLE_THING_POINTER_LIST_H
#define FABLE_STLPORT_FABLE_THING_POINTER_LIST_H
#include "stlport/fable_containers.h"
class CThing;
template<class T> class CIntelligentPointer;
namespace std {
template<> _List_base<CIntelligentPointer<CThing>, allocator<CIntelligentPointer<CThing> > >::_List_base(const allocator<CIntelligentPointer<CThing> >&);   // 0x004B8920
}
#endif

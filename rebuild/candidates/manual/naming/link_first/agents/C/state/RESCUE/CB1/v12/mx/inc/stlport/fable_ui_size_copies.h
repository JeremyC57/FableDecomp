#ifndef FABLE_STLPORT_FABLE_UI_SIZE_COPIES_H
#define FABLE_STLPORT_FABLE_UI_SIZE_COPIES_H
// Size-built bodies of templates that the UI's units share: map<CCharString, long> and CCountedPointer<NUISystem::CComponent>.
// Fidelity: scaffolding, not retail: it is for link determinism. A unit built for speed emits its own speed copies of them, while
// Fable.exe kept the copies of a unit built for size (0x00428000 to 0x0042E000), whose rows set the same pragmas. VC7.1 gives a template
// instance the setting at the end of the file and an explicit specialization the one at its definition, so each body stands here once
// more, with the text of the shared headers (stlport/fable_map.h, engine/CCountedPointer.h); _M_find has the text of its row 0x0042B467.
// All stay visible and inline, so that the callers expand them where they did before; Fable.exe calls _M_find everywhere, so it is
// noinline. Include after the headers above and before the first use of the instances. Each block ends with optimize("", on): no row-head
// optimize pragma may stand before this include.
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CComponent.h"
#ifdef _MSC_VER
namespace std {
typedef pair<const CCharString, long> CStringLongPair;
typedef _Rb_tree<CCharString, CStringLongPair, _Select1st<CStringLongPair>, less<CCharString>, allocator<CStringLongPair> > CStringLongTree;
#pragma optimize("y", off)
#pragma optimize("s", on)
// 0x0042B467. The header node is read once.
template<> template<> __declspec(noinline) inline _Rb_tree_node<CStringLongPair>* CStringLongTree::_M_find<CCharString>(const CCharString& key) const
{
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    _Link_type header=this->_M_header._M_data;
    while(x!=0) {
        if(!_M_key_compare(_S_key(x),key)) {y=x;x=_S_left(x);}
        else x=_S_right(x);
    }
    if(y==header || _M_key_compare(key,_S_key(y)))y=header;
    return y;
}
#pragma optimize("", on)
#pragma optimize("s", on)
template<> inline map<CCharString, long>::const_iterator map<CCharString, long>::find(const CCharString& key) const {return _M_t.find(key);} // 0x0042BEF2
#pragma optimize("", on)
}
#pragma optimize("s", on)
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData() // 0x004291DE
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); } // 0x00429C53
template<> inline void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent* p) // 0x00429C6F
{
    ReleaseData();
    Data = p;
    if (p)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
#pragma optimize("", on)
#endif
#endif

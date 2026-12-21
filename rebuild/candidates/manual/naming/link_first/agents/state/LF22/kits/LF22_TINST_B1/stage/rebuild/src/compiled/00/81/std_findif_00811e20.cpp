// class CListIterator<class CCountedPointer<class NEntityEvents::CEventBase>> __fastcall std::__find_if<class CListIterator<class CCountedPointer<class NEntityEvents::CEventBase>>, class NEntityEvents::
// Leaf: ??$__find_if@V?$CListIterator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@@VCIsEventOfTypeAfterFrame@NEntityEvents@@@std@@YI?AV?$CListIterator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@@@V1@0VCIsEventOfTypeAfterFrame@NEntityEvents@@ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811E20; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00811380 (CTCEntityEvents::HasEventOfTypeCreatedAfterFrame) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__find_if@U?$_List_iterator@V?$CCountedPointer@VCEventBase@NEntityEvents@@@@U?$_Const_traits@V?$CCountedPoi....
// Model: the caller 0x00811380's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
template <class T> struct SListNode {
    SListNode* next;
    SListNode* prev;
    T value;
};
namespace std {
struct input_iterator_tag { };
struct forward_iterator_tag : public input_iterator_tag { };
struct bidirectional_iterator_tag : public forward_iterator_tag { };
}
template <class T> class CListIterator {
public:
    SListNode<T>* m_node;
    CListIterator(SListNode<T>* node) : m_node(node) {}
    T& operator*() const { return m_node->value; }
    CListIterator& operator++() { m_node = m_node->next; return *this; }
    bool operator!=(const CListIterator& o) const { return m_node != o.m_node; }
};
template <class T> inline std::bidirectional_iterator_tag iterator_category(const CListIterator<T>&) { return std::bidirectional_iterator_tag(); }
#include "engine/CCountedPointer.h"
template <class T> class CEventList {
public:
    SListNode<T>* m_node;
    CListIterator<T> begin() const { return CListIterator<T>(m_node->next); }
    CListIterator<T> end() const { return CListIterator<T>(m_node); }
};
namespace std {
#pragma auto_inline(off)
template <class _InputIter, class _Predicate>
__declspec(noinline) _InputIter __fastcall __find_if(_InputIter __first, _InputIter __last, _Predicate __pred, const input_iterator_tag&)
{
    while (__first != __last && !__pred(*__first))
        ++__first;
    return __first;
}
#pragma auto_inline(on)
template <class _InputIter, class _Predicate>
inline _InputIter find_if(_InputIter __first, _InputIter __last, _Predicate __pred)
{
    return __find_if(__first, __last, __pred, iterator_category(__first));
}
}
namespace NEntityEvents {
enum EEventType { EVENT_TYPE_PLACEHOLDER = 0 };
class CEventBase {
public:
    virtual ~CEventBase();
    virtual EEventType GetType() const;            
    long WorldFrame;                               
};
class CIsEventOfTypeAfterFrame {
public:
    EEventType Type;                               
    long Frame;                                    
    CIsEventOfTypeAfterFrame(EEventType type, long frame) : Type(type), Frame(frame) {}
    bool operator()(const CCountedPointer<CEventBase>& ev) const
    {
        return ev->GetType() == Type && Frame < ev->WorldFrame;
    }
};
}
class CTCEntityEvents {
public:
    unsigned char _pad00[0x0c];
    CEventList<CCountedPointer<NEntityEvents::CEventBase> > Events;    
    bool HasEventOfTypeCreatedAfterFrame(NEntityEvents::EEventType type, long frame) const;
};
template CListIterator<CCountedPointer<NEntityEvents::CEventBase> > __fastcall std::__find_if<CListIterator<CCountedPointer<NEntityEvents::CEventBase> >, NEntityEvents::CIsEventOfTypeAfterFrame>(CListIterator<CCountedPointer<NEntityEvents::CEventBase> >, CListIterator<CCountedPointer<NEntityEvents::CEventBase> >, NEntityEvents::CIsEventOfTypeAfterFrame, std::input_iterator_tag const &);

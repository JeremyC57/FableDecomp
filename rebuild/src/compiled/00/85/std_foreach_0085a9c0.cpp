// std::for_each(std::list<CCountedPointer<CCombatActionBase::CStrikeEvent> >::iterator first, std::list<CCountedPointer<CCombatActionBase::CStrikeEvent> >::iterator last, CGetActiveStrikeEventThatIsFirstToFinish f) -- among the strike events active on a frame, keeps the one that ends first
// Leaf: ??$for_each@U?$_List_iterator@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@@std@@@std@@VCGetActiveStrikeEventThatIsFirstToFinish@?A0x0932ba3a@@@std@@YI?AVCGetActiveStrikeEventThatIsFirstToFinish@?A0x0932ba3a@@U?$_List_iterator@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@@std@@@0@0V12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085A9C0, 82 bytes, `ret 14h`. Caller: 0x00856E88 (CCombatActionBase first-active-strike getter).
// Byte-identical to 0x0085A960 (a second instantiation, e.g. iterator vs const_iterator).
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Shape: see 0x0085A960 (inline IsActiveOnFrame member keeps retail's edx/esi colouring).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CCombatActionBase {
public:
    class CStrikeEvent {
    public:
        unsigned char _pad[0xc];
        long m_startFrame;                        // +0x0C
        long m_endFrame;                          // +0x10
        bool IsActiveOnFrame(long frame) const { return frame >= m_startFrame && frame <= m_endFrame; }
    };
};
namespace {   // the PDBs have it in an anonymous namespace
class CGetActiveStrikeEventThatIsFirstToFinish {
public:
    long m_frame;                                 // +0x00
    const CCombatActionBase::CStrikeEvent* m_pBest;   // +0x04
    long m_bestEndFrame;                          // +0x08
    CGetActiveStrikeEventThatIsFirstToFinish(long frame) : m_frame(frame), m_pBest(0), m_bestEndFrame(0x7fffffff) {}
    void operator()(const CCountedPointer<CCombatActionBase::CStrikeEvent>& ev)
    {
        if (ev->IsActiveOnFrame(m_frame) && ev->m_endFrame < m_bestEndFrame) {
            m_pBest = ev.Data;
            m_bestEndFrame = ev->m_endFrame;
        }
    }
};
}
typedef std::list<CCountedPointer<CCombatActionBase::CStrikeEvent> >::iterator CIterator;
template CGetActiveStrikeEventThatIsFirstToFinish __fastcall std::for_each(CIterator, CIterator, CGetActiveStrikeEventThatIsFirstToFinish);

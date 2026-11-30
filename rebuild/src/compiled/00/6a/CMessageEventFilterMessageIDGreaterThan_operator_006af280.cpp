// CMessageEventFilter_MessageIDGreaterThan::operator()(const CMessageEvent& event) const
// Leaf: ??RCMessageEventFilter_MessageIDGreaterThan@@QBE_NABVCMessageEvent@@@Z
// NF535 (2026-11-30; NF533-2, R489-3): the parameter retyped `CMessageEventCalls*` -> `const CMessageEvent&` (operator() const) inside the
//   row-local filter model (the filter class has no engine header; DEBT); the self is now its Ego_r.pdb + FableWin.pdb spelling. The
//   event is the shared engine/CMessageEvent.h (MessageID +0x40; was the local stand-in CMessageEventCalls), and the threshold carries
//   its Ego_r.pdb name (CMessageEventFilter_MessageIDGreaterThan { unsigned long MessgeID; }, sic).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AF280, oracle length 16 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[esp+4] ; mov edx,[eax+40h] ; cmp [ecx],edx ; sbb eax,eax ; neg eax ; ret 4
// PDB: the filter holds the threshold id at +0x00; CMessageEvent carries its id at +0x40. True when
// the event's id is above the threshold; the unsigned `cmp ; sbb ; neg` is the plain
// `return a < b;` form for unsigned operands (bool via a full register).
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#include "engine/CMessageEvent.h"

class CMessageEventFilter_MessageIDGreaterThan { public:
    unsigned long MessgeID;                 // +0x00 threshold
    bool operator()(const CMessageEvent& event) const;
};

bool CMessageEventFilter_MessageIDGreaterThan::operator()(const CMessageEvent& event) const
{
    return event.MessageID > this->MessgeID;   // operand order gives retail's `cmp [this],edx`
}

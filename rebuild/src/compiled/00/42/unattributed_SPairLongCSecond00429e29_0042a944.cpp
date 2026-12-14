// SPairLongCSecond_00429e29::SPairLongCSecond_00429e29(const SPairLongCSecond_00429e29&) -- copy constructor of a {unsigned long, CUIState} pair: scalar copied inline, CUIState copy ctor @ 0x00429E29
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042A944, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; mov esi,ecx ; mov ecx,[eax] ; add eax,4 ; mov [esi],ecx ; push eax ; lea ecx,[esi+4] ; call CUIState::CUIState(const CUIState&) ; mov eax,esi ; pop esi ; ret 4
// Copy constructor of a std::pair-like {unsigned long, CUIState} value (the map node value of the
// manifest label `pair<unsigned_long,...>`): the scalar first member is copied inline and the
// second member through its out-of-line copy constructor @ 0x00429E29; `this` is returned.
// The second type is named from the constructor's label when unique. One of 13 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/0042a944 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0?$pair@$$CBKVCUIState@NUISystem@@@std@@QAE@ABU01@@Z
// CComponent's state map owns unsigned-long keys and inline 36-byte CUIState values.
// The 0042BDF0 node constructor calls this instance before publishing its new node.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CUIState.h"

typedef std::pair<const unsigned long, NUISystem::CUIState> UIStateRecord;
template UIStateRecord::pair(const UIStateRecord&);

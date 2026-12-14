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

#ifndef FABLE_ENGINE_CCRIMEWAITINGFORBRIBE_H
#define FABLE_ENGINE_CCRIMEWAITINGFORBRIBE_H
#include "engine/EOpinionDeedType.h"
// Ego_d 0x253d7 and Ego_r layout, eight bytes in the tc_guard deque.
class CCrimeWaitingForBribe {
public:
    long DeedHandle;
    EOpinionDeedType Type;
#ifdef FABLE_RETAIL_CCRIMEWAITINGFORBRIBE_DEFAULT_CTOR
    // Retail opt-in (row 0x007B5310): ??0CCrimeWaitingForBribe@@QAE@XZ (FableWin.pdb), inline in retail; the default record of
    // resize(n) zeroes both members (0x007B5323, 0x007B5327).
    CCrimeWaitingForBribe() : DeedHandle(0), Type((EOpinionDeedType)0) {}
#endif
};
#endif

#ifndef FABLE_ENGINE_CTCPLOT_H
#define FABLE_ENGINE_CTCPLOT_H
// RTTI .?AVCTCPlot@@ : CTCDiceGame, class table 0x012409B4. Members and access: Ego_r.pdb and FableWin.pdb. The copy constructor, the destructor and the assignment are
// the compiler's own (both PDBs), so none is declared.
#include "engine/CTCDiceGame.h"
class CTCPlot : public CTCDiceGame {
public:
    virtual ETCInterfaceType GetInterfaceType() const;                          // slot 21 0x004DB44B
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                        // 0x004DCE3A
#ifdef FABLE_RETAIL_CCHARSTRING
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCPlot", -1); }   // 0x004D608F
#endif
    virtual CCharString GetClassTypeName() const;                               // slot 22 0x004DB451
    CTCPlot(CThing& thing);                                                     // 0x004DB433
};
FABLE_STATIC_ASSERT(sizeof(CTCPlot) == 0x18);
#endif

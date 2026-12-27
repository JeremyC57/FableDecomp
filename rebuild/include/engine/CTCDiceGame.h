#ifndef FABLE_ENGINE_CTCDICEGAME_H
#define FABLE_ENGINE_CTCDICEGAME_H
// RTTI .?AVCTCDiceGame@@ : CTCBase, class table 0x0124093C. Members and access: Ego_r.pdb and FableWin.pdb. The copy constructor, the destructor 0x004D607C and the
// assignment are the compiler's own (both PDBs), so none is declared.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#endif
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCDiceGame : public CTCBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;                          // slot 21 0x004DB401
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                        // 0x004DCE1D
#ifdef FABLE_RETAIL_CCHARSTRING
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCDiceGame", -1); }   // 0x004D6069
#endif
    virtual CCharString GetClassTypeName() const;                               // slot 22 0x004DB407
    CTCDiceGame(CThing& thing);                                                 // 0x004DB3DB
    void SetCurrentPlayer(CThing* player);
private:
    long NumberOfPlayers;                                                       // +0x0c
    CIntelligentPointer<CThing> CurrentPlayer;                                  // +0x10
};
FABLE_STATIC_ASSERT(sizeof(CTCDiceGame) == 0x18);
#endif

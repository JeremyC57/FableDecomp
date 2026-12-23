#ifndef FABLE_ENGINE_CTCDICEGAME_H
#define FABLE_ENGINE_CTCDICEGAME_H
// CTCDiceGame: base class and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb. Includers define what engine/CTCBase.h needs first.
#include "engine/CTCBase.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; enum ETCInterfaceType;
class CTCDiceGame : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;

public:
    CTCDiceGame(CThing &);
    long NumberOfPlayers;                                // Ego_r.pdb +0x0C
    CIntelligentPointer<CThing> CurrentPlayer;           // Ego_r.pdb +0x10
};
#endif

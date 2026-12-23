// CTCDiceGame: class body of headers/CTCDiceGame.h (complete header there)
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

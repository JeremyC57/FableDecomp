// CCombatAction_StrikeResponseScorpionKing: class body of headers/CCombatAction_StrikeResponseScorpionKing.h (complete header there)
class CCombatAction_StrikeResponseScorpionKing : public CCombatAction_GenericStrikeResponseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual bool AllowsCombinationAnims() const;
    virtual void Initialise();

public:
    CCombatAction_StrikeResponseScorpionKing() { }
};

class CCombatAction_StrikeResponseScorpionKing {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _base_0x04[0x80];                          // +0x04 flattened base-class subobject(s)
    unsigned char _pad_0x84[0x24];                           // +0x84
    unsigned char _pad_0xa8[0x14];                           // +0xa8
    unsigned char _pad_0xbc[0x4];                            // +0xbc
    unsigned char _pad_0xc0[0x21];                           // +0xc0
    unsigned char _pad_0xe1[0x3];                            // +0xe1
    unsigned char _pad_0xe4[0x6];                            // +0xe4
    unsigned char _pad_0xea[0x2];                            // +0xea
    unsigned char _pad_0xec[0x4];                            // +0xec
    unsigned char _pad_0xf0[0xc];                            // +0xf0
    unsigned char _pad_0xfc[0x3a];                           // +0xfc
    unsigned char _pad_0x136[0x2];                           // +0x136
    unsigned char _pad_0x138[0x10];                          // +0x138
};

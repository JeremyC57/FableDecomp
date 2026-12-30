#ifndef FABLE_ENGINE_CTCMONEYRECEIVER_H
#define FABLE_ENGINE_CTCMONEYRECEIVER_H
// CTCMoneyReceiver: a CTCBase with one member. Size 0x10 and the member name: Ego_r.pdb. The functions: Ego_r.pdb and FableWin.pdb.
#ifdef FABLE_RETAIL_CTCMONEYRECEIVER
// The class on its base (row 0x004D49DD). Virtual functions as in the class record of FableWin.pdb. Declarations only.
#include "engine/CTCBase.h"
class CCharString;
class CThing;
class CTCMoneyReceiver : public CTCBase {
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    long AmountOfMoneyWanted;                                            // +0x0C
    static long __fastcall GetDefaultAmountOfMoneyWanted();              // 0x007898F0
    long GetAmountOfMoneyWanted() const;                                 // 0x00789900
    CTCMoneyReceiver(CThing& owner);                                     // 0x004D49DD
};
#else
// The flattened view, so that a row with its own CThing can use it (rows 0x00789900, 0x007ED560).
class CThing;
class CTCMoneyReceiver {
public:
    void*   __vftable;                                                   // +0x00
    CThing* ParentThing;                                                 // +0x04 (CTCBase)
    long    _pad_0x08;                                                   // +0x08 (CTCBase)
    long    AmountOfMoneyWanted;                                         // +0x0C
    static long __fastcall GetDefaultAmountOfMoneyWanted();              // 0x007898F0
    long GetAmountOfMoneyWanted() const;                                 // 0x00789900
};
#endif
typedef char CTCMoneyReceiver_size_must_be_0x10[sizeof(CTCMoneyReceiver) == 0x10 ? 1 : -1];
#endif // FABLE_ENGINE_CTCMONEYRECEIVER_H

#ifndef FABLE_LIBPK_IUSERCALLBACK_H
#define FABLE_LIBPK_IUSERCALLBACK_H
// The callback of an asynchronous read: whoever starts the read gets `context` back, with 0 in `success` when it failed. The name stands in the landed rows
// 0x00C32060 and 0x00C3BF30 (descriptive: libpk has no PDB or RTTI).
struct IUserCallback {
    virtual void ReplyToUser(char success, void* context) = 0;               // slot 0
};
#endif // FABLE_LIBPK_IUSERCALLBACK_H

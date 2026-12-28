#ifndef FABLE_LIBPK_IUSERCALLBACK_H
#define FABLE_LIBPK_IUSERCALLBACK_H
// The callback of an asynchronous read: whoever starts the read gets `context` back. The name stands in the landed rows 0x00C32060 and 0x00C3BF30
// (descriptive: libpk has no PDB or RTTI).
// Fable.exe has no class table of the interface and no store of one, so it carries novtable.
#ifdef _MSC_VER
struct __declspec(novtable) IUserCallback {
#else
struct IUserCallback {
#endif
    virtual void ReplyToUser(bool success, void* context) = 0;               // slot 0
};
#endif // FABLE_LIBPK_IUSERCALLBACK_H

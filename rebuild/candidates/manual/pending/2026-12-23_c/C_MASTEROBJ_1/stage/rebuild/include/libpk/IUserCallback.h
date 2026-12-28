#ifndef FABLE_LIBPK_IUSERCALLBACK_H
#define FABLE_LIBPK_IUSERCALLBACK_H
// The callback of an asynchronous read: whoever starts the read gets `context` back. The name stands in the landed rows 0x00C32060 and 0x00C3BF30
// (descriptive: libpk has no PDB or RTTI).
// Per-TU opt-in FABLE_RETAIL_IUSERCALLBACK_NOVTABLE (row 0x00C62E60), like FABLE_RETAIL_CPREDICATEBASE_NOVTABLE: no class table of the interface itself.
// The unit of 0x00C62E60 has no store of one; whether Fable.exe holds this interface's table is open (it has several tables of one pure slot). It is not a means for the bytes: the functions are equal with and without it.
#if defined(FABLE_RETAIL_IUSERCALLBACK_NOVTABLE) && defined(_MSC_VER)
struct __declspec(novtable) IUserCallback {
#else
struct IUserCallback {
#endif
    virtual void ReplyToUser(bool success, void* context) = 0;               // slot 0
};
#endif // FABLE_LIBPK_IUSERCALLBACK_H

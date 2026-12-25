#ifndef FABLE_LIBPK_PKCAUTODELETEARRAY_H
#define FABLE_LIBPK_PKCAUTODELETEARRAY_H
// PKCAutoDeleteArray<T> -- libpk's owner of an array; the name comes from the file name in the trace strings, "libpk\PKCAutoDeleteArray.h"
// (libpk has no PDB or RTTI). Destructor of the unsigned short instance: 0x00C169A0.
template <class T> class PKCAutoDeleteArray {
public:
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
    PKCAutoDeleteArray();                          // out of line in retail: 0x00C167B0 for unsigned short
#else
    PKCAutoDeleteArray() : Data(0), Count(0) { }
#endif
#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL
    ~PKCAutoDeleteArray();                         // out of line in retail
#else
    ~PKCAutoDeleteArray()
    {
        if (Data) {
            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC
            Data = 0;
        }
    }
#endif
    T* Data;                                       // +0x00
    unsigned long Count;                           // +0x04
};
#endif

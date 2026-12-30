#ifndef FABLE_LIBPK_PKCWIDESTRING_H
#define FABLE_LIBPK_PKCWIDESTRING_H
// libpk's wide string over an owned character array. Identity (descriptive; libpk has no PDB or RTTI and the GameCODA SDK does not name
// the class): the spelling of the landed assignment from text, 0x00C16970; Assign writes its text through the array whose trace strings
// name libpk\PKCAutoDeleteArray.h. No destructor is declared here: 0x00C169A0 is the array's.
#ifdef FABLE_RETAIL_PKCWIDESTRING_LIFETIME                 // the owner form: the array member is destroyed by 0x00C169A0
#ifndef FABLE_RETAIL_PKCWIDESTRING_DTOR               // the row of 0x00C167C0, where the compiler expands the array destructor
#define FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL
#endif
#include "libpk/PKCAutoDeleteArray.h"
class PKCWideString : public PKCAutoDeleteArray<unsigned short> {
public:
    PKCWideString() { }                            // the array constructor 0x00C167B0
    PKCWideString(const PKCWideString& other);     // 0x00C16900
    ~PKCWideString();                              // 0x00C167C0
#ifdef FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR
    PKCWideString(const unsigned short* text);     // 0x00C168B0
#endif
#else
class PKCWideString {
public:
    unsigned short* m_pData;                                // +0x00 the array: characters
    unsigned long m_count;                                  // +0x04 and length + 1
#endif
    void Assign(const unsigned short* text);                // 0x00C16820
    const unsigned short* GetText() const;                  // 0x00C16800
    PKCWideString& operator=(const PKCWideString& other);   // 0x00C16950
    PKCWideString& operator=(const unsigned short* text);   // 0x00C16970
#ifdef FABLE_RETAIL_PKCWIDESTRING_BUFFER                    // descriptive, after MFC's CString: the characters to write to
    unsigned short* GetBuffer();                            // 0x00C167E0
#endif
#ifdef FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS            // each is a jump to its accessor
    operator const unsigned short*() const;                 // 0x00C16890
    operator unsigned short*();                             // 0x00C168A0
#endif
};
#endif

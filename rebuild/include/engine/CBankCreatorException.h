#ifndef FABLE_ENGINE_CBANKCREATOREXCEPTION_H
#define FABLE_ENGINE_CBANKCREATOREXCEPTION_H
#ifdef FABLE_RETAIL_CBANKFILE_UPDATE_PASS27

#include "fable_string.h"

class CBankCreatorException {
public:
    CBankCreatorException(const CCharString& entry_symbol, const CCharString& error_text);
#ifdef FABLE_RETAIL_CBANKCREATOREXCEPTION_TEXT_CTOR
    // Opt-in (row 0x009CB910): FableWin.pdb ??0CBankCreatorException@@QAE@ABVCCharString@@@Z, the error text alone. Fable.exe has it inline at
    // 0x009CE630 (CBankFile::AddEntryMultipleFiles 0x009CE5E0), so the body stands here.
    CBankCreatorException(const CCharString& error_text) : ErrorText(error_text) {}
#endif
    CBankCreatorException(const CBankCreatorException& other);
    ~CBankCreatorException();
    CCharString GetText() const;
private:
    CCharString EntrySymbol;
    CCharString ErrorText;
};

class CBankCreatorAbortException {
public:
    CBankCreatorAbortException() {}
};
#endif
#endif

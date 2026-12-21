// CBankFileException::CBankFileException(CCharString message, EBankFileExceptionType type) -- the exception base takes the message
//   (release build: the text conversion only), Type stored, the by-value message destroyed
// Leaf: ??0CBankFileException@@QAE@VCCharString@@W4EBankFileExceptionType@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D1E70, length 33 bytes.
// Identity (FableWin.pdb ??0CBankFileException@@QAE@VCCharString@@W4EBankFileExceptionType@0@@Z): its caller
//   CBankFile::ReadFileInformation 0x009D0880 throws it with a message and emits the same pick-any copy of the header inline.
// Shape: engine/CBankFileException.h's inline constructor (FABLE_RETAIL_CBANKFILE_READFILEINFORMATION_PASS29; CExceptionBase(const char*)
//   of engine/CExceptionBase.h, FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS, the opt-ins 0x009D0880 uses). A constructor has no address,
//   so it is emitted as this row's pick-any COMDAT by an in-place construction helper under inline_depth(0) (rule-3 home change
//   form (a)); comdat_cmp IDENTICAL to 0x009D0880's copy.
#define FABLE_RETAIL_CBANKFILE_READFILEINFORMATION_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include <new>
#include "engine/CBankFileException.h"
namespace {   // Fidelity: scaffolding, not retail (emits the header's inline constructor as this row's COMDAT)
#pragma inline_depth(0)
template<int N> struct CEmitCBankFileExceptionCtor {
    static void Construct(void* p, CCharString message, CBankFileException::EBankFileExceptionType type) { ::new(p) CBankFileException(message, type); }
};
template struct CEmitCBankFileExceptionCtor<0>;
#pragma inline_depth()
}

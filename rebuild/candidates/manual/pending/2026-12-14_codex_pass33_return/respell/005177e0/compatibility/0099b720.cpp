// Leaf: ??0CWideString@@QAE@ABV0@@Z
// Naming (wfr3 C06 u11): UnassignString is protected in both PDB sets (?UnassignString@CWideString@@IAEXXZ, 0x0099B4D0); the
//   default branch of fable_string.h declares it protected under FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION (as the conversion
//   constructor, which both TPI records also give protected), so the out-of-line call takes the PDB spelling (was the private AAE).
#define FABLE_RETAIL_CWIDESTRING_NOSTRINGS
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

CWideString::CWideString(const CWideString& other)
    : storage_(0)
{
    ++NoStrings;                                   // 0x013BCA20 ?NoStrings@CWideString@@1JA

    if (&other != this && other.storage_ != storage_)
    {
        if (storage_ != 0)
            UnassignString();

        if (other.storage_ != 0)
        {
            storage_ = other.storage_;
            ++storage_->owners;
        }
    }
}

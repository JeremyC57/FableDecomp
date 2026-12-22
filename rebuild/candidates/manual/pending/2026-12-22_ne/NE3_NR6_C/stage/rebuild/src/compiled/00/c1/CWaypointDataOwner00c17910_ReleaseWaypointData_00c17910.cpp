// PKCAutoDelete<CBankData>::~PKCAutoDelete() -- delete the owned bank record
// Leaf: ??1?$PKCAutoDelete@UCBankData@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C17910.
// Name: descriptive: the class of libpk\PKCAutoDelete.h (libpk/PKCAutoDelete.h); its other CBankData members are 0x00C17740 and 0x00C17850. The object is destroyed by ~CBankData 0x00C2EF30.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/PKCAutoDelete.h"

struct CBankData {
    ~CBankData();                                              // 0x00C2EF30
};

template PKCAutoDelete<CBankData>::~PKCAutoDelete();

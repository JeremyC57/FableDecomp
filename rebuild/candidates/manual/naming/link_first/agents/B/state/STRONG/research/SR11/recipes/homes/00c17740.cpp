// Leaf: ?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ
// Flags: /EHsc
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#include "libpk/PKCAutoDelete.h"
struct CBankData;
template CBankData* PKCAutoDelete<CBankData>::GetChecked();

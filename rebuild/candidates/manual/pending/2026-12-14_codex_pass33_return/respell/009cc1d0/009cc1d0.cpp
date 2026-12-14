// Leaf: ?GetEntrySymbol@CBankFile@@QBE?AVCCharString@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_SYMBOL_OWNER_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

CCharString CBankFile::GetEntrySymbol(unsigned long index) const
{
    if (Symbols.empty())
        return CCharString("(Unknown)", -1);
    return CCharString(*(Symbols.begin() + index));
}

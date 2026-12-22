// Leaf: ?GetDefNameFromGlobalIndex@CDefinitionManager@@QBE?AVCDefString@@J@Z
// CDefinitionManager::GetDefNameFromGlobalIndex(long index) -- the name of the definition at a global index, by value
// Retail: Fable.exe (TLC, VC7.1) @ 0x009ACCC0. The entry's name word (+4) is a CDefString (engine/CDefString.h: one long, TablePos); the
//   function returns a copy of it. The row-local CDefString model with an empty default constructor is gone (it emitted a 3-byte
//   ??0CDefString copy that differed from retail's 0x0042D9D0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CDefString.h"

struct CDefEntry
{
    void* unused0;
    CDefString name;
};

class CDefinitionManager
{ public:
    char pad[0xA4];
    CDefEntry** globalIndexTable;

    CDefString GetDefNameFromGlobalIndex(long index) const;
};

CDefString CDefinitionManager::GetDefNameFromGlobalIndex(long index) const
{
    return globalIndexTable[index]->name;
}

// Leaf: ?Reserve@CCharString@@QAEXJ@Z
// The retail caller asks for script-buffer space. The release PDBs identify Reserve,
// MakeOwnCopyOfDataOrEmptyString and ExtendData. FableWin and Ego_d also record
// the two inline Reserve forwarding members on the owned data and basic string.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE
#define FABLE_RETAIL_CCHARSTRING_RESERVE_BODY
#include "fable_string.h"
void CCharString::Reserve(long length)
{
    MakeOwnCopyOfDataOrEmptyString();
    PStringData->Reserve(length);
}

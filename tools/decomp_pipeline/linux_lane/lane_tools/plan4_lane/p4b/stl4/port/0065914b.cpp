#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "stlport/fable_map.h"

class CTCVillage {
public:
    unsigned char   _pad_0x00[0x64];
    std::set<long>  PlayersCrimes;                           // +0x64 (PDB +0xDC)
    bool HasCrimeBeenReported(long crime);
};

bool CTCVillage::HasCrimeBeenReported(long crime)
{
    std::set<long>::iterator it = PlayersCrimes.find(crime);
    if (it != PlayersCrimes.end())
        return true;
    return false;
}

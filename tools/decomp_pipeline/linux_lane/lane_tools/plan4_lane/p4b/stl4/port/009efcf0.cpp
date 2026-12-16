#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CCharString
{
public:
    void* PStringData;
    CCharString();                                  // 0x0099E4B0
    CCharString(const CCharString& other);          // 0x0099EC30
    ~CCharString();                                 // 0x0099EAE0
};

namespace std {
template CCharString& map<char, CCharString>::operator[](const char&);
}
 // namespace std
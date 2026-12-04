#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_VECTOR_PUSHBACK
#define FABLE_RETAIL_CVECTORMAP_SETDIRTY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include <cstdio>

typedef NParticleEngine::CParticleUpdateParameters<unsigned long,unsigned long> UpdateParameters;
typedef CVectorMap<unsigned long,C3DVector,UpdateParameters::CParticleUpdateCCompareVector<unsigned long> > VectorMap;
typedef std::pair<unsigned long,C3DVector> Entry;

template<> void VectorMap::Insert(const Entry&);
template void std::vector<Entry>::_M_insert_overflow(Entry*, const Entry&, const std::__false_type&, unsigned int, bool);

int main()
{
    VectorMap map;
    map.SetDirty(false);
    map.Insert(Entry(9u, C3DVector(1.0f,2.0f,3.0f)));
    map.Insert(Entry(4u, C3DVector(4.0f,5.0f,6.0f)));
    map.Insert(Entry(7u, C3DVector(7.0f,8.0f,9.0f)));
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&map);
    if (sizeof(map) != 0x10 || bytes[0x0d] != 1 || map.size() != 3u)
        return 1;
    if (map.begin()[0].first != 9u || map.begin()[1].first != 4u || map.begin()[2].first != 7u)
        return 2;
    if (map.begin()[2].second.X != 7.0f || map.begin()[2].second.Y != 8.0f || map.begin()[2].second.Z != 9.0f)
        return 3;
    std::puts("0076b700_TEST PASS");
    return 0;
}

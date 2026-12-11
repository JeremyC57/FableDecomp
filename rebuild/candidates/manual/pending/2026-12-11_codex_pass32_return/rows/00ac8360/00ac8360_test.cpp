#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_ISILLEGAL
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00ac8360.cpp"
#else
#include "engine/QuadricOptimiserTypes.h"
#endif

using namespace QuadricOptimiserInternals;
static unsigned int seed = 0x24a179;
static unsigned int random_word()
{
    seed = seed * 1664525u + 1013904223u;
    return seed;
}
int main()
{
    unsigned long keys[] = {0, 1, 2, 3, 17, 63, 0x80000000UL, 0xffffffffUL};
    unsigned counts[2] = {0, 0};
    unsigned duplicate_pairs = 0;
    for (unsigned t = 0; t < 4096; ++t) {
        CVertexPairContraction contraction;
        CSubContraction unique[20];
        unsigned size = 0;
        unsigned n = t % 21;
        for (unsigned j = 0; j < n; ++j) {
            CSubContraction sub;
            sub.Index1 = (t % 3) ? keys[(random_word() >> 16) % 8] : 2 * j;
            sub.Index2 = (t % 3) ? keys[(random_word() >> 16) % 8] : 2 * j + 1;
            if (j && !(t % 5)) sub = contraction.SubContractions[j - 1];
            contraction.SubContractions.push_back(sub);
            unsigned k = 0;
            while (k < size && (unique[k].Index1 != sub.Index1 || unique[k].Index2 != sub.Index2)) ++k;
            if (k == size) unique[size++] = sub;
            else ++duplicate_pairs;
        }
        unsigned long index[40];
        bool expected = false;
        for (unsigned k = 0; k < size; ++k) {
            index[2 * k] = unique[k].Index1;
            index[2 * k + 1] = unique[k].Index2;
        }
        for (unsigned i = 0; i < 2 * size; ++i)
            for (unsigned j = 0; j < i; ++j)
                if (index[i] == index[j]) expected = true;
        contraction.Weight2 = 19.5f;
        contraction.Cost = -0.5f;
        const bool actual = contraction.IsIllegal();
        assert(actual == expected && contraction.SubContractions.size() == size);
        assert(contraction.Weight2 == 19.5f && contraction.Cost == -0.5f);
        for (unsigned i = 0; i < size; ++i) {
            assert(contraction.SubContractions[i].Index1 == unique[i].Index1);
            assert(contraction.SubContractions[i].Index2 == unique[i].Index2);
        }
        ++counts[actual];
    }
    assert(duplicate_pairs && counts[0] > 512 && counts[1] > 512);
    puts("4096 cases");
    puts("00ac8360_TEST PASS");
    return 0;
}

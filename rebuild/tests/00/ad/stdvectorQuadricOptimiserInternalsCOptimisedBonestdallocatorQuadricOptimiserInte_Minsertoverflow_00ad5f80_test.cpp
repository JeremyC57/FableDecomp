#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#include "engine/COptimisedBone.h"
#include "stlport/fable_containers.h"

typedef QuadricOptimiserInternals::COptimisedBone Bone;
namespace std {
template<> void vector<Bone>::_M_insert_overflow(Bone*, const Bone&, const __false_type&, size_type, bool);
}

static int live_strings;
static int tokens[256];
static unsigned int next_token;
CCharString::CCharString()
    : PStringData(reinterpret_cast<CCharStringData*>(&tokens[next_token++ % 256])) { ++live_strings; }
CCharString::CCharString(const CCharString& other)
    : PStringData(other.PStringData) { ++live_strings; }
CCharString::~CCharString() { assert(live_strings > 0); --live_strings; }

class BoneVectorFixture : public std::vector<Bone> {
public:
    void grow(unsigned int position, const Bone& value, unsigned int copies)
    {
        _M_insert_overflow(position ? begin()+position : begin(), value, std::__false_type(), copies, position==size());
    }
};

static const void* token(const Bone& bone)
{
    const void* pointer;
    std::memcpy(&pointer, &bone.BoneName, sizeof(pointer));
    return pointer;
}

static void check(const Bone& actual, const Bone& expected)
{
    assert(token(actual) == token(expected));
    assert(actual.Parent == expected.Parent && actual.Remapped == expected.Remapped);
    assert(actual.NewIndex == expected.NewIndex);
}

static void run(unsigned int original, unsigned int position, unsigned int copies)
{
    Bone seed[9];
    Bone inserted;
    inserted.Parent=-17; inserted.Remapped=true; inserted.NewIndex=97;
    BoneVectorFixture output;
    for (unsigned int i=0; i<original; ++i) {
        seed[i].Parent=static_cast<long>(i)-3;
        seed[i].Remapped=(i%2)!=0;
        seed[i].NewIndex=static_cast<long>(i)*3;
        output.grow(i,seed[i],1);
    }
    output.grow(position,inserted,copies);
    assert(output.size()==original+copies);
    for(unsigned int j=0; j<output.size(); ++j) {
        if(j<position) check(output.begin()[j],seed[j]);
        else if(j<position+copies) check(output.begin()[j],inserted);
        else check(output.begin()[j],seed[j-copies]);
    }
}

int __cdecl main()
{
    for(unsigned int n=0; n<9; ++n)
        for(unsigned int pos=0; pos<=n; ++pos)
            for(unsigned int copies=1; copies<=4; ++copies) {
                assert(live_strings==0);
                run(n,pos,copies);
                assert(live_strings==0);
            }
    std::puts("00ad5f80_TEST PASS");
    return 0;
}

#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS
#include "engine/CTriangleStripifier2.h"

typedef CArray<unsigned short> Corners;
typedef CArray<long> Faces;
typedef CArray<Faces> Adjacency;
typedef void (CTriangleStripifier2::*Fill)(const Corners&, const Adjacency&, const Corners&,
    const CArray<bool>&, Faces&, Corners&, bool);
static Fill fill;
// Explicit instantiation can name a private member without changing its access or ABI.
template<Fill fn> struct Access {
    Access() { fill = fn; }
    static Access instance;
};
template<Fill fn> Access<fn> Access<fn>::instance;
template struct Access<&CTriangleStripifier2::FillInPolygons>;

static unsigned seed = 918271;
static unsigned choose(unsigned n)
{
    seed = seed * 1664525U + 1013904223U;
    return (seed >> 10) % n;
}

static int rotations[3], replacements, ties;
static bool run(int trial)
{
    const int nv = 3 + choose(6), nf = trial % 13;
    Corners in, order, result;
    Faces ids;
    Adjacency map(nv);
    CArray<bool> mask(nf, false);
    int rank[8], original[12][3];
    int v, p, i, j;
    for (v=0; v<nv; ++v) {
        rank[v] = -1;
        order.push_back((unsigned short)v);
    }
    for (i=0; i<nv; ++i) {
        j = i + choose(nv-i);
        unsigned short t=order[i];
        order[i]=order[j];
        order[j]=t;
    }
    if (trial % 7 == 0) order.clear();
    else if (trial % 11 == 0) order.pop_back();
    for (i=0; i<(int)order.size(); ++i) rank[order[i]]=i;
    for (p=0; p<nf; ++p) {
        mask[p] = (trial%5 == 1 || choose(4) != 0);
        for (j=0; j<3; ++j) {
            v=choose(nv);
            original[p][j]=v;
            in.push_back((unsigned short)v);
            map[v].push_back(p);
        }
    }
    // Alternate between spare storage and repeated growth. Both outputs must lose the sentinel.
    if (trial & 2) for (i=0; i<40; ++i) { result.push_back(98); ids.push_back(-9); }
    result.push_back(99);
    ids.push_back(-7);
    // The leaf never reads the receiver. Give it an aligned, checked receiver image.
    unsigned long receiver[3]={51,52,53};
    CTriangleStripifier2* self=reinterpret_cast<CTriangleStripifier2*>(receiver+1);
    (self->*fill)(in,map,order,mask,ids,result,(trial&1)!=0);
    if (receiver[0]!=51 || receiver[1]!=52 || receiver[2]!=53 || result.size()!=3*ids.size()) return false;

    // Independent oracle scans the original faces in insertion order. The first cyclic
    // permutation with a sorted uncached subsequence wins the rotation bonus.
    bool done[12]={false}, cached[8]={false};
    unsigned out=0;
    for (i=0; i<(int)order.size(); ++i) {
        int current=order[i];
        while (true) {
            int best=-1, weight=-1, rotation=-1;
            for (p=0; p<nf; ++p) {
                if (!mask[p] || done[p]) continue;
                int hits=0;
                bool incident=false, ready=true;
                for (j=0; j<3; ++j) {
                    v=original[p][j];
                    incident |= v==current;
                    hits += cached[v] || v==current;
                    if (!cached[v] && rank[v]>i) ready=false;
                }
                if (!incident || !ready) continue;
                int r;
                for (r=0; r<2; ++r) {
                    int previous=-2;
                    for (j=0; j<3; ++j) {
                        v=original[p][(j+3-r)%3];
                        if (cached[v]) continue;
                        if (rank[v]<previous) break;
                        previous=rank[v];
                    }
                    if (j==3) break;
                }
                const int score=(r<2 ? 4 : 0)+hits;
                if (score==weight) ++ties;
                if (score>weight) {
                    if (best>=0) ++replacements;
                    weight=score;
                    rotation=r;
                    best=p;
                }
            }
            if (best<0) break;
            if (out>=ids.size() || ids[out]!=best) return false;
            ++rotations[rotation];
            done[best]=true;
            for (j=0; j<3; ++j) {
                v=original[best][(j+3-rotation)%3];
                if (result[3*out+j]!=v) return false;
                cached[v]=true;
            }
            ++out;
        }
    }
    return out==ids.size();
}

int main()
{
    if (!fill) return 2;
    for (int n=0;n<4096;++n)
        if (!run(n)) { printf("failure at mesh %d\n",n); return 1; }
    printf("4096 meshes, rotations %d %d %d, ties %d, replacements %d\n",
        rotations[0],rotations[1],rotations[2],ties,replacements);
    if (!rotations[0] || !rotations[1] || !rotations[2] || !ties || !replacements) return 3;
    puts("00f3c990_TEST PASS");
    return 0;
}

#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/C2DCoordI.h"
#include "stlport/fable_containers.h"

typedef std::vector<C2DCoordI> Points;
static unsigned appends;
template<> void Points::_M_fill_insert(C2DCoordI* pos,unsigned n,const C2DCoordI& v){
    assert(pos==end() && size()+n<=64);
    for(unsigned i=0;i<n;++i)new(pos+i) C2DCoordI(v);
    pos+=n;
    memcpy(reinterpret_cast<unsigned char*>(this)+4,&pos,4);
    ++appends;
}

#ifndef FABLE_TEST_REAL_POINTERS
template<> C2DCoordI* Points::erase(C2DCoordI* first,C2DCoordI* last){
    assert(last==end() && first>=begin() && first<last);
    memcpy(reinterpret_cast<unsigned char*>(this)+4,&first,4);
    return first;
}
#endif

int main(){
    for(unsigned trial=0;trial<4096;++trial){
        Points points;
        unsigned n=1+trial%42;
        C2DCoordI* begin=static_cast<C2DCoordI*>(malloc(65*sizeof(C2DCoordI)));
        for(unsigned j=0;j<65;++j)new(begin+j) C2DCoordI(long(j),~long(j));
        C2DCoordI* native[3]={begin,begin+n,begin+64};
        memcpy(&points,native,sizeof(native));

        unsigned length=(trial*19)%65;
        C2DCoordI fill(550+trial,-35);
        appends=0;
        points.resize(length,fill);
        assert(points.size()==length && appends==(length>=n));
        for(unsigned i=0;i<length;++i){
            long x=i<n?long(i):fill.X;
            long y=i<n?~long(i):fill.Y;
            assert(points[i].X==x && points[i].Y==y);
        }
        assert(begin[64].X==64 && begin[64].Y==~64L);
    }
    puts("00656fab_TEST PASS 4096 coordinate vector changes");
    return 0;
}

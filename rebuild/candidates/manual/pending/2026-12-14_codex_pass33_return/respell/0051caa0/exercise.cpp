#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#define TEST_GROUP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CNavigationLayerUpdate Layer;
typedef CNavigationAreaUpdate::CSwitchableBlockage Block;
namespace std {
template<> void __fastcall fill(Layer*,Layer*,const Layer&);
}
#ifndef TEST_GROUP
static Layer* first;
static const Layer* expected;
static unsigned lines,blocks;
namespace std {
template<> inline vector<C2DLineF>& vector<C2DLineF>::operator=(const vector<C2DLineF>& value) {
    assert(lines==blocks && &value==&expected->LineList && this==&first[lines].LineList);
    ++lines;
    return *this;
}
template<> inline vector<Block>& vector<Block>::operator=(const vector<Block>& value) {
    assert(lines==blocks+1 && &value==&expected->SwitchableBlockages && this==&first[blocks].SwitchableBlockages);
    ++blocks;
    return *this;
}
}
int main() {
    Layer data[10],source;
    first=data; expected=&source;
    data->LineList=source.LineList;
    data->SwitchableBlockages=source.SwitchableBlockages;
    for(unsigned i=0;i<8192;++i) {
        first=data+i%3;
        unsigned n=(i/3)%9;
        expected=(i&1)?&source:first;
        lines=blocks=0;
        std::fill(first,first+n,*expected);
        assert(lines==n && blocks==n);
    }
    puts("0051caa0_TEST PASS 8192");
}
#else
static void prepare(Layer& layer,unsigned seed) {
    C2DLineF line;
    for(unsigned i=0;i<seed%5;++i) {
        line.Point1.X=float(seed); line.Point1.Y=float(i);
        line.Point2=line.Point1;
        layer.LineList.push_back(line);
    }
    for(unsigned j=0;j<(seed/3)%4;++j) {
        Block block;
        block.UniqueID=seed*16+j;
        for(unsigned k=0;k<(seed+j)%4;++k) {
            line.Point1.X=float(seed+j); line.Point1.Y=float(k);
            line.Point2=line.Point1;
            block.LineList.push_back(line);
        }
        layer.SwitchableBlockages.push_back(block);
    }
}
static void verify(const Layer& layer,unsigned seed) {
    assert(layer.LineList.size()==seed%5 && layer.SwitchableBlockages.size()==(seed/3)%4);
    for(unsigned i=0;i<layer.LineList.size();++i) {
        assert(layer.LineList[i].Point1.X==float(seed) && layer.LineList[i].Point2.Y==float(i));
    }
    for(unsigned j=0;j<layer.SwitchableBlockages.size();++j) {
        const Block& block=layer.SwitchableBlockages[j];
        assert(block.UniqueID==seed*16+j);
        std::list<C2DLineF>::const_iterator it=block.LineList.begin();
        for(unsigned k=0;k<(seed+j)%4;++k) {
            assert(it!=block.LineList.end() && it->Point1.X==float(seed+j) && it->Point2.Y==float(k));
            ++it;
        }
        assert(it==block.LineList.end());
    }
}
int main() {
    for(unsigned i=0;i<8192;++i) {
        Layer data[5],source;
        prepare(source,i);
        for(unsigned j=0;j<5;++j) prepare(data[j],i+j+2);
        unsigned first=i%2, n=(i/2)%5;
        bool alias=(i&16)!=0;
        unsigned seed=alias?i+first+2:i;
        Layer& value=alias?data[first]:source;
        std::fill(data+first,data+first+n,value);
        for(unsigned k=0;k<5;++k) verify(data[k],k>=first && k<first+n?seed:i+k+2);
        if(n>1) {
            Layer& last=data[first+n-1];
            if(!last.LineList.empty()) last.LineList[0].Point1.X=-1;
            if(!last.SwitchableBlockages.empty()) {
                Block& block=last.SwitchableBlockages[0];
                if(!block.LineList.empty()) block.LineList.begin()->Point1.X=-2;
            }
            verify(data[first],seed);
            verify(value,seed);
        }
    }
    puts("0051caa0_GROUP PASS 8192");
}
#endif

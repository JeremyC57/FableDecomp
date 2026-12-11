#include <cstdio>
#include <cstdlib>
struct Vector { long *first, *last, *end; };
extern "C" long* __fastcall allocateCopy(Vector*,void*,unsigned,const long*,const long*);
extern "C" Vector* __fastcall assignVector(Vector*,void*,const Vector*);
int main() {
    unsigned cases=0;
    for (unsigned old=0;old<16;++old) for(unsigned count=0;count<16;++count) {
        for(unsigned spare=0;spare<16;++spare) {
            unsigned capacity=old+spare;long sourceData[16];
            for(unsigned i=0;i<16;++i)sourceData[i]=long(i)*7-long(old);
            Vector source={sourceData, sourceData+count, sourceData+16};
            Vector dest;
            dest.first=static_cast<long*>(std::malloc((capacity?capacity:1)*sizeof(long)));
            dest.last=dest.first+old;dest.end=dest.first+capacity;
            for(unsigned j=0;j<old;++j)dest.first[j]=long(j)-91;
            long* direct=allocateCopy(&dest,0,count,source.first,source.last);
            if(!count && direct)return 1;
            for(unsigned k=0;k<count;++k)if(direct[k]!=sourceData[k])return 2;
            std::free(direct);
            if(assignVector(&dest,0,&source)!=&dest || dest.last-dest.first!=count || dest.last>dest.end)return 3;
            long* backing=dest.first;
            if(assignVector(&dest,0,&dest)!=&dest || dest.first!=backing)return 4;
            for(unsigned k=0;k<count;++k)if(dest.first[k]!=sourceData[k])return 5;
            std::free(dest.first);++cases;
        }
    }
    std::printf("%u vector allocation, assignment and self-assignment cases passed\n",cases);
    std::puts("00454961_TEST PASS");return 0;
}

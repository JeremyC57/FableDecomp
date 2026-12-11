#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Required by unrelated targeting constructors emitted from the original shared header.
extern const float DELTA_NOTIONAL_ZERO = 9.99999975e-05f;
struct Record {void* object; unsigned count;};
struct Point {void* table;Record* record;long index;float coords[3];long frame;};
extern "C" {
    Point* __fastcall Scan(Point*,Point*,void*,const void*);
    Point* __fastcall Find(Point*,Point*,void*);
    Point* __fastcall Remove(Point*,Point*,void*);
    Point* __fastcall Copy(Point*,Point*,Point*,void*);
    void* mainGame;
    void Unexpected(){abort();}
}
static unsigned states[16],things[16][48],enemy[16][12],pivot[48],pivotEnemy[12];
static Record references[16];static unsigned id,comparisons;
static void check(bool ok,unsigned step){if(!ok){printf("case %u, step %u\n",id,step);exit(1);}}
static unsigned identity(const void* thing){
    for(unsigned i=0;i<16;++i)if(thing==things[i])return i;
    check(false,1);return 0;
}
extern "C" bool __fastcall SelectEnemy(const void* thing,const void** component,const void*& original,bool useFollowerRule){
    check(thing==original,2);
    if(thing==pivot){*component=pivotEnemy;check(!useFollowerRule,3);}
    else {unsigned i=identity(thing);check(useFollowerRule,4);*component=states[i]==6?0:enemy[i];}
    return true;
}
extern "C" bool __fastcall EnemyOf(const void* component,void*,const void* other){
    ++comparisons;
    if(component==pivotEnemy)return states[identity(other)]==3;
    check(other==pivot,5);
    for(unsigned i=0;i<16;++i)if(component==enemy[i])return states[i]==7;
    check(false,6);return false;
}
static void reset(Point* points,unsigned n,unsigned seed) {
    unsigned r=seed+71;
    for(unsigned i=0;i<16;++i) {
        r=1664525*r+1013904223;states[i]=seed<8?seed:(r>>28)&7;
        references[i].object=states[i]==1?0:things[i];references[i].count=32;
        ((void**)things[i])[1]=references+i;
        ((unsigned char*)things[i])[0x91]=states[i]==2?0x81:0x80;
        ((unsigned char*)enemy[i])[0xc]=states[i]==5;
        points[i].table=0;points[i].record=states[i]?references+i:0;
        points[i].index=i;points[i].coords[0]=float(i*2);points[i].coords[1]=-float(i+4);
        points[i].coords[2]=float(i);points[i].frame=123+i;
    }
}
static bool kept(unsigned state){return state!=4 && state!=5 && state!=6;}
static void verifyPoint(const Point& p,unsigned i) {
    check(p.index==long(i) && p.frame==long(123+i) && p.coords[0]==i*2.f && p.coords[1]==-float(i+4) && p.coords[2]==float(i),7);
    check(p.record==(states[i]<=1?0:references+i),8);
}
int main() {
    ((unsigned char*)pivot)[0x10]=2;
    unsigned found=0,retained=0;
    for(unsigned seed=0;seed<160;++seed)for(unsigned lo=0;lo<=2;++lo)for(unsigned n=0;n<=13;++n){
        Point input[16],out[16]={0};unsigned tag=0;
        reset(input,n,seed);unsigned index=lo;
        while(index<lo+n && kept(states[index]))++index;
        Point* last=input+lo+n;
        check(Scan(input+lo,last,pivot,&tag)==input+index,9);
        check(Find(input+lo,last,pivot)==input+index,10);found+=index<lo+n;
        reset(input,n,seed);Point* end=Copy(input+lo,last,out,pivot);
        unsigned k=0;for(unsigned j=lo;j<lo+n;++j)if(kept(states[j]))verifyPoint(out[k++],j);
        check(end==out+k,11);retained+=k;
        reset(input,n,seed);end=Remove(input+lo,last,pivot);
        for(unsigned j=lo,k=0;j<lo+n;++j)if(kept(states[j]))verifyPoint(input[lo+k++],j);
        check(end==input+lo+k,12);++id;
    }
    check(comparisons && retained && found,13);
    printf("%u range scenarios, %u found, %u retained, %u enemy queries\n00807f20_TEST PASS\n",id,found,retained,comparisons);
    return 0;
}

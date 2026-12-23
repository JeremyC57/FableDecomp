#include "fable_compiler.h"
#include <stdio.h>
#include <assert.h>
// BEGIN exact source snapshot SHA256 890ee15e9389f0cab22bd1808bb07f8f022f03db2c981c5fd7932d7604b6f0df
// 00cbc470 SGI::SortHeap_script16
// Flags: /O2 /Oy /Gr
// Leaf: sort_heap
// Layout: retail counted block has count +0, destroy callback +4 and object +8.
struct CountBlock { int references; void (__fastcall *Destroy)(void*); void* object; };
template<class T> struct CountedPointer {
 T* object; CountBlock* block;
 CountedPointer():object(0),block(0){}
 CountedPointer(const CountedPointer& p):object(p.object),block(p.block){if(block)++block->references;}
 FABLE_FORCEINLINE CountBlock* GetBlock()const{return block;}
 CountedPointer& Assign(T* nextObject,CountBlock* nextBlock) {
  if(block!=nextBlock){if(block){--block->references;if(block->references==0){block->Destroy(block->object);operator delete(GetBlock());}}object=nextObject;block=nextBlock;if(block)++block->references;}return *this;
 }
 CountedPointer& operator=(const CountedPointer& p){return Assign(p.object,p.block);}

 ~CountedPointer(){if(block && --block->references==0){block->Destroy(block->object);operator delete(GetBlock());}}
};
template<class K,class V> struct Pair { K first;V second;Pair(){}Pair(const Pair& p):first(p.first),second(p.second){} };
struct Object;typedef Pair<unsigned __int64,CountedPointer<Object> > Record;
struct Compare {int state;bool operator()(const Record&a,const Record&b)const{return a.first<b.first;} };

template<class T,class C> void __push_heap(T* first,int hole,int top,T value,C comp) {
 int parent=(hole-1)/2;
 while(hole>top && comp(first[parent],value)) {
  first[hole]=first[parent];hole=parent;parent=(hole-1)/2;
 }
 first[hole]=value;
}
template<class T,class C> void __adjust_heap(T* first,int hole,int length,T value,C comp) {
 int top=hole;int second=2*hole+2;
 while(second<length){
  if(comp(first[second],first[second-1]))--second;
  first[hole]=first[second];hole=second;second=2*(second+1);
 }
 if(second==length){first[hole]=first[second-1];hole=second-1;}
 __push_heap(first,hole,top,value,comp);
}
template<class T,class C> inline void __pop_heap(T* first,T* last,T* dest,T value,C comp) {
 *dest=*first;__adjust_heap(first,0,int(last-first),value,comp);
}
template<class T,class C> void sort_heap(T* first,T* last,C comp) {
 for(;last-first>1;--last)__pop_heap(first,last-1,last-1,*(last-1),comp);
}
template void sort_heap<Record,Compare>(Record*,Record*,Compare);

// END exact source snapshot
int main(){CountBlock blocks[6];for(int b=0;b<6;++b){blocks[b].references=100;blocks[b].Destroy=0;blocks[b].object=0;}const int n=5;int keys[n]={7,5,6,3,4};Record v[n];Compare comp;comp.state=0;int i;
for(i=0;i<n;++i){v[i].first=keys[i];}for(i=0;i<n;++i){v[i].second.block=&blocks[i];v[i].second.object=(Object*)(i+1);}

sort_heap(v,v,comp);sort_heap(v,v+1,comp);sort_heap(v,v+n,comp);for(i=1;i<n;++i)assert(!comp(v[i],v[i-1]));
for(i=0;i<n;++i){int origin=-1;if(v[i].first==8)origin=5;else for(int j=0;j<n;++j)if(v[i].first==keys[j])origin=j;assert(origin>=0 && v[i].second.block==&blocks[origin] && v[i].second.object==(Object*)(origin+1));}puts("00cbc470_TEST PASS");return 0;}
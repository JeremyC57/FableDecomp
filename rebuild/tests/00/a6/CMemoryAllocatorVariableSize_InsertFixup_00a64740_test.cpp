#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_ALLOCATOR_INSERT_TREE_PASS32
#ifdef FABLE_TEST_CHUNK_REMOVE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
#endif
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32
#include "engine/CMemoryAllocatorVariableSize.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef CMemoryAllocatorVariableSize::CMemoryArea Area;
static void check(bool expression) { if (!expression) abort(); }
#ifndef FABLE_TEST_ALLOCATOR_OWNER
inline void CMemoryAllocatorBase::ConsolidateFreeAreas() { abort(); }
#endif
class Allocator : public CMemoryAllocatorVariableSize {
public:
    void checkRotations() {
        for (int attachment=0; attachment<3; ++attachment) {
            for (int middle=0; middle<2; ++middle) {
                Area nodes[4];
                memset(nodes,0,sizeof nodes);
                Area *parent=attachment?&nodes[0]:0;
                Area *lo=&nodes[1], *hi=&nodes[2], *mid=middle?&nodes[3]:0;
                Area **link=!parent?&PTreeRoot:attachment==1?&parent->PLeftChild:&parent->PRightChild;
                PTreeRoot=parent;
                *link=lo;
                lo->PParentArea=parent;
                lo->PRightChild=hi;
                hi->PParentArea=lo;
                hi->PLeftChild=mid;
                if (mid) mid->PParentArea=hi;
                RotateLeft(lo);
                check(*link==hi && hi->PParentArea==parent && hi->PLeftChild==lo);
                check(lo->PParentArea==hi && lo->PRightChild==mid && (!mid || mid->PParentArea==lo));
                RotateRight(hi);
                check(*link==lo && lo->PParentArea==parent && lo->PRightChild==hi);
                check(hi->PParentArea==lo && hi->PLeftChild==mid && (!mid || mid->PParentArea==hi));
                check(!lo->PLeftChild && !hi->PRightChild);
                PTreeRoot=0;
            }
        }
    }
    void insert(Area* p) { InsertIntoTree(PTreeRoot,p); }
    Area* root() const { return PTreeRoot; }
    void load(Area* area) { PTreeRoot=area; }
    void remove(Area* area) { RemoveFromTree(area); }
    void* Allocate(unsigned long) { abort(); }
    void Deallocate(void*) { abort(); }
    unsigned long GetAllAllocatedAreas(void**,unsigned long) { abort(); }
    unsigned long GetAllocationSize(void*) { abort(); }
    unsigned long GetAllocationSizeIncludingHeader(void*) { abort(); }
    unsigned long GetLargestFreeAreaSize() { abort(); }
    unsigned long GetTotalMemoryControlledByAllocator() { abort(); }
    unsigned long GetTotalMemoryAllocated() { abort(); }
    unsigned long GetNoFreeAreas() { abort(); }
    unsigned long GetNoAllocatedAreas() { abort(); }
    float GetFragmentation() { abort(); }
    void* GetAllocatedArea(long) { abort(); }
    unsigned long GetHeaderOverhead() { abort(); }
    void Validate() { abort(); }
};

#ifdef FABLE_TEST_CHUNK_REMOVE
class Chunk : public CMemoryAllocatorVariableSize::CMemoryAreaChunk {
public: void attach(Area* p) { InsertAreaIntoFreeList(p); }
    void detach(Area* p) { RemoveAreaFromFreeList(p); }
};
#endif

// Each shape has increasing keys in in-order traversal. Shape ranks partition by left-subtree size.
static const unsigned shapes[]={1,1,2,5,14,42,132,429,1430};
static Area* build(Area* nodes,unsigned first,unsigned count,unsigned rank,Area* parent) {
    if (!count) return 0;
    unsigned left=0;
    while (rank>=shapes[left]*shapes[count-1-left]) {
        rank-=shapes[left]*shapes[count-1-left]; ++left;
    }
    const unsigned right=count-1-left;
    Area* node=&nodes[first+left];
    node->PParentArea=parent;
    node->PLeftChild=build(nodes,first,left,rank/shapes[right],node);
    node->PRightChild=build(nodes,first+left+1,right,rank%shapes[right],node);
    return node;
}
static int blackHeight(const Area* node) {
    if (!node) return 1;
    int left=blackHeight(node->PLeftChild), right=blackHeight(node->PRightChild);
    if (left<0 || left!=right) return -1;
    if (!node->Colour && ((node->PLeftChild && !node->PLeftChild->Colour) ||
                          (node->PRightChild && !node->PRightChild->Colour))) return -1;
    return left+node->Colour;
}
static unsigned walk(Area* nodes,unsigned count,Area* node,Area* parent,int low,int high,unsigned& seen) {
    if (!node) return 0;
    int index=node-nodes;
    check(index>low && index<high && index>=0 && unsigned(index)<count);
    check(!(seen&(1U<<index)) && node->PParentArea==parent);
    seen|=1U<<index;
    return 1+walk(nodes,count,node->PLeftChild,node,low,index,seen)
            +walk(nodes,count,node->PRightChild,node,index,high,seen);
}
static unsigned trees,cases,blackDeletes,redDeletes,twoChildren;
static void exercise(unsigned count,unsigned rank,unsigned mask,unsigned first) {
    Area nodes[8];
    memset(nodes,0,sizeof(nodes));
    Area* root=build(nodes,0,count,rank,0);
    for (unsigned i=0;i<count;++i) {
        nodes[i].Colour=(mask>>i)&1;
        nodes[i].DataSize=16*(i+1); nodes[i].ID=(unsigned char)(0x41+i);
        nodes[i].PNextArea=&nodes[(i+1)%count];
        nodes[i].PPreviousArea=&nodes[(i+count-1)%count];
    }
    Allocator alloc; alloc.load(root);
#ifdef FABLE_TEST_CHUNK_REMOVE
    Chunk chunk;
    chunk.PParentAllocator=&alloc; chunk.PFirstFreeArea=nodes; chunk.PLastFreeArea=&nodes[count-1];
    chunk.FreeDataSize=8*count*(count+1); chunk.NoFreeAreas=count;
    nodes[0].PPreviousArea=0; nodes[count-1].PNextArea=0;
#endif
    unsigned remaining=(1U<<count)-1;
    for (unsigned step=0;step<count;++step) {
        unsigned key=(first+step)%count;
        Area* area=nodes+key;
        if (area->Colour) ++blackDeletes; else ++redDeletes;
        if (area->PLeftChild && area->PRightChild) ++twoChildren;
#ifdef FABLE_TEST_CHUNK_REMOVE
        chunk.detach(area);
#else
        alloc.remove(area);
#endif
        ++cases; remaining &= ~(1U<<key);
        check(!area->PLeftChild && !area->PRightChild && !area->PParentArea);
        root=alloc.root();
        check(!root || (root->Colour==1 && !root->PParentArea));
        unsigned seen=0;
        check(walk(nodes,count,root,0,-1,count,seen)==count-step-1 && seen==remaining);
        check(blackHeight(root)>=0);
#ifdef FABLE_TEST_CHUNK_REMOVE
        Area* previous=0; Area* next=chunk.PFirstFreeArea;
        long freeSize=0;
#endif
        for (unsigned j=0;j<count;++j) {
            check(nodes[j].DataSize==long(16*(j+1)) && nodes[j].ID==0x41+j);
#ifdef FABLE_TEST_CHUNK_REMOVE
            if (remaining&(1U<<j)) {
                check(next==nodes+j && next->PPreviousArea==previous);
                previous=next; freeSize+=next->DataSize; next=next->PNextArea;
            } else check(!nodes[j].PNextArea && !nodes[j].PPreviousArea);
#else
            check(nodes[j].PNextArea==&nodes[(j+1)%count]);
            check(nodes[j].PPreviousArea==&nodes[(j+count-1)%count]);
#endif
        }
#ifdef FABLE_TEST_CHUNK_REMOVE
        check(!next && chunk.PLastFreeArea==previous && chunk.FreeDataSize==freeSize &&
              chunk.NoFreeAreas==long(count-step-1) &&
              chunk.SmallestFreeAreaSize==(chunk.PFirstFreeArea?chunk.PFirstFreeArea->DataSize:0) &&
              chunk.LargestFreeAreaSize==(chunk.PLastFreeArea?chunk.PLastFreeArea->DataSize:0));
#endif
    }
}
static unsigned sequences;
static void roundTrip(const int* order, int count, int pattern) {
    Allocator allocator;
    allocator.load(0);
    Area nodes[7];
    memset(nodes,0,sizeof(nodes));
    int i;
    for (i=0;i<count;++i)
        nodes[i].DataSize = pattern==0 ? (i-3)*16 : pattern==1 ? 16 : 16*(i/2+1);
#ifdef FABLE_TEST_CHUNK_REMOVE
    Chunk chunk;
    memset(&chunk,0,sizeof(chunk));
    chunk.PParentAllocator=&allocator;
#endif
    unsigned mask=0;
    for (i=0;i<2*count;++i) {
        int key=order[i%count];
        Area* p=nodes+key;
        if (i<count) {
            mask |= 1u<<key;
#ifdef FABLE_TEST_CHUNK_REMOVE
            chunk.attach(p);
#else
            allocator.insert(p);
#endif
        } else {
            mask &= ~(1u<<key);
#ifdef FABLE_TEST_CHUNK_REMOVE
            chunk.detach(p);
#else
            allocator.remove(p);
#endif
        }
        Area* root=allocator.root();
        unsigned seen=0;
        unsigned size=walk(nodes,count,root,0,-1,count,seen);
        check(seen==mask && (!root || root->Colour==1) && blackHeight(root)>0);
        check(size==unsigned(i<count ? i+1 : 2*count-i-1));
#ifdef FABLE_TEST_CHUNK_REMOVE
        Area* previous=0;
        long sum=0;
        seen=0;
        for (Area* n=chunk.PFirstFreeArea;n;n=n->PNextArea) {
            int j=n-nodes;
            check(j>=0 && j<count && !(seen&(1u<<j)));
            check(n->PPreviousArea==previous && (!previous || previous->DataSize<=n->DataSize));
            previous=n; sum+=n->DataSize; seen|=1u<<j;
        }
        check(seen==mask && previous==chunk.PLastFreeArea && sum==chunk.FreeDataSize &&
              chunk.NoFreeAreas==long(size) &&
              chunk.LargestFreeAreaSize==(previous ? previous->DataSize : 0) &&
              chunk.SmallestFreeAreaSize==(chunk.PFirstFreeArea ? chunk.PFirstFreeArea->DataSize : 0));
#endif
    }
    ++sequences;
}
static void permutations(int* order, int length) {
    if (length)
        for (int pattern=0;pattern<3;++pattern)
            roundTrip(order,length,pattern);
    for (int i=0;i<=length && length<7;++i) {
        // Extend the permutation by inserting the new maximum at each position.
        int next[7];
        for (int k=0;k<=length;++k) next[k]=k==i ? length : order[k-(k>i)];
        permutations(next,length+1);
    }
}
int main() { permutations(0,0); check(sequences==17739); printf("%u round trips\n", sequences); Allocator allocator; allocator.checkRotations();
    Area nodes[8];
    for (unsigned count=1;count<=8;++count) {
        for (unsigned shape=0;shape<shapes[count];++shape) {
            Area* root=build(nodes,0,count,shape,0);
            for (unsigned colors=1;colors<(1U<<count);++colors) {
                for (unsigned i=0;i<count;++i) nodes[i].Colour=(colors>>i)&1;
                if (!root->Colour || blackHeight(root)<0) continue;
                ++trees;
                for (unsigned start=0;start<count;++start) exercise(count,shape,colors,start);
            }
        }
    }
    check(trees>80 && blackDeletes && redDeletes && twoChildren);
    printf("%u valid trees, %u deletions, %u black, %u red, %u two-child cases\n",
           trees,cases,blackDeletes,redDeletes,twoChildren);
    puts("00a64740_TEST PASS"); return 0;
}

#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVREGION_CONNECTIONS
#define FABLE_RETAIL_CNAVREGION_ISCONNECTED
#define FABLE_RETAIL_NAV_REGION_SEARCH_PASS32
#include "engine/CNavRegionConnection.h"
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a77780.cpp"
#endif

#ifdef TEST_INTEGRATED
extern "C" bool RegionSearchViaNavigator(CNavRegion*,CNavRegion*);
#endif
long CNavRegion::CurrentSearchID=0;
CNavRegion::CNavRegion(long mapIndex,long internalIndex) {
    RegionID=(mapIndex<<16) ^ (internalIndex&0xffff);
    MostRecentSearchID=0;
}

struct TestGraph {
    CNavRegion* nodes[4];
    int count[4];
    int edges[4][12];

    TestGraph(unsigned mask,unsigned extra){
        memset(count,0,sizeof(count));
        for(int i=0;i<4;++i) nodes[i]=new CNavRegion(1,i);
        unsigned bit=1;
        for(int left=0;left<4;++left) for(int right=left+1;right<4;++right,bit<<=1)
            if(mask&bit) connect(left,right);
        if(extra&1) connect(0,0);
        if(extra&2) {connect(3,1);connect(3,1);}
        if(extra&4) nodes[3]->RegionID=nodes[0]->RegionID;
    }

    void connect(int first,int second){
        CCountedPointer<CNavRegionConnection> pair(new CNavRegionConnection(*nodes[first],*nodes[second]));
        nodes[first]->Connections.push_back(pair);
        nodes[second]->Connections.push_back(pair);
        edges[first][count[first]++]=second;
        edges[second][count[second]++]=first;
    }

    bool expected(int start,int dest,long* stamps,long& generation){
        if(nodes[start]->RegionID==nodes[dest]->RegionID) return true;
        ++generation;
        int pending[4],head=0,tail=0;
        pending[tail++]=start;
        stamps[start]=generation;
        while(head<tail) {
            const int node=pending[head++];
            for(int index=0;index<count[node];++index){
                const int next=edges[node][index];
                if(next==dest) return true;
                if(stamps[next]!=generation){
                    stamps[next]=generation;
                    assert(tail<4);
                    pending[tail++]=next;
                }
            }
        }
        return false;
    }
    ~TestGraph(){for(int i=0;i<4;++i) delete nodes[i];}
};

int main(){
    long generation=0;
    unsigned cases=0;
    for(unsigned mask=0;mask<64;++mask) for(unsigned extra=0;extra<8;++extra){
        TestGraph graph(mask,extra);
        long stamps[4]={0,0,0,0};
        for(int start=0;start<4;++start) for(int end=0;end<4;++end){
            const bool reachable=graph.expected(start,end,stamps,generation);
#ifdef TEST_INTEGRATED
            assert(RegionSearchViaNavigator(graph.nodes[start],graph.nodes[end])==reachable);
#else
            assert(graph.nodes[start]->IsConnectedToRegion(*graph.nodes[end])==reachable);
#endif
            for(int i=0;i<4;++i) assert(graph.nodes[i]->MostRecentSearchID==stamps[i]);
            ++cases;
        }
    }
    printf("%u cases\n00a77780_TEST PASS\n",cases);
}

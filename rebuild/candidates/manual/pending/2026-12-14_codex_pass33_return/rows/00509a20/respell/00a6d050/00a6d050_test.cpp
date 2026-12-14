#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_CPAIR_TO_SINGLE_FIRST_PASS33
#include "engine/CPhysicsMesh.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
namespace std {
template<class I,class Fn> Fn __fastcall for_each(I first,I last,Fn function);
}
typedef std::pair<CCharString,C3DHelperPoint> Entry;
typedef CPairToSingleFirst<std::vector<CCharString> > Action;
static const Entry* expectedFirst;
static unsigned expectedCount,reserved,seen;
static const std::vector<CCharString>* expectedVector;
template<> inline void std::vector<CCharString>::reserve(unsigned int n) {assert(this==expectedVector && n==expectedCount);++reserved;}
namespace std {
template<> inline Action __fastcall for_each(const Entry* first,const Entry* last,Action function) {
 assert(first==expectedFirst && unsigned(last-first)==expectedCount && reserved==seen+1);
 assert(*reinterpret_cast<const void* const*>(&function)==expectedVector);++seen;return function;
}
}
int main() {
 unsigned matrix[64]={0},entries[48]={0},storage[3]={0};std::vector<CCharString>& values=*reinterpret_cast<std::vector<CCharString>*>(storage);
 expectedVector=&values;expectedFirst=reinterpret_cast<const Entry*>(entries);expectedCount=0;values.reserve(0);std::for_each(expectedFirst,expectedFirst,Action(values));assert(seen==1);seen=reserved=0;
 for(unsigned i=0;i<8192;++i) {
  expectedCount=i%8;expectedVector=&values;expectedFirst=reinterpret_cast<const Entry*>(entries+(i%3)*5);
  matrix[4]=reinterpret_cast<unsigned>(expectedFirst);matrix[5]=reinterpret_cast<unsigned>(expectedFirst+expectedCount);
  matrix[6]=reinterpret_cast<unsigned>(expectedFirst+expectedCount);
  reinterpret_cast<const CPhysicsMesh*>(matrix)->GetAllHelperPointNames(values);
  assert(seen==i+1);
 }
 puts("00a6d050_TEST PASS 8192 capacities and exact helper ranges");
}

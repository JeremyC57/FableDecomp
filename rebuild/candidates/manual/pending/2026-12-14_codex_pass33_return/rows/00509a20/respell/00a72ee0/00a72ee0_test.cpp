#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
static unsigned long copied,grew;
inline CCharString::CCharString(const CCharString& other) { *reinterpret_cast<unsigned long*>(this)=*reinterpret_cast<const unsigned long*>(&other);++copied; }
namespace std {
template<> inline void vector<CCharString>::_M_insert_overflow(CCharString* pos,const CCharString& v,const __false_type&,unsigned int n,bool is_end) {
 assert(n==1 && is_end && pos==_M_finish);++grew; _M_end_of_storage._M_data=_M_finish+1;new(_M_finish) CCharString(v);++_M_finish;
}
}
int main() {
 unsigned matrix[3]={0},data[32]={0},entry[48]={0};
 matrix[0]=matrix[1]=matrix[2]=reinterpret_cast<unsigned>(data);reinterpret_cast<std::vector<CCharString>*>(matrix)->push_back(*reinterpret_cast<const CCharString*>(entry));assert(copied==1 && grew==1);
 for(unsigned i=0;i<8192;++i) {
  unsigned n=i%8,already=(i/8)%3,room=(i/24)%9;copied=grew=0;
  memset(data,0,sizeof data);for(unsigned j=0;j<8;++j){entry[j*5]=0x100+j;data[j]=j<already?0x200+j:0;}
  matrix[0]=reinterpret_cast<unsigned>(data);matrix[1]=reinterpret_cast<unsigned>(data+already);matrix[2]=reinterpret_cast<unsigned>(data+already+room);
  std::vector<CCharString>& values=*reinterpret_cast<std::vector<CCharString>*>(matrix);const Entry* first=reinterpret_cast<const Entry*>(entry);
  Action result=std::for_each(first,first+n,Action(values));
  assert(*reinterpret_cast<const void* const*>(&result)==&values);
  assert(copied==n && grew==(n>room?n-room:0) && matrix[1]==reinterpret_cast<unsigned>(data+already+n));
  for(unsigned j=0;j<already;++j)assert(data[j]==0x200+j);
  for(unsigned j=0;j<n;++j)assert(data[already+j]==0x100+j);
 }
 puts("00a72ee0_TEST PASS 8192 pair ranges, retained names and capacity crossings");
}

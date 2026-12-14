#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
class CCharString;
namespace std {template<class T> class allocator {};template<class T,class A=allocator<T> > class vector {};}
class CPhysicsMesh {public:void GetAllHelperPointNames(std::vector<CCharString>&) const;};
class CPhysicsMeshObject {public:void GetAllHelperPointNames(std::vector<CCharString>&) const;};
static const CPhysicsMesh* meshes[8];static unsigned hit;
static std::vector<CCharString>* expected;
inline void CPhysicsMesh::GetAllHelperPointNames(std::vector<CCharString>& result) const {
    assert(this==meshes[hit%8] && &result==expected);++hit;
}
int main() {
 unsigned data[8]={0},object[16]={0};
 for(unsigned n=0;n<8;++n)meshes[n]=reinterpret_cast<CPhysicsMesh*>(data+n);
 {std::vector<CCharString> result; expected=&result; meshes[0]->GetAllHelperPointNames(result);assert(hit==1);hit=0;}
 for(unsigned i=0;i<8192;++i) {
  std::vector<CCharString> result;expected=&result;object[1]=reinterpret_cast<unsigned>(meshes[i%8]);
  reinterpret_cast<CPhysicsMeshObject*>(object)->GetAllHelperPointNames(result);
  assert(hit==i+1);
 }
 puts("00a11820_TEST PASS 8192 mesh and destination identities");
}

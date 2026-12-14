#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CPHYSICSMESH_HELPER_POSITION_PASS33
// Leaf: ?GetHelperPointPositionStatic@CPhysicsMesh@@QBE?AVC3DVector@@ABVCCharString@@J@Z
// Flags: /O2 /Oy /W3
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

#include "engine/CPhysicsMesh.h"
#include <assert.h>
#include <stdio.h>
typedef std::pair<CCharString,C3DHelperPoint> Entry;
typedef CVectorMap<CCharString,C3DHelperPoint,CCompareString<C3DHelperPoint> > PointMap;
inline bool CCharString::operator<(const CCharString& rhs) const {
    return *reinterpret_cast<const unsigned*>(this)<*reinterpret_cast<const unsigned*>(&rhs);
}
int main() {
    unsigned mesh[48]={0};
    unsigned key[1]={4}, smaller[1]={2};
    unsigned storage[9*5]={0};
    const CCharString* expectedKey=reinterpret_cast<const CCharString*>(key);
    assert(*reinterpret_cast<const CCharString*>(smaller)<*expectedKey);
    for(unsigned i=0;i<9;++i)storage[5*i]=i;
    mesh[4]=reinterpret_cast<unsigned>(storage);
    mesh[5]=mesh[6]=reinterpret_cast<unsigned>(storage+45);
    for(unsigned trial=0;trial<8192;++trial) {
        for(unsigned k=0;k<9;++k) {
            float* xyz=reinterpret_cast<float*>(storage+5*k+1);
            xyz[0]=float(int(trial%631)-279+int(k)*4);
            xyz[1]=float(int(k)*2-int(trial%13));
            xyz[2]=float(int(trial%19)-int(k));
        }
        long index=long(trial%9)-4;
        C3DVector result=reinterpret_cast<const CPhysicsMesh*>(mesh)->GetHelperPointPositionStatic(*expectedKey,index);
        unsigned slot=index+4;float* xyz=reinterpret_cast<float*>(storage+5*slot+1);
        assert(result.X==xyz[0] && result.Y==xyz[1] && result.Z==xyz[2]);
    }
    puts("00a6c9c0_TEST PASS 8192 positive and negative indexed vector-map positions");
}

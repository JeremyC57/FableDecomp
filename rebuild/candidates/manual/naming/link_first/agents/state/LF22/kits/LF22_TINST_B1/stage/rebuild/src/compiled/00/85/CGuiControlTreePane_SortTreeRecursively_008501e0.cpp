// public: __thiscall std::_List_base<struct std::pair<float, long>, class std::allocator<struct std::pair<float, long>>>::~_List_base<struct std::pair<float, long>, class std::allocator<struct std::pair
// Leaf: ??1?$_List_base@U?$pair@MJ@std@@V?$allocator@U?$pair@MJ@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008501E0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00850330 (NCameraModes::CPhysicsCollisionPointsObject::~CPhysicsCollisionPointsObject) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// Model: the caller 0x00850330's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
namespace NCameraModes {
class CPhysicsCollisionPointsObject {
public:
    CPhysicsCollisionPointsObject(long scanDensity, float startTheta, float deltaTheta, long red, long green, long blue);
    ~CPhysicsCollisionPointsObject();
    void GetPointsList();
    long GetNumberOfTests(float theta) const;
    std::list<C3DVector>                                Points;              
    std::list<std::pair<float, std::list<C3DVector> > > SmartPointList;      
    std::list<std::pair<float, long> >                  NumTestsPerTheta;    
    long                                                ScanDensity;         
    float                                               StartTheta;          
    float                                               DeltaTheta;          
    long                                                DebugGraphicsRed;    
    long                                                DebugGraphicsGreen;  
    long                                                DebugGraphicsBlue;   
};
}
template  std::_List_base<std::pair<float, long>, std::allocator<std::pair<float, long> > >::~_List_base<std::pair<float, long>, std::allocator<std::pair<float, long> > >();

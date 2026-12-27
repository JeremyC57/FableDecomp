// public: virtual void * __thiscall CEngineSceneMap::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCEngineSceneMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98560.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CEngineSceneGrid;
class CBaseClassNonCopyable {
protected:
    CBaseClassNonCopyable();
    virtual ~CBaseClassNonCopyable();             // 0x0099A300
};
class CEngineSceneMap : public CBaseClassNonCopyable {
public:
    CEngineSceneMap();
    unsigned char _pad04[0x18 - 4];
    std::vector<CCountedPointer<CEngineSceneGrid> > Grids;   // +0x18 (descriptive)
};
// forces the deleting destructor into the object; not part of the retail body
CEngineSceneMap::CEngineSceneMap() { }

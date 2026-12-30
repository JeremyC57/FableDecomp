// Leaf: ?InitialiseSecuritySweeps@CTCVillage@@AAEXXZ
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CVillageTaskSecuritySweep;
#pragma optimize("s",on)
// CTCVillage::InitialiseSecuritySweeps @ 0x00659085

typedef std::list<CCountedPointer<CVillageTaskSecuritySweep> > Sweeps;

class CTCVillage
{ public:
    char  pad00[0x10];    // +0x00
    int   m_field10;      // +0x10
    char  pad14[0x5c-0x14];  // +0x14 .. +0x5b
    Sweeps m_sweeps;      // +0x5c
    char  pad60[0xb8-0x60];  // +0x60 .. +0xb7
    float m_field_b8;     // +0xb8
    private:
    void InitialiseSecuritySweeps();
    public:
};

void CTCVillage::InitialiseSecuritySweeps()
{
    m_sweeps.clear();
    m_field10 = 0;
    m_field_b8 = 20.0f;
}
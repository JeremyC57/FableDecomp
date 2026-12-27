// Behaviour test for 0x00AF7B40, the deleting destructor of NParticleEngine::CParticle (slot 0 of its class table 0x0129F4F0): it runs the
// destructor once on the same object, and only with bit 0 of the flags it gives the memory back through the class's own operator delete.
// The object is made by the constructor in the row's object file, and the function is called through the class table that file writes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_MULASSIGN
#define FABLE_RETAIL_CPARTICLE_CTOR
#include "engine/CParticle.h"
#include <cstdio>
#include <cstdlib>
using NParticleEngine::CParticle;

static int g_dtors = 0, g_frees = 0;
static const void* g_destroyed = 0;
static const void* g_freed = 0;

CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CParticle::~CParticle() { ++g_dtors; g_destroyed = this; }
void __fastcall CParticle::operator delete(void* object) { ++g_frees; g_freed = object; }
void CParticle::Delete() { std::abort(); }

typedef void* (__fastcall *DeletingDestructor)(CParticle*, int edx, unsigned int flags);

static bool Check(unsigned int flags, int frees)
{
    CParticle* particle = ::new(std::malloc(sizeof(CParticle))) CParticle;
    DeletingDestructor destroy = (*(DeletingDestructor**)particle)[0];
    g_dtors = g_frees = 0; g_destroyed = g_freed = 0;
    void* result = destroy(particle, 0, flags);
    return result == particle && g_dtors == 1 && g_destroyed == particle && g_frees == frees && g_freed == (frees ? particle : 0);
}

int main()
{
    if (Check(0, 0) && Check(1, 1) && Check(2, 0)) { std::printf("VDD_OK\n"); return 0; }
    std::printf("VDD_FAIL d=%d f=%d\n", g_dtors, g_frees);
    return 1;
}

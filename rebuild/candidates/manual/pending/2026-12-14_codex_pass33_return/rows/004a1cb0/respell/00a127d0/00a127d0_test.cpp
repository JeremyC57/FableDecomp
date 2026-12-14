#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#include <cassert>
#include <cstdio>
#include <new>
static unsigned actualBases, deletedMeshes;
static unsigned long mesh[8], referenceBefore;
static void* table[2];
static void* active;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {
    if (active) {
        assert(active == this && !reinterpret_cast<unsigned long*>(this)[1]);
        ++actualBases;
    }
}
static void __fastcall deleteMesh(void* self, void*) {
    assert(self == mesh && mesh[1] == 0 && referenceBefore == 1);
    ++deletedMeshes;
}
static void deleteViaBase(CBaseClass* object) { delete object; }
int main() {
    CBaseClass fixture;
    table[1] = reinterpret_cast<void*>(&deleteMesh);
    mesh[0] = reinterpret_cast<unsigned long>(table);
    for (unsigned i=0; i < 8192; ++i) {
        unsigned long storage[16];
        const bool heap = (i & 1) != 0;
        const bool present = (i & 2) != 0;
        referenceBefore = 1 + ((i >> 2) % 5);
        const unsigned previous = deletedMeshes;
        CPhysicsMeshObject* object = heap ? new CPhysicsMeshObject : new(storage) CPhysicsMeshObject;
        active = object;
        mesh[1] = referenceBefore;
        reinterpret_cast<unsigned long*>(object)[1] = present ? reinterpret_cast<unsigned long>(mesh) : 0;
        if (heap) deleteViaBase(object);
        else object->CPhysicsMeshObject::~CPhysicsMeshObject();
        active = 0;
        assert(mesh[1] == referenceBefore - unsigned(present));
        assert(deletedMeshes == previous + unsigned(present && referenceBefore == 1));
        assert(actualBases == i + 1);
    }
    printf("00a127d0_TEST PASS 8192 direct and virtual scalar destructions, %u mesh deletions\n",deletedMeshes);
}

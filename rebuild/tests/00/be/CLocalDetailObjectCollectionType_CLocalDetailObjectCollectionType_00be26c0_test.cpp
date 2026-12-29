// Behaviour test for 0x00BE26C0, the copy constructor of CLocalDetailObjectCollectionType, linked with the row object: the base's default constructor
// runs on the new object (the source's base is not touched), the object gets the table of its own class, and all twenty words from +0x04 to +0x50 come
// from the source. The members of the base class CBaseClassNonCopyable (shared header) are recorders here.
#include <cstdio>

#include "engine/CBaseClassNonCopyable.h"
static int g_ctor = 0, g_dtor = 0; static const void* g_ctorThis = 0; static void* g_baseTable = 0;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_ctor; g_ctorThis = this; g_baseTable = *(void**)this; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_dtor; }

class CLocalDetailObjectCollectionType : public CBaseClassNonCopyable {
public:
    CLocalDetailObjectCollectionType(const CLocalDetailObjectCollectionType& other);      // the row
    long Words[20];                                                 // +0x04
};
inline void* operator new(unsigned int, void* p, int) { return p; }

int main()
{
    static long from[22], to[22];
    for (int i = 0; i < 22; ++i) { from[i] = 1000 + i; to[i] = -1; }
    void* made = new (to, 0) CLocalDetailObjectCollectionType(*(const CLocalDetailObjectCollectionType*)from);
    bool ok = made == to && g_ctor == 1 && g_ctorThis == to && g_dtor == 0 && (void*)to[0] != g_baseTable && to[0] != -1 && to[0] != 1000 && to[21] == -1;
    for (int i = 1; i <= 20; ++i) ok = ok && to[i] == 1000 + i;
    for (int i = 0; i < 22; ++i) ok = ok && from[i] == 1000 + i;
    printf(ok ? "00be26c0_TEST PASS\n" : "00be26c0_TEST FAIL\n");
    return ok ? 0 : 1;
}

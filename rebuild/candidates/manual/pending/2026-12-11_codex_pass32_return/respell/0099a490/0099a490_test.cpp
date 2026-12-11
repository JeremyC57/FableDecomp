#include <stdio.h>
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CInitBaseClass.h"

unsigned long GNoInitClassesInitialised;
#ifdef FABLE_TEST_LINK_SUBJECT
#include <new>
#include <string.h>

// Import the subject object's actual retail-shaped vtable. The fixture supplies
// the 8-byte input image and the four possible combinations of Valid and flags.
extern "C" void* const candidateTable[];
#pragma comment(linker, "/alternatename:_candidateTable=??_7CInitBaseClass@@6B@")
void CInitBaseClass::Validate() const {}

struct DestructorCall {
    void* Destroy(unsigned int flags);
};
#pragma comment(linker, "/alternatename:?Destroy@DestructorCall@@QAEPAXI@Z=??_GCInitBaseClass@@UAEPAXI@Z")

int main()
{
    GNoInitClassesInitialised = 7;
    for (unsigned int flags=0; flags<2; ++flags) {
        for (unsigned char valid=0; valid<2; ++valid) {
            unsigned char* input = static_cast<unsigned char*>(::operator new(sizeof(CInitBaseClass)));
            void* const* table = candidateTable;
            memcpy(input, &table, sizeof(table));
            input[4]=valid;
            const unsigned long expected = GNoInitClassesInitialised - valid;
            if (reinterpret_cast<DestructorCall*>(input)->Destroy(flags)!=input) return 1;
            if (GNoInitClassesInitialised!=expected) return 2;
            if (!flags) {
                if (input[4]) return 3;
                ::operator delete(input);
            }
        }
    }
    puts("0099a490_TEST PASS");
    return 0;
}
#else
static bool constructValid;
CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
CInitBaseClass::CInitBaseClass() : Valid(constructValid) {}
void CInitBaseClass::Validate() const {}

#ifndef FABLE_TEST_LINK_SUBJECT
inline void CInitBaseClass::Uninitialise()
{
    if (Valid == true) {
        --GNoInitClassesInitialised;
        Valid = false;
    }
}
CInitBaseClass::~CInitBaseClass()
{
    Uninitialise();
}
#endif

int main()
{
    GNoInitClassesInitialised = 7;
    constructValid = false;
    { CInitBaseClass object; }
    if (GNoInitClassesInitialised != 7)
        return 1;
    constructValid = true;
    { CInitBaseClass object; }
    if (GNoInitClassesInitialised != 6)
        return 1;
    constructValid = true;
    CBaseClass* valid = new CInitBaseClass;
    delete valid;
    if (GNoInitClassesInitialised != 5) return 2;
    constructValid = false;
    CBaseClass* invalid = new CInitBaseClass;
    delete invalid;
    if (GNoInitClassesInitialised != 5) return 3;
    puts("0099a490_TEST PASS");
    return 0;
}

#endif

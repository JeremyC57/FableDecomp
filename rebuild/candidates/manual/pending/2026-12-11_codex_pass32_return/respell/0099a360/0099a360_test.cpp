#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#include "engine/CInitBaseClass.h"
unsigned long GNoInitClassesInitialised;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CInitBaseClass::CInitBaseClass() : Valid(false) {}
CInitBaseClass::~CInitBaseClass() {}
#ifndef FABLE_TEST_LINK_SUBJECT
void CInitBaseClass::Uninitialise() {
    if (Valid == true) { --GNoInitClassesInitialised; Valid = false; }
}
#endif
struct Probe : CInitBaseClass {
    void run() { Uninitialise(); }
};
int main() {
    Probe object;
    unsigned char *flag = reinterpret_cast<unsigned char*>(&object) + 4;
    GNoInitClassesInitialised = 5;
    *flag = 1;
    object.run();
    if (*flag != 0 || GNoInitClassesInitialised != 4) return 1;
    object.run();
    if (*flag != 0 || GNoInitClassesInitialised != 4) return 2;
    *flag = 2;
    object.run();
    if (*flag != 2 || GNoInitClassesInitialised != 4) return 3;
    *flag = 0;
    puts("0099a360_TEST PASS");
    return 0;
}

#ifndef FABLE_STLPORT_VECTOR_CWIDESTRING_DTOR_H
#define FABLE_STLPORT_VECTOR_CWIDESTRING_DTOR_H
// Fidelity: scaffolding, not retail. std::vector<CWideString>::~vector() is declared here and has no body: its home is 0x00412130 in Fable.exe, which is speed
// code. A template member takes the optimize setting of its unit, so a unit under optimize("s") that makes its own copy gives other bytes than the home.
// Include it last, in such a unit only; the calls then go to the home and the object holds no copy.
#include "stlport/fable_containers.h"
#include "fable_string.h"
namespace std { template<> vector<CWideString>::~vector(); }      // 0x00412130
#endif

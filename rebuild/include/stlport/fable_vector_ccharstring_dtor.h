#ifndef FABLE_STLPORT_VECTOR_CCHARSTRING_DTOR_H
#define FABLE_STLPORT_VECTOR_CCHARSTRING_DTOR_H
// Fidelity: scaffolding, not retail. std::vector<CCharString>::~vector() is declared here and has no body: its home is 0x00414EA0 in Fable.exe, which is speed
// code. A template member takes the optimize setting of its unit, so a unit under optimize("s") that makes its own copy gives other bytes than the home.
// Include it last, in such a unit only; the calls then go to the home and the object holds no copy (twin of fable_vector_cwidestring_dtor.h).
#include "stlport/fable_containers.h"
#include "../fable_string.h"
namespace std { template<> vector<CCharString>::~vector(); }      // 0x00414EA0
#endif

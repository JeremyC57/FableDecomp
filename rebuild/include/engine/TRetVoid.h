#ifndef FABLE_ENGINE_TRETVOID_H
#define FABLE_ENGINE_TRETVOID_H
#include "rebuild_abi.h"
// Layout: FableWin TPI fa51 proves the original empty class, sizeof 1.
// Original script_language.hpp:23 has the public void Return() member.
// The 11-byte debug body has only this; retail generated-script returns have no helper operation.
class TRetVoid {
public:
#ifdef FABLE_RETAIL_HAUNTED_RETURN_OWNER_PASS31
    void Return();
#else
    void Return() { }
#endif
};
FABLE_STATIC_ASSERT_AT(11,sizeof(TRetVoid)==1);
#endif

#if defined(FABLE_RETAIL_HAUNTED_RETURN_DEFINITION_PASS31) && !defined(FABLE_RETAIL_HAUNTED_RETURN_DEFINED_PASS31)
#define FABLE_RETAIL_HAUNTED_RETURN_DEFINED_PASS31
inline void TRetVoid::Return() {}
#endif

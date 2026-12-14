// Leaf: ?erase@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEPAVCScriptThing@@PAV3@0@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the range erase calls the original 008AC2A0 random-access copy.
// The copy expands the complete counted assignment as in its standalone owner.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"

inline CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    PImp = other.PImp;
    return *this;
}
namespace std {
template vector<CScriptThing>::iterator vector<CScriptThing>::erase(
    vector<CScriptThing>::iterator, vector<CScriptThing>::iterator);
}

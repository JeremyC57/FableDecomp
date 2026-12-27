// public: virtual void * __thiscall CCreatureAction_PlayerInteractionViewQuests::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCCreatureAction_PlayerInteractionViewQuests@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EB540.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCreatureActionBase {
public:
    CCreatureActionBase();
    unsigned char _pad04[0xa4];
    virtual ~CCreatureActionBase();                      // 0x00693EF0
};
class CCreatureAction_PlayerInteractionViewQuests : public CCreatureActionBase {
public:
    CBaseIntelligentPointer Target;                      // +0xa8 (name descriptive)
};

void* MakeOne_007eb540() { return new CCreatureAction_PlayerInteractionViewQuests; }   // forces the vtable and with it the deleting destructor; not part of the retail body

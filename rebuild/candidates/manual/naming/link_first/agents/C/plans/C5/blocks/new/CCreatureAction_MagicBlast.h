// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CCREATUREACTION_MAGICBLAST
#ifndef FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
#define FABLE_ENGINE_CCREATUREACTION_MAGICBLAST_H
#include "rebuild_abi.h"
class CCreatureActionBase;
#ifndef FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_BASE_OBJECT
#endif
#ifndef FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#endif
#include "engine/CCreatureActionBase.h"
class CCreatureAction_MagicBlast : public CCreatureActionBase {
public:
    virtual void PerformAction();                                                                                            // slot 3 0x00842FD0
    virtual CCreatureActionBase* Clone() const;                                                                              // slot 11 0x009826A0
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x8];
};
#endif
#endif

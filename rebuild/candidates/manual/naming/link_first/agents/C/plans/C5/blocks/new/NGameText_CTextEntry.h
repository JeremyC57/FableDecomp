// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_NGAMETEXT_CTEXTENTRY
#ifndef FABLE_ENGINE_NGAMETEXT_CTEXTENTRY_H
#define FABLE_ENGINE_NGAMETEXT_CTEXTENTRY_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CResource.h"
namespace NGameText {
class CTextEntry : public CResource {
public:
    virtual bool UnloadResource();                                                                                           // slot 2 0x009C7E00
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x40];
};
}
#endif
#endif

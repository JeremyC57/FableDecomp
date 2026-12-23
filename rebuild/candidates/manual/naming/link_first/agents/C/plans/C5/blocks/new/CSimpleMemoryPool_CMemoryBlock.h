// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CSIMPLEMEMORYPOOL_CMEMORYBLOCK
#ifndef FABLE_ENGINE_CSIMPLEMEMORYPOOL_CMEMORYBLOCK_H
#define FABLE_ENGINE_CSIMPLEMEMORYPOOL_CMEMORYBLOCK_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CIVCountedPointeeBase.h"
class CSimpleMemoryPool { public:
class CMemoryBlock : public CIVCountedPointeeBase {
public:
    virtual ~CMemoryBlock();                                                                                                 // slot 0 0x00A5C9B0
public:   // members: PDB layout (debug sizes; check container members against retail)
    unsigned char            BlockData[0x4];        // +0x08 uchar *
    bool                     OwnsData;        // +0x0c
    unsigned long            BlockSize;        // +0x10
    unsigned char            NextBlock[0x4];        // +0x14 CMemoryBlock *
}; };
#endif
#endif

#ifndef FABLE_LIBPK_CASYNCFILEREADER_H
#define FABLE_LIBPK_CASYNCFILEREADER_H
// The reader behind the bank files of libpk, .\PKCFile.cpp (that text stands in the messages of ReadRemote). Descriptive names: no PDB, no RTTI.
#include "libpk/IUserCallback.h"
struct CAsyncFileReader {
    virtual void v00();
    virtual bool ReadBlocks(unsigned long block, unsigned long blocks, unsigned long size, void* dest, unsigned long context, IUserCallback* callback);   // slot 1
    virtual unsigned long GetBlockSize();                                    // slot 2
    bool ReadRemote(unsigned long offset, unsigned long size, void* dest, unsigned long context, IUserCallback* callback);   // 0x00C3BF30
};
#endif // FABLE_LIBPK_CASYNCFILEREADER_H

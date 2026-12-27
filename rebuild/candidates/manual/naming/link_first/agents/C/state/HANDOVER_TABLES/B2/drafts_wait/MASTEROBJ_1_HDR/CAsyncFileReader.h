#ifndef FABLE_LIBPK_CASYNCFILEREADER_H
#define FABLE_LIBPK_CASYNCFILEREADER_H
// The asynchronous reader behind the bank files of libpk. Descriptive names: no PDB, no RTTI. The original class name is open: ReadRemote reports from
// ".\PKCFile.cpp", the callback that waits for it in 0x00C32060 from "libpk\PKCASyncFileReader.h".
#include "libpk/IUserCallback.h"
struct CAsyncFileReader {
    virtual bool GetSize(unsigned long* size);                               // slot 0: 0x00C31F60 and 0x00C4B300 call it before they read
    virtual bool ReadBlocks(unsigned long block, unsigned long blocks, unsigned long size, void* dest, unsigned long context, IUserCallback* callback);   // slot 1
    virtual unsigned long GetBlockSize();                                    // slot 2
    bool ReadRemote(unsigned long offset, unsigned long size, void* dest, unsigned long context, IUserCallback* callback);   // 0x00C3BF30
};
#endif // FABLE_LIBPK_CASYNCFILEREADER_H

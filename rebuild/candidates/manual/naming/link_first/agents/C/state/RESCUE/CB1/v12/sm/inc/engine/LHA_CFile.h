#ifndef FABLE_ENGINE_LHA_CFILE_H
#define FABLE_ENGINE_LHA_CFILE_H
// LHA::CFile, LHA::CFile::CCallback and LHA::CFileManager, the file interfaces of the audio library. Ego_r.pdb and FableWin.pdb: the three classes have size 4 with
// exactly these virtual functions in this order. Fable.exe has no table of its own for LHA::CFileManager (its destructor is not virtual and
// no store of such a table exists), so the interface carries novtable.
#include "rebuild_abi.h"
namespace LHA {
class CFile {
public:
    class CCallback {
    public:
        virtual void Callback(bool success, void* userData) = 0;
    };
    virtual bool GetLength(unsigned int* length) = 0;                                                  // slot 0
    virtual bool BlockRead(unsigned int block, unsigned int blockCount, unsigned int reserved, void* buffer, void* userData,
                           CCallback* callback) = 0;                                                   // slot 1
    virtual unsigned int GetBlockSize() = 0;                                                           // slot 2
    virtual void DeleteMe() = 0;                                                                       // slot 3
    virtual ~CFile() { }                                                                               // slot 4
};
class __declspec(novtable) CFileManager {
public:
    virtual CFile* CreateFileObject(const unsigned short* fileName) = 0;                               // slot 0
};
}
#endif

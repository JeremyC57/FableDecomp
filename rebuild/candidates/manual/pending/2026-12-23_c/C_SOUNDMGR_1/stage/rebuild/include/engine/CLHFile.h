#ifndef FABLE_ENGINE_CLHFILE_H
#define FABLE_ENGINE_CLHFILE_H
// CLHFile: the game's file object for the audio library, 0x14 bytes, class table 0x0129F094 (RTTI .?AVCLHFile@@ : LHA::CFile), five slots. The
// class is in no PDB; the slots are those of LHA::CFile (engine/LHA_CFile.h, Ego_r.pdb and FableWin.pdb). Member names are descriptive.
#include "engine/CCountedPointer.h"
#include "engine/LHA_CFile.h"
class CLHFileManager;
class CThreadedFile;
class CLHFile : public LHA::CFile {
public:
    CLHFile(CLHFileManager* manager, const char* fileName);                                            // 0x00ADD380
    CLHFile(CLHFileManager* manager, const unsigned short* fileName);                                  // 0x00ADD4A0
    virtual bool GetLength(unsigned int* length);                                                      // slot 0 0x00ADD160
    virtual bool BlockRead(unsigned int block, unsigned int blockCount, unsigned int reserved, void* buffer, void* userData,
                           CCallback* callback);                                                       // slot 1 0x00ADD240
    virtual unsigned int GetBlockSize();                                                               // slot 2 0x00ADD190
    virtual void DeleteMe();                                                                           // slot 3 0x00ADD330
    virtual ~CLHFile();                                                                                // slot 4 ??_G 0x00ADD5F0, destructor 0x00ADD1F0
private:
    CCountedPointer<CThreadedFile> File;                                                               // +0x04
    unsigned long Unknown0C;                                                                           // +0x0C set to 0, no reader found
    bool IsWMA;                                                                                        // +0x10 the file name ends in .WMA
};
#endif

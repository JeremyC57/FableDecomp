#ifndef FABLE_ENGINE_CLHFILEMANAGER_H
#define FABLE_ENGINE_CLHFILEMANAGER_H
// CLHFileManager: the game's file manager for the audio library, class table 0x0129D2B4 (RTTI .?AVCLHFileManager@@ : LHA::CFileManager), two
// slots. Slot 0 is the interface's CreateFileObject (engine/LHA_CFile.h). Slot 1 is the class's own: the same function for a narrow file name
// (0x00AAB7A0 calls the narrow constructor of CLHFile); no PDB lists it, so it has the name of slot 0 (best evidence, descriptive_names.tsv).
#include "engine/CLHFile.h"
class CLHFileManager : public LHA::CFileManager {
public:
    CLHFileManager() { }
    virtual LHA::CFile* CreateFileObject(const unsigned short* fileName);                              // slot 0 0x00AAB7D0
    virtual LHA::CFile* CreateFileObject(const char* fileName);                                        // slot 1 0x00AAB7A0
};
#endif

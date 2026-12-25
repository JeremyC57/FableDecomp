// CForwardingAudioFile.h: a file manager that hands every call to another one, and the files it opens (0x00C1B8B0 wraps each file).
// libpk has no PDB or RTTI: descriptive names. Tables: the manager 0x012B3224, the file 0x012B4F60 (base table 0x012B4F38, CAudioFile).
#ifndef FABLE_LIBPK_CFORWARDINGAUDIOFILE_H
#define FABLE_LIBPK_CFORWARDINGAUDIOFILE_H
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23           // libpk/PKCFileManager.h
#endif
#include "libpk/PKCFileManager.h"
class CForwardingFileManager;
class CForwardingAudioFile : public CAudioFile {
public:
    CForwardingAudioFile(CForwardingFileManager* owner, CAudioFile* file);                                   // 0x00C330A0
    virtual bool GetSize(unsigned long* size);                                                               // slot 0: 0x00C33070
    virtual bool Read(unsigned long count, long unused, void* a, void* b, void* c, void* d);                 // slot 1: 0x00C33080
    virtual unsigned long GetUnitSize();                                                                     // slot 2: 0x00C33090
    virtual void Close();                                                                                    // slot 3: 0x00C33050
    virtual ~CForwardingAudioFile();                                                                         // slot 4: 0x00C330C0
    CAudioFile* m_pFile;                             // +0x04
    CForwardingFileManager* m_pOwner;                // +0x08
};
class CForwardingFileManager : public PKCFileManager {
public:
    CForwardingFileManager(PKCFileManager* files);   // 0x00C1B950
    virtual CAudioFile* Open(const unsigned short* name);   // slot 0: 0x00C1B8B0
    virtual ~CForwardingFileManager();               // slot 1: 0x00C1B970
    PKCFileManager* m_pFiles;                        // +0x04
    void ReleaseFileObject(CAudioFile* file);        // 0x00C1B930
};
#endif

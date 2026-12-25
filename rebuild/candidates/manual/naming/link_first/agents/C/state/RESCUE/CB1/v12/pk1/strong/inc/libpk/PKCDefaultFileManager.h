#ifndef FABLE_LIBPK_PKCDEFAULTFILEMANAGER_H
#define FABLE_LIBPK_PKCDEFAULTFILEMANAGER_H
class CAudioFile;
// Real library class: native trace PKCDefaultFileManager.cpp and factory00C1ABB0.
// External declarations only; no manager fields or complete size are asserted.
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#include "libpk/PKCFileManager.h"
class PKCDefaultFileManager : public PKCFileManager {   // class table 0x012B30E4: slot 0 Open, slot 1 the deleting destructor
public:
    virtual CAudioFile* Open(const unsigned short* name);              // slot 0: 0x00C1ABB0
    virtual ~PKCDefaultFileManager();
private:
    unsigned char _pad04[0x80];                     // members not modelled here
    unsigned long m_unitSize;                        // +0x84
public:
#else
class PKCDefaultFileManager {
public:
#endif
#if defined(FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS) || defined(FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS)
    bool OpenFile(const unsigned short* name, unsigned long* key);     // 0x00C1A510
    bool GetFileSize(unsigned long key, unsigned long* size);          // 0x00C1A070
    bool QueueRead(unsigned long key, unsigned long size, void* a, void* b, void* c, void* d);   // 0x00C1A110
    unsigned long GetUnitSize();                     // 0x00C19F90
#endif
    bool ReleaseFile(unsigned long key); // native00C1A870; existing landed method name.
    void ReleaseFileObject(CAudioFile* file); // native00C19FA0; descriptive member name.
};
#endif

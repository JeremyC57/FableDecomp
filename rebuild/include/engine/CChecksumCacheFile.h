#ifndef FABLE_ENGINE_CCHECKSUMCACHEFILE_H
#define FABLE_ENGINE_CCHECKSUMCACHEFILE_H
#ifdef FABLE_RETAIL_CBANKFILE_UPDATE_PASS27

#include "fable_string.h"
#include "engine/CDateAndTime.h"
#include "stlport/fable_map.h"

class CChecksumCacheFile {
public:
    CChecksumCacheFile(long buffer_size);
    ~CChecksumCacheFile();
    void Open(const CWideString& path);
    void Close();
    unsigned long GetChecksum(const CWideString& path);
private:
#ifdef FABLE_RETAIL_CHECKSUM_ENTRY_PASS33
    friend struct CChecksumEntryAccess;
#endif
#ifdef FABLE_RETAIL_CCHECKSUMCACHEFILE_SAVE_ONE
    bool IsOpen() const { return Filename.GetLength() != 0; }
    void Save();                                                         // 0x00A60A60
#endif
    struct CEntry {
#ifdef FABLE_RETAIL_CHECKSUM_ENTRY_CTOR_DECL_PASS33
        CEntry();
#endif
        CDateAndTime TimeStamp;
        unsigned long Checksum;
    };
    CWideString Filename;
    std::map<CWideString, CEntry> Entries;
    long BufferSize;
    bool NeedsSaving;
};

FABLE_STATIC_ASSERT_AT(27, sizeof(CChecksumCacheFile) == 0x18);
#endif
#endif

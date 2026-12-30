#pragma once

#include <stddef.h>

#include "rebuild_abi.h"

class CWideString;
#ifdef FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY
#include "engine/EThreadedFilePriority.h"
#endif

#ifdef FABLE_RETAIL_CTHREADEDFILE
#ifdef FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#include "fable_string.h"
// Descriptive: THREADED_FILE_DEVICE_COUNT denotes the two device queues.
enum EThreadedFileDeviceID { THREADED_FILE_DEVICE_HARD_DISK, THREADED_FILE_DEVICE_DVD, THREADED_FILE_DEVICE_COUNT };
#endif
// Retail opt-in (chunk 775, row 0x009A8840): Ego_r.pdb CThreadedFile (0x1C bytes, not polymorphic: DeviceID +0x04 follows an
// opaque first word), FableWin.pdb ??0CThreadedFile@@QAE@XZ (0x0098DFD0) and ?Open@CThreadedFile@@QAE_NABVCWideString@@_N@Z
// (0x0098E1E0). No CCountedPointer<CThreadedFile> specialization here: engine/CCountedPointer.h owns the template.
class CThreadedFile
{
public:
#ifdef FABLE_RETAIL_BANK_WAIT_PASS33
    void WaitForObjectToFinish(unsigned long uid);
private:
    static class CThreadedFileManager Manager;
public:
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_GETMANAGER
    // Opt-in (kit E4_VARS_2, row 0x00401B80): the private static ?Manager@CThreadedFile@@0VCThreadedFileManager@@A (0x013BC870) and
    // FableWin.pdb's public accessor ?GetManager@CThreadedFile@@SIPAVCThreadedFileManager@@XZ, expanded in retail. No layout change.
#ifndef FABLE_RETAIL_BANK_WAIT_PASS33
private:
    static class CThreadedFileManager Manager;
public:
#endif
    static class CThreadedFileManager* __fastcall GetManager() { return &Manager; }
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY
    // K5 opt-in (row 0x0098F0E0 and its caller 0x009D5630): Ego_r.pdb + FableWin.pdb ?SetObjectPriority@CThreadedFile@@QAEXKW4EThreadedFilePriority@@@Z.
    // Declaration only; define it before the first include, with FABLE_RETAIL_CTHREADEDFILE.
    void SetObjectPriority(unsigned long uid, EThreadedFilePriority priority);   // 0x0098F0E0
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_ADDOBJECT_DECL
    // Opt-in (row 0x009D5A90): all three PDBs ?AddObject@CThreadedFile@@QAEKABVCThreadedFileObjectDesc@@@Z. Declaration only, no layout change.
    unsigned long AddObject(const class CThreadedFileObjectDesc& desc);  // 0x0098F350
#endif
    CThreadedFile();                                                    // 0x0098DFD0
    bool Open(const CWideString& filename, bool noCaching);             // 0x0098E1E0
#ifdef FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#ifdef FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
    // FableWin lib_threaded_file.obj calls this accessor before indexing DeviceQueue.
    EThreadedFileDeviceID PeekDeviceID() const { return DeviceID; }
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
    unsigned long PeekPhysicalSortKey() const { return PhysicalSortKey; }
#endif
#ifdef FABLE_RETAIL_CTHREADEDFILE_ISOPEN_GETLENGTH   // opt-in (kit C_SOUNDMGR_1): two inline functions of the class record in FableWin.pdb
    bool IsOpen() { return OpenFlag; }
    long GetLength() { return Length; }
#endif
    bool IsOpenForWrite() const { return OpenedForWrite; }
private:
    friend class CThreadedFileManager;
    unsigned char Padding[4];
    EThreadedFileDeviceID DeviceID;
    void* FileHandle;
    CWideString Filename;
    unsigned long Length;
    unsigned long PhysicalSortKey;
    bool OpenedForWrite;
    bool OpenFlag;
#else
    unsigned char _data[0x1C];
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CThreadedFile) == 0x1C);
#else
class CThreadedFile
{
public:
    CThreadedFile();
    bool Open(const CWideString& name, bool noCaching);

    fable_u32 vtable_;
    fable_u32 deviceId_;
    void* fileHandle_;
    void* filenameStorage_;
    fable_u32 length_;
    fable_u32 physicalSortKey_;
    bool openedForWrite_;
    bool openFlag_;
    fable_u8 padding1A_[2];
};

FABLE_STATIC_ASSERT_AT(39, sizeof(CThreadedFile) == 0x1C);
FABLE_STATIC_ASSERT_AT(40, offsetof(CThreadedFile, fileHandle_) == 0x08);
FABLE_STATIC_ASSERT_AT(41, offsetof(CThreadedFile, filenameStorage_) == 0x0C);
FABLE_STATIC_ASSERT_AT(42, offsetof(CThreadedFile, openedForWrite_) == 0x18);

template<typename T>
class CCountedPointer;

template<>
class CCountedPointer<CThreadedFile>
{
public:
    void Reset(CThreadedFile* data);

    CThreadedFile* data_;
    void* control_;
};

FABLE_STATIC_ASSERT_AT(57, sizeof(CCountedPointer<CThreadedFile>) == 0x08);
#endif // FABLE_RETAIL_CTHREADEDFILE

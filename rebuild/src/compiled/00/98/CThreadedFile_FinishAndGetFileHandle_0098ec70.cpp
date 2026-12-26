// Leaf: ?FinishAndGetFileHandle@CThreadedFile@@QAEPAXXZ
// CThreadedFile::FinishAndGetFileHandle  @ 0x0098ec70
// __fastcall, returns void* (the file handle stored at this+8)

class CThreadedFile;

class CThreadedFileManager
{ public:
    void CloseAllStreamsForFile(CThreadedFile* f);   // NF296: PDB name, was RemovePending
};

// Global manager instance at 0x13bc870

class CThreadedFile
{
private:
    static CThreadedFileManager Manager;           // 0x013BC870
public:
    int   field_0;   // +0
    int   DeviceID;   // +4
    void* handle;    // +8

    void* FinishAndGetFileHandle();
};

void* CThreadedFile::FinishAndGetFileHandle()
{
    if (this->handle != (void*)-1)
    {
        Manager.CloseAllStreamsForFile(this);
    }
    return this->handle;
}
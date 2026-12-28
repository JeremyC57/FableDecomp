// CThreadedFile::CThreadedFile() -- default-construct a threaded file: no handle, empty name, not open
// Leaf: ??0CThreadedFile
// Retail: Fable.exe @ 0x0098DFD0, 41 bytes. CBaseClassNonCopyable base ctor (0x0099A2F0), CThreadedFile vtable 0x0129A158 (RTTI),
// CWideString default ctor (0x0099AED0) for Filename at +0x0C, then the two flags (+0x18, +0x19, one `xor al,al`)
// and FileHandle = INVALID_HANDLE_VALUE (+0x08) last -- the flags are mem-initialisers, the handle is assigned in
// the body. DeviceID (+4), Length (+0x10) and PhysicalSortKey (+0x14) are left unset. Layout from Ego_r.pdb
// (sizeof 0x1C); no engine header exists. The catalog label NPlayerGui::CMultiStatBar::CMultiStatBar is propagated.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);   // IAT 0x0143FE30
class CThreadedFile;
class CThreadedFileManager { public:
    void CloseAllStreamsForFile(CThreadedFile* file);          // 0x0098E7D0
};
class CBaseClassNonCopyable {
protected:
    CBaseClassNonCopyable();                                   // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();
};
class CWideString {
public:
    CWideString();                             // 0x0099AED0
    ~CWideString();
private:
    unsigned short* m_pData;
};
enum EThreadedFileDeviceID { THREADED_FILE_DEVICE_DEFAULT };
class CThreadedFile : public CBaseClassNonCopyable {
private:
    static CThreadedFileManager Manager;                       // 0x013BC870
public:
    CThreadedFile();
    void Close()                             // out-of-line copy 0x0098EC40
    {
        if (FileHandle != (void*)-1) {
            Manager.CloseAllStreamsForFile(this);
            CloseHandle(FileHandle);
            FileHandle = (void*)-1;
            OpenFlag = false;
            OpenedForWrite = false;
        }
    }
    virtual ~CThreadedFile() { Close(); }                      // expanded in ??_G 0x00991450
    EThreadedFileDeviceID DeviceID;            // +0x04
    void*                 FileHandle;          // +0x08
    CWideString           Filename;            // +0x0C
    unsigned long         Length;              // +0x10
    unsigned long         PhysicalSortKey;     // +0x14
    bool                  OpenedForWrite;      // +0x18
    bool                  OpenFlag;            // +0x19
};
namespace {
// Fidelity: scaffolding, not retail; VC7.1 expands the destructor in ??_G (0x00991450) only when the unit also uses it directly.
template <class T> void DestroyDirectly(T* object) { object->T::~T(); }
template void DestroyDirectly<CThreadedFile>(CThreadedFile*);
}

CThreadedFile::CThreadedFile()
    : OpenedForWrite(false), OpenFlag(false)
{
    FileHandle = (void*)-1;                    // INVALID_HANDLE_VALUE
}

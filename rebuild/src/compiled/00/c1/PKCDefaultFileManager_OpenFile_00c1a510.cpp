// PKCDefaultFileManager::OpenFile(const wchar16* fileName, unsigned long* key) -- under the manager's lock: trace and fail when the file does not exist (line 101) or CreateFile fails (line 116); otherwise record the Win32 handle in a new open-file record with one reference, hand out the next file key through `key` and insert the record into the open-file map (tracing and breaking on an allocation or insert failure, lines 122 and 132); true when opened
// Leaf: ?OpenFile@PKCDefaultFileManager@@QAE_NPBGPAK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1A510, 850 bytes, thiscall `ret 8`, EH-framed (the lock, the four trace strings).
// Identity (class proven, method name descriptive; libpk has no PDB or RTTI): the traces name ".\PKCDefaultFileManager.cpp"
//   (lines 101, 116, 122, 132); the members are the landed CloseFile 0x00C1A370's (critical section +4, open-file map +0x20,
//   the open-file record {Win32 handle, reference count}) plus the next file key +0x80. Only caller: the landed
//   CreateFromFile 0x00C1ABB0 (`Resolve(name, &name)`: the key overwrites the name argument).
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0, KERNEL32 GetFileAttributesW / GetLastError / CreateFileW (IAT
//   0x0143FDBC / 0x0143FD58 / 0x0143FE2C), operator new 0x00BFEA1A (8 bytes), PKCTRRedblackMap::Insert 0x00C1B720 (its body is in this file),
//   the libpk trace stream (CString operator<< text 0x00C0DEC0 / long 0x00C0DF00 / unsigned int 0x00C0DEF0 / pointer
//   0x00C0DF20 -- the wide file name streams as a pointer -- ~CString 0x00C0BA40, _afxPchNil 0x0139C900,
//   g_pfnAssertHook 0x0143BB2C) and CDebugBreak 0x00C16750.
// Shape: the GetLastError argument of each trace chain is evaluated before the chain (right-to-left argument order);
//   `*key = m_nextKey; ++m_nextKey;` re-reads the counter after the store through `key`.
//   The record pointer itself is the map value: `Insert(key, (void* const*)&file)` with Insert's body in this file
//   (it only reads through the pointer, and VC7.1 calls it) keeps `file` in edi and stores it to its home slot
//   right after `new`, as retail. A separate `void* value = file;` copy gives retail's code with esi/edi swapped (c2
//   priority: file 55 over this 51), and Insert declared only keeps `file` in memory (861v850).
typedef unsigned short wchar16;
#define FABLE_RETAIL_PKCMAILBOX_TEMPLATE
#include "libpk/PKCProtectionInstance.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar16* fileName);   // 0x0143FDBC
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();                               // 0x0143FD58
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar16* name, unsigned long access, unsigned long share,
                                                             void* security, unsigned long disposition, unsigned long attributes,
                                                             void* templateFile);                    // 0x0143FE2C
void* __cdecl operator new(unsigned int size);                                                         // 0x00BFEA1A

#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_APPEND_UNSIGNED
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23        // with the next line: the text of a pointer, 0x00C0DF20
#define FABLE_RETAIL_CSTRING_APPEND_POINTER
#include "engine/CString.h"

#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#include "libpk/PKCDefaultFileManager.h"

// Insert 0x00C1B720 has its one body here; its row includes this file.
long PKCTRRedblackMap::Insert(const unsigned long* key, void* const* value)
{
    PKCTRRedblackMapNode* parent = 0;
    PKCTRRedblackMapNode* current = Root;
    while (current != &Sentinel) {
        if (*key == current->Key)
            return 2;
        parent = current;
        if (*key < current->Key)
            current = current->Left;
        else
            current = current->Right;
    }
    PKCTRRedblackMapNode* x = (PKCTRRedblackMapNode*)PAllocator->Allocate();
    if (x == 0)
        return 1;
    x->Parent = parent;
    x->Left = &Sentinel;
    x->Right = &Sentinel;
    x->Colour = PKCTR_RED;
    x->Key = *key;
    x->Value = *value;
    if (parent) {
        if (*key < parent->Key)
            parent->Left = x;
        else
            parent->Right = x;
    } else {
        Root = x;
    }
    InsertFixup(x);
    LastFound = 0;
    return 0;
}
bool PKCDefaultFileManager::OpenFile(const wchar16* fileName, unsigned long* key)
{
    PKCProtectionInstance lock(&m_lock);
    if (GetFileAttributesW(fileName) == (unsigned long)-1) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 101L << ") : " << "GetFileAttributes for file '" << (const void*)fileName
          << "' failed: " << (unsigned int)GetLastError() << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return false;
    }
    void* handle = CreateFileW(fileName, 0x80000000, 3, 0, 4, 0, 0);
    if (handle == (void*)-1) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 116L << ") : " << "CreateFile '" << (const void*)fileName
          << "' failed: " << (unsigned int)GetLastError() << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return false;
    }
    SOpenFile* file = new SOpenFile;
    if (!file) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 122L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    file->m_refCount = 1;
    file->m_hFile = handle;
    *key = m_nextKey;
    ++m_nextKey;
    long result = m_files.Insert(key, (void* const*)&file);
    if (result != 0) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 132L << ") : " << "Inserting tree item failed (EMEM or duplicate)" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    return true;
}

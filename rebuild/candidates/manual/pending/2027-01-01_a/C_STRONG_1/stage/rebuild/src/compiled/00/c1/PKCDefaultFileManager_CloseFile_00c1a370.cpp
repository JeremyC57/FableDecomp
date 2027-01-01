// PKCDefaultFileManager::CloseFile(unsigned long key) -- under the manager's lock, release one reference to an open file: trace an unknown key (line 65) and return; trace and break on a reference count already at zero (line 68); on the last reference remove it from the open-file map, CloseHandle the Win32 handle and delete the record
// Leaf: ?CloseFile@PKCDefaultFileManager@@QAEXK@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1A370, 404 bytes, thiscall `ret 4`, EH-framed (the lock, the two trace strings).
// Identity (class proven, method name descriptive; libpk has no PDB or RTTI): the traces name ".\PKCDefaultFileManager.cpp"
//   (0x012B30A8), and the body uses the landed GetFileSize 0x00C1A070's members -- the critical section +4 under
//   PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 and the open-file map +0x20 (PKCTRRedblackMap::Find 0x00C1AE50, 0 on a
//   hit, the key passed by the address of its own argument slot), whose value is the open file record (Win32 handle +0,
//   reference count +4). Caller: the async read thread 0x00C1A9C0, after a request's completion callback. The manifest
//   label "FileManager_CloseHandle" is descriptive.
// Callees: PKCTRRedblackMap::Find 0x00C1AE50 and Remove 0x00C1B7D0 (descriptive names), the libpk trace stream (CString 0x00C0DEC0 / 0x00C0DF00 /
//   ~0x00C0BA40, buffer _afxPchNil 0x0139C900, hook g_pfnAssertHook 0x0143BB2C, CDebugBreak 0x00C16750), KERNEL32 CloseHandle (import 0x0143FE30),
//   operator delete 0x00BFE9BC.
// Shape: the map's Find and Remove have their bodies in this file, as in Fable.exe, where the compiler sees that neither keeps the key's address: it then homes the
//   first trace string in the dead `key` argument slot (declared only, it took the `file` slot). Both bodies, and the allocator's Release 0x00C1B1E0 that Remove
//   calls, are those of their own rows and stay out of line; Find and Remove are strong here as there, Release is pick-any as there. The zero test is `m_refCount <= 0` on the unsigned count (retail `test ; ja`). The
//   first trace has no debugger break.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23        // PKCFileManager, the manager's base class
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
#define FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/PKCProtectionInstance.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x0143FE30
void __cdecl operator delete(void* block);                                   // 0x00BFE9BC

#pragma auto_inline(off)
inline void CMapNodeAllocator::Release(PKCTRRedblackNode** node)   // 0x00C1B1E0
{
    Free(*node);
    *node = 0;
}
long PKCTRRedblackMap::Find(const unsigned long* key, void** value)   // same-TU body (the landed GetFileSize 0x00C1A070 form)
{
    PKCTRRedblackMapNode* node = Root;
    while (node != &Sentinel) {
        if (*key == node->Key) {
            *value = node->Value;
            LastFound = node;
            return 0;
        }
        if (*key < node->Key)
            node = node->Left;
        else
            node = node->Right;
    }
    return 3;
}
long PKCTRRedblackMap::Remove(const unsigned long* key)
{
    PKCTRRedblackMapNode* z;
    if (LastFound != 0 && LastFound->Key == *key) {
        z = LastFound;
    } else {
        z = Root;
        while (z != &Sentinel) {
            if (*key == z->Key)
                break;
            if (*key < z->Key)
                z = z->Left;
            else
                z = z->Right;
        }
        if (z == &Sentinel)
            return 3;
    }
    PKCTRRedblackMapNode* y;
    if (z->Left == &Sentinel || z->Right == &Sentinel) {
        y = z;
    } else {
        y = z->Right;
        while (y->Left != &Sentinel)
            y = y->Left;
    }
    PKCTRRedblackMapNode* x;
    if (y->Left != &Sentinel)
        x = y->Left;
    else
        x = y->Right;
    x->Parent = y->Parent;
    if (y->Parent) {
        if (y == y->Parent->Left)
            y->Parent->Left = x;
        else
            y->Parent->Right = x;
    } else {
        Root = x;
    }
    if (y != z) {
        z->Key = y->Key;
        z->Value = y->Value;
    }
    if (y->Colour == PKCTR_BLACK)
        DeleteFixup(x);
    PAllocator->Release((PKCTRRedblackNode**)&y);
    LastFound = 0;
    return 0;
}
#pragma auto_inline(on)
void PKCDefaultFileManager::CloseFile(unsigned long key)
{
    SOpenFile* file;
    PKCProtectionInstance lock(&m_lock);
    if (m_files.Find(&key, (void**)&file) != 0) {
        CString s;
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 65L << ") : " << "something has gone wrong here" << "\n";
        if (g_pfnAssertHook)
            g_pfnAssertHook(s.m_pchData);
        return;
    }
    if (file->m_refCount <= 0) {
        {
            CString s;
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 68L << ") : " << "Reference count for file out of sync" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pchData);
        }
        CDebugBreak();
    }
    if (--file->m_refCount == 0) {
        m_files.Remove(&key);
        CloseHandle(file->m_hFile);
        delete file;
    }
}

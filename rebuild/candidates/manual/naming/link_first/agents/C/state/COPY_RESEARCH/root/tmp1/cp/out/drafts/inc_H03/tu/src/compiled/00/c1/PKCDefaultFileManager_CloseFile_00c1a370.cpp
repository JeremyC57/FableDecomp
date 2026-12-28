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
// Callees: PKCTRRedblackMap::Find 0x00C1AE50 (bound) and the map's remove-by-key 0x00C1B7D0 (unbound: descriptive
//   `Remove`), the libpk trace stream (CString 0x00C0DEC0 / 0x00C0DF00 / ~0x00C0BA40, buffer _afxPchNil 0x0139C900,
//   hook g_pfnErrorReport 0x0143BB2C, CDebugBreak 0x00C16750: the dominant landed spellings), KERNEL32 CloseHandle (import
//   0x0143FE30), operator delete 0x00BFE9BC.
// Shape: the map's Find and remove-by-key have same-TU bodies (`#pragma auto_inline(off)`; Find is the landed GetFileSize
//   body, Remove the body of its own row 0x00C1B7D0; neither keeps the key's address): VC7.1 then homes the first trace string in the dead `key`
//   argument slot as retail (declared only, it took the `file` slot). The zero test is `m_refCount <= 0` on the unsigned
//   count (retail `test ; ja`). The first trace has no debugger break. Land the leaf only.
#include "libpk/PKCProtectionInstance.h"
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x0143FE30
void __cdecl operator delete(void* block);                                   // 0x00BFE9BC

class CString { public:
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text); // 0x00C0DEC0
    CString& __fastcall operator<<(long value);       // 0x00C0DF00
    ~CString();                                       // 0x00C0BA40
};
struct CDebugBreak { CDebugBreak(); };                     // 0x00C16750
extern char* _afxPchNil;                               // 0x0139C900
extern void (__fastcall* g_pfnErrorReport)(const char*);   // 0x0143BB2C

struct SOpenFile_00c1a370 {
    void*         m_hFile;                 // +0x00 Win32 handle
    unsigned long m_refCount;              // +0x04
};
struct PKCTRRedblackMapNode {
    PKCTRRedblackMapNode* Left;      // +0x00
    PKCTRRedblackMapNode* Right;     // +0x04
    PKCTRRedblackMapNode* Parent;    // +0x08
    long                  Colour;    // +0x0c
    unsigned long         Key;       // +0x10
    void*                 Value;     // +0x14
};
enum { PKCTR_BLACK = 0, PKCTR_RED = 1 };
struct PKCTRRedblackNode;                  // the node type the landed Release spelling names
class CMapNodeAllocator {                  // vtable 0x012B30EC (landed 0x00C1B1E0 model)
public:
    virtual void Free(void* node);         // slot 0 (0x00C1B320)
    virtual void* Allocate();              // slot 1 (0x00C1B330)
    void Release(PKCTRRedblackNode** node);   // 0x00C1B1E0
};
struct PKCTRRedblackMap {                  // +0x20: PKCTRRedblackMap (0x24 bytes)
    CMapNodeAllocator*    PAllocator;    // +0x00
    PKCTRRedblackMapNode  Sentinel;      // +0x04
    PKCTRRedblackMapNode* Root;          // +0x1c
    PKCTRRedblackMapNode* LastFound;     // +0x20
    long Find(const unsigned long* key, void** value);   // 0x00C1AE50
    long Remove(const unsigned long* key);               // 0x00C1B7D0
    void DeleteFixup(PKCTRRedblackMapNode* x);     // 0x00C1B560
};
// Inline-budget: auto_inline(off) -- CMapNodeAllocator::Release in Remove: retail calls 0x00C1B1E0 there (0x00C1B892); without the pragma it is
//   expanded and the kept copy of Remove 0x00C1B7D0 has 200 bytes instead of 213. CloseFile itself is the same with and without it.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
inline void CMapNodeAllocator::Release(PKCTRRedblackNode** node)      // 0x00C1B1E0, same-TU body as in the row of Remove 0x00C1B7D0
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
// Same-TU body of the remove-by-key 0x00C1B7D0 (the text of its own row): it does not keep the key's address, so VC7.1 may reuse the key's
// argument slot on the not-found path, as retail.
inline long PKCTRRedblackMap::Remove(const unsigned long* key)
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
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
struct PKCDefaultFileManager {
    void* m_vtable;                        // +0x00 (vtable 0x012B30E4)
    unsigned char m_section[0x18];         // +0x04 CRITICAL_SECTION
    void* m_pNodeAllocator;                // +0x1c
    PKCTRRedblackMap m_files;              // +0x20
    void CloseFile(unsigned long key);
};

void PKCDefaultFileManager::CloseFile(unsigned long key)
{
    SOpenFile_00c1a370* file;
    PKCProtectionInstance lock((PKCCriticalSection*)m_section);
    if (m_files.Find(&key, (void**)&file) != 0) {
        CString s(_afxPchNil);
        s << ".\\PKCDefaultFileManager.cpp" << "(" << 65 << ") : " << "something has gone wrong here" << "\n";
        if (g_pfnErrorReport)
            g_pfnErrorReport(s.m_pBuffer);
        return;
    }
    if (file->m_refCount <= 0) {
        {
            CString s(_afxPchNil);
            s << ".\\PKCDefaultFileManager.cpp" << "(" << 68 << ") : " << "Reference count for file out of sync" << "\n";
            if (g_pfnErrorReport)
                g_pfnErrorReport(s.m_pBuffer);
        }
        CDebugBreak();
    }
    if (--file->m_refCount == 0) {
        m_files.Remove(&key);
        CloseHandle(file->m_hFile);
        delete file;
    }
}
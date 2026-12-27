// CCRCSymbolMap::LoadFromFile(const CWideString& filename, const CCharString& enumName) -- load a CRC symbol file: clear the map, read the whole file into a zeroed byte buffer, strip comments, parse the wanted enum and trim the map
// Leaf: ?LoadFromFile@CCRCSymbolMap@@QAE_NABVCWideString@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A39010, 378 bytes, thiscall, `ret 8`, returns bool.
// Identity (proven): Ego_r.pdb ?LoadFromFile@CCRCSymbolMap@@QAE_NABVCWideString@@ABVCCharString@@@Z (donor 00B95030, after
//   ParseBuffer / Clear / DeallocateUnusedMemory / UpdateDirty / UpdateDirtyQuick, the retail order 0x00A38E50 .. 0x00A38FE0
//   then this row); reloc_bindings already binds 0x00A39010 to that symbol (two callers 0x004CDB46, 0x00A01A4F).
// Callees: CVectorMap<unsigned long,long>::DeallocateMemory 0x00A39900 and set<unsigned long>'s _Rb_tree::_M_erase
//   0x004CF810 (the inlined Clear, landed 0x00A38550), CWideString::operator=(const CWideString&) 0x0099B7D0 /
//   (const unsigned short*) 0x0099B800 on the static CCRCSymbolMap::CurrentFilename 0x013D27E8 (Ego_r dynamic initializer
//   name), the inlined CDiskFileWin32 default ctor / dtor (CBaseClassNonCopyable 0x0099A2F0 / 0x0099A300, vtable 0x0122D06C,
//   CWideString() 0x0099AED0 / ~ 0x0099B510, Close 0x0099A920) as in the landed CConsole::RunScript 0x009EC890, Open
//   0x0099A6A0, Read 0x0099A960, malloc / free (the inlined STLport vector<char>(n): allocate, memset, free),
//   GFRemoveComments 0x00A60410 x3 ("//" 0x0129B204 to newline 0x0129B208 / carriage return 0x0129B200; "/*" 0x0129B1F8 to "*/"
//   0x0129B1FC), ParseBuffer 0x00A38E50 (Ego_r: protected, const char*, const CCharString&), the inlined UpdateDirty
//   (retail 0x00A38FB0: CVectorMap::Update = Sort, std::sort 0x009B8520 when Dirty, then CArray::DeallocateUnusedMemory
//   0x00A39A00), L"" 0x0122D70C.
// Layout: Ego_r.pdb CCRCSymbolMap re-laid at retail sizes (landed 0x00A38550): SLONGMap +0x04 (CVectorMap 0x10: Data
//   +0, Compare +0xc, Dirty +0xd), NamesUsed set +0x14 (12 bytes), CheckForDuplicateSymbols +0x20. Local models (the
//   generated engine/CDiskFileWin32.h is a flat pack(1) layout without the vtable; NOTES.md header debt).
// Shape: Clear and UpdateDirty are plain members defined earlier in the file (retail keeps both out of line and inlines
//   them here); the result flag is a stack bool set only on success; the buffer is the real STLport vector<char>.
//   CurrentFilename is protected, as its definition row 0x012242F0 (the Ego_r dynamic initializer) spells it (kit P4B_EP5).
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_STLP_FILL_CHAR                     // vector<char>(n) fills through memset
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL                // std::sort 0x009B8520
#define FABLE_RETAIL_STLP_TREE_ERASE                   // set::clear
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY        // 0x004CF810
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY       // 0x00A39900
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY     // 0x00A39A00
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CASuspendableProcess;
void __fastcall GFRemoveComments(char* text, const char* start, const char* end);   // 0x00A60410

#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"

class CCRCSymbolMap : public CBaseClassNonCopyable { public:      // vtable 0x0129CF84
    mutable CVectorMap<unsigned long, long> SLONGMap;   // +0x04
    std::set<unsigned long>                 NamesUsed;  // +0x14
    bool                                    CheckForDuplicateSymbols;   // +0x20
    void Clear();
    void UpdateDirty() const;
    bool LoadFromFile(const CWideString& filename, const CCharString& enumName);
protected:
    static CWideString CurrentFilename;                 // 0x013D27E8 (protected: the definition row 0x012242F0 spells ?CurrentFilename@CCRCSymbolMap@@1VCWideString@@A; kit P4B_EP5)
    bool ParseBuffer(const char* buffer, const CCharString& enumName);   // 0x00A38E50
};

void CCRCSymbolMap::Clear()
{
    SLONGMap.DeallocateMemory();
    NamesUsed.clear();
}

void CCRCSymbolMap::UpdateDirty() const
{
    SLONGMap.Update();
    SLONGMap.DeallocateUnusedMemory();
}

bool CCRCSymbolMap::LoadFromFile(const CWideString& filename, const CCharString& enumName)
{
    bool result = false;
    Clear();
    CurrentFilename = filename;
    CDiskFileWin32 file;
    file.Open(filename, FILE_ACCESS_READ, 2);
    std::vector<char> buffer(file.GetLength() + 1);
    buffer[file.GetLength()] = 0;
    file.Read(&buffer[0], file.GetLength(), 0);
    GFRemoveComments(&buffer[0], "//", "\n");
    GFRemoveComments(&buffer[0], "//", "\r");
    GFRemoveComments(&buffer[0], "/*", "*/");
    if (ParseBuffer(&buffer[0], enumName))
        result = true;
    UpdateDirty();
    CurrentFilename = (const unsigned short*)L"";
    return result;
}
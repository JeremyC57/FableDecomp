#if defined(FABLE_RETAIL_CDISKFILEWIN32)
#ifndef FABLE_ENGINE_CDISKFILEWIN32_H
#define FABLE_ENGINE_CDISKFILEWIN32_H
#include "engine/CAFile.h"
// Layout: Ego_r CDiskFileWin32 0x1c; native ctor stores fields at +4,+8,+c,+10,+14,+18.
class CDiskFileWin32 : public CAFile {
public:
    CDiskFileWin32(const CWideString&,FileAccessType,unsigned long);
#ifdef FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
    // Nested opt-in (chunk 775, row 0x009A8840): FableWin.pdb ??0CDiskFileWin32@@QAE@XZ, expanded in retail after
    // operator new(0x1C) (0x009A886E: base ctor 0x0099A2F0, vtable 0x0122D06C, Pathname() 0x0099AED0, then Opened = false).
    CDiskFileWin32() { Opened = false; }
#endif
#ifdef FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR
    // Opt-in (C_DISKFILE_1, row 0x0099AE00 Clone; off by default): ??0CDiskFileWin32@@QAE@ABV0@@Z (Ego_r.pdb, FableWin.pdb), expanded in Clone after
    // operator new(0x1C). The out-of-line copy is the row 0x0099ADC0, which has the declaration below and the same body.
    CDiskFileWin32(const CDiskFileWin32& other) : Opened(false) { Open(other.Pathname, FILE_ACCESS_READ, 2); }
#elif defined(FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR_DECL)
    CDiskFileWin32(const CDiskFileWin32& other);             // 0x0099ADC0
#endif
#if defined(FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR_OUTOFLINE) && !defined(FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR)
    // NF275 opt-in (row 0x00418DCA CMainGameComponent ctor): the same ??0CDiskFileWin32@@QAE@XZ (Ego_r.pdb / FableWin.pdb), called out of
    // line in that TU (0x00418E6B `call 0x00415C30`, ecx = this + 0x16154; the landed row 0x00415C30 is its body). Declaration only.
    CDiskFileWin32();                                        // 0x00415C30
#endif
#ifdef FABLE_RETAIL_CDISKFILEWIN32_DTOR_DECL_ONLY
    // NF275 opt-in (row 0x00418DCA CMainGameComponent ctor, which holds a CDiskFileWin32 member but never destroys one): the same
    // ??1CDiskFileWin32@@UAE@XZ (Ego_r.pdb / FableWin.pdb; retail COMDAT 0x00401630) declared only, so that TU emits no copy of the dtor,
    // of the vtable it stores, or of the header-implicit ~CAFile it calls (a 5-byte copy NEQ to the folded 0x0099A300 table line).
    virtual ~CDiskFileWin32();
#else
    virtual ~CDiskFileWin32() { Close(); }
#endif
    virtual void Open(const CWideString&,FileAccessType,unsigned long);
    virtual void Close();
    virtual void Read(void*,long,CASuspendableProcess* = 0);
    virtual void Write(const void*,long,CASuspendableProcess*);
    virtual void SetPosition(long);
    virtual void MovePosition(long);
// The player-interface constructor emits this vtable. Its slot 7 is the
// out-of-line Win32 getter at 0x0099ABD0 (Ego_r and FableWin PDBs).
// R54-2 (agent BEH55): declared out of line for every includer, the retail way (callers call 0x0099ABD0; no TU emits a copy). The
// three older per-TU opt-ins (ANIMATION_EVENTS_LOAD_PASS29 / TGA_DISK_POSITION_PASS29 / CGAMEPLAYERINTERFACE_CTOR) gave this same
// declaration and are now no-ops. The body is below, under FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY (the owner row only).
    virtual long GetPosition() const;
    virtual long GetLength() const { return Length; }
    virtual void SetLength(long);
#ifdef FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE
    // Nested opt-in (chunk 2010, row 0x004959E0 CFrontendGameComponent::GetProfileNames): Ego_r.pdb / FableWin.pdb ?IsOpen@CDiskFileWin32@@UBE_NXZ
    // is defined in the class: its vtable slot 10 (0x0122D06C + 0x28) is the COMDAT 0x00401680 (`mov al,[ecx+14h] ; ret`), and a local
    // object's call is expanded in place (0x00495BCF `mov al,[esp+0BCh] ; test al,al`).
    virtual bool IsOpen() const { return Opened; }
#else
    virtual bool IsOpen() const;
#endif
#ifdef FABLE_RETAIL_CDISKFILEWIN32_GETPATHNAME_INLINE
    // Nested opt-in (C_UITABLES_4, rows 0x009AEF60, 0x009AF480): ?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ (Ego_r.pdb / FableWin.pdb) is
    // defined in the class: slot 11 (0x0122D06C + 0x2C) is the COMDAT 0x00401690, and the calls on a local object are expanded in place.
    virtual CWideString GetPathname() const { return Pathname; }
#else
    virtual CWideString GetPathname() const;
#endif
    virtual CFileInformation GetFileInformation();
    virtual CAFile* Clone() const;
private:
    FileAccessType AccessType;
    long Position;
    long Length;
    void* WinFileHandle;
    bool Opened;
    CWideString Pathname;
};
FABLE_STATIC_ASSERT_AT(43, sizeof(CDiskFileWin32)==0x1c);
#endif
#ifdef FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY
#ifndef FABLE_ENGINE_CDISKFILEWIN32_GETPOSITION_BODY_H
#define FABLE_ENGINE_CDISKFILEWIN32_GETPOSITION_BODY_H
// R54-2: the body of ?GetPosition@CDiskFileWin32@@UBEJXZ (Ego_r.pdb 0x00B04580 / FableWin.pdb 0x02FEDFD0), defined by the owner row
// 0x0099ABD0 only. Retail queries the Win32 file pointer (SetFilePointer, zero move, FILE_CURRENT; kernel32 import 0x0143FDE8, as the
// sibling SetPosition 0x0099ABF0) and returns the cached Position (+0x08), discarding the API result.
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void*, long, long*, unsigned long);   // 0x0143FDE8
long CDiskFileWin32::GetPosition() const
{
    SetFilePointer(WinFileHandle, 0, 0, 1 /* FILE_CURRENT */);
    return Position;
}
#endif
#endif
#else
#ifndef FABLE_ENGINE_CDISKFILEWIN32_H
#define FABLE_ENGINE_CDISKFILEWIN32_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CDiskFileWin32 = 0x1c.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CWideStringData;

#pragma pack(push, 1)
class CDiskFileWin32 {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    AccessType[0x4];                        // +0x04 FileAccessType
    long             Position;                               // +0x08
    long             Length;                                 // +0x0c
    void*            WinFileHandle;                          // +0x10
    bool             Opened;                                 // +0x14
    unsigned char    _pad_0x15[0x3];                         // +0x15
    CWideStringData* Pathname_PStringData;                   // +0x18 CWideString::PStringData
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(72, sizeof(CDiskFileWin32) == 0x1c);
FABLE_STATIC_ASSERT_AT(73, offsetof(CDiskFileWin32, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(74, offsetof(CDiskFileWin32, AccessType) == 0x4);
FABLE_STATIC_ASSERT_AT(75, offsetof(CDiskFileWin32, Position) == 0x8);
FABLE_STATIC_ASSERT_AT(76, offsetof(CDiskFileWin32, Length) == 0xc);
FABLE_STATIC_ASSERT_AT(77, offsetof(CDiskFileWin32, WinFileHandle) == 0x10);
FABLE_STATIC_ASSERT_AT(78, offsetof(CDiskFileWin32, Opened) == 0x14);
FABLE_STATIC_ASSERT_AT(79, offsetof(CDiskFileWin32, Pathname_PStringData) == 0x18);

#endif // FABLE_ENGINE_CDISKFILEWIN32_H
#endif

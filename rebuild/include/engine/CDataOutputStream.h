#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM
#ifndef FABLE_ENGINE_CDATAOUTPUTSTREAM_H
#define FABLE_ENGINE_CDATAOUTPUTSTREAM_H
// Retail opt-in (retry11a, Codex pass 11 rows 0x00520670 / 0x00521620): the polymorphic retail class -- RTTI chain
// CDataOutputStream : CDataStream : CBaseClassNonCopyable : CBaseClass (vptr +0x00), NewLine (CCharString) +0x04, sizeof 8
// (Ego_r.pdb member list; the default branch below flattens the vptr into __vftable). Write is the pure virtual the
// CMemoryDataOutputStream override fills (Ego_r slot order). Method addresses as in the default branch.
#include "engine/CDataStream.h"
#include "fable_string.h"
class C2DVector;
class C3DVector;
class CRGBColour;
class CDataOutputStream : public CDataStream {
public:
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
    // Per-TU opt-in (kit N1_RS, the lib_data_stream unit 0x00993B50): Ego_r / FableWin ??0CDataOutputStream@@QAE@XZ, out of line at
    //   0x00993E00 (lib_data_stream.obj Release proc 14). The destructor is then implicit, as retail's is: Ego_r has no ??1CDataOutputStream,
    //   and 0x00996BE0 / 0x00996B30 store no 0x0129A6E0 on destruction. Other TUs keep the out-of-line declaration.
    CDataOutputStream();                                     // 0x00993E00
#else
    virtual ~CDataOutputStream();
#endif
    virtual void Write(const void* data, long size) = 0;
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_COPYFROM_ONE
    void CopyFrom(class CDataInputStream& input, unsigned long size);   // opt-in (rows 0x00996970, 0x009D4AB0): FableWin.pdb, 0x00996970. Declaration only.
#endif
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTREAM
    // Retail opt-in (chunk Q2, row 0x004C84B0 CThing::SaveBinary): Ego_r.pdb ?Write@CDataOutputStream@@QAEXABVCMemoryDataOutputStream@@@Z
    // (retail 0x00995EB0: writes the memory stream's PeekData() / GetLength() through the virtual Write). Declaration only.
    void Write(const class CMemoryDataOutputStream& stream);  // 0x00995EB0
#endif
    void WriteEBOOL(bool value);                             // 0x00993E30 ?WriteEBOOL@CDataOutputStream@@QAEX_N@Z
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEUBYTE
    // Nested opt-in (naming agent NF21, 2026-11-11, row 0x00A8E6C0): Ego_r.pdb 0x00AFBE90 / FableWin.pdb 0x03082760
    // ?WriteUBYTE@CDataOutputStream@@QAEXE@Z, retail 0x00993E50 (between WriteEBOOL and WriteUWORD as in Ego_r). Declaration only.
    void WriteUBYTE(unsigned char value);                    // 0x00993E50
#endif
    void WriteUWORD(unsigned short value);                   // 0x00993E80 ?WriteUWORD@CDataOutputStream@@QAEXG@Z
    void WriteSWORD(short value);                            // 0x00993E90 ?WriteSWORD@CDataOutputStream@@QAEXF@Z
    void WriteULONG(unsigned long value);                    // 0x00993EA0 ?WriteULONG@CDataOutputStream@@QAEXK@Z
    void WriteSLONG(long value);                             // 0x00993EB0 ?WriteSLONG@CDataOutputStream@@QAEXJ@Z
    void WriteUHUGE(unsigned __int64 value);                 // 0x00993EC0 ?WriteUHUGE@CDataOutputStream@@QAEX_K@Z
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_ZLIB
    // Opt-in (chunk 2052, row 0x0049F4C0): Ego_r.pdb ?WriteZlibCompressed@CDataOutputStream@@QAEXPBXJJ@Z (0x009967E0) and
    // ?WriteRepeatedByte@CDataOutputStream@@QAEXEJ@Z (0x00994230), out of line. Declarations only.
    void WriteZlibCompressed(const void* data, long size, long chunk_size);   // 0x009967E0
    void WriteRepeatedByte(unsigned char value, long count);                 // 0x00994230
#endif
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITECOMPRESSED
    // Opt-in (row 0x00A75400 CContainmentVolume::SaveBinary), off by default: Ego_r.pdb ?WriteCompressed@CDataOutputStream@@QAEXPBXJ@Z. Declaration only.
    void WriteCompressed(const void* data, long size);       // 0x00996610
#endif
    void WriteFloat(float value);                            // 0x00993EE0 ?WriteFloat@CDataOutputStream@@QAEXM@Z
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE
    void WritePixelFormat(const class CPixelFormat& format); // opt-in (rows 0x00993F60, 0x009FD1E0): both PDBs, 0x00993F60. Declaration only.
#endif
    void WriteNullTerminatedWString(const CWideString& text); // 0x00993F00 ?WriteNullTerminatedWString@CDataOutputStream@@QAEXABVCWideString@@@Z
    void WriteColour(const CRGBColour& colour);              // 0x00993F30 ?WriteColour@CDataOutputStream@@QAEXABVCRGBColour@@@Z
    void Write2DVector(const C2DVector& vector);             // 0x00993F90 ?Write2DVector@CDataOutputStream@@QAEXABVC2DVector@@@Z
    void Write3DVector(const C3DVector& vector);             // 0x00993FD0 ?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z
#ifdef FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTRING
    // Nested opt-in (chunk 1020, row 0x005C0A98): Ego_r.pdb ?WriteString@CDataOutputStream@@QAEXABVCCharString@@@Z, out of line at
    // 0x009959F0 (landed; the characters only, no length or terminator). Declaration only.
    void WriteString(const CCharString& text);               // 0x009959F0
#endif
    void WriteStringNewLine(const CCharString& text);        // 0x00995A20 ?WriteStringNewLine@CDataOutputStream@@QAEXABVCCharString@@@Z
    void WritePresizedString(const CCharString& text);       // 0x00995A80 ?WritePresizedString@CDataOutputStream@@QAEXABVCCharString@@@Z
    void WriteNullTerminatedString(const CCharString& text); // 0x00995AE0 ?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z
private:
    CCharString NewLine;                                     // +0x04
};
FABLE_STATIC_ASSERT_AT(55, sizeof(CDataOutputStream) == 0x8);
#endif // FABLE_ENGINE_CDATAOUTPUTSTREAM_H
#else
#ifndef FABLE_ENGINE_CDATAOUTPUTSTREAM_H
#define FABLE_ENGINE_CDATAOUTPUTSTREAM_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CDataOutputStream = 0x8.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class C2DVector;
class C3DVector;
class CCharString;
class CCharStringData;
class CRGBColour;
class CWideString;

#pragma pack(push, 1)
class CDataOutputStream {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    CCharStringData* NewLine_PStringData;                    // +0x04 CCharString::PStringData
    void WriteEBOOL(bool value);                             // 0x00993E30 ?WriteEBOOL@CDataOutputStream@@QAEX_N@Z
    void WriteUWORD(unsigned short value);                   // 0x00993E80 ?WriteUWORD@CDataOutputStream@@QAEXG@Z
    void WriteSWORD(short value);                            // 0x00993E90 ?WriteSWORD@CDataOutputStream@@QAEXF@Z
    void WriteULONG(unsigned long value);                    // 0x00993EA0 ?WriteULONG@CDataOutputStream@@QAEXK@Z
    void WriteSLONG(long value);                             // 0x00993EB0 ?WriteSLONG@CDataOutputStream@@QAEXJ@Z
    void WriteUHUGE(unsigned __int64 value);                 // 0x00993EC0 ?WriteUHUGE@CDataOutputStream@@QAEX_K@Z
    void WriteFloat(float value);                            // 0x00993EE0 ?WriteFloat@CDataOutputStream@@QAEXM@Z
    void WriteNullTerminatedWString(const CWideString& text); // 0x00993F00 ?WriteNullTerminatedWString@CDataOutputStream@@QAEXABVCWideString@@@Z
    void WriteColour(const CRGBColour& colour);              // 0x00993F30 ?WriteColour@CDataOutputStream@@QAEXABVCRGBColour@@@Z
    void Write2DVector(const C2DVector& vector);             // 0x00993F90 ?Write2DVector@CDataOutputStream@@QAEXABVC2DVector@@@Z
    void Write3DVector(const C3DVector& vector);             // 0x00993FD0 ?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z
    void WriteStringNewLine(const CCharString& text);        // 0x00995A20 ?WriteStringNewLine@CDataOutputStream@@QAEXABVCCharString@@@Z
    void WritePresizedString(const CCharString& text);       // 0x00995A80 ?WritePresizedString@CDataOutputStream@@QAEXABVCCharString@@@Z
    void WriteNullTerminatedString(const CCharString& text); // 0x00995AE0 ?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(97, sizeof(CDataOutputStream) == 0x8);
FABLE_STATIC_ASSERT_AT(98, offsetof(CDataOutputStream, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(99, offsetof(CDataOutputStream, NewLine_PStringData) == 0x4);

#endif // FABLE_ENGINE_CDATAOUTPUTSTREAM_H
#endif // FABLE_RETAIL_CDATAOUTPUTSTREAM

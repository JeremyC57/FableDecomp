#ifdef FABLE_RETAIL_CCOMPRESSORZLIB
#ifndef FABLE_ENGINE_CCOMPRESSORZLIB_H
#define FABLE_ENGINE_CCOMPRESSORZLIB_H
// Retail opt-in (retry11a, Codex pass 11 row 0x00520670): original zlib stream56 and flags +54..56.
// The const-input virtuals introduce slots5..7, distinct from CACompressor.
#include "engine/CACompressor.h"
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_COMPRESS_ARRAY
#include "engine/CArray.h"
#endif
struct internal_state;
struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    internal_state* state;
    void* (__cdecl *zalloc)(void*,unsigned int,unsigned int);
    void (__cdecl *zfree)(void*,void*);
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
};
class CCompressorZlib : public CACompressor {
public:
    CCompressorZlib() : CACompressor(GetRequiredWorkspaceSize()) { Initialise(); }
    virtual ~CCompressorZlib();
    virtual void Compress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&);
    virtual void CompressAsImage(const void*,unsigned long,void*,unsigned long,long,long,long,CCompressionInfo&);
    virtual void Decompress(const void*,unsigned long,void*,unsigned long,CCompressionInfo&);
    static unsigned long __fastcall GetRequiredWorkspaceSize();
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_STREAM
    // Retail opt-in (Codex pass17): both PDBs, native00a3a840 takes bool reference.
    unsigned long DecompressStream(void*,unsigned long,bool&);
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT
    // Opt-in (rows 0x009967E0, 0x00A3A7F0, 0x00A3A8C0, 0x00A3ACC0): Ego_r.pdb + FableWin.pdb. Declarations only.
    unsigned long CompressStream(void* dst, unsigned long dst_size);                       // 0x00A3A7F0
    unsigned long FinishCompressStream(void* dst, unsigned long dst_size, bool& finished); // 0x00A3A8C0
    void FinishCompressStream();                                                           // 0x00A3A930
private:
    void SetupStream(z_stream_s& stream, const void* src, unsigned long src_size, void* dst, unsigned long dst_size);   // expanded in 0x00A3ACC0
public:
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
    // Opt-in (hand3c2, row 0x009C3C20 CFileInstaller::ProcessActiveFileForDecompression): the stream-input members the row calls,
    // spellings and parameter names from Ego_d.pdb: ?HasStreamInput@CCompressorZlib@@QBE_NXZ (retail 0x00A3A7E0),
    // ?SetStreamInput@CCompressorZlib@@QAEXPBXK@Z (0x00A3AB90; src, src_size), ?FinishDecompressStream@CCompressorZlib@@QAEXXZ
    // (0x00A3ABB0, landed) and ?GetErrorFlag@CCompressorZlib@@QBE_NXZ, inline in retail (the row reads ErrorFlag in place,
    // 0x009C3CDD `mov cl,[esi+8Eh]`; Ego_d debug length 17). Declarations and one accessor body; no layout change.
    bool HasStreamInput() const;                                // 0x00A3A7E0
    void SetStreamInput(const void* src,unsigned long src_size); // 0x00A3AB90
    void FinishDecompressStream();                              // 0x00A3ABB0
    bool GetErrorFlag() const { return ErrorFlag; }
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_NATIVE_BUFFER_PASS27
    // Original FableWin and Ego_r QAEKPBXKPAXK, called at native 009AE390.
    unsigned long InternalCompress(const void*, unsigned long, void*, unsigned long);
#endif
    unsigned long InternalDecompress(const void*,unsigned long,void*,unsigned long);
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_INTERNALCOMPRESS
    // Opt-in (row 0x00523CF0, for the same-TU NThingManager::CEntityRuntimePersistence::SetGamePersistentSaveData body): Ego_r.pdb
    // ?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z (retail 0x00A3ADD0). Declaration only.
    unsigned long InternalCompress(const void*,unsigned long,CArray<unsigned char>&);   // 0x00A3ADD0
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_COMPRESS_ARRAY
    // Opt-in (chunk 2003, row 0x0051F480): Ego_r.pdb / FableWin.pdb ?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z, out of line
    // at 0x00A3ADD0 (the landed 0x00523860 SetGamePersistentSaveData binds it under the stand-in class name CCompressorZlibNative). Declaration only;
    // the includer declares CArray (engine/CArray.h).
    unsigned long InternalCompress(const void*,unsigned long,CArray<unsigned char>&);
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_COMPRESS_ELEMENTS
    // Opt-in (row 0x00A3AD20): FableWin.pdb ?Compress@CCompressorZlib@@QAEJPBXJJAAV?$CArray@E@@@Z; the includer has engine/CArray.h. Declaration only.
    long Compress(const void* data,long count,long elementSize,CArray<unsigned char>& output);
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS
    // Opt-in (agent BEH55, row 0x00A3AB00 InternalDecompress): the zlib allocator hooks, private statics in Ego_r.pdb / FableWin.pdb /
    // Ego_d: ?Alloc@CCompressorZlib@@CAPAXPAXII@Z (retail 0x00A3A9C0) and ?Free@CCompressorZlib@@CAXPAX0@Z (0x00A3AA00), both bound.
    // Declarations only; no layout change.
private:
    static void* __cdecl Alloc(void*,unsigned int,unsigned int);   // 0x00A3A9C0
    static void __cdecl Free(void*,void*);                           // 0x00A3AA00
#endif
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_INFLATE_STATICS
    // Opt-in (agent BEH56, row 0x00A3AB00 InternalDecompress; ruling R55-4): the static inflate state, two private statics in Ego_d PUB32
    // (one PDB): ?InflateStream@CCompressorZlib@@0Uz_stream_s@@A (retail 0x013D27EC, 0x38 bytes) and ?InflateInitialised@CCompressorZlib@@0_NA
    // (0x013D2824 = 0x013D27EC + sizeof(z_stream_s)). Declarations only; static data adds nothing to the object layout.
private:
    static z_stream_s InflateStream;                                // 0x013D27EC
    static bool InflateInitialised;                                 // 0x013D2824
#endif
private:
    void Initialise();
    z_stream_s Stream;
    bool ZlibInitialised;
    bool Compressing;
    bool ErrorFlag;
};
FABLE_STATIC_ASSERT_AT(58, sizeof(z_stream_s)==56);
FABLE_STATIC_ASSERT_AT(59, sizeof(CCompressorZlib)==88);
#endif // FABLE_ENGINE_CCOMPRESSORZLIB_H
#else
#ifndef FABLE_ENGINE_CCOMPRESSORZLIB_H
#define FABLE_ENGINE_CCOMPRESSORZLIB_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CCompressorZlib = 0x5c.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CCompressorZlib = 0x58.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct _func___cdecl_void_ptr_void_ptr_uint_uint;
struct _func___cdecl_void_void_ptr_void_ptr;
struct internal_state;

#pragma pack(push, 1)
class CCompressorZlib {
public:
    void*                                      __vftable;    // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char                              _pad_0x04[0x4]; // +0x04
    unsigned char                              _pad_0x08[0x4]; // +0x08
    unsigned char                              _pad_0x0c[0x1]; // +0x0c
    unsigned char                              _pad_0x0d[0x1]; // +0x0d
    unsigned char                              _pad_0x0e[0x2]; // +0x0e
    unsigned char                              _pad_0x10[0xc]; // +0x10
    void*                                      Stream_next_in; // +0x1c z_stream_s::next_in
    unsigned int                               Stream_avail_in; // +0x20 z_stream_s::avail_in
    unsigned long                              Stream_total_in; // +0x24 z_stream_s::total_in
    void*                                      Stream_next_out; // +0x28 z_stream_s::next_out
    unsigned int                               Stream_avail_out; // +0x2c z_stream_s::avail_out
    unsigned long                              Stream_total_out; // +0x30 z_stream_s::total_out
    void*                                      Stream_msg;   // +0x34 z_stream_s::msg
    internal_state*                            Stream_state; // +0x38 z_stream_s::state
    _func___cdecl_void_ptr_void_ptr_uint_uint* Stream_zalloc; // +0x3c z_stream_s::zalloc
    _func___cdecl_void_void_ptr_void_ptr*      Stream_zfree; // +0x40 z_stream_s::zfree
    void*                                      Stream_opaque; // +0x44 z_stream_s::opaque
    int                                        Stream_data_type; // +0x48 z_stream_s::data_type
    unsigned long                              Stream_adler; // +0x4c z_stream_s::adler
    unsigned long                              Stream_reserved; // +0x50 z_stream_s::reserved
    bool                                       ZlibInitialised; // +0x54
    bool                                       Compressing;  // +0x55
    bool                                       ErrorFlag;    // +0x56
    unsigned char                              _pad_0x57[0x1]; // +0x57
#ifdef FABLE_RETAIL_CCOMPRESSORZLIB_HPORT_00A3AA40
    // hport opt-in (add-only, off by default): the retail declaration this header lacks (PDB spelling ?InternalCompress@CCompressorZlib@@QAEKPBXKPAXK@Z).
public:
    unsigned long InternalCompress(void const*, unsigned long, void*, unsigned long);
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(108, sizeof(CCompressorZlib) == 0x58);
FABLE_STATIC_ASSERT_AT(109, offsetof(CCompressorZlib, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(110, offsetof(CCompressorZlib, Stream_next_in) == 0x1c);
FABLE_STATIC_ASSERT_AT(111, offsetof(CCompressorZlib, Stream_avail_in) == 0x20);
FABLE_STATIC_ASSERT_AT(112, offsetof(CCompressorZlib, Stream_total_in) == 0x24);
FABLE_STATIC_ASSERT_AT(113, offsetof(CCompressorZlib, Stream_next_out) == 0x28);
FABLE_STATIC_ASSERT_AT(114, offsetof(CCompressorZlib, Stream_avail_out) == 0x2c);
FABLE_STATIC_ASSERT_AT(115, offsetof(CCompressorZlib, Stream_total_out) == 0x30);
FABLE_STATIC_ASSERT_AT(116, offsetof(CCompressorZlib, Stream_msg) == 0x34);
FABLE_STATIC_ASSERT_AT(117, offsetof(CCompressorZlib, Stream_state) == 0x38);
FABLE_STATIC_ASSERT_AT(118, offsetof(CCompressorZlib, Stream_zalloc) == 0x3c);
FABLE_STATIC_ASSERT_AT(119, offsetof(CCompressorZlib, Stream_zfree) == 0x40);
FABLE_STATIC_ASSERT_AT(120, offsetof(CCompressorZlib, Stream_opaque) == 0x44);
FABLE_STATIC_ASSERT_AT(121, offsetof(CCompressorZlib, Stream_data_type) == 0x48);
FABLE_STATIC_ASSERT_AT(122, offsetof(CCompressorZlib, Stream_adler) == 0x4c);
FABLE_STATIC_ASSERT_AT(123, offsetof(CCompressorZlib, Stream_reserved) == 0x50);
FABLE_STATIC_ASSERT_AT(124, offsetof(CCompressorZlib, ZlibInitialised) == 0x54);
FABLE_STATIC_ASSERT_AT(125, offsetof(CCompressorZlib, Compressing) == 0x55);
FABLE_STATIC_ASSERT_AT(126, offsetof(CCompressorZlib, ErrorFlag) == 0x56);

#endif // FABLE_ENGINE_CCOMPRESSORZLIB_H
#endif // FABLE_RETAIL_CCOMPRESSORZLIB

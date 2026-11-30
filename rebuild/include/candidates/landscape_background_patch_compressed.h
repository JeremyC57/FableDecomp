#ifndef FABLETLC_LANDSCAPE_BACKGROUND_PATCH_COMPRESSED_H
#define FABLETLC_LANDSCAPE_BACKGROUND_PATCH_COMPRESSED_H

#include <stddef.h>
#include "rebuild_abi.h"

class CMemoryDataInputStream
{
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual long GetPosition();

    long ReadPosition;
    fable_u32 Unknown08;
    unsigned char* Cursor;
    fable_u32 Unknown10;
    long RemainingInSourceChunk;
    fable_i32 SourceChunkBase;

    CMemoryDataInputStream(unsigned char* data, unsigned long size);
    ~CMemoryDataInputStream();

    static void ReadWithSrcChunkOverflow(
        CMemoryDataInputStream* stream,
        unsigned char* destination,
        unsigned long size);
    void SetPositionAssumeWithinSourceChunk(long position);
};

FABLE_STATIC_ASSERT(sizeof(CMemoryDataInputStream) == 0x1C);
FABLE_STATIC_ASSERT(offsetof(CMemoryDataInputStream, ReadPosition) == 0x04);
FABLE_STATIC_ASSERT(offsetof(CMemoryDataInputStream, Cursor) == 0x0C);
FABLE_STATIC_ASSERT(offsetof(CMemoryDataInputStream, RemainingInSourceChunk) == 0x14);
FABLE_STATIC_ASSERT(offsetof(CMemoryDataInputStream, SourceChunkBase) == 0x18);

class CTemporaryBuffer
{
public:
#ifdef FABLE_RETAIL_CTEMPORARYBUFFER_HP29_VIRTUAL_DTOR
    // HP29 opt-in (2026-11-30, R522-6 / nf377; for row 0x00BE8920 CLandscapeBackgroundPatch::LoadCompressed): the destructor is virtual, as
    // Ego_r.pdb / FableWin.pdb ??1CTemporaryBuffer@@UAE@XZ (retail 0x00A98910; the one slot of ??_7CTemporaryBuffer@@6B@ 0x0129DFD8 is
    // its ??_G 0x00A98980, rtti-vtables-full.tsv). The vptr takes +0x00, which the default branch spells as the opaque Unknown00
    // (Ego_r.pdb struct_layouts_egor.tsv: CTemporaryBuffer 24 bytes, +0x00 unnamed = the CBaseClassNonCopyable vptr, Data +0x04; the landed
    // 0x00A98910 / 0x00BDE860 models agree). The row never names Unknown00. Same size and offsets: the asserts below hold in both branches.
    // The constructor keeps the default branch's spelling (its PDB parameter types are a separate respell).
    virtual ~CTemporaryBuffer();
    unsigned char* Data;
    fable_u8 Unknown08[0x10];

    CTemporaryBuffer(unsigned long size, void* memoryPool, void* allocationTag);
#else
    fable_u32 Unknown00;
    unsigned char* Data;
    fable_u8 Unknown08[0x10];

    CTemporaryBuffer(unsigned long size, void* memoryPool, void* allocationTag);
    ~CTemporaryBuffer();
#endif
};

FABLE_STATIC_ASSERT_AT(48, sizeof(CTemporaryBuffer) == 0x18);
FABLE_STATIC_ASSERT_AT(49, offsetof(CTemporaryBuffer, Data) == 0x04);

extern fable_u8* DAT_01436ea8;
extern fable_u8 DAT_013cb498;

void lzo1x_decompress_asm_fast(
    fable_i32 source,
    fable_i32 compressedSize,
    unsigned char* destination,
    unsigned long* destinationSize,
    fable_i32 flags);

class CLandscapeBackgroundPatch
{
public:
    bool LoadCompressed(CMemoryDataInputStream& stream, float worldX, float worldY);
    bool Load(CMemoryDataInputStream& stream, float worldX, float worldY);
};

#endif

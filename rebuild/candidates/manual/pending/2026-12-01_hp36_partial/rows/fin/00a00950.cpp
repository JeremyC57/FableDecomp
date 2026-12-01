// CBankStateBlock::CalcCRC(void*, unsigned long) -- table-driven CRC-32 of a byte buffer with a zero seed (table 0x0129A168), zero for an empty buffer
// Leaf: ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A00950, 80 bytes, thiscall with two stack arguments, `ret 8`, ecx (this) not read.
// Name: FableWin.pdb ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z (0x02D96850; one PDB; Ego_d carves CBankStateBlock::CalcCRC too): the protected
//   wrapper `return CCRC::Calc(0, data, length);`. Callers: CGraphicBankStateBlock::CreateCRC 0x00A00946 (FableWin 0x02D96820 calls CalcCRC
//   with (&State, 0x60) exactly there), 0x00A5F6A6, 0x00A62586, 0x00A63896 -- the small CreateCRC methods passing `this + 4` and a fixed size,
//   `this` left in ecx. Was the stand-in ?Calc@CCRC@@SGKPBXK@Z (a __stdcall CCRC::Calc no PDB has).
// HP36 (RHP34-1 unit, RHP36-1): declared through engine/CBankStateBlock.h's FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (declaration only).
//   Retail expands CCRC::Calc's loop in this body; VC7.1 RTM does not expand the header's CCRC::Calc into a standalone CalcCRC (probe: a
//   `return CCRC::Calc(0, data, length);` body compiles to a call), so the body keeps HEAD's statements of that loop, unchanged.
// Shape: `crc = CRC32TAB[bytes[i] ^ (crc & 0xFF)] ^ (crc >> 8)` over an unsigned index; the explicit empty-buffer `return 0`
//   ahead of the loop leaves the loop's own `jbe` guard in place.
// NF479 (Codex pass 29 name fixes): the CRC-32 table at 0x0129A168 is the global ?CRC32TAB@@3QBKB (raw Ego_r / FableWin / Ego_d PDB publics).
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE
#include "engine/CCRC.h"
#include "engine/CBankStateBlock.h"

unsigned long CBankStateBlock::CalcCRC(void* data, unsigned long length)
{
    unsigned long crc = 0;
    if (length == 0)
        return 0;
    const unsigned char* bytes = (const unsigned char*)data;
    for (unsigned long i = 0; i < length; ++i)
        crc = CRC32TAB[bytes[i] ^ (crc & 0xFF)] ^ (crc >> 8);
    return crc;
}

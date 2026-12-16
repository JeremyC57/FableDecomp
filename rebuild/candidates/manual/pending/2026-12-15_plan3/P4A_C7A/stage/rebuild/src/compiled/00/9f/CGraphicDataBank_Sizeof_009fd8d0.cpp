// CGraphicDataBank::Sizeof() const -- 0x324 bytes plus 0x2c per entry of the 44-byte vector at +0x1e0 plus 16 per element of the 16-byte vector at +0x1ec
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD8D0, length 64 bytes.
// Callees: none. Shape: the 44-byte element count through the reciprocal multiply (0x2E8BA2E9, `sar 3`, the sign fix-up) then `imul 2Ch`, the 16-byte count by `sar 4 ; shl 4`,
// both folded into one `lea`.
// Leaf: ?Sizeof@CGraphicDataBank@@QBEKXZ
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint pilot): CGraphicDataBank::Sizeof takes the spelling ?Sizeof@CGraphicDataBank@@QBEKXZ (Ego_r and
//   FableWin name sets; engine/CGraphicDataBank.h declares it). Placement: Ego_r object order only (FableWin silent, bracket counts 12/1) and no
//   independent check: ruling R11 tier B alone, a one-source layout-predictor name with a descriptive_names line.
//   Was ?Sizeof@CGraphicDataBank@@QAEJXZ on the row-local model (kept: HEAD's model, its member names).
struct SEntry44_009fd8d0 { unsigned char _body[0x2c]; };
struct SEntry16_009fd8d0 { unsigned char _body[0x10]; };

class CGraphicDataBank { public:
    unsigned char      _pad[0x1e0];
    SEntry44_009fd8d0* m_pEntriesFirst;            // +0x1e0
    SEntry44_009fd8d0* m_pEntriesLast;             // +0x1e4
    SEntry44_009fd8d0* m_pEntriesEnd;              // +0x1e8
    SEntry16_009fd8d0* m_pSlotsFirst;              // +0x1ec
    SEntry16_009fd8d0* m_pSlotsLast;               // +0x1f0
    SEntry16_009fd8d0* m_pSlotsEnd;                // +0x1f4
    unsigned long Sizeof() const;
};

unsigned long CGraphicDataBank::Sizeof() const
{
    return (m_pEntriesEnd - m_pEntriesFirst) * 0x2c + (m_pSlotsEnd - m_pSlotsFirst) * 0x10 + 0x324;
}
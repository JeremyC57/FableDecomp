# Header overlay for 0x009C3FB0 CFileInstaller::ProcessActiveFileForWrite (B13A run 2)

- `engine/CFileInstaller.h`: the current repo header in full plus one additive opt-in,
  `FABLE_RETAIL_CFILEINSTALLER_CACTIVEWRITE_CTOR` (in class CActiveWrite): the constructor
  `CActiveWrite(CFileInstaller* pinstaller, CActiveFile& file, CBufferChunk* pchunk)` with its body visible
  (FableWin.pdb ??0CActiveWrite@CFileInstaller@@QAE@PAV1@AAVCActiveFile@1@PAVCBufferChunk@1@@Z, FableWin 0x030495B0: +0 &file,
  +4 chunk, +0x1C installer). Retail expands it inline at 0x009C3FEA..0x009C3FEF. Without the define the header is unchanged.
- pin_asserts.py: pinned 0.

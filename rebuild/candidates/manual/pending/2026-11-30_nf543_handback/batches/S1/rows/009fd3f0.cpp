// CGraphicInfoFrame::GetBlankTexture()
// Leaf: ?GetBlankTexture@CGraphicInfoFrame@@QBEPBVCTexture@@XZ
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?GetBlankTexture@CGraphicInfoFrame@@QAEPAUCBlankTextureSlot@@XZ respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?GetBlankTexture@CGraphicInfoFrame@@QBEPBVCTexture@@XZ (const, returns const CTexture*: the slot address, cast); engine/CGraphicInfoFrame.h declares it so. Old spelling bound by this row only (tracker rec).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD3F0, oracle length 17 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[ecx+0Ch] ; mov ecx,[eax+1Ch] ; mov edx,[eax+20h] ; lea eax,[edx+ecx*8+2B4h] ; ret
// PDB: CGraphicInfoFrame +0x0C = CGraphicInfo* GraphicInfo; CGraphicInfo +0x1C = ETextureType
// TextureType, +0x20 = CGraphicDataBank* Bank. The data bank keeps one 8-byte "blank texture"
// slot per texture type starting at +0x2B4; this returns the address of the slot for this
// frame's texture type. The slot type is opaque here (manifest return type: CTexture*).

class CTexture;
struct CBlankTextureSlot { unsigned char _slot[8]; };   // 8-byte per-type slot (manifest return type: CTexture*)

class CGraphicDataBank { public:
    unsigned char _pad_0x000[0x2B4];
    CBlankTextureSlot BlankTextures[1];           // +0x2B4 indexed by ETextureType
};

class CGraphicInfo { public:
    unsigned char     Header[0x1C];               // +0x00 CGraphicHeader (PDB)
    long              TextureType;                // +0x1C ETextureType (PDB)
    CGraphicDataBank* Bank;                       // +0x20 (PDB)
};

class CGraphicInfoFrame { public:
    void*          __vftable;                     // +0x00
    unsigned short FrameNum;                      // +0x04 (PDB)
    signed char    SmallMipmapLevel;              // +0x06 (PDB)
    unsigned char  _pad_0x07;
    void*          Data;                          // +0x08 CIVCountedPointer<CFrameData> (PDB)
    CGraphicInfo*  GraphicInfo;                   // +0x0C (PDB)
    const CTexture* GetBlankTexture() const;
};

const CTexture* CGraphicInfoFrame::GetBlankTexture() const
{
    CGraphicInfo* info = this->GraphicInfo;
    return (const CTexture*)&info->Bank->BlankTextures[info->TextureType];
}
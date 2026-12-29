// Leaf: ?Copy@CSimVoicesDef@@UAEXPBVCDefClassBase@@@Z
// CSimVoicesDef::Copy(const CDefClassBase* src) -- copy another CSimVoicesDef: the parent def-class assignment, then the voice entry.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046311F: thiscall, src on the stack (`ret 4`).
// Callees: CParentDefClassBase::operator= @ 0x00431ED0 (??4CParentDefClassBase@@QAEAAV0@ABV0@@Z, both PDBs; declared out of line in
//   engine/CParentDefClassBase.h) on `this` with src, and CSimVoice::operator= @ 0x0046313E (??4CSimVoice@@QAEAAV0@ABV0@@Z, Ego_r /
//   FableWin) on the member at +0x3c with src's member at +0x3c.
// Respell (wfr3 C20, 2026-12-02): the row-local CDefClassBase view with the made-up Copy_00431ed0 is replaced by the engine header's
//   CParentDefClassBase (the RTTI direct base, as the landed 0x00462B10 CBrainDef::Copy recipe), and the stand-in sub-object class
//   SubVoices::Copy(const SubVoices*) by the PDB class CSimVoice and its operator= (no engine header: a row-local declaration).
//   Both calls pass the same pointers as before. Base and member from the PDB / RTTI: rtti_bases.tsv .?AVCSimVoicesDef@@ direct base
//   CParentDefClassBase@0; Ego_r.pdb CSimVoicesDef (92 bytes) member `CSimVoice Entry` at PDB +64 = retail +0x3c (the retail parent is
//   0x39 bytes, packed; Ego_r's 0x3D carries a Dinkumware vector).
// Size mode: 0x0046311F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"

class CSimVoice
{
public:
    CSimVoice& operator=(const CSimVoice& other);                        // 0x0046313E
};

class CSimVoicesDef : public CParentDefClassBase
{
public:
    unsigned char _pad39[3];                                             // +0x39 (the packed parent ends at 0x39; CSimVoice is dword-aligned)
    CSimVoice Entry;                                                     // +0x3c (Ego_r.pdb CSimVoice: 28 bytes, opaque here)
    virtual void Copy(const CDefClassBase* src);
};

void CSimVoicesDef::Copy(const CDefClassBase* src)
{
    const CSimVoicesDef* other = (const CSimVoicesDef*)src;
    CParentDefClassBase::operator=(*other);
    Entry = other->Entry;
}

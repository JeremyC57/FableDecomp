// CMaskedChickenSign::MergeByteD(unsigned short mask, unsigned short value) -- widen the byte field's override mask by the given bits and store the record's own masked bits merged with the masked new value
// Leaf: ?MergeByteD@CMaskedChickenSign@@
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C1BAB0 ?GetGroup@CSoundPlayParameters@@QBEGXZ (was ?GetByteD@CChickenSign@@QBEGXZ)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27D80, 53 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "Navigator_UpdateState" is propagated. Callers: 0x00C2C69D and a code reference at
//   0x00CCA1E9.
// C32X s2ci respell (2026-12-12): GetGroup -> GetPitchSendFaders. Ego_r PDB: LHA::CEventPlayOptions has WhichParams, WhichGainSendFaders,
//   WhichPitchSendFaders, then Params (LHA::CResourceOptions: ... GainSendFaders, PitchSendFaders (ushort), Group (uint) ...). The
//   override record's second 16-bit mask (+6) pairs with this accessor (CMaskedChickenSign::MergeByteD 0x00C27D80 here, Codex pass 32
//   CSoundPlayParameterOverride::ApplyTo 0x00C20580), so it is the PitchSendFaders read; Group is the 32-bit field read at 0x00C1BAC0.
// Callees: CSoundPlayParameters::GetPitchSendFaders @ 0x00C1BAB0, CMaskedChickenSign::SetByteD @ 0x00C27BF0. The word twin is 0x00C27D40.
// Shape: as the word twin: the in-place `mask |= m_byteDMask`, then a named `own` word with `own |= mask & value`
//   (16-bit `and ax,[esi+6]`, `or eax,edx`); a byte-typed merge expression gives byte ops (`and al,cl`).

struct CSoundPlayParameters {                           // the packed parameter record (chunk 433 model, landed 0x00C1BC90)
    unsigned char  m_level;                     // +0x00
    unsigned char  m_offset;                    // +0x01
    unsigned char  m_flags;                     // +0x02
    unsigned char  m_byteD;                     // +0x03
    short          m_wordB;                     // +0x04
    unsigned short m_wordC;                     // +0x06
    short          m_scale;                     // +0x08
    unsigned short m_wordA;                     // +0x0a
    unsigned short m_wordE;                     // +0x0c
    unsigned short m_time;                      // +0x0e
    unsigned short m_rangeMin;                  // +0x10
    unsigned short m_rangeMax;                  // +0x12
    unsigned short GetWordC() const;            // 0x00C1BAA0 (`mov ax,[ecx+6]`)
    unsigned short GetPitchSendFaders() const;  // 0x00C1BAB0 (`movzx ax,byte [ecx+3]`)
    void SetWordC(unsigned short value);        // 0x00C1BBE0
    void SetByteD(unsigned char value);         // 0x00C1BBF0
};

struct CMaskedChickenSign {                     // a CSoundPlayParameters plus per-field override masks
    unsigned long  m_flags;                     // +0x00
    unsigned short m_wordCMask;                 // +0x04 bits of m_wordC this record owns
    unsigned short m_byteDMask;                 // +0x06 bits of m_byteD this record owns
    CSoundPlayParameters   m_sign;                      // +0x08
    void SetWordC(unsigned short mask, unsigned short value);   // 0x00C27BA0 (landed as "vector_EWeaponClass_Umove")
    void SetByteD(unsigned short mask, unsigned char value);    // 0x00C27BF0
    void MergeByteD(unsigned short mask, unsigned short value);
};

void CMaskedChickenSign::MergeByteD(unsigned short mask, unsigned short value)
{
    mask |= m_byteDMask;
    unsigned short own = m_sign.GetPitchSendFaders() & m_byteDMask;
    own |= mask & value;
    SetByteD(mask, (unsigned char)own);
}
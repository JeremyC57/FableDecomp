// CTextureMorphs::TransferBinaryOut(CDataOutputStream& stream) -- write the element count, the raw 24-byte elements and the end marker
// Leaf: ?TransferBinaryOut@CTextureMorphs@@QBEXAAVCDataOutputStream@@@Z
// Identity: ?TransferBinaryOut@CTextureMorphs@@QBEXAAVCDataOutputStream@@@Z in Ego_r.pdb and FableWin.pdb; the landed caller CPersistContext::Transfer<CTextureMorphs> 0x004E7822 binds it. The 24-byte element is that class's entry.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081ACE0, 102 bytes (+ int3 padding).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (x2; the manifest "WriteCBYTE" writes 4 bytes),
//          CDataOutputStream::Write(const void*, long) virtual slot 4 (`call [edx+10h]`).
// Layout: `this` is a three-pointer vector (first +0, last +4); the elements are 44 bytes
//   (the 0x2AAAAAAB / sar 2 reciprocal multiply is a signed divide by 24).
// Shape: the element count is computed twice -- once for the leading WriteLong and once (re-reading both pointers
//   after the call) for the data block; the data pointer is the CSmallVector-style `count ? first : this` select
//   written into the dead this-register; 0x01AB6CBB (outside the image) is a constant end marker, not an address.
//   The same template body is instantiated for 24-, 40- and 12-byte elements at 0x00757500 (44), 0x0081ACE0 (24), 0x0081AD50 (40), 0x0086F590 (12).
class CDataOutputStream { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Write(const void* data, long bytes);  // slot 4
public:
    void WriteSLONG(long);   // 0x00993EB0
};

struct SRecord24 { long m_words[6]; };                // 24-byte element

class CTextureMorphs {
    SRecord24* m_first;                                 // +0x00 the entries, a vector (three pointers)
    SRecord24* m_last;                                  // +0x04
    SRecord24* m_end;                                   // +0x08
    long size() const { return m_last - m_first; }
public:
    void TransferBinaryOut(CDataOutputStream& stream) const;
};

void CTextureMorphs::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(size());
    long count = size();
    stream.Write(count ? (const void*)m_first : (const void*)this, count * sizeof(SRecord24));
    stream.WriteSLONG(0x01AB6CBB);
}

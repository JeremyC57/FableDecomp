// CParticleMorphs::TransferBinaryOut(CDataOutputStream& stream) -- write the element count, the raw 40-byte elements and the end marker
// Leaf: ?TransferBinaryOut@CParticleMorphs@@QBEXAAVCDataOutputStream@@@Z
// Identity: ?TransferBinaryOut@CParticleMorphs@@QBEXAAVCDataOutputStream@@@Z in Ego_r.pdb and FableWin.pdb; the landed caller CPersistContext::Transfer<CParticleMorphs> 0x004E78F2 binds it. The 40-byte element is that class's entry.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081AD50, 102 bytes (+ int3 padding).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (x2; the manifest "WriteCBYTE" writes 4 bytes),
//          CDataOutputStream::Write(const void*, long) virtual slot 4 (`call [edx+10h]`).
// Layout: `this` is a three-pointer vector (first +0, last +4); the elements are 44 bytes
//   (the 0x66666667 / sar 4 reciprocal multiply is a signed divide by 40).
// Shape: the element count is computed twice -- once for the leading WriteLong and once (re-reading both pointers
//   after the call) for the data block; the data pointer is the CSmallVector-style `count ? first : this` select
//   written into the dead this-register; 0x01AB6CBC (outside the image) is a constant end marker, not an address.
//   The same template body is instantiated for 24-, 40- and 12-byte elements at 0x00757500 (44), 0x0081ACE0 (24), 0x0081AD50 (40), 0x0086F590 (12).
class CDataOutputStream { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Write(const void* data, long bytes);  // slot 4
public:
    void WriteSLONG(long);   // 0x00993EB0
};

struct SRecord40 { long m_words[10]; };                // 40-byte element

class CParticleMorphs {
    SRecord40* m_first;                                 // +0x00 the entries, a vector (three pointers)
    SRecord40* m_last;                                  // +0x04
    SRecord40* m_end;                                   // +0x08
    long size() const { return m_last - m_first; }
public:
    void TransferBinaryOut(CDataOutputStream& stream) const;
};

void CParticleMorphs::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(size());
    long count = size();
    stream.Write(count ? (const void*)m_first : (const void*)this, count * sizeof(SRecord40));
    stream.WriteSLONG(0x01AB6CBC);
}

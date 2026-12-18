// Leaf: ?GetActualDataLength@CMediaSample@@UAGJXZ
// Retail 0x00CA9380. Verified ten-byte IMediaSample method, returns the used length at +0x10.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?GetActualDataLength@CMediaSample@@UAGJXZ -- 10 bytes verified against Fable.exe 0x00CA9380
class CMediaSample {
public:
    virtual long __stdcall GetActualDataLength();
private:
    unsigned char m_beforeLength[0xc];
    long m_lActual;
};

long __stdcall CMediaSample::GetActualDataLength()
{
    return m_lActual;
}

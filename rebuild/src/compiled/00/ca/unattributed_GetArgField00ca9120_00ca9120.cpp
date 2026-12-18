// Leaf: ?GetSize@CMediaSample@@UAGJXZ
// Retail 0x00CA9120. Verified ten-byte IMediaSample method, returns the allocated buffer length at +0x14.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/amfilter.cpp) ?GetSize@CMediaSample@@UAGJXZ -- 10 bytes verified against Fable.exe 0x00CA9120
class CMediaSample {
public:
    virtual long __stdcall GetSize();
private:
    unsigned char m_beforeLength[0x10];
    long m_cbBuffer;
};

long __stdcall CMediaSample::GetSize()
{
    return m_cbBuffer;
}

// Leaf: ?BreakConnect@CRendererInputPin@@UAEJXZ
// Retail 0x00CA5170. Verified 31-byte SDK function. Calls the renderer at +0xd8, checks HRESULT and delegates to CBaseInputPin::BreakConnect.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?BreakConnect@CRendererInputPin@@UAEJXZ -- 31 bytes verified against Fable.exe 0x00CA5170
struct CBaseRenderer {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual long BreakConnect();                         // slot 35 (+0x8C)
};

class CBaseInputPin {
public:
    virtual long BreakConnect();
private:
    unsigned char m_pin[0xd4];
};

class CRendererInputPin : public CBaseInputPin {
public:
    virtual long BreakConnect();
private:
    CBaseRenderer* m_pRenderer;
};

long CRendererInputPin::BreakConnect()
{
    long result = m_pRenderer->BreakConnect();
    if (result < 0)
        return result;
    return CBaseInputPin::BreakConnect();
}

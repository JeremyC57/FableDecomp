#ifndef FABLE_CSAL_BUFFER_H
#define FABLE_CSAL_BUFFER_H
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaObject.h"
#include "engine/CodaBufferDesc.h"
#include "engine/CSalOpenALBuffer.h"
// Both original GameCODA CodeView records name the second base and count.
// Retail GetDesc returns this+16, immediately after CCodaObject and this count.
#ifdef FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
// Retail opt-in (CX1_CODAREF_1; add-only, default off): Fable's GameCODA build derives the reference counter from CCodaObject,
// and CSalBufferBase derives from it alone. Evidence: the buffer base ctor 0x00C3C3B0 calls 0x00C3C590 (??0CCodaObject 0x00C4CF20,
// vftable 0x012B5860, count +0x0C = 0); the dtor 0x00C3C5C0 restores 0x012B5860, then jumps to ~CCodaObject 0x00C4CF40; the
// increment / decrement 0x00C3C5D0 / 0x00C3C5F0 read this+0x0C and their seven retail call sites pass the bare buffer pointer.
// This shape differs from SDK 2.10, whose CCodaRefCounter is a 4-byte non-polymorphic second base (CODAApiDbg.lib CodeView);
// the class name and the member bodies are the SDK's (CodaRefCounter.obj), so the name is descriptive. Declarations only: no
// translation unit emits the class's vftable through this opt-in, and CSalBufferBase's virtual slots are unchanged.
class CCodaRefCounter : public CCodaObject {
public:
    CCodaRefCounter();
    ~CCodaRefCounter();
#ifdef FABLE_RETAIL_CSALBUFFER_METHODS
    virtual void Release();                        // slot 1 of the class table 0x012B5860: 0x00C3C5B0, empty; CSalBufferBase and CSalBuffer override it
#endif
    bool IncRefCount();
    void DecRefCount();
#ifdef FABLE_RETAIL_CSALBUFFERBASE_ISUSED
    unsigned int GetRefCount() const { return m_uiRefCount; }   // SDK 2.10 inline ?GetRefCount@CCodaRefCounter@@QBEIXZ
#endif
private:
    unsigned int m_uiRefCount;
};
class CSalBufferBase : public CCodaRefCounter {
#else
class CCodaRefCounter {
    unsigned int m_uiRefCount;
};
class CSalBufferBase : public CCodaObject, public CCodaRefCounter {
#endif
public:
#ifdef FABLE_RETAIL_CSALBUFFER_METHODS
    // Retail opt-in (R1; with FABLE_RETAIL_CCODAREFCOUNTER_OBJECT and FABLE_RETAIL_PASS22_CCODA3D_CREATE; add-only, default off): the
    // members of SDK 2.10 SalBufferBase.obj / SalBuffer.obj in the slot order of Fable's tables 0x012B4F74 and 0x012B4F84
    // (0 destructor, 1 Release, 2 SetLocalDesc, 3 SetRemoteDesc). Create and SetLocalDesc of the base are byte-identical to the SDK.
    CSalBufferBase();
    virtual ~CSalBufferBase();
    virtual void Release();
    int Create(const _CBUFFERDESC& desc);
    int SetData(const _CBUFFERDESC* pDesc);
protected:
    virtual int SetLocalDesc(const _CBUFFERDESC& desc);
    virtual int SetRemoteDesc(const _CBUFFERDESC& desc);
public:
#endif
    const _CBUFFERDESC& GetDesc() const;
#ifdef FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
    // Retail opt-in (CX1_CODASNP_1; default off, add-only): SDK 2.10 inline ?IsRemote@CSalBufferBase@@QBE_NXZ (CODAApiDbg.lib
    // SalBufferBase.obj COMDAT: the status word masked with 4 and converted to bool); CanPlayBuffer 0x00C43D30 inlines it.
    bool IsRemote() const { return (bool)(m_ffStatus & 4); }
#endif
#ifdef FABLE_RETAIL_CSALBUFFERBASE_ISUSED
    // Retail opt-in (row 0x00C35990; default off, add-only; with FABLE_RETAIL_CCODAREFCOUNTER_OBJECT): SDK 2.10 inlines
    // ?IsStreaming@CSalBufferBase@@QBE_NXZ (status word masked with 8) and ?IsUsed@CSalBufferBase@@QBE_NXZ (GetRefCount not 0).
    bool IsStreaming() const { return (bool)(m_ffStatus & 8); }
    bool IsUsed() const { return GetRefCount() != 0; }
#endif
protected:
    _CBUFFERDESC m_Desc;
    unsigned int m_ffStatus;
};
class CSalBuffer : public CSalBufferBase {
#ifdef FABLE_RETAIL_CSALBUFFER_METHODS
public:
    CSalBuffer();
    virtual ~CSalBuffer();
    virtual void Release();
    int Create(const _CBUFFERDESC& desc);
    virtual int SetLocalDesc(const _CBUFFERDESC& desc);
private:
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_LIFETIME
// Retail opt-in (row 0x00C3CDE0; default off): the vtable slots 0 and 1 of the buffer, SDK 2.10 ??_G and ?Release@CSalBuffer@@UAEXXZ.
public:
    virtual ~CSalBuffer();
    virtual void Release();
private:
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND
    // Inferred: the native voice reads the private m_OALBuffer directly (CSalOpenALVoice::GetBufferID 0x00C724F0:
    // mov ecx,[eax+30h] on the buffer reference, no accessor call); friendship keeps the proven member access.
    friend class CSalOpenALVoice;
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_USE_PORT30
public:
    int Use();
private:
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER
// Opt-in (NFB28 run oal2d_gb, row 0x00C73340; add-only): SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj COMDAT
// ?GetOpenALBuffer@CSalBuffer@@QAEAAVCSalOpenALBuffer@@XZ (lea eax,[ecx+30h] ; ret), inlined by ?GetBufferID@CSalOpenAL2DVoice
// (retail 0x00C7334B add esi,30h).
public:
    CSalOpenALBuffer& GetOpenALBuffer() { return m_OALBuffer; }
private:
#endif
    CSalOpenALBuffer m_OALBuffer;
};
#endif
#endif

// Leaf: ?Pause@CVideoSys@@QAE_NXZ
// CVideoSys::Pause() -- when a movie is loaded, pause the graph, wait for State_Paused and record state 2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3B1C0, length 48 bytes.
// Callees: CVideoSys::WaitForState @ 0x00A3B0F0 (this chunk), IMediaControl::Pause (slot 8).
// Shape: `State == 0` early `xor al,al` return (an unsigned char result: no `xor eax,eax`), then the
// COM call, `push 1 ; call WaitForState`, `mov dword ptr [esi+28h],2` and `mov al,1`.
// Model: engine/CVideoSys.h (PDB) has the DirectShow interface pointers at +0..+0x1c, the texture renderer
// at +0x20, PlayMode +0x24, State +0x28, RenderVideo +0x2c; the interfaces are modelled as COM vtables
// (`virtual __stdcall`, `this` pushed) in IDispatch slot order (IMediaControl: Run 7, Pause 8, Stop 9,
// GetState 10; IMediaPosition: get_Duration 7, get_CurrentPosition 9; IBasicAudio: put_Volume 7).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CVIDEOSYS
#define FABLE_RETAIL_CSUBTITLE_STRUCT
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CVideoSys.h"
#include "engine/CTextureRenderer.h"
struct IDispatchRetail {
    virtual long __stdcall QueryInterface(void* iid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetTypeInfoCount(unsigned int* count);
    virtual long __stdcall GetTypeInfo(unsigned int index, unsigned long lcid, void** info);
    virtual long __stdcall GetIDsOfNames(void* iid, void* names, unsigned int count, unsigned long lcid, long* ids);
    virtual long __stdcall Invoke(long id, void* iid, unsigned long lcid, unsigned short flags, void* params, void* result, void* excep, unsigned int* err);
};
struct IMediaControl : IDispatchRetail {
    virtual long __stdcall Run();                                   // slot 7  (+0x1c)
    virtual long __stdcall Pause();                                 // slot 8  (+0x20)
    virtual long __stdcall Stop();                                  // slot 9  (+0x24)
    virtual long __stdcall GetState(long timeout, long* state);     // slot 10 (+0x28)
};
struct IMediaPosition : IDispatchRetail {
    virtual long __stdcall get_Duration(double* length);            // slot 7  (+0x1c)
    virtual long __stdcall put_CurrentPosition(double time);        // slot 8  (+0x20)
    virtual long __stdcall get_CurrentPosition(double* time);       // slot 9  (+0x24)
};
struct IBasicAudio : IDispatchRetail {
    virtual long __stdcall put_Volume(long volume);                 // slot 7  (+0x1c)
};


bool CVideoSys::Pause()
{
    if (State == 0)
        return 0;
    MControl->Pause();
    WaitForState((_FilterState)1);
    State = 2;
    return 1;
}
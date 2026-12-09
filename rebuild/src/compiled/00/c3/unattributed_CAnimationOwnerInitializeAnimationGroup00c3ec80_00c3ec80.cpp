// CSalPlatform::CreateSwDirectSound(params) -- EH-framed: builds the DirectSound output stream (0x18 bytes, CCodaObjectBase::operator new =
// _CodaMalloc 0x00C3C360, null-checked; constructor @ 0x00C572F0; EH state 0 frees the raw block) into m_pOutputStream (+0x180) and opens it
// through slot 1 (Create) with params->pGuid / params->hWnd and false, deleting it (virtual destructor, slot 0) on failure; with a hardware
// layer (m_pHw, +0x1D4) a second DirectSound output for the reverb send (constructor @ 0x00C56D30, its raw block homed in the dead argument
// slot; state 1) goes into m_pReverbOutputStream (+0x184) and is opened the same way, a failure deleting both; true when every step succeeded.
// Leaf: ?CreateSwDirectSound@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EC80, oracle length 388 bytes. Built under /EHsc.
// Retail bytes:  ... push ecx ; push ebx ; push esi ; push 18h ; mov esi,ecx ; call _CodaMalloc ; add esp,4 ; mov [esp+8],eax ; xor ebx,ebx ; cmp eax,ebx ; mov [esp+14h],ebx ; je null ; mov ecx,eax ; call ctor A ; jmp got ; null: xor eax,eax ; got: cmp eax,ebx ; mov dword ptr [esp+14h],-1 ; mov [esi+180h],eax ; jne open ; ... xor al,al ; ... ret 4 ; open: mov edx,[eax] ; push edi ; mov edi,[esp+20h] ; mov ecx,[edi+14h] ; push ebx ; push ecx ; mov ecx,[edi+10h] ; push ecx ; mov ecx,eax ; call [edx+4] ; test al,al ; jne second ; mov ecx,[esi+180h] ; cmp ecx,ebx ; je a ; mov edx,[ecx] ; push 1 ; call [edx] ; a: pop edi ; mov [esi+180h],ebx ; ... xor al,al ; ... ret 4 ; second: cmp [esi+1D4h],ebx ; je ok ; push 18h ; call _CodaMalloc ; add esp,4 ; mov [esp+20h],eax ; cmp eax,ebx ; mov dword ptr [esp+18h],1 ; je null2 ; mov ecx,eax ; call ctor B ; jmp got2 ; null2: xor eax,eax ; got2: cmp eax,ebx ; mov dword ptr [esp+18h],-1 ; mov [esi+184h],eax ; jne open2 ; (delete +180h) ; ... xor al,al ; ... ret 4 ; open2: ... call [edx+4] ; test al,al ; jne ok ; (delete +180h ; delete +184h) ; ... xor al,al ; ... ret 4 ; ok: ... mov al,1 ; ... ret 4
// Name (NFB35 run csd, resolves T3 rename2): the self is the spelling the landed caller 0x00C3F9D0 (?CreateSw@CSalPlatform, cases 2 and 0
//   of params->SWOutputDevice) already binds to this address through engine/CSalPlatform.h. Descriptive: the GameCODA 2.10 SDK has no
//   such member (its CSalPlatform::CreateSw builds the outputs in line); retail's fork split it out. The manifest's
//   "CTCHeroStats_InitializeAnimationGroup" is a propagated label.
// Model: `this` is engine/CSalPlatform.h; the two output classes are still named by address (the DirectSound output class cut gives them
//   engine/CSalOutputDs.h); they derive from engine/CSalOutputKS.h's CSalOutput, whose slot 1 is Create(const GUID*, HWND, bool).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#include "engine/CSalPlatform.h"
#include "engine/CSalOutputKS.h"

class CGroupA_00c3ec80 : public CSalOutput {       // 0x18 bytes, vftable 0x012B8DF8
public:
    CGroupA_00c3ec80();                            // 0x00C572F0
    virtual ~CGroupA_00c3ec80();
    virtual bool Create(const GUID*, HWND, bool);
    virtual void Release();
    virtual bool CreateBuffer(unsigned int, unsigned int);
    virtual void ReleaseBuffer();
    virtual bool FrameIsReady();
    virtual void* FrameLock();
    virtual void FrameUnlock(void*);
    virtual unsigned int GetMinBufferSamples() const;
private:
    unsigned char _body[0x14];
};
class CGroupB_00c3ec80 : public CSalOutput {       // 0x18 bytes, vftable 0x012B8D98
public:
    CGroupB_00c3ec80();                            // 0x00C56D30
    virtual ~CGroupB_00c3ec80();
    virtual bool Create(const GUID*, HWND, bool);
    virtual void Release();
    virtual bool CreateBuffer(unsigned int, unsigned int);
    virtual void ReleaseBuffer();
    virtual bool FrameIsReady();
    virtual void* FrameLock();
    virtual void FrameUnlock(void*);
    virtual unsigned int GetMinBufferSamples() const;
private:
    unsigned char _body[0x14];
};

bool CSalPlatform::CreateSwDirectSound(const CPLATFORMDESC* params)
{
    m_pOutputStream = new CGroupA_00c3ec80;
    if (!m_pOutputStream)
        return false;
    if (!m_pOutputStream->Create(params->pGuid, (HWND)params->hWnd, false)) {
        delete m_pOutputStream;
        m_pOutputStream = 0;
        return false;
    }
    if (m_pHw != 0) {
        m_pReverbOutputStream = new CGroupB_00c3ec80;
        if (!m_pReverbOutputStream) {
            delete m_pOutputStream;
            m_pOutputStream = 0;
            return false;
        }
        if (!m_pReverbOutputStream->Create(params->pGuid, (HWND)params->hWnd, false)) {
            delete m_pOutputStream;
            m_pOutputStream = 0;
            delete m_pReverbOutputStream;
            m_pReverbOutputStream = 0;
            return false;
        }
    }
    return true;
}

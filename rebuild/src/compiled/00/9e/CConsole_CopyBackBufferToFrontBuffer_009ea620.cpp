// CConsole::CopyFrontBufferToBackBuffer  retail 0x009ea620

class CCharString { public:
    void* Data;
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
};

struct ConBuffer {
    CCharString   data;    // +0x00
    unsigned char flag;    // +0x04
    int           extra;   // +0x08
    int           pad;     // +0x0C
};

class CConsole { public:
    char      pad0[0x20];  // +0x00
    ConBuffer front;       // +0x20 (FrontCommandLine)
    ConBuffer back;        // +0x30 (BackCommandLine)
private:
    void CopyFrontBufferToBackBuffer();
};

void CConsole::CopyFrontBufferToBackBuffer()
{
    this->back.data = this->front.data;
    this->back.flag = this->front.flag;
    int* pd = &this->back.extra;
    int* ps = &this->front.extra;
    *pd = *ps;
}
// Naming (NF493, 2026-11-29): self ?CopyBackBufferToFrontBuffer@CConsole@@QAEXXZ -> ?CopyFrontBufferToBackBuffer@CConsole@@AAEXXZ (both PDB sets; NF492: this body copies the lower command line (+0x20, Front) into the higher (+0x30, Back), as Ego_r CopyFrontBufferToBackBuffer; the field names were swapped to match).

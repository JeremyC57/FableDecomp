#include <cstdio>

struct CUIState;

struct CInstanceStopMailbox {
    void* Receive(void* out);
};

static CUIState* g_ret;
static CInstanceStopMailbox* g_seen_self;
static void* g_seen_out;

void* CInstanceStopMailbox::Receive(void* out)
{
    g_seen_self = this;
    g_seen_out = out;
    return g_ret;
}

struct CComponent {
    char pad[0xd8];
    CInstanceStopMailbox inner;
};

CUIState* __fastcall CComponent_GetCurrentState(CComponent* self)
{
    int tmp;
    return static_cast<CUIState*>(self->inner.Receive(&tmp));
}

int main()
{
    CComponent c;
    g_ret = (CUIState*)0x12345678;
    CUIState* r = CComponent_GetCurrentState(&c);
    if (r != (CUIState*)0x12345678) { std::printf("FAIL ret\n"); return 1; }
    if (g_seen_self != &c.inner) { std::printf("FAIL self\n"); return 1; }
    if ((char*)g_seen_self - (char*)&c != 0xd8) { std::printf("FAIL off\n"); return 1; }
    std::printf("CComponent_00c38af0_TEST PASS\n");
    return 0;
}
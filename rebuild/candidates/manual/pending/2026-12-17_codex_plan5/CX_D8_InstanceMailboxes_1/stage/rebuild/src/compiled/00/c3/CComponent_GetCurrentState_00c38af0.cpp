// Leaf: ?CComponent_GetCurrentState@@YIPAUCUIState@@PAUCComponent@@@Z
struct CUIState;

struct CInstanceStopMailbox {
    void* Receive(void* out);
};

struct CComponent {
    char pad[0xd8];
    CInstanceStopMailbox inner;
};

CUIState* __fastcall CComponent_GetCurrentState(CComponent* self)
{
    int tmp;
    return static_cast<CUIState*>(self->inner.Receive(&tmp));
}
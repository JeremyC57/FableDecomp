// CGameScriptInterface::FastForwardTimeTo(float timeOfDay, float speed) const -- wrap the time of day below 24 hours and fast-forward the game time manager to that fraction of a day
// Leaf: ?FastForwardTimeTo@CGameScriptInterface@@UBEXMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088FE90.
// Identity: Ego_r / FableWin ?FastForwardTimeTo@CGameScriptInterface@@UBEXMM@Z, a virtual of the class (RTTI slot; plan 3 kit S2_04: was
//   declared non-virtual, the same code).
class CGameTimeManager
{
public:
    void FastForwardTimeTo(float timeOfDay, float speed);
};

class CGameScriptInterface
{
public:
    virtual void FastForwardTimeTo(float timeOfDay, float speed) const;   // virtual (RTTI slot; plan 3 kit S2_04)
};

struct SelfOverlay
{
    unsigned char pad00[0x04];
    void* field04;
};

struct Field04Overlay
{
    unsigned char pad00[0x1C];
    CGameTimeManager* field1C;
};



void CGameScriptInterface::FastForwardTimeTo(
    float timeOfDay,
    float speed) const
{
    while (timeOfDay >= 24.0f)
    {
        timeOfDay -= 24.0f;
    }

    const SelfOverlay* self = (const SelfOverlay*)this;
    const Field04Overlay* field04 = (const Field04Overlay*)self->field04;
    field04->field1C->FastForwardTimeTo(
        timeOfDay * (1.0f / 24.0f),
        speed);
}
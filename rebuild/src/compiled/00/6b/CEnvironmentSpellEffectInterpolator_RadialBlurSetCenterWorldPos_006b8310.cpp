// CEnvironmentSpellEffectInterpolator::RadialBlurSetCenterWorldPos(void* position, void* a) -- set the radial-blur priority stack's area centre (both variants) and its area track position (both variants, with 1)
// Leaf: ?RadialBlurSetCenterWorldPos@CEnvironmentSpellEffectInterpolator@@QAEXPAXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8310, length 61 bytes.
// Callees: CScreenEffectPriorityStack::SetAreaCenter @ 0x00881010 and @ 0x008810C0 (position, a), SetAreaTrackPos @ 0x00881150 and @ 0x008811D0 (position, 1), all on
// the stack at +0x90. Shape: the two arguments live in edi / ebx, the stack address in esi; four `push ; push ; mov ecx,esi ; call` groups; `ret 8`.
enum ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION;
class C3DVector;
namespace NScreenEffect { struct CScreenEffectPriorityStack {
    void SetAreaCenter(void* position, const C3DVector& pos);         // 0x00881010
    void SetBlurCenter(void* position, const C3DVector& pos);        // 0x008810C0
    void SetAreaTrackPos(void* position, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION flag);     // 0x00881150
    void SetBlurTrackPos(void* position, ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION flag);    // 0x008811D0
}; } using NScreenEffect::CScreenEffectPriorityStack;

class CEnvironmentSpellEffectInterpolator { public:
    unsigned char              _pad[0x90];
    CScreenEffectPriorityStack m_radialBlurStack;  // +0x90
    void RadialBlurSetCenterWorldPos(void* position, const C3DVector& pos);
};

void CEnvironmentSpellEffectInterpolator::RadialBlurSetCenterWorldPos(void* position, const C3DVector& pos)
{
    m_radialBlurStack.SetAreaCenter(position, pos);
    m_radialBlurStack.SetBlurCenter(position, pos);
    m_radialBlurStack.SetAreaTrackPos(position, (ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION)1);
    m_radialBlurStack.SetBlurTrackPos(position, (ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION)1);
}
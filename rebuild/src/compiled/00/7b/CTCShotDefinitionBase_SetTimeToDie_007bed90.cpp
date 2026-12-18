// CTCShotDefinitionBase::SetTimeToDie(float) -- schedules the shot's death a number of seconds from the current world frame
// Leaf: ?SetDieInSeconds@CTCShotDefinitionBase@NThingShot@@IAEXM@Z
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BED90, 53 bytes (+11 int3 padding). Manifest label
// "CTCHeroExperience::AddSuccessfulBlockParry" is propagated from an unrelated body: the store is
// CTCShotDefinitionBase::DieOnFrame (+0x60 in retail, PDB +0x64 -- the HitThingsList vector ahead of it is 12
// bytes, not 16), the field IsToDie (0x007BED10) compares against GetWorldFrame(). The only caller is
// NThingShot::CTCShotDefinitionTearInGround vtable slot 41 (0x007BBE24), which passes a float constant.
// Callees: GetWorldFrame() @ 0x0049D870 (returns the global @ 0x013B89BC), __ftol2 @ 0x00BFEA70.
// Globals: frames-per-second long @ 0x01375550 (15).
//
// Shape: the frame-rate global is copied into a frame slot BEFORE the call (`mov eax,[g] ; mov [esp+8],eax`):
// the source reads it first, so its value must survive the call; then `fild frame ; fild fps ; fmul seconds ;
// faddp` and __ftol2 into DieOnFrame. Written `(long)(CMainGameComponent::GetConstantFPS() * seconds + GetWorldFrame())` VC7.1
// hoists the call and `fild`s the global afterwards; the rate has to be read into a named local first.
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SELFROWS_P3_A1_1
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};                           // 0x0049D870

void NThingShot::CTCShotDefinitionBase::SetDieInSeconds(float seconds)
{
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    DieOnFrame = (long)(framesPerSecond * seconds + CWorld::GetFrame());
}

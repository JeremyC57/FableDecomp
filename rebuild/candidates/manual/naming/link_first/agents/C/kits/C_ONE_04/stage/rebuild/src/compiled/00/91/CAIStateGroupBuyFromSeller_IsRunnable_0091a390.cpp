// Leaf: ?IsRunnable@CAIStateGroup_BuyFromSeller@@UAE_NXZ
// CAIStateGroup_BuyFromSeller::IsRunnable()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091A390, length 73 bytes.
// Callees: GFGetFrameCount @ 0x0049D870 (__fastcall, reads the frame counter global),
// CAIStateGroup_WorkBase::IsInWorkHours @ 0x0091A6F0, HasSeller @ 0x0091A630 (bool: the
// creature's seller list at +0x12c holds exactly two entries), AcquireSeller @ 0x0091A9B0.
// Globals: frames-per-second long @ 0x01375550 (the idiv), the minimum seconds between buys
// (unsigned long @ 0x0138C694, hence the unsigned `jbe`).
// Runnable when enough seconds passed since FrameLastBought (+0x14, engine header), the shop
// is open, and a seller is (or can be) acquired; the final `test al,al ; setne al` is the
// `? true : false` form of the second HasSeller test.
// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 is ?ConstantFPS@CMainGameComponent@@1JA (protected static long,
//   engine/CMainGameComponent.h), read through the inline public accessor GetConstantFPS() (Ego_r + FableWin
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ) as retail code outside the class does; was the row-local stand-in g_framesPerSecond.
#include "engine/CMainGameComponent.h"
extern unsigned long TIME_BEFORE_MORE_PURCHASING;   // 0x0138C694
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};          // 0x0049D870

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    unsigned char _pad[0x10];               // +0x4..+0x13
};

// NF127 (2026-11-20, q4946): the row-local CAIStateGroup_WorkBase respelled in place as the class template it is (Ego_r.pdb 0x0093E1A0 +
//   FableWin.pdb 0x02BA9910 ?IsInWorkHours@?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@@@IBE_NXZ: protected const member of
//   CAIStateGroup_WorkBase<CAIStateGroupBase>; engine/CAIStateGroup_WorkBase.h declares the same template); was ?IsInWorkHours@CAIStateGroup_WorkBase@@QAE_NXZ.
template<class Base> struct CAIStateGroup_WorkBase : Base {
protected:
    bool IsInWorkHours() const;             // 0x0091A6F0
    void AcquireSeller();                   // 0x0091A9B0 Ego_r.pdb 0x0093E470 / FableWin.pdb 0x02BC8D20 protected (NF127)
public:
    bool HasSeller() const;                 // 0x0091A630 (the landed self row's spelling, public const)
};

struct CAIStateGroup_BuyFromSeller : CAIStateGroup_WorkBase<CAIStateGroupBase> {
    long FrameLastBought;                   // +0x14
    virtual bool IsRunnable();
};

bool CAIStateGroup_BuyFromSeller::IsRunnable()
{
    long frames = CWorld::GetFrame() - FrameLastBought;
    if (frames / CMainGameComponent::GetConstantFPS() > TIME_BEFORE_MORE_PURCHASING && IsInWorkHours()) {
        if (!HasSeller())
            AcquireSeller();
        return HasSeller() ? true : false;
    }
    return false;
}
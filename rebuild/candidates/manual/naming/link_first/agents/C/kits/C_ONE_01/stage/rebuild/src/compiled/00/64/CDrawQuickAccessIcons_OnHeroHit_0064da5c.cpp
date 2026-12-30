// Leaf: ?OnHeroHit@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ
#pragma optimize("s",on)
struct OH { char pad[0x2c]; int f2c; char pad2[0x34-0x30]; char f34; };
// Naming (NF481 gen): 0x0064B668 ?ClearSoundEffects@CDrawQuickAccessIcons@NPlayerGui@@QAEXXZ (was ?h_0064da5c@@YIXPAUOH@@@Z, MEMBER)
namespace NPlayerGui { class CDrawQuickAccessIcons { public: void ClearSoundEffects(void);  public: void OnHeroHit(); public: }; }  /* NF481: PDB declaration (bodiless, r3) */
void NPlayerGui::CDrawQuickAccessIcons::OnHeroHit()
{
    OH* icons = (OH*)this; reinterpret_cast<NPlayerGui::CDrawQuickAccessIcons*>(icons)->ClearSoundEffects(); icons->f2c = -1; icons->f34 = 0; }
#ifndef FABLE_ENGINE_CAGRAPHICAPPEARANCECOMPONENT_H
#define FABLE_ENGINE_CAGRAPHICAPPEARANCECOMPONENT_H
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
// Full original Ego_r 0x29e64 interface; all five virtual slots retained.
namespace NGraphicAppearance {
class CTCGraphicAppearance; class CGraphicAppearanceDrawInfo; class CMeshInfo;
class CAGraphicAppearanceComponent {
public:
#ifdef FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
 // Off by default. The empty constructor and destructor with their bodies: Fable.exe has both inline in every derived class (only the store of the
 // class table 0x0125A170 is left, e.g. 0x0077B250 and 0x0077B290); FableWin.pdb ??0 / ??1CAGraphicAppearanceComponent@NGraphicAppearance@@QAE@XZ.
 ~CAGraphicAppearanceComponent() { }
#else
 ~CAGraphicAppearanceComponent();
#endif
 virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance & p0, const NGraphicAppearance::CGraphicAppearanceDrawInfo & p1) = 0;
 virtual void OnAppearanceClear() = 0;
 virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo,std::allocator<NGraphicAppearance::CMeshInfo> > & p0) const;
 virtual void GetTexturesUsed(std::vector<long,std::allocator<long> > & p0) const;
 virtual bool IsAppearanceSentEveryRenderFrame();
 CAGraphicAppearanceComponent(const NGraphicAppearance::CAGraphicAppearanceComponent & p0);
#ifdef FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
 CAGraphicAppearanceComponent() { }
#else
 CAGraphicAppearanceComponent();
#endif
 NGraphicAppearance::CAGraphicAppearanceComponent & operator=(const NGraphicAppearance::CAGraphicAppearanceComponent & p0);
};
}
#endif

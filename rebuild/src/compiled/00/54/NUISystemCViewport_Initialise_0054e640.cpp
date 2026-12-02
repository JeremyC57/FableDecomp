// NUISystem::CViewport::Initialise() -- initialise the changing-state component, then size the viewport to the frame of its graphic in the UI manager's graphics bank
// Leaf: ?Initialise@CViewport@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054E640, 176 bytes through `ret` 0x0054E6EF. RTTI vtable 0x01249A5C slot 43 is CViewport's.
// Callees: NUISystem::CChangingStateComponent::Initialise @ 0x0052C730 (called qualified), CManager::GetInstance @ 0x0041E5F2 (twice), the graphics
//   bank's virtual GetGraphicFrameWidth / GetGraphicFrameHeight (frame 0) through the inline CManager::GetGraphicsBank() counted-pointer copy,
//   whose temporary is released inline (DeleteFunc on the data, then operator delete of the info record).
// Header port (wfr3 C13, 2026-12-02): the row-local CChangingStateComponentInitialiseCalls / CViewportInitialiseView views, the local NUISystem::CManager
//   and the CSpriteGraphicsPointer / CGraphicDataBankCalls stand-ins are replaced by engine/NUISystem_CViewport.h (GraphicIndex +0x170;
//   CComponent::Size +0xcc), engine/NUISystem_CManager.h (GetGraphicsBank, PGraphicsBank +0x10) and engine/CGraphicDataBank.h (_GRAPHICSIZE + _FRAMESIZE opt-ins: GetGraphicFrameWidth / Height at slots 21 / 22). The self respells
//   to the PDB ?Initialise@CViewport@NUISystem@@UAEXXZ (Ego_r / FableWin) and the base call to ?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ.
// Counted-pointer COMDATs (the landed TU-mate recipe of 0x00554740 CMorphingSprite::Draw): the GetGraphicsBank temporary's release expands
//   in the leaf; the pick-any copies VC7.1 still emits take their size-TU owners' bodies (~CCountedPointer<CGraphicDataBank> 0x004194B5,
//   ReleaseData 0x00419108) through FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, _CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY and the /Os destructor
//   specialisation below.
#define FABLE_RETAIL_CCOUNTEDPOINTER_CGRAPHICDATABANK_RELEASEDATA_SIZE_BODY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICSIZE
#define FABLE_RETAIL_CGRAPHICDATABANK_FRAMESIZE
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
class CGraphicDataBank;
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline CCountedPointer<CGraphicDataBank>::~CCountedPointer(){ReleaseData();}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicDataBank.h"
namespace NUISystem {
void CViewport::Initialise()
{
    CChangingStateComponent::Initialise();
    Size.X = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameWidth(GraphicIndex, 0);
    Size.Y = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameHeight(GraphicIndex, 0);
}
}

// NUISystem::CSprite::Initialise() -- initialise the changing-state component, then size the sprite to frame 0 of its graphic in the UI manager's graphics bank
// Leaf: ?Initialise@CSprite@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041A8D0, 176 bytes. Slot 43 of CSprite's first class table 0x0122F5D4 (RTTI .?AVCSprite@NUISystem@@); name in Ego_r.pdb and FableWin.pdb.
// Callees: CChangingStateComponent::Initialise 0x0052C730 (called qualified), CManager::GetInstance 0x0041E5F2 (twice), and the graphics bank's virtual
//   GetGraphicFrameWidth / GetGraphicFrameHeight (slots 21 and 22) through the inline CManager::GetGraphicsBank(), whose temporary is released in place.
// Same text as the landed CViewport::Initialise 0x0054E640. The pick-any copies of ~CCountedPointer<CGraphicDataBank> (0x004194B5) and ReleaseData (0x00419108)
//   are size-shaped in Fable.exe, hence the two switches and the specialization below.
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
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CGraphicDataBank.h"
namespace NUISystem {
void CSprite::Initialise()
{
    CChangingStateComponent::Initialise();
    Size.X = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameWidth(GraphicIndex, 0);
    Size.Y = (float)CManager::GetInstance()->GetGraphicsBank()->GetGraphicFrameHeight(GraphicIndex, 0);
}
}

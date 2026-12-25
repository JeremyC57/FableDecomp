// NPlayerGui::CDrawGuildSeal::CDrawGuildSeal(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), own vtable, flags and flash cleared, fade
//   built, reminder timer and level-up positions cleared, the level-up graphic read from the GUI def, the message queue built and ten primitive handles
//   reserved.
// Leaf: ??0CDrawGuildSeal@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00651904, 104 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65, CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 (on +0x30), CPlayerGui::PeekGuiDef @
//   0x00438570 (`__fastcall`, no arguments; its +0x1bc word is the guild-seal level-up graphic), queue<pair<CCharString,long>>::queue() @ 0x00656D0B
//   (Messages +0x68), vector<CEnginePrimitiveHandle>::resize @ 0x00443F90 (PrimitiveHandles +0x1c, 10). Vtable 0x0125A6BC.
// Layout: Ego_r.pdb CDrawGuildSeal (136 bytes): Enabled +0x2c, ReadyToLevelUp +0x2d, FlashAlpha +0x2e, FlashCycles +0x30, FadeInOut +0x34, ReminderTime
//   +0x50, LevelUpPositions +0x54, LevelUpGraphic +0x64, CurrentMessageEndFrame +0x68, NextMessageDelayEndFrame +0x6c, Messages +0x70; retail 4 lower up
//   to the positions vector and 8 lower after it (12-byte vectors in the shipped build).
// Shape: size TU with pass-through base arguments; one zero register (ebx) shared by every integer zero; the positions vector is an inline member
//   constructor stored directly; all members in the initialiser list in declaration order.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
class CEnginePrimitivePrepareInfo;
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawGuildSeal::CDrawGuildSeal(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList), Enabled(false), ReadyToLevelUp(false), FlashAlpha(0), FlashCycles(0), ReminderTime(0.0f),
      LevelUpGraphic(CPlayerGui::PeekGuiDef().DPadGuildSealLevelUpGraphic), CurrentMessageEndFrame(0), NextMessageDelayEndFrame(0)
{
    PrimitiveHandles.resize(10);
}
}

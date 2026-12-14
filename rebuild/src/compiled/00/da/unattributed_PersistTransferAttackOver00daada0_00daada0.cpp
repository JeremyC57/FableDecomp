// NScript::CQ_NewOakValeIntroScript::OnPersist(CPersistContext* context) -- persists the "AttackOver" flag at +0x50
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DAADA0, oracle length 33 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ecx ; lea eax,[esp+3] ; push eax ; add ecx,0x50 ; push ecx ; mov ecx,[esp+10h] ; push offset "AttackOver" ; mov byte ptr [esp+0Fh],0 ; call CPersistContext::Transfer<signed char> ; pop ecx ; ret 4
// Virtual persist hook (slot 1 of this class's vtable): transfers the single byte member at
// +0x50 through CPersistContext::Transfer<signed char>(name, value, default) @ 0x004045C0,
// with a zero default built in a one-byte stack temporary. The member name is taken
// from the persisted key. One of 44 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00daada0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnPersist@CQ_NewOakValeIntroScript@NScript@@UAEXAAVCPersistContext@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00DE7C60 and FableWin 03804C80. Slot 4 of the quest table.
// The persisted key agrees with the boolean at +0x50 reset by Init.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CQ_NewOakValeIntroScript.h"
#include "engine/CPersistContext.h"

void NScript::CQ_NewOakValeIntroScript::OnPersist(CPersistContext& context)
{
    context.Transfer("AttackOver", AttackOver, false);
}

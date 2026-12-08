# 00ee4dd0 header opt-ins -- touches A-area header? no (CV_* script header, T1B1 area)

1. `engine/CV_TourGuideScript.h` -- `FABLE_RETAIL_CV_TOURGUIDESCRIPT_FOLLOWER` (copied fresh from today's repo header 2026-12-08;
   add-only). The chunk 841 opt-in (pending/2026-11-07_linux_hand841/hdr) re-applied: `#include "engine/CEntityScriptBase.h"` and the
   nested entity script CTourGuideFollower (Ego_r.pdb struct_layouts_egor.tsv, 0x20: ParentClass pointer +0x14 as the landed Alloc
   0x00EE4CF0 stores it, PMasterData +0x18, FollowerSpokenToHeroThisWaypoint +0x1c cleared by the landed Init 0x00EE4DA0; entity
   vtable 0x012F5160 slots 0..3 = 0x00EE4DB0 / 0x00EE4DD0 Main / 0x00EE4DA0 Init / 0x00EE4D90 GetParentScript; Main / Init private
   in Ego_r.pdb + FableWin.pdb). Default branch token-identical; pin_asserts run.

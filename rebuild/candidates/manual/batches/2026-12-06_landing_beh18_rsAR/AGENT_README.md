# runs/rsAR (agent BEH18, PRIORITY beh18): 0x004C8DA0 CThing::OnCollision drops its last local class (CTCAssassinRush)
- Header (HEADERS/engine/CTCAssassinRush.h, granted in BRIEF_BEH18): add-only opt-in `FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR` at the
  top of the class: public `static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ASSASSIN_RUSH; }` (FableWin.pdb
  ?StatGetInterfaceType@CTCAssassinRush@@SI?AW4ETCInterfaceType@@XZ 0x01CFF960, one PDB set) and `void SetThingCollisionPtr(CThing*)`
  (Ego_r 0x004CDCD0 + FableWin 0x01CF9410 ?SetThingCollisionPtr@CTCAssassinRush@@QAEXPAVCThing@@@Z; retail 0x004CBFB0), then `private:`
  (the members stay private as before). No layout change. The unpinned `FABLE_STATIC_ASSERT(sizeof==0xa8)` moved 40 -> 49: pinned
  `FABLE_STATIC_ASSERT_AT(40, ...)`.
- Row: local class gone; the assassin-rush lookup is now the typed `GetTC(&assassin_rush)` (as the battle charge's); the row forward-declares
  CSpecialAbilitiesAssassinRushDef / CCreatureActionBase / CThingCreatureBase (the header names them without declaring them, as its one
  includer 0x007AAC50 gets them from earlier includes).
- Grade: RELOCATION_MATCH PASS, strict headers + strict leaf, 0 WARN lines (HEAD graded here gives WARN SHARED_HEADER_AVAILABLE, i.e. needed non-strict). Object identical to HEAD's (comdatcmp 18 / 18). pk_all
  EQ 3 NEQ 0 NOADDR 15; vtgate2 GATE2 OK. hdrcheck2: CHANGED default=same (cpp-err: the header does not preprocess alone, as at HEAD), new macro
  DIFF; includer proof 1 SAME / 0 DIFF (0x007AAC50). No name, table or tracker change.
- HEADER.diff: the header change as a unified diff against HEAD.

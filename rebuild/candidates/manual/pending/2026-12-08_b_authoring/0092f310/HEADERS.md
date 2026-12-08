# 0092f310 header opt-ins (B12B run 12) -- add-only, copied from the current repo header, pin_asserts: 0 pinned (no assert moved)

engine/CAIStateGroup_MinionReactToPlayerInteraction.h
  FABLE_RETAIL_MINION_GETGOSSIPPHRASE -- declaration only of
  `bool GetGossipPhrase(unsigned long& phrase); // 0x0092F310` (Ego_r.pdb + FableWin.pdb
  ?GetGossipPhrase@CAIStateGroup_MinionReactToPlayerInteraction@@QAE_NAAK@Z, public, `ret 4`;
  caller TestOrDoInteraction 0x0092FAB0). Inserted before `virtual bool IsTimingCritical() const;`.

engine/CTCAIScratchpad.h
  Nested opt-in under FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_GETTERS && _GOSSIP_MAPS && _GOSSIP_BOOL_MAPS:
  inline static FABLE_FASTCALL GetActiveGossipCategories / GetIsGossipForPlayer / GetGossip /
  GetGossipVillages (retail inlines all four into 0x0092F310: map find, end test, operator[]),
  each `iterator it = map.find(name); if (it == map.end()) return 0; return &map[name];`;
  GetGossipFactions declaration only (out of line, 0x008AE970).
  Inserted before `#ifdef FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP`.
  Coordinator: check the getter bodies against any landed out-of-line copy (pick-any / R3) before landing.
  Name evidence (Ego_r.pdb name set, egor_pdb_names.tsv; static __fastcall, CCharString by value):
    ?GetActiveGossipCategories@CTCAIScratchpad@@SIPA_NVCCharString@@@Z, ?GetIsGossipForPlayer@CTCAIScratchpad@@SIPA_NVCCharString@@@Z,
    ?GetGossip@CTCAIScratchpad@@SIPBV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@VCCharString@@@Z,
    ?GetGossipVillages@...@SIPBV?$vector@...@VCCharString@@@Z, ?GetGossipFactions@...@SIPBV?$vector@...@VCCharString@@@Z (out of line at 0x008AE970).
  FableWin.pdb carries the same Get* names (e.g. ?GetActiveGossipCategories@CTCAIScratchpad@@SIPA_NVCCharString@@@Z at 0x02AC41C0), so two PDB sets.

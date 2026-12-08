# run longfind1 (agent NFB16, 2026-12-08): the 14 long-key tree finds of F-NFB15-2, selves respelt to their STLport instantiations

14 rows, all ACCEPT; strict and non-strict MATCH (HEAD strict: 14 LEAF_MISMATCH). Selves only: no binder is touched in this run, so
TABLE_CHANGES is empty and no reloc_bindings line is deleted or respelt. No header change (HEADERS/ empty). Tests unchanged (own models).

## Identification (evidence/IDENT.tsv, evidence/CALLERS.tsv)
Retail keeps every byte-identical copy of this 71-byte body (no ICF), so each address is one instantiation. Each address was identified by:
- its retail call sites (raw E8 scan): the receiver `lea` offset at each call;
- the member at that offset in Ego_r.pdb and FableWin.pdb (both read from the type records). Retail offsets differ from both PDBs because
  retail STLport maps are 12 bytes; the repo's engine headers carry the retail offsets where they exist;
- the caller's constness (QBE / CDefPointer<const ...>), or for 0x0070A860 the PDB iterator type of the local.

Every address also has an uncalled `map::find` / `set::find` forwarder 16 bytes after another function (`mov eax,[esp+8] ; push esi ; mov esi,[esp+8] ;
push eax ; push esi ; call find`). These are the out-of-line container wrappers, as q592's 0x00616B70; none has a row.

| address | container | find | receiver |
|---|---|---|---|
| 0x004D0980 | map<long, CCharString> | const | CGlobalDef::ConversationCameras (retail +0xF4) |
| 0x0052DF20 | set<NUISystem::EEvent> | const (set find) | NUISystem::CObserver::EventsToObserve (+0x4) |
| 0x00566F00 | map<long, CCountedPointer<CTexture> > | non-const | CTCHeroOnlineScoreboard::PictureCache (+0x10) |
| 0x00566F50 | map<CTCHeroOnlineScoreboard::EOnlineScoreboardActivity, float> | non-const | CTCHeroOnlineScoreboard::LocalScoreboard (+0x1C) |
| 0x00615870 | map<long, CRegion> | non-const | CTCInventoryMap::MapRegions (+0x218) |
| 0x0069CF90 | map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > | non-const | CGameCameraManager::RegisteredModes (+0x138) |
| 0x006C7830 | map<long, COpinionDeed*> | const | CTCHeroOpinionDeedLog::OpinionDeedMap (+0xC) |
| 0x006E69E0 | map<long, CScriptConversation> | const | CScriptConversationManager::Conversations (+0); the non-const twin is the landed 0x006E6990 |
| 0x00701FC0 | map<EOpinionAttitudeType, float> | const | CShopDef Attitude{Buy,Sell}PriceMultiplier; COpinionReactionManagerDef::ToleranceToBeingHit |
| 0x0070A860 | map<long, CEngineTextureDecal> | non-const | the local texture_to_decal_map of CTCTextureDecal::PeekEngineDecals (PDB S_BPREL32) |
| 0x007F1FA0 | map<EQuakeStrength, float> | const | CRumbleDef::QuakeIntensities (+0x28) |
| 0x007F1FF0 | map<EQuakeLength, float> | const | CRumbleDef::QuakeDurations (+0x34) |
| 0x007F9830 | map<ETargetingType, float> | const | CTargetingDef::TargetingRanges (+0x74) |
| 0x008014F0 | map<EIdleStateGroup, long> | const | CIdleSchedulerDef::Period (+0x3C) |

- Spelling: the STLport 4.6.1 member-template find (owner D1, 2026-11-03), as q592's 0x00616580. Each was read from what VC7.1 emits for
  the instantiation on stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY for const, FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
  for non-const; existing macros, no header change).
- Uniqueness gate: no proposed spelling appears at another address in self_symbols, a Leaf line or reloc_bindings.
- Value types come from the shared headers (fable_string.h, engine/CCountedPointer.h, engine/CRegion.h, engine/CScriptConversation.h,
  engine/CEngineTextureDecal.h, engine/CTCHeroOnlineScoreboard.h, engine/EOpinionAttitudeType.h, engine/NCreatureActionEvents.h,
  engine/ETargetingType.h, engine/NUISystem_enums.h). Forward declarations are used where only a pointer or enum is needed.

## Tables
- SELF_SYMBOLS.tsv: all 14 (was ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z). relabel.tsv: module std::_Rb_tree<...> and name
  find<K>, as q592's relabel line. TABLE_CHANGES / HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: none. The made-up self is in no table line.
- Tracker: no moves. All 14 stay split_unknown, because the binder lines still name the made-up or non-template container spellings
  (19 lines, listed in NOTES.md "longfind binders"). The binders follow in later sub-runs or as debt (DEBT D-NFB16-4).

## Gates
- Grades: new ns 14 MATCH, st 14 MATCH (HEAD st 14 LEAF_MISMATCH: no Leaf line). After-tables sandbox: the same.
- pk: no NEQ; each object gains only NOADDR inline helpers of its tree. relsym 0 problems. ppcheck 14 same. purity genuine. vtgate2 OK.
- Witness: 0 table lines touched; 0 of 14 rows miss a pair. land_check pre + lcrest: PASS (after the claim check). Post simulation: 0 holds.

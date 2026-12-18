# Kit P3_NUIFWD: NUISystem component forwarders become their PDB overrides

PLAN6 producer P3 (forwarder-override class units, coordinator-approved plan 2026-12-18). Rows were found by a survey of every landed
`extern "C" void ForwardTarget_<t>()` thunk row. Each row was checked strictly: the exact derived mangled name is in Ego_r.pdb and FableWin.pdb, the row's
address is in the derived class's primary vtable (object-locator offset 0), the base class's vtable holds the target at the same slot, and the row is a
one-statement thunk. Hand probes are proven and assembled by `respell_batch.py prep / build --headers`. Kit input: `logs/P3_NUIFWD.tsv`. Edits: `logs/edits.patch`.
Built at ba029e2631. Gated at 716b4e2d86 (gd_gate BASE 716b4e2d86): `KIT_P3_NUIFWD_GATES_PASS`, 813 s (`logs/gate_P3_NUIFWD.log`).

## Rows and evidence
Each row was `extern "C" void ForwardTarget_<base>(); extern "C" void <Class>_<Method>() { ForwardTarget_<base>(); }`. It becomes
`void NUISystem::<Class>::<Method>(<params>) { NUISystem::<Base>::<Method>(<args>); }`. VC7.1 emits the same 5-byte `jmp rel32`.
- 0x00540E20 NUISystem::CDynamicList::ChangeState: vtable 0x01246E44 slot 48 -> base NUISystem::CChangingStateComponent::ChangeState 0x0052CF40; opt-in in engine/NUISystem_CDynamicList.h (`FABLE_RETAIL_CDYNAMICLIST_FORWARDS`)
- 0x005419C0 NUISystem::CIconText::Initialise: vtable 0x012470CC slot 43 -> base NUISystem::CChangingStateComponent::Initialise 0x0052C730; already declared in engine/NUISystem_CIconText.h
- 0x005419D0 NUISystem::CIconText::Update: vtable 0x012470CC slot 1 -> base NUISystem::CChangingStateComponent::Update 0x0052C7E0; already declared in engine/NUISystem_CIconText.h
- 0x005419E0 NUISystem::CIconText::ChangeState: vtable 0x012470CC slot 48 -> base NUISystem::CChangingStateComponent::ChangeState 0x0052CF40; already declared in engine/NUISystem_CIconText.h
- 0x00543ED0 NUISystem::CParticleEffect::Update: vtable 0x0124735C slot 1 -> base NUISystem::CChangingStateComponent::Update 0x0052C7E0; opt-in in engine/NUISystem_CParticleEffect.h (`FABLE_RETAIL_CPARTICLEEFFECT_FORWARDS`)
- 0x00547BD0 NUISystem::CMovie::Initialise: vtable 0x0124881C slot 43 -> base NUISystem::CChangingStateComponent::Initialise 0x0052C730; opt-in in engine/CMovie.h (`FABLE_RETAIL_CMOVIE_FORWARDS`)
- 0x0054EC90 NUISystem::CText::Initialise: vtable 0x01249CCC slot 43 -> base NUISystem::CChangingStateComponent::Initialise 0x0052C730; opt-in in engine/CText.h (`FABLE_RETAIL_CTEXT_FORWARDS`)
- 0x0054ECA0 NUISystem::CText::Update: vtable 0x01249CCC slot 1 -> base NUISystem::CChangingStateComponent::Update 0x0052C7E0; already declared in engine/CText.h
- 0x00550060 NUISystem::CMesh::Initialise: vtable 0x01249F9C slot 43 -> base NUISystem::CChangingStateComponent::Initialise 0x0052C730; already declared in engine/NUISystem_CMesh.h
- 0x00558D80 NUISystem::CDraggableInto::Initialise: vtable 0x0124B2D4 slot 43 -> base NUISystem::CHoverable::Initialise 0x0055B880; opt-in in engine/NUISystem_CDraggableInto.h (`FABLE_RETAIL_NUISYSTEM_CDRAGGABLEINTO_FORWARDS`)
- 0x005590A0 NUISystem::CScrollBarOutside::Initialise: vtable 0x0124B54C slot 43 -> base NUISystem::CClickable::Initialise 0x0055AC90; opt-in in engine/NUISystem_CScrollBarOutside.h (`FABLE_RETAIL_CSCROLLBAROUTSIDE_FORWARDS`)

Proofs: objeq for the Initialise / ChangeState rows. The three Update(float) rows prove by leafeq (LEAFEQ.tsv), because the member form's object also
references `__fltused` (a float parameter), which the free stand-in did not.

## Headers (6, each guarded, add-only, off by default; F1-H1: overrides of existing base slots)
Each block sits just before the class's closing brace:
`#ifdef FABLE_RETAIL_<CLASS>_FORWARDS` / `public:` / `virtual void <Method>(<params>);  // slot 0x<row>` / `#endif`, with a comment naming the PDB spelling and the
slot. These are overrides of slots the base already has (43 Initialise, 1 Update, 48 ChangeState(unsigned long)), so there is no new slot and no layout change.
They are guarded so that no other includer's bytes can change, and only the opt-in row sets the macro. The `public:` sits last in the class, so it changes no other member's access.
Step 4b in the build: 151 includers of the 6 headers, 47 differ as preprocessed text (line markers move). The build proved 51 rows leaf-equal (the 11 kit rows and 40 includers), listed in OWNERS.tsv.
0x00550010, 0x00550020 and 0x0055FEC0 are graded against HEAD's headers (HDR_AS_HEAD.txt).

## Not in this kit
- 0x00550C50 NUISystem::CTable::Update: engine/CTable.h is the generated flat struct (no base class), so it cannot declare the override.
- The CChangingStateComponent targets 0x0052C730 / 0x0052C7E0 / 0x0052CF40 keep other stand-in binders (local QAE models), so no move and no decision.
  0x0055AC90 CClickable::Initialise keeps 0x0055A3D0 (CODEX reserved), so no move and no decision.

## Tracker moves (EXPECTED_MOVES.tsv, the build's tracker check matches)
12: the eleven thunk rows agree_unverified -> agree_pdb; 0x0055B880 NUISystem::CHoverable::Initialise split_fixable -> agree_pdb (last binder 0x00558D80).
DECISIONS.tsv: 12 lines, PDB. The thunk rows take lane TRUTH (decisions_check label: plan5 truth) and the target takes lane B.

## Landing
- Queue subject: land: eleven NUISystem component forwarders take their PDB override names on the shared headers, closing NUISystem::CHoverable::Initialise, 12 tracker moves (kit P3_NUIFWD)
- Body: Eleven 5-byte overrides of NUISystem::CChangingStateComponent / CHoverable / CClickable Initialise, Update and ChangeState (CDynamicList, CIconText, CParticleEffect, CMovie, CText, CMesh, CDraggableInto, CScrollBarOutside) were free extern C forwarders to ForwardTarget placeholders; each is now the member override calling the base member (same jmp). Six headers gain a guarded add-only declaration of an override of an existing base slot (F1-H1). CHoverable::Initialise loses its last stand-in binder. Built at ba029e2631: 11 agree_unverified -> agree_pdb, 1 split_fixable -> agree_pdb.

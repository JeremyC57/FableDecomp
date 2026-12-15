# Naming kit n13: six BankStateBlock subclasses get their own deleting destructors (step 3, rtti_conflict pilot)

**HOLD for a coordinator decision (see "Debt and the alternative").** Staged and gated; nothing landed. In-place respell of six landed rows (`OWNERS.tsv`). No new row and no table change. This is the first
rtti_conflict batch: the landed self is a base class's deleting destructor at an address that retail RTTI places in a subclass's vftable.

## Evidence (two sources per address)
Each row was a generated copy of `CBankStateBlock`'s deleting destructor and defined `??_GCBankStateBlock@@UAEPAXI@Z`. Seven landed rows spelt
that one symbol; CBankStateBlock's own is 0x009FCCA0, slot 0 of its vftable 0x0129C82C. Retail has no ICF (GOTCHAS 458), so six of those rows
were misnamed.
- **Source 1, retail RTTI.** The vftable of each row's address, read from the exe, and its RTTI type descriptor with its base class array. Each
  is a direct CBankStateBlock subclass, and the address is slot 0 of its table (`rebuild/manifest/rtti-vtables.tsv`):

  | address | vftable | class |
  |---|---|---|
  | 0x00A00920 | 0x0129C888 | CGraphicBankStateBlock |
  | 0x00A3A360 | 0x0129CFD0 | CWADBankStateBlock |
  | 0x00A5EE70 | 0x0129D594 | CStreamingFontBankStateBlock |
  | 0x00A61F70 | 0x0129D630 | CShaderBankStateBlock |
  | 0x00A63320 | 0x0129DA5C | CFontBankStateBlock |
  | 0x00B43B30 | 0x012A1F3C | CStaticMapBankStateBlock |

- **Source 2, names.** `ghidra_out/labels_rtti_port_dtors.tsv` names each subclass's deleting destructor, and the PDB name sets carry the class
  (the tracker reads the new spellings as agree_pdb).
- **Kind.** The body is scalar (`test [esp+4],1`), so the kind is `??_G`; the tracker's rule takes the kind from the body (two of the port labels
  say `??_E`).
- **Why the body reads like the base one.** The subclass destructor's own vftable store is dead, because the base destructor stores 0x0129C82C
  right after it, and VC7.1 drops it.

## Change
Each row keeps its local CBankStateBlock and adds `class <Sub> : public CBankStateBlock { };`, constructed in the row's `MakeOne`, so its object
emits `??_G<Sub>@@UAEPAXI@Z`. The `// Leaf:` line becomes the full mangled name. `SELF_SYMBOLS.tsv` and `RENAMED.tsv` record the new and old
self. Members are left out, because the deleting destructor does not read them.

## Gates (`land_check.sh` = the n12 gate; last line `ADV_N13_GATES_PASS`; results `logs/land_check.log`)
- **Regrade.** All six rows at strict leaf. They are `HDR_AS_HEAD.txt` rows: their local models read HEADER_POLICY at HEAD too.
- **Byte purity and pk_all.**
- **7d LEAFEQ.** Each new `??_G<Sub>` equals HEAD's `??_GCBankStateBlock`: 31 bytes and 2 relocations, with no map beyond the leaf pair.
- **vtgate2 (`VT_ACCEPT.tsv`, `logs/vt_<addr>.expected`, from the tools01 vtgate2).** GATE2 BAD as at HEAD, because the local base table is
  RETAIL_LONGER. Now there is also the subclass table: slot 0 is OK (this function, bytes EQ), and the other retail slots are not declared.
- **Owner link.** All nine definers (`OWNER_DEFINERS.txt`).
- **Residual-binder census, tracker, booking.** The tracker moves match `EXPECTED_MOVES.tsv`: six addresses go rtti_conflict -> agree_pdb.
  Booking follows. `reloc_bindings.tsv` is unchanged.

## Debt and the alternative (re-checked after the first gate)
- **Header policy.** Each row adds one local class where a shared header exists (`engine/C<Sub>BankStateBlock.h`). That is one new
  SHARED_HEADER_AVAILABLE warning per row, on top of the CBankStateBlock warning they had at HEAD. The rows pass only as `HDR_AS_HEAD.txt`
  rows, so the gate does not see the added warning.
- **Short subclass table.** The member-less local subclass emits a 1-slot vftable; retail's has 4 slots (the VT_ACCEPT lines above).
- **The cleaner recipe.** Three of the vptr-storing landed units already emit `??_G<Sub>` as a pick-any COMDAT: 0x00A3A410 (WAD),
  0x00A63630 (Font) and 0x00B3FF70 (StaticMap), compiled here and checked with llvm-objdump. For those three, an Option S thin row that
  includes the unit (the n11 / 0x00BBBBA0 pattern) gives the real table with no VT_ACCEPT and no local model. The other three units
  (0x009FEA20 / 0x00B2C4E0 / 0x00B2D330 Graphic, 0x00A5F290 StreamingFont, 0x00A62020 Shader) do not emit it, so this kit's form, or
  a header port of those units, is the remaining route.
- **Owner link.** It was regated with all nine definers (0x009FCCA0 plus the eight vptr-storing units): 0 LNK2005 gained, because every
  copy is a pick-any COMDAT.
- **Decision.** Land as is, booking the local subclass and short table as debt; or rebuild the WAD / Font / StaticMap rows as thin rows.

## Rest of the bucket (not in this kit)
- **67 of 75 rtti_conflict rows.** Their rows are generated `return new <Base>` deleting-destructor copies, so the same port applies class by
  class: CAnimFilter*, CCombatAbility*Data, CEngineInternalPrimitive*, CSB*, CReactionMatch_*, CAnimComponent*, and others. Each needs its RTTI
  base chain checked first.
- **The other 8.** FinishAction, MakeRegion and some non-generated destructors need their own identity check.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n13 \
      "land: six CBankStateBlock subclasses get their own deleting destructors at the addresses retail RTTI gives them (naming kit n13)" \
      "rtti_conflict pilot: RTTI slot 0 of each subclass vftable; graded bytes and relocations equal (LEAFEQ)."

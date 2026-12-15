# PLAN3 kit G08: CScreenEffectPriorityStack::Process calls its three private Process<list> instances by their PDB names on the shared header, and the CRadialBlurEntry copy constructor is defined once

Staged and gated; nothing landed. This is the G05-1 T3 header port of 0x00880E50, with finding G07-1 folded in; both use the FULL branch
of engine/NScreenEffect_CScreenEffectPriorityStack.h. No row changes a COMDAT selection.

## Header (declaration-only opt-in)
engine/NScreenEffect_CScreenEffectPriorityStack.h FULL, `FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_PROCESS_TEMPLATE`:
- **ICustomProcessInterface** in the retail virtual order, read from the vtables 0x0127803C / 0x01278014 / 0x01278028 and their landed slot
  rows: slot 0 scalar deleting destructor, 1 ResetToDefault, 2 OnErase, 3 Process.
- **The three processes** CRadialBlurProcess / CDisplacementProcess / CScreenFilterProcess, each {vptr, TheStack} (Ego_r.pdb
  struct_layouts), with the inline constructor from the stack. Each inline destructor clears TheStack, as retail's deleting destructors
  do (finding G08-1).
- **The private template** `template <class T> void Process(T* stacks, ICustomProcessInterface* process)` (`AAE`).

## Rows (in place)
| row | change |
|---|---|
| 0x00880E50 Process() | from a local model (a row-local nested `list` template, public, slot 2 named `Unused`) to the FULL header; its three callees take the PDB spellings |
| 0x00883530 / 0x00883640 / 0x00883750 Process<list<..> > | unchanged text; each gets its self line (its own Leaf, the spelling 0x00880E50 now binds) |
| 0x00881690 InsertRadialBlurEntry | Option S owner of the Screen_Effect_Priority_Stack slice: the CRadialBlurEntry copy constructor now follows InsertRadialBlurEntry in retail address order, without `#pragma auto_inline(off)` |
| 0x00882C90 CRadialBlurEntry copy constructor | an Option S thin row of 0x00881690 (full `// Leaf:`; the local model with the records misplaced in NScreenEffect is gone) |
| 0x00882D00 / 0x008808E0 (thin rows of 0x00881690), 0x00880920 (thin row of 0x00880E50) | unchanged text, regraded as includers of the edited owners |

0x00880E50's callees, each bound to the address the census reads:

| was | now | address |
|---|---|---|
| `??$Process@U?$list@UCRadialBlurEntry@..@@@..@@QAEXPAU?$list@..` (row-local list, public) | `??$Process@V?$list@UCRadialBlurEntry@..@V?$allocator@..@std@@@std@@@..@@AAEXPAV?$list@..` | 0x00883530 |
| the CDisplacementMonochromeEffectColourEntry instance, same form | the PDB spelling | 0x00883640 |
| the CScreenFilterEntry instance, same form | the PDB spelling | 0x00883750 |

## G07-1: the CRadialBlurEntry copy constructor was defined twice
At HEAD, 0x00881690 defined the constructor strongly before its caller, under auto_inline(off), and the home 0x00882C90 defined it too:
an LNK2005, shown in `logs/LINK_owners_head_lnk2005.log`. Both PDBs put both functions in Screen_Effect_Priority_Stack.obj.

0x00881690's old copy was not even retail's: it called the CStackEntry copy constructor and was 92 bytes. Defined after the caller, it
is still called (InsertRadialBlurEntry LEAFEQ PASS) and compiles to retail's 104 bytes (0x00882C90 LEAFEQ PASS against the home's graded
copy).

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | 9 / 9 MATCH or RELOCATION_MATCH, test PASS (strict headers + strict leaf) |
| 4b header equivalence | 46 includers; only kit rows differ |
| 7d LEAFEQ | 0x00880E50 98 B (3 map lines, the callees), 0x00881690 229 B, 0x00882C90 104 B, 0x00882D00 / 0x008808E0 / 0x00880920 31 B: all PASS |
| 7c | the three Process<list> homes: objeq PASS, objects unchanged |
| pk_all | 0 NEQ gained, after 1 PK_DEBT line: 0x00882C90's unit object carries 0x00881690's existing `_Rb_global::_M_decrement` copy, object-identical to 0x00881690's own |
| vtgate2 | 6 objects, 6 OK. At HEAD 0x00880E50 read BAD: slot 2 named `Unused` (G08-2) and 31-byte ??_G copies on slot 0 (G08-1). Now all four vftables are GATE2 OK, with ??_G bytes EQ (38) |
| 6b | 0 clashes, 26 self hits (tools02f, Leaf selves); 3 new selves, 0 other definers |
| owner link | new: 0 LNK2005; HEAD: 7 lines (the copy constructor clash, plus the thin rows' own HEAD objects); 0 gained |
| tracker | 3 moves: 00883530 / 00883640 / 00883750 split_fixable -> agree_pdb |

Gated on c980d62863 (tools02f applied): `KIT_G08_GATES_PASS`.

## Tables
- reloc_bindings: 3 replace lines, the Process<list> spellings (0x00880E50 was the only binder).
- self_symbols: 3 lines added.

## Not done here
- The three Process<list> homes keep their local list models; their text was not touched. A header port of them is a later item.
- The PROCESSES (non-FULL) branch of the same header keeps its unproven virtual order (FINDINGS_LOG); its users are leaf-only.

## Landing
Independent of the other pending kits. EXPECTED_MOVES lists the 3 moves.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G08 \
      "land: CScreenEffectPriorityStack::Process calls its three private Process<list> instances by their PDB names on the shared header, and the CRadialBlurEntry copy constructor is defined once in the InsertRadialBlurEntry unit (PLAN3 kit G08)" \
      "PLAN3 G08: LEAFEQ x6, vtgate2 BAD -> OK on 0x00880E50, the copy-constructor LNK2005 is gone, 3 moves to agree_pdb."

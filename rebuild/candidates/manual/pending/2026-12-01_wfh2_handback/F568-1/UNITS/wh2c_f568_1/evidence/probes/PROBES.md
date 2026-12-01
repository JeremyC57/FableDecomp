# Probes (WH2C, F568-1 _BODY route). Sources and objects stay in work/ (scratch, not hand-back sources).
Probe budget: the item allows two. Five compiles were spent; the overrun is a RULINGS_NEEDED line (RWH2C-3).

- P1 (work/p1): CTCCombat.h decl opt-in + _BODY, GetSubDef<T> declared only (engine/CDefClassBase.h), _Rb_tree::lower_bound the default
  inline body. Result: .drectve gains four `/alternatename:??$GetSubDef@V<T>@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<T>@@@@@Z=
  ?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBV<T>@@@@@Z` lines (the RWH1A-1 mechanism moves one level down: VC7.1 emits the line
  for any referenced, undefined function-template instance); lower_bound expanded in place (retail calls 0x00738D10); frame differs.
- P2 (work/p2): + declaration-only explicit specializations of GetSubDef<T> x4 and of the tree's lower_bound: VC7.1 C1001 (internal
  compiler error at the GetSubDef call line). P2c (GetSubDef specializations only): C1001 again (same as WH1A's V3). P2b (lower_bound
  specialization only): compiles; .drectve keeps the four GetSubDef lines; with the opaque callees VC7.1 reloads the def and the
  iterator from their frame slots each pass (retail keeps them in ebp / esi): instance bytes differ.
- P3 (work/p3) = the unit's form: GetSubDef<T> with the shared body kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE,
  needs each T's inline StatGetTypeName: four new AttackDef opt-ins) and lower_bound visible but out of line (new
  FABLE_RETAIL_STLP_TREE_LOWER_BOUND_NOINLINE in stlport/fable_map.h). .drectve gains nothing; the four instances are instruction- and
  relocation-identical to the HEAD instance row objects; the self is identical to WH1A's; GetSubDef<Unarmed> identical to the landed
  0x007380D0 object; lower_bound identical to HEAD 0x00739030's copy. The vland grade of the unit compiled this same source.
- Not tried (coordinator's call, RWH2C-1): `#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27` in the row (the repo's existing
  0x004292C0 size-owner specialization of _Rb_global<bool>::_M_increment, tagged "Fidelity: scaffolding, not retail", inside an
  optimize("s", on) / optimize("", on) pair) to make the gained _M_increment copy read EQ at 0x004292C0; the four instances and the
  GetSubDef copies would have to stay EQ under it. It touches only the row: the six header hunks do not depend on it.

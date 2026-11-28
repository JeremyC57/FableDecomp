# NF482 lessons (2026-11-28)

- **A class port of a binder flips its own override.** Deriving the row's class from the real polymorphic base makes a same-named member
  virtual: the self goes QAE -> UAE. gate438 expects every rename in the UND delta; gate482 takes the self flip from selfren.tsv (DEF set
  and section keys mapped, not expected in UND). finalize482 puts HEAD self in RESULTS `old`, the UAE self in `new` and SELF_SYMBOLS.
- **The tracker reads the self from rebuild/oracles/self_symbols.tsv.** A dry run that only copies rows misses the self flip; sandbox482.py
  applies SELF_SYMBOLS.tsv to a copy. c1's six selves go agree_unverified -> agree_pdb only that way.
- **Default-path model may lack the callee's virtual.** 0x005f6b47's qualified `OnInitialActivate()` silently bound
  `?OnInitialActivate@CTCBase@@UAEXXZ` (the base of the base) because the _VTABLE model does not declare it; objgate's UND delta caught it.
  The existing landed `FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE` opt-in fixed it. Grep the header's opt-ins for the callee address.
- **Self-census from objects, by two tokens.** Candidates = landed rows whose source names the method identifier AND the class token (a
  sound superset of any object binding `?M@C@@...`); 62 HEAD objects compiled with defobj.py (no locks), scanned by selfcensus482.py.
- **Ctor rows of these classes emit 1-slot stand-in COMDAT vftables** (`?v00@CTCInventoryMap@@UAEXXZ`): their ??_7 lines are nf459-shape
  ports, not something a binder port touches.
- **link377 needs absolute object paths** (it prints Path(x).parts[-6]); a planted control must sit at least six levels deep.
- **xrcheck438 needs FABLE_EXE** (source env.sh): one chain run printed `-> none` for a correct object; a rerun with env.sh was OK.
- **The NF480 -> NF482 sed** also repointed hard-coded paths (pylib, nf.py lock owner) - fine for nf.py, but ast438 / rebind480 need the
  NF480 pylib, which was not installed here (not needed for class ports).

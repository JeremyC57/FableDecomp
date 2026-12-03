# Rulings taken by P50AUDIT (2026-12-03; closest written precedent applied, for the coordinator to confirm or reverse at landing)

- **R1 (SUBTITLE header shape).** The size-body opt-in wraps the existing in-class `IsSubtitlingEnabled` definition in `#else`
  (the new branch declares it and defines it after the class under the size pragma). That moves one existing line under a new
  `#ifdef`/`#else`, which is not strictly "every added line inside its #ifdef". Precedent: the landed CAnimInit
  FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY (nf184) uses exactly this `#elif` / `#else` shape, and RHP14-1 allows a member under
  `#ifdef`/`#else` with every includer proven equal: the whole affected closure (every row that defines the enclosing SUBTITLING
  macro) is OBJ EQUAL.
- **R2 (GUILDSEAL scaffolding condition 1).** With the new macro removed the row still grades RELOCATION_MATCH (condition 1's first
  half), but two COMDATs change, not one: the specialization disappears AND CThing::HasTC stops expanding it (58 -> 8 bytes). The
  nf398 extension lets a function change along with the wrapped definition when its new copy is EQ at its bound retail address;
  HasTC is EQ at 0x004118C0 with the macro (it is a caller that expands the wrapped body, not a compiler-generated helper, which is
  the stretch). Taken as covered by nf398.
- **R3 (late include).** The GUILDSEAL opt-in must be the row's last include (it specializes a member already used by earlier
  headers; VC7.1 accepts that for a declared-only member, as many landed tests do). The header comment and an `#error` guard state
  the requirement. No precedent forbids it; the nf189 "no row-head pragma before the include" condition holds.

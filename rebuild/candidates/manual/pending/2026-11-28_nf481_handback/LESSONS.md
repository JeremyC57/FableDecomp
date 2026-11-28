# NF481 lessons (2026-11-28)

- **The lane has no clang Python bindings**, and installing them into an agent folder was refused. `clang -Xclang -ast-dump=json` gives the
  same locator data. Track the current file in document order: JSON omits `file` when it is unchanged, and macro locations nest a
  `spellingLoc` / `expansionLoc`. CXXConstructExpr carries no reference to its constructor declaration, so constructor calls cannot be
  matched by mangled name.
- **llvm-undname drops the last symbol when stdin has no trailing newline.** One-symbol lookups failed silently: every friend line looked
  "not demangled" until the input ended in `\n`.
- **name_gate.py writes to `$S/wine/ng/<addr>`**, outside any agent folder. Run it with `S` pointing at a folder of your own
  (`work/fakeS/wine/ng`), plus `FABLE_ROOT` and `LANDVERIFY_WORK` inside your folder. It needs only those three.
- **ref_scan.py's per-symbol regex over 57k landed sources** took over 10 minutes for 91 symbols. Tokenise each source once and intersect
  the tokens. Its identifier regex also missed `@name@N` (C fastcall) spellings. For the census the objects are enough, so skip the test
  compiles: that roughly halves the time (about 20 rows a minute on 4 cores).
- **The T1 residue of NF438 / NF442 / NF443 is mostly not caller-respell work.** Of 1,348 lines, 631 are special members and 97 are vftables:
  local models of shared-header classes in made-up namespaces, STLport container stand-ins, and emitted `??_7`. A further 139 are template
  scopes. These are ports. The generator's real yield is free -> static / namespaced free, stand-in member calls (bodiless r3), and data.
- **Data stand-ins usually change type, not only name.** 24 of the 40 data rows read the global through their own view struct, so an
  in-place respell is a type pun (ruling R481-1). Keep pun rows in their own batch, so that a decline holds only them.
- **Partition batches by target component.** Every row that renames a given (old, target) line has to be in one batch. Otherwise a delete
  witnessed in one batch drops a binding that another batch's row still uses.

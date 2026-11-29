# NF489 lessons

- **A self rename is a DEF rename.** gate438 expects every rename in the UND delta, so a self row fails NOT_EQ with "UND delta -[] +[]".
  gate489 checks a rename whose old symbol the HEAD object defines in the DEF set only.
- **xrcheck reports the self line BAD (`-> none`).** A self is not its own callee. Check the graded self instead: the new object defines the
  new self and not the old, and a full or prefix leaf matches it. A prefix leaf (`?M@Q@`) is neither full nor bare; finalize489 accepts it
  when exactly one new DEF starts with it.
- **name_gate LOCAL_CLASS counts every class body, r3 bodiless declarations included.** NF487's r3 rows were NO_WORSE only because the
  stand-in they replaced was a FAIL. When the stand-in is a DEBT line (a plain `?Class_Destruct@@` free function), the r3 row goes WORSE
  by one (R489-2).
- **Some RELOC_NAME FAILs come only from the catalog label.** For a self name fix, read name_gate once in a sandbox with the label changed
  (rscat489). The repo name_gate hard-codes ROOT, so name_gate489 takes it from NG_ROOT.
- **A census hit on an old destructor spelling can be a definer.** Inline COMDAT copies (00be8e60) and sibling selves show up as REFS. Read
  DEF / UND before calling a row a caller.
- **ref_scan scope rule:** `class Outer::Inner : Base {` is an out-of-class nested definition; a plain `class\s+(\w+)` regex reads the outer
  name. The recall control caught it (1 LOST -> 0).
- **The identifier census misses references the row text never names.** About 23% of member-symbol references in cached objects come
  from shared-header vftables. That matters only for header-declared members.
- **Self retypes did not move a byte in any pilot family:** pointer -> reference, cv, integer width / sign (including a return type), and a
  byte-neutral const_cast. objgate ALL_EQ on 14 / 14.
- **Check the PDB member type when the PDB adds `const` to a parameter.** A body that stores the parameter into a non-const PDB member
  needs a const_cast, as retail's source must have had.
- **The JSON-AST locator must use the row's compiler flags.** Without /Gr, clang mangles a free function `YA` and misses a `YI` self.
- **The permission classifier refuses scripts containing `shutil.rmtree` / `os.remove`, even on own-folder paths.** Write such scripts
  without removal and use clean.py.

# park50 continuation landing (2026-12-03): 0x01212472 funclet header (audit fix of account B's landed row)

Hand-back: `pending/2026-12-03_park50_continuation/FUNCLET/` (porter P50AUDIT; audit of the 31 park50 rows account B landed).

## Row

- 0x01212472, EH unwind funclet of `CAudioResources::UpdateSourcePositions` (parent 0x00C1C460). The row gets the standard funclet
  header every other landed funclet uses: parent evidence from retail FuncInfo 0x0136BBA0 (magic 0x19930520, maxState 1, unwind map
  (-1, 0x01212472)), __ehhandler thunk 0x0121247D, and the `funclet block offset 0x0` Grade line. The catalog name moves from
  `Unwind01212472` to `_global::Unwind@01212472` (the form of sibling funclets 0x01212460 / 0x01212487), so recheck slices the
  parent's block instead of comparing the 445-byte parent object with the 21-byte oracle (HEAD grade DIFFER(445v21)).

Order note: the catalog relabel has to run AFTER the pre stage (which compares head/payload.json with a fresh HEAD payload) and BEFORE
the land stage (whose recheck reads the catalog name), so the stages ran by hand in that order instead of through land_all.sh.

Gates: lander 1 landed, 0 held; tracker exactly the 1 expected move; pk 0 leaf-referenced NEQ; witness nothing to reproduce. Purity
genuine.

## Moves

agree_unverified -> agree_std: 0x01212472. agree_pdb 33,061, agree_std 5,398.

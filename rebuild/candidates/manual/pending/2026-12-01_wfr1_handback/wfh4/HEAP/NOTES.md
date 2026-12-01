# WH4A-HEAP notes (F-WB1-HEAP, 2026-12-01)
- One unit: UNITS/HEAP1 (README.md there has every gate). Header: HEADERS/rebuild/include/engine/CDynamicObjectHeap.h, HEADERS.diff.
- Macro design: `_DTOR_INLINE` (in-class body) and `_CTOR_INLINE` (forced-inline body + fable_compiler.h), independent; see the README table.
- tools/: the wfb1 P3 kit with paths repointed; runpair481 / strictpair485 / ng569 take the overlay on the new side only; gates2.sh has
  the twelve `--addrs` lines; job_gates.sh / job2.sh are the two compile jobs; hclosure.py / equiv_check.py / link_dups.py from HP37.
- equiv_check lesson: give it an absolute old tree and a full (symlink) new tree, or `__FILE__` in a header flags rows falsely.
- work/ holds objects, sandboxes and the one tracker dump (work/trk/dry/status/rec.json); not part of the hand-back.

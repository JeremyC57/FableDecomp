# 0x00AE2E20 CParticleProgram::OptimiseSpringOrder -- B12A run 17

## What made it match (symptom -> source form)
- 1403v1293 baseline: HEAD's engine/CArray.h no longer had FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH (hand849's overlay never merged).
  Re-added add-only to the CURRENT header in hdr/engine/CArray.h -> 1307v1293 (8 hunks).
- 1307v1293: two calls pushed args (cdecl) where retail passes ecx/edx: std::sort 0x00AE7DC0 and __destroy_aux 0x00AE76E0 are
  fastcall (YI mangling) = the TU's /Gr. `--flags /Gr` -> RELOCATION_MATCH.
- The row-local `template<> __declspec(noinline) CArray<set<unsigned long> >::CArray(unsigned)` specialization is NOT needed:
  plain inline ctor -> RELOCATION_MATCH (a2); VC7.1 keeps it out of line (0x00AE7880) by itself. Removed (no inline device left).
- Final: 00ae2e20.cpp, Flags /Gr, vt PASS (and FAILs on a mutated reorder), addmatch, vland strict RELOCATION_MATCH PASS.
  Test: removed the bare `__forceinline` (NOT_PORTABLE) from the self-contained test (FABLE_VECTOR_INLINE -> inline).

## Open (why the row is not `matched`)
1. Pick-any 0x00464ACE vector<unsigned long>::_M_insert_overflow(__true_type): LEAF-REFERENCED NEQ (ours /O2 216 B, retail owner is
   the size-mode 188 B body, landed row 0x00464ACE). Retail's own TU expands the /O2 body at the BFS site (0x00AE3010/33/50), so
   declaration-only (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY) is ruled out without a grade. Measured copy-EQ attempts all move
   the leaf: a4 FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 1207v1293 (and its copy still NEQ, 180 B: /Gr TU); a5 PASS30 minus
   auto_inline(off) (overlay hx1) 1389v1293; a6 new size-pragma explicit specialization (overlay hx2) 1175v1293; a7 row-end size
   pragma 1477v1293 (breaks 9 other copies). The 2026-11-24 debt path needs a landed emitter of the identical copy: none found
   (0x00AA65A0 uses a row-local stand-in body). Coordinator decision -> BLOCKED.md.
2. Pick-any 0x004292C0 _Rb_global<bool>::_M_increment: NEQ, not leaf-referenced, bound at HEAD: debt, `// Pick-any:` line written.
3. RELOC_CONFLICT on __destroy_aux<set<unsigned long>*>: ours binds 0x00AE76E0, landed 0x0051C470 binds 0x0051AC70. Evidence that
   the LANDED spelling is wrong: 0x00AE76E0 calls _Rb_tree<unsigned long>::_M_erase 0x004CF810; 0x0051AC70 calls
   _Rb_tree<long>::_M_erase 0x004A9CB0 (reloc_bindings ?_M_erase@?$_Rb_tree@JJ...). 0x0051AC70's named callers are
   CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070 (x2), whose CArray<CStaticMapGenerationVisibiilityInfo::CMapDesc>
   holds CMapDesc { set<long> VisibleMaps } (Ego_r layout; FableWin world_map.obj: vector<CMapDesc>::resize/clear, set<long> only;
   no vector<set<long> > in any PDB set). FableWin OptimiseSpringOrder (0x03338010) uses CArray<set<unsigned long> > -> ours is right.
   NAME_FIXES entry written after row 0x00507070 gives the spelling from its object.

## Lessons
- Regrade on HEAD first: a held RELOCATION_MATCH can decay when its overlay opt-in never merged.
- Pass the TU's recorded flags (/Gr here: YI-mangled std templates in the leaf's callees).
- pickany "EQ" zeroes relocations: an EQ at a disputed binding is not a naming proof; compare call targets.

## Grades: 11 (count_grades.py), best RELOCATION_MATCH (a1 /Gr, a2 /Gr, final /Gr).

## Run 17 final checks
- Call at retail 0x00AE2E37 (`e8 444a0000` -> 0x00AE7880): our object relocates it to
  `??0?$vector@V?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@V?$allocator@V?$set@...@std@@QAE@I@Z` (no reloc_bindings line).
  The emitted copy (214 bytes) is EQ to retail 0x00AE7880 with relocations masked; its relocation targets are
  _malloc x2, set<unsigned long> copy ctor 0x00AD3A10, unsigned-long _M_erase 0x004CF810 and _free (cmp_copy.py, ae7880_ours.txt).
- Pick-any was checked only with lane_tools pickany_vs_retail.py (exe, reloc_bindings.tsv, obj, addr). pk.py is row-specific and was not run.
- Grade count: count_grades.py says 10 (an earlier STATUS line said 11).
- NAME_FIXES suspects extended with 0x00512CE0 (operator= on the long tree, bound as @KK) and its caller 0x00517060.

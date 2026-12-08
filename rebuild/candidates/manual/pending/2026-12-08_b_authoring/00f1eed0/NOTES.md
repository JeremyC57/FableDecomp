# 0x00F1EED0 CQ_ArenaScript::PlayWave -- B12F notes (2026-12-08)

State: DIFFER(9262v9262), one raw byte (SIB at 0x00F1FFBA: retail `lea eax,[edi+eax+0x30]`, ours `[eax+edi+0x30]`). Unchanged. No match.
Best source: v/b0.cpp (= B24B9's pragma-free form, overlay hdr/ with the CRGBColour ctor3 opt-in). B12F grades used: 0 (every experiment
below is compile-only: cc.py raw compare against the retail bytes, and leaf.sh symbol-number readouts; nothing was graded as a match).

## Lessons that applied
- The operand order is a c2 hash of two symbol numbers: L (leaf imported at the HUD line) and T (strength-reduction temp). Flip iff
  T mod 2048 >= 1024 and 2*(T mod 1024) > L mod 2048. Baseline L 2863 / T 7465 (594 < 815). With L += a, T += b: need 2b - a > ~220.
- New (B12F), a working model resting on FOUR readings only (n5, d456, t23, B24B's d2b), not a proven rule: numbers seem to come from
  symbol nodes and call nodes in the IL (also in dead arms), not from inline depth: an extra inline layer with parameters only cost 0
  (t23), a named local in an expanded body cost 1 per expansion (d2b).
- New (B12F): the count of ~CScriptThing expansions (17 expanded, 26 called) is a second, independent calibrator: any form that makes
  CCountedPointer<CScriptThing>::ReleaseData heavier drops it to 10 and changes ~860 bytes.
- fg.py / q.py were not needed: cc.py (this folder) compiles with the verifier's flags and compares raw bytes incl. branch targets.

## What was checked (all against evidence, pre-registered in LOG.md before measuring)
1. Debug-build checks inside the helpers PlayWave inlines (never looked at before: B24B7 checked PlayWave's own body only).
   FableWin bodies read (fw/*.txt): CCountedPointer IsNull 0x018F0B00, operator-> 0x018F0AB0, ReleaseData 0x018FFBF0 (bare `int 3` pair
   checks), CScriptThing::GetPos 0x018C5650 / GetDataString 0x018C5090 (script_thing.hpp lines 52 / 49: "This script thing is not valid!"
   in the null branch), CDefPointer::operator-> 0x03B09CB0 (lib_definition_pointer.hpp line 116: ASSERT(Object)).
   Release form = dead `if (0)` arm (fable_assert.h; landed for ReleaseData<ScriptedThingBase> under FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL).
   | variant | content | bytes | HUD | L | T | 2b-a |
   | s1   | b0 + landed ORCHARD opt-in                         | 9262, SIB only | ours | - | - | - |
   | a1 / a2 | all six helpers (in place / landed Validate() text) | 8197 / 8053 | -    | - | - | - |
   | d3 / d3f | ReleaseData checks only (plain / forced inline)  | 8405        | (retail order, but 860 bytes moved) | - | - | - |
   | c1   | light form `if (0) { if (!(c)) __debugbreak(); }`     | 8613        | -    | - | - | - |
   | n5   | everything except ReleaseData (IsNull, ->, GetPos, GetDataString, CDefPointer) | 9262, SIB only | ours | 2963 | 7593 | 156 |
   | d456 | GetPos + GetDataString + CDefPointer only             | 9262, SIB only | ours | 2895 | 7497 | 32 |
   | m1   | n5 + ReleaseData checks for the two resource-object types only (information only) | 9262, SIB only | ours | - | - | - |
   What was measured: with dead arms in CCountedPointer<CScriptThing>::ReleaseData (three spellings), THIS draft's ~CScriptThing
   expansions drop from retail's 17 to 10. I read that as "no arm in that instantiation in retail"; a compensating difference elsewhere
   cannot be excluded. The same arms on the two resource-object instantiations (s1 = the landed ORCHARD specialization, m1) are
   byte-neutral here. COORDINATOR DECISION: six landed rows of this unity TU carry the ORCHARD ReleaseData<ScriptedThingBase> arms; one
   class template cannot have the checks in one instantiation and not in another, so either those rows' arms are a fitted device or
   this row's draft is missing a compensating form. Not resolved here.
   The DoErrorMessage-kind arms (d456) are byte-neutral and consistent with fable_assert.h but move L and T by the same 32: no flip.
2. Original STLport text of the vector destroy chain (expanded 27 times). Vendor files read: STLport 4.5.3 stl/_construct.h, _alloc.h,
   _vector.h, config/stl_msvc.h (public mirror github.com/TheSuperHackers/stlport-4.5.3 = 4.5.3 PLUS EA's Generals patch, per its README;
   fetched as raw files into the session scratchpad, no git). The repo models 4.6.2, which I could NOT open: "same text in 4.6.2" and
   "4.6 + VC7.1 has no proxy layer" are from memory / the 4.5.3 `#if ! defined (_STLP_MEMBER_TEMPLATE_CLASSES)` comment, UNVERIFIED.
   S1 _STLP_alloc_proxy::deallocate -> __stl_alloc_rebind (existing FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND): only when the compiler has no
      member template classes ("else it is rebound already"); S2 allocator::deallocate -> __malloc_alloc<0>::deallocate (existing
      FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE); S3 `__pointer;` no-effect statement in _Destroy(_Tp*) (`# if _MSC_VER >= 1010`, missing
      from the model; tried as FABLE_RETAIL_STLP_DESTROY_POINTER_STATEMENT in hdrS/, an experiment overlay, NOT handed back);
      S4 vendor POD `struct __false_type {}` (existing FABLE_RETAIL_STLP_FALSE_TAG_POD; the default carries the owner's D2 empty ctor).
   t1, t2, t3, t13, t23, t4, t234: 9262, SIB only. t12 / t123: 9205 (late ~CTimer / ~CWideScreenMagicPauseEntities stop expanding).
   leaf t23: L 2863 / T 7465 = unchanged. Vendor layers cost no numbers.
3. Flags (compile-only): /Zi, /Z7, /GR, /GR-, /Gy, /GF, /G6, /Zc:wchar_t, /Zc:forScope, /vmg, /GA, /Oi, /J, /GT, /Gs: all 9262 SIB only; /G7 9246.
4. FableWin PlayWave locals (FableWin.4k.pdb, S_BPREL32 + S_BLOCK32 nesting): 17 function-scope locals, one Conversation in the countdown
   block, i / j / idx / NextCreature nests, five later `i` loops, the gift block (CreatedObject, random, RandAngle, random_vector,
   spawn_pos), answer + Conversation: the same set and nesting as v/b0.cpp. No reference local, no extra object alive at the exits.
   FableWin's HUD statement is the direct subscript chain (0x03651DC8..0x03651E46): no accessor, no reference local. (FableWin is another
   revision there: its HUDType sits at +0x34 and is passed by address, like retail's +0x30: retail has NO conversion call at the HUD line.)
5. FableWin callee set of PlayWave (exp/fw_callees.txt) v ours: same functions; helper sizes (exp/fwsize_b0_eh.txt): every Lionhead helper
   is SAME or explained (VC10 idioms; the checks of item 1). STL rows are VC10's library in FableWin (no evidence for STLport text).

## Not acceptable, recorded for the coordinator
- n5 is byte-neutral and gets 156 of the ~221 needed, but it rests on the light CCountedPointer checks, which item 1 shows leave nothing
  in release. Adding or trimming arms from here would be fitting text to a count.

## Sources named in the task: state
- ~MovieBase / GROBase family (ESCALATE question 2): CLOSED for this row. FableWin ~CScriptGameResourceObjectMovieBase 0x02467C90 and
  ~ScriptedThingBase 0x027AAC30 (20 instructions each: PImp destructor call, base destructor call), ~CScriptGameResourceObjectBase
  0x02467C20, the MovieBase ctor 0x02467BB0: no checks, same text as the repo headers; ~CCountedPointer is `{ ReleaseData(); }` (SAME size).
- VC6 for-scope wrap set (ESCALATE question 3, GOTCHAS 442): the row defines the macro before every include. The only `for` in a body
  PlayWave expands is STLport's __destroy_aux loop; B24B2 measured macro-after-includes = 9374 and no macro = 11061, so the wrap set
  (PlayWave's own loops + STLport) is pinned by code. Per-loop `if (false) {} else for` spellings were not retried (B24B do-not-retry list).
- CTimer, AR_CREATURE: CTimer texts pinned by FableWin hashes (B24B3). AR_CREATURE is the direct subscript chain in FableWin (item 4).
- NOT checked by B12F: Ego_d / Ego_r locals and line records of PlayWave (ghidra_out has only the proc record: Ego_r 0x00CF07F0, 11588
  bytes, .\Release\register_scripts.obj = another revision; both are VC10 Dinkumware builds; Codex pass 25 and p25Q used Ego_d's locals,
  and the 2026-11-21 advisor criterion treats PlayWave's Ego_d as a possibly different revision). Sibling rows' include sets: B12B's check.
- Journals / GOTCHAS / FINDINGS_LOG address grep: only p25Q's 2026-11-21 entries (dead asserts in PlayWave's OWN body moved nothing
  in the per-site ~CTimer split; the inline penalty is function-global). Nothing about checks inside the inlined helpers.

## Tool notes / hygiene
- cc.py (compile + raw compare), odis.py (listing with reloc names), leaf.sh (lk readout, ~7 min) live in this folder.
- MISTAKE to clean up (coordinator): my /Zi probe (09:05) left the compiler's default program database `vc70.pdb` at the repo root
  (/home/user/FableDecomp/vc70.pdb, 405504 bytes): the /Fd path I passed was not honoured. I did not delete it (rule: never delete
  under the repo). It is untracked scratch and must not be committed. My Python tools imported the repo verifier without
  PYTHONDONTWRITEBYTECODE until 09:18, so tools/decomp_pipeline/__pycache__/*.pyc may have been refreshed by them (fg.py / q.py do the same).

# 0x00EE91E0 NScript::CGlobal_DebugCycleThroughSpeechScript::Main -- B12A run 13: PARKED (not converging), 4 grades

Best: v/b1.cpp DIFFER(605v613) 9 hunks (shared headers, FableWin body, no devices; heuristic inliner). a0 575v613 is the
record draft (local std model) -- a dead-end local optimum (see the monotonicity argument).

## What retail does (dis_all.txt, xdis of the callees)
- Callee bodies: 0x004D0740 and 0x004D0E20 are BYTE-IDENTICAL (`_M_erase` 0x004CF810 -- labels_*.tsv: _Rb_tree<unsigned long,...>::_M_erase, header reset, free 0x00BFEA14) and each has
  exactly ONE caller (this function: 0x00EE9279 / 0x00EE93D2), so they are two distinct COMDAT symbols of one chain -- most likely
  `set<unsigned long>::~set` and `_Rb_tree<...>::~_Rb_tree` (which is which is NOT proven; the autoname labels
  LTextTreeWalkThrough_dtor/_Cleanup are wrong either way). 0x004CFF70 = tree clear (1 caller, here), 0x004CFFB0 = 14-byte
  `if (header) free` (~_Rb_tree_base / alloc-proxy shape), 0x00A394D0 = `_Rb_tree(const less&, const allocator&)` (1 caller, here).
- The set destructor is expanded to THREE different depths at its three source sites:
  exit1 (terminate after DebugGetAllTextEntriesForTargetedThing): `call 0x4D0740` (depth 0, own epilogue);
  shared loop-exit pad 0x00EE938D (all 4 in-loop/after-loop terminate returns tail-merged): ~set and ~_Rb_tree opened,
  `call clear 0x4CFF70` + `call 0x4CFFB0` (depth 2); normal end: `call 0x4D0E20` (depth 1).
- The set ctor is opened but the tree ctor is called (0x00A394D0, `push &alloc; push &less`).
- `++it` opened, `_Rb_global<bool>::_M_increment 0x004292C0` called.
- ~CScriptThing called whole (0x004AA840) at every early exit; opened at the normal end (CCountedPointer release inline, then
  ~CBaseClass 0x0099A2E0). ~CScriptGameResourceObjectScriptedThingBase called whole (0x007E74D0) at both its sites.
  CScriptThing copy at the top fully opened (vtable store + PImp copy + refcount inc).

## Why the heuristic inliner cannot produce it (b1/b2 traces, inl/ and binl/)
c2's heuristic score is monotone in site frequency for one callee. Our traces put exit1 at f=0.0625, the loop-exit sites at
0.039/0.0195 and the normal end at 0.22-0.28. Retail opens the set dtor DEEPEST at the LOWEST-frequency sites and calls it at a
higher-frequency one, so no frequency / threshold / for-scope lever fits. b1/b2: ~set called everywhere, tree ctor opened.

## Budget inliner (b1g: `#pragma optimize("g", on)` + `/Og- /d2vol10`, the 0x00D17A80 device) -- DIFFER(802v613)
Gets the STL half right in KIND: tree ctor called, `++` opened with `_M_increment` called, clear + base pad, ~_Rb_tree called at
one site. Wrong in AMOUNT on the Fable half:
| site | retail | b1g |
| CCountedPointer copy / CScriptGameResourceObjectBase() | opened | called |
| ~CScriptGameResourceObjectScriptedThingBase (both sites) | called whole | opened one level |
| ~CScriptThing at the pads | called whole | opened one level |
| set dtor at exit1 | depth 0 | depth 1 |
| set dtor at end | depth 1 | depth 3 |
Budget trace (binl/b1g.txt; new tool binl/tr.sh hooks c2.dll 13.10.3077 0x107284A3/0x107284BA/0x1078D601/0x107284CC and the
heuristic call 0x1078CFD5): top-level sites see the whole remaining budget (1142 falling to 245), so on the pure budget path a
top-level ~CScriptThing (IL 53) and ~set (IL 31 <= 40: always accepted) can NEVER be called whole -- retail's early-exit
`call ~CScriptThing` / `call 0x4D0740` rule out a pure budget compile. Nested shares grow 30 -> 122 in forward order, so the
loop pad (earlier) cannot get a deeper expansion than the normal end (later) either.
=> Retail looks MIXED: Fable-class callees on the heuristic path (record at sym+0x99), the STLport chain on the budget path.
Probes that did NOT split the paths (all heuristic): `#pragma optimize("g", off)` around the fable_map.h include (p1, templates
instantiate under the later state); moving the row-level CScriptThing inlines after Main (o1).

Tracer caveat: binl logs only decisions that end at 0x1078D601 (accept), 0x107284CC or 0x1078CFE2 (reject); exits through
0x107CF92D / 0x107CF8CE / 0x107CF8C1 (depth test, force-inline and other branches) are dropped, and p=? marks a decision that
never reached either path hook.
Sharpest residue: the loop pad -- 0x004CFFB0 is a 14-byte body the heuristic always opens, yet retail calls it there; the normal
end is closer (heuristic sc 81-90 against 74).

## Next ideas (not tried)
- Find what makes c2 give a callee no inline-info record (sym+0x99) while /Og is on the command line: read c1's 0x1000 function
  flag setter for template instantiations / PCH-imported bodies (retail was a PCH build). The 0x1078CFB0 test
  (`[esp+18h] > [esp+1Ch]` -> reject) and the 0x108A87D4 branch are unexplored.
- Codex pass 31 escalated this row at 593v613 with SPEECH_*26 opt-ins + inline_depth.

## Files
v/a0 a1 b1 b1g b2 p1 o1 .cpp; inl/ (heuristic traces), binl/ (budget+heuristic tracer: binl.py, host.py, an.py, tr.sh), cc/.
No header opt-ins, no NAME_FIXES (the 0x004D0740/0x004D0E20 labels are wrong but which is ~set is unproven).

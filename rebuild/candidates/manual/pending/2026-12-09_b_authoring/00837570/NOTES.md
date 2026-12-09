# 0x00837570 CThingTrackNode::Save (B13A run 2) -- working, DIFFER(697v697) 7 hunks, 2 grades
Lessons that apply:
- Residue is not code: every instruction equal; (1) entry: retail stores the conditional-temporary flag (`mov [esp+18h],0`, home R-4 =
  top frame slot) after `push esi`, before `mov ebp,[esp+20h]`; ours after `mov esi,ecx`; (2) ScriptName line: retail puts the
  "ScriptName "+x result in the flag's slot R-4 and the NULL temporary at R-8; ours result R-8, NULL R-12 (slots.py: retail never uses
  R-4 in lines 1-4, so the flag home is exclusive there and shared only with the last line's first result).
- Measured negative before (pass24 / e09): last-line spellings (inverted / swapped arms, reference forms, explicit copy arm 748 b,
  implicit "NULL"), accessors PeekTrackName / IsTrackStart / IsTrackEnd, CThingGameObject::Save base.
- FableWin 0x027FD3A0 (fw_save.txt, fw_names.txt): same statement order; calls CThing::PeekThingManager() (FableWin.pdb only,
  ?PeekThingManager@CThing@@IBEABVCThingManager@@XZ, forwards PeekPCurrentThingManager) before RemapUIDForSerialisation; the
  ScriptName arm `CCharString(TrackName)` copy with flag bit 2 is VC10's conforming conditional (VC7.1 binds the lvalue), so the
  source is the draft's `TrackName == "" ? CCharString("NULL") : TrackName`.

## Analysis (free probes, not grades)
- c2 frame packer (fr/phook.py from hand886, fr/pp.sh): 19 nodes, all 4 bytes; the flag home (2 IL refs: entry store, false-arm
  reload) is in the conflict set of EVERY temporary including the three last-line temporaries (result2 = dead `script` arg slot +8,
  result1, NULL). Retail's layout is exactly what the join rule produces when the flag is NOT in result1's set (items flag, result2,
  result1, NULL: result1 would join the flag's slot). So 4 frame hunks need the flag home dead at result1's definition.
- Allocator (fr/prio_b0_tr.txt, c2prio --trace): flag = candidate #8 (lines 39,44, refs 3), split into #32 (2 refs, forwarded, ebx:
  the true-arm 1 and the end `test bl,1`) and #34 (1 ref, dropped: the entry store); the false arm reloads `mov bl,[R-4]`.
- Scheduler (sched/show.py on b0.json region 0): retail's entry order is exactly what the list scheduler gives if the arg load
  `mov ebp,[esp+20h]` depends on the flag store (a memory edge); ours has no such edge. A plausible common cause with (2): retail's
  flag home shares an address-taken slot (result1) and the arg slot is address-taken (result2 lives there), so the store and the arg
  load are not disambiguated. Unmeasured: whether the entry hunks share the packer cause.
- No change (probes): five #include orders (offsets identical); s1 PeekThingManager (grade, 7 hunks, same).

## Grades
- b0 (pass24 draft unchanged): DIFFER(697v697) 7 hunks. s1 (PeekThingManager via overlay opt-in): same 7 hunks.
- Landed rows with the same `x == "" ? CCharString("NULL") : x` ternary (grep): CThingAICreature::Save 0x008304A0 (flag kept in
  memory to the end: `test byte ptr [esp+0Ch],1`, exclusive slot, store late), CThingSwitch::Save 0x0083BF90 and
  CThingPhysicalSwitch::Save 0x0083D800 (flag in ebx, `test bl,1/2`, no memory home), CThing::Save 0x004C9120 (two ternaries, memory
  flag tested `test byte ptr [esp+20h],1/2`). None has Save's pattern (memory home zeroed at entry, byte reload `mov bl,[home]` in the
  false arm, home reused by a later temporary), so there is no landed form to copy.
- State: left `working` (advisor): no authority block shown and not compile order; the brief has no state for "code-neutral
  spellings exhausted below 50 grades", so the coordinator decides. Best source: differ/00837570.cpp (= v/s1.cpp, PeekThingManager
  overlay opt-in, FableWin evidence).
- Next experiment: a c2 packer what-if (phook-style gdb hook at the interference build, hand885 pk/wi.py pattern): clear the flag
  home's bit in the three last-line nodes' live sets and regrade the object; if all 7 hunks close, the entry order follows the packer
  (one cause); if only the 4 frame hunks close, the entry schedule is a second cause (memory-edge question in sched/).

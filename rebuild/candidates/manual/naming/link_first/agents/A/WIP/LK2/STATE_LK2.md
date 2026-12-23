# STATE LK2 (link tools, second container)
- 2026-12-23 01:20 read brief, jobF README, gen/README, probe tools. Base 7b8a205111.
- Plan: patch 1 probe (carry.py, carry.sh, build_objs.py address file, test_carry.py); patch 2 gen_vars / gen_vendor_objs / chain.sh;
  patch 3 gen_layouts + gen_data + check_data + tests; patch 4 open_report, find_addresses. Snapshot when the census fill logs all say DONE.
- Order from main (01:15): after the open-names list and BEFORE Job G: table of every differing copy that REACHED code uses in the build copy (names without a
  home row, and names gen_cut.py makes private): name, object, retail address if known, size of copy / of retail, reached uses, "harmless" when a script proves it
  (same code apart from size form, register choice, frame). Do NOT read the bodies again: account B does (sheet WRONG_BODY on origin/FullDecomp-B, agents/B, from ~01:30).
- Order of work: (0) small patches 1, (1) snapshot at the census commit, chain as it stands at HEAD, interim open list to main, (2) gen_layouts / gen_data / check_data, (3) final open list, (4) copies table, (5) Job G.
- capstone was missing in the container: wheel in $L/py, PYTHONPATH. dinput8.lib and strmiids.lib are on disk now (sdk/dxsdk_sum2004/Lib).
- Rulings from main (about 01:09): DirectInput formats and IID_IPinFlowControl come from the SDK libraries' own objects, every byte compared with retail, no header parsing;
  gen/README says library and member of each block; a block that differs stays open with its reason. One more detached sparse worktree at $L/root is allowed: remove
  it with git worktree remove when no longer needed, watch the disk. capstone is installed for the container now, own copy dropped.
- Done (01:12): test_carry.py passes (15 checks, synthetic repo); gen_vendor_objs --rows = the 53 listed stubs plus 00ca7200, which VENDOR_STUBS.tsv lacks. lp0 = 69 objects of the open list's rows, 0 failures.
- dinput8.lib (Summer 2004): dilib1 c_dfDIMouse, dilib2 c_dfDIKeyboard, dilib3 c_dfDIJoystick, dilib5 c_dfDIMouse2; tables c_rgodf* in the members' .text, retail too.
- Copies table, sharper order from main (about 01:14): complete at my snapshot, by script (new tool check_copies.py): (1) reached code that uses a private copy whose bytes differ from
  retail, expected empty; (2) callers of a name without a home row that are missing in moved.tsv, each a real fault; (3) class tables, which B did not cover; (4) start-up
  initialisers (_$E) that no address proves (B judges 8, e.g. 00413200, 00839940, 0098de70). (1) and (2) empty: table shrinks to these lists, Job G next. A deliberate mistake must make
  each of (1) and (2) fail. B's sample: 161 of 164 caller uses bound right, 3 keep a copy with the exe's bytes, 146 open; 0 private names reached in 4,613 objects.
- Next: gen_layouts.py from vendor objects (xiph sources by vendor_lib.build_tu, SDK libraries' members), test_layouts.py, chain.sh, test_small.py (gen_vars pattern, pdbdata words).
- 01:20 handed over: patches/LK2_1_probe.patch, patches/LK2_2_layouts.patch (base 7b8a205111, in this order). mkpatch.sh in the lane folder cuts patches against a shadow tree.
- gen_layouts.py: 12 names of LINK_STILL_OPEN.tsv proven as vendor data (39 blocks). carry.sh itself has never been run; carry.py only on the synthetic repo.
- Working on: gen_data.py (Layouts, _PDATA, .text data section, declared types, blocks), check_data.py. The reconstructed line tails are to be marked for main.
- Lesson: an `rm` with a bare variable is refused as a whole command; send reports only after the step has finished.
- Patches 1 and 2 are pushed to FullDecomp by main. README has to say that carry.sh is unproven until a later snapshot is carried from the one I take now.
- Check (2) of the copies tool, corrected by B: a caller missing in moved.tsv is a fault only if ALL THREE hold: not in moved.tsv; the name is no alias of the row at retail_address;
  the object's own copy lacks the exe's bytes. 150 of B's 320 caller uses are untested, my complete run settles them. 107 of the 184 pairs are placeholder bodies around a helper no
  object defines (may also be open names). Sheet: agents/B/state/STRONG/research/sheets/WRONG_BODY/ on FullDecomp (README, three tables). Read it from git show, do not move wt_lk.
- gen_data.py and check_data.py are placed from the change files (all code lines present); one deliberate change: decide() uses class members for `T*`/`T[]` names only if the name is known to be an array.
- From GEN6 via main: gSkinIME (013ac708) is no row fault: the word at +4 is a colour (member symbolColor), a number. Take it from the member types of the declared class; only if that is not known, a
  one-line entry with this reason. GEN6's next kit gives CODA its full size in 01224ba0 and removes the names of places inside it (0143bb5c, 0143bb70, 0143bbd4, 0143bbfc) and inside g_SalCaps
  (0139c988..): until it lands mark them "known, GEN6" in the open list.
- 01:33 handed over: patches/LK2_3_data.patch (gen_data, check_data, gen_vendor_objs cut, chain.sh, tables.sh, test_blocks, test_small). Applies to fca79e293d.
- Plumbing set: lp0 / out0 in the lane folder (419 objects, throwaway). chain.sh ran through on it; 5 check_link errors there come from 248 self names removed by hand (to be confirmed at the snapshot).
- Snapshot recipe: when the five logs say DONE: LP=$L/lp1, FABLE_ROOT=wt_lk (still 7b8a205111, equal to wt_census in rebuild/), build_objs.py 3 under nice -n 10, tables.sh, chain.sh, chain.sh tests.
- Next: open_report.py (kit column), check_copies.py (four lists, two deliberate mistakes), find_addresses.py.

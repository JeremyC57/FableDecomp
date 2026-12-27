S='/tmp/claude-0/s/912842151751/scratchpad/'
import re
for p in (S+'codex_review/kits/C_KRAKEN_1/README.md',S+'lanes/CB2/extra/C_KRAKEN_1/README.md'):
    t=open(p).read(); m=re.search(r'- Pre-check with all steps [^\n]*\n',t); assert m and 'GATES_PASS on' not in t
    a='''- Full gate, all steps, on this stage, twice, from two root paths (for the names of unnamed namespaces): GATES_PASS on b98ac63f9f (`logs/land_check.log`) and GATES_PASS on ebde88e0d3 (`logs/land_check_path1.log`). The two logs differ in the times of the steps and in nothing else.
- An earlier run of the gate on fa68c02e0c stopped at its size guard: NOHOME_gained.txt had 578 KB, the limit is 400 KB. The gate has grouped the rows of one unit in that list since b98ac63f9f. Neither a check nor the limit was changed, and this kit was not changed.
'''
    a+='- **Selection change (step 7d).** 13 homes, 0x00925A70, 0x00925A90, 0x00925AB0, 0x00925AD0, 0x00925AF0, 0x00925B10, 0x00925B30, 0x00925B50, 0x00925B70, 0x00925B90, 0x00925BB0, 0x00925BD0, 0x00925BF0 (all of them deleting destructors) go from strong to pick-any.\n'
    t=t[:m.end()]+a+t[m.end():]; open(p,'w').write(t)

"""outok6.py KIT RUNDIR : the outside copies that step 6b of the builder's run lists (RUNDIR/OUTSIDE_COPIES.txt) against the lines main has read (extra/KIT/DIFFCOPY_OK.txt, `- home 0xHOME SYMBOL: 0xCOPY, ..`).
rc 0 only when: the number is that of the new-self line, every line is pick-any on both sides, identical to the copy's own object at HEAD and unreferenced, and the set of (symbol, copy) is exactly that of DIFFCOPY_OK.txt."""
import re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; K,O=sys.argv[1:3]; bad=0; a=set(); n=0
def no(x):
    global bad; bad+=1; print('OUTOK STOP',x[:260])
for l in open(O+'/OUTSIDE_COPIES.txt',errors='replace').read().split('\n'):
    if not l.strip(): continue
    n+=1; m=re.match(r"OUTSIDE\t0x([0-9A-F]{8}) .*\(pickany\) v 0x([0-9A-F]{8}) \(pickany\): (\S+) \[(.*)\]$",l)
    if not m: no('a line that is not pick-any on both sides: '+l); continue
    if not ("IDENTICAL to 0x%s's own copy at HEAD"%m[2] in m[4] and m[4].endswith('; unreferenced')): no('not as at HEAD, or used: '+l); continue
    a.add((m[3],m[2]))
t=open(S+'extra/%s/DIFFCOPY_OK.txt'%K).read(); b=set((y,z) for x,y,z in re.findall(r'(?m)^- home 0x([0-9A-F]{8}) (\S+): 0x([0-9A-F]{8}),',t))
for x in sorted(a-b): no('no line in DIFFCOPY_OK.txt: %s %s'%(x[1],x[0]))
for x in sorted(b-a): no('a line of DIFFCOPY_OK.txt that step 6b does not list: %s %s'%(x[1],x[0]))
c=re.findall(r', (\d+) pre-existing outside copies listed',open(O+'/STRONGDEF.out').read()) if len(sys.argv)<4 else [sys.argv[3]]
if c!=[str(n)]: no('step 6b says %s copies, the file holds %d'%(c,n))
print('OUTOK %s lines %d copies %d stops %d'%(K,n,len(a),bad)); sys.exit(bad!=0)

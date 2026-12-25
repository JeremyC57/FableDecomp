# finpb2.sh BASE: C_PREDBASE_2 after its chain: runs with complete control for 00d7f460, DIFFCOPY_OK.txt, link order, README sections
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/t.sh; K=C_PREDBASE_2; D=$KITS/$K; T=$L/dd; mkdir -p $D/logs/control; cp $T/mutrun.py $T/log/00d7f460.*.txt $D/logs/control/
python3 - <<'P' || exit 1
import os,sys; L=os.environ['L']; sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),[(o,y[j]['name']) for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
O=L+'/b/C_PREDBASE_2/_work/obj/00d7f460.'; h,n,r=g(O+'head.obj'),g(O+'new.obj'),g(L+'/d7/new.obj')
for f in('??_GCScriptThing@@UAEPAXI@Z','??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z','??1CIsThingAlive@NScript@@UAE@XZ'): assert h[f]==n[f]==r[f],f
print('00d7f460: the three copies are those of the runs, and those of HEAD')
P
cat > $D/DIFFCOPY_OK.txt <<'X'
Three copies in 00d7f460 that differ in form from their landed home and do the same; A agreed to this form for this row (2026-12-23). The kit does not change them. The home has a destructor expanded in place, the copy calls it (1, 2), or the other way round (3).
Shown by a run of both over the same memory, with a control that changes the copy at every place, one at a time: logs/control/; every state the same, every change reported.
1. 00d7f460: ??_GCScriptThing@@UAEPAXI@Z, home 004ab170: same behaviour (logs/control/00d7f460.G_CScriptThing.txt)
2. 00d7f460: ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z, home 007e7520 (object 007e72a0): same behaviour (logs/control/00d7f460.G_ScriptedThingBase.txt)
3. 00d7f460: ??1CIsThingAlive@NScript@@UAE@XZ, home 00e241b0: same behaviour (logs/control/00d7f460.D_CIsThingAlive.txt)
X
[ -f $L/$K.done ] || python3 $L/tools/predsay.py $K | tail -3
python3 - $D/README.md <<'P'
import sys
p=sys.argv[1]; t=open(p).read(); b='- Behaviour tests:'; assert t.count(b)==1 and 'three kept copies' not in t
y='''- **0x00D7F460, the three kept copies, shown by a run** (`logs/control/`, script `mutrun.py`; A's yes for this row, `DIFFCOPY_OK.txt`). All three are identical before and after the kit. Home and copy ran over the same memory, the home from Fable.exe, the copy from the object with its calls linked by name. Compared: each DeleteFunc and operator delete call with its argument and the memory at that moment, all memory written, return value, esp, saved registers. A's table RS4 `COVERAGE.tsv.gz` says "same" for the three too, with every block of code run (home and copy 6 of 6 and 3 of 3, 6 of 6 and 3 of 3, 4 of 4 and 1 of 1).

| Copy | Home, line in `link_order.txt` | States, all the same | Control: changes made, reported |
|---|---|---|---|
| `??_GCScriptThing` | 0x004AB170, line 4526 | 70 | 73, 73 |
| `??_GCScriptGameResourceObjectScriptedThingBase` | 0x007E7520, object 0x007E72A0, line 23099 | 210 | 72, 72 |
| `??1CIsThingAlive` | 0x00E241B0, line 51339 | 5 | 97, 97 |

  The control takes out each instruction and changes each branch, offset, constant bit, base register and call or table target of the copy, one at a time. One exchange is not counted: 0x006E7B80 in place of 0x007E74D0. These two landed destructors have the same 21 instructions with the same targets, so the exchange is no mistake.
  Link order (A's rule of 2026-12-23): the row stands in line 51404, after all three homes (read at 780afbb2d4), so the link keeps the homes' text and `link_order_first.tsv` needs no line.
'''
t=t.replace(b,y+b); open(p,'w').write(t)
P
python3 $L/tools/cover.py $K $1 readme | tail -1

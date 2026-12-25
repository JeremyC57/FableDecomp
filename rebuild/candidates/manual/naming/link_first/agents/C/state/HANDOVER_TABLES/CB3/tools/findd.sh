# findd.sh BASE: C_DTORDECL_1 after its chain: the runs with complete control (dd/log), DIFFCOPY_OK.txt, README
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/t.sh; K=C_DTORDECL_1; D=$KITS/$K; T=$L/dd; mkdir -p $D/logs/control; rm -f $D/logs/control/*; cp $T/mutrun.py $D/logs/control/; cp $T/log/00d02b80* $T/log/00d37530* $T/log/00dc3fc0* $T/log/00e1b1f0* $T/log/00e7e640* $T/log/00def6a0* $D/logs/control/
python3 - <<'P' || exit 1
import os,sys; L=os.environ['L']; sys.path[:0]=[os.environ['LT']+'/naming_batch']; import decl_check as DC
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),[(o,y[j]['name']) for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
M='??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z'; C='??0CScriptGameResourceObjectMovieBase@@QAE@XZ'; H='??_GCScriptThing@@UAEPAXI@Z'
for a in open(L+'/dd1.txt').read().split():
    for w,v in(('head','h'),('new','a')):
        x,y=g(f'{L}/b/C_DTORDECL_1/_work/obj/{a}.{w}.obj'),g(f'{L}/dd/{a}.{v}.obj')
        for f in((H,) if a=='00def6a0' else (M,C)): assert x[f]==y[f],(a,w,f)
print('the copies in the built objects are those of the runs')
P
cat > $D/DIFFCOPY_OK.txt <<'X'
Six copies of a deleting destructor that differ in form from their landed home and do the same; A agreed to this form for these six rows (2026-12-23). The kit changes each of them: before it, the copy did something else (README, section 1).
The home has the class's destructor expanded in place (87 bytes), the copy calls it (30 bytes). Shown by a run of both over the same memory, with a control that changes the copy at every place, one at a time: logs/control/<row>.after.*.txt; every state the same, every change reported.
1. 00d02b80: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z, home 006e7bd0: same behaviour (logs/control/00d02b80.after.G_MovieBase.txt)
2. 00d37530: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z, home 006e7bd0: same behaviour (logs/control/00d37530.after.G_MovieBase.txt)
3. 00dc3fc0: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z, home 006e7bd0: same behaviour (logs/control/00dc3fc0.after.G_MovieBase.txt)
4. 00e1b1f0: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z, home 006e7bd0: same behaviour (logs/control/00e1b1f0.after.G_MovieBase.txt)
5. 00e7e640: ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z, home 006e7bd0: same behaviour (logs/control/00e7e640.after.G_MovieBase.txt)
6. 00def6a0: ??_GCScriptThing@@UAEPAXI@Z, home 004ab170: same behaviour (logs/control/00def6a0.after.G_CScriptThing.txt)
X
bash $L/tools/fin.sh $K $1 "the destructor line of six rows, with the class table edit in five of them" $L/notes_dd.txt "the row keeps this local class and needs its own edit" | tail -2 | cut -c1-300
python3 - $D/README.md <<'P'
import sys
p=sys.argv[1]; t=open(p).read(); a='**Edits**\n'; assert t.count(a)==1
x='''**What was wrong before, second part.** The local class in these rows did not say that it has a destructor of its own. The row's copy of the deleting destructor therefore called the destructor of the base class:

- In five rows (0x00D02B80 0x00D37530 0x00DC3FC0 0x00E1B1F0 0x00E7E640) the copy of `??_GCScriptGameResourceObjectMovieBase` calls `~CBaseObject` (0x0099A430). The movie's count block is then never released: the count is not lowered, the last owner does not delete the movie. The landed home 0x006E7BD0 does both.
- In 0x00DEF6A0 the copy of `??_GCScriptThing` calls `~CBaseClass` (0x0099A2E0), so the reference of the script thing is never given back. The home 0x004AB170 does that. The row's copy of `??1CScriptThing` had the same fault; it is gone now.

With the destructor declared, each copy calls the real one (0x006E7B80, 0x004AA840). It is still not equal in form to the home, which has the destructor expanded, but it does the same.

'''
t=t.replace(a,x+a)
b='- Behaviour tests:'; assert t.count(b)==1
y='''- **The six kept copies, shown by a run** (`logs/control/`, script `mutrun.py`; A's yes for this form, `DIFFCOPY_OK.txt`). Home and copy ran over the same memory, the home from Fable.exe, the copy from the object with its calls linked by name. Compared: each DeleteFunc and operator delete call with its argument and the memory at that moment, all memory written, return value, esp, saved registers. States: 14 values of the flags, no count block or counts 0, 1, 2, 7, and for the movie no weak block or weak counts 0 and 1.

| Copy | Rows | Before the kit | After it | Control: changes made, reported |
|---|---|---|---|---|
| `??_GCScriptGameResourceObjectMovieBase` | 5 | differs in 210 of 210 states | the same in 210 of 210 | 72, 72 |
| `??_GCScriptThing` | 0x00DEF6A0 | differs in 70 of 70 | the same in 70 of 70 | 73, 73 |
| `??0CScriptGameResourceObjectMovieBase` (home 0x006E7B60) | 5 | differs in bytes, the same in its 1 state | unchanged by the kit | 71, 71 |

  The control takes out each instruction and changes each branch, offset, constant bit, base register and call or table target of the copy, one at a time. One exchange is not counted: 0x007E74D0 in place of 0x006E7B80. These two landed destructors have the same 21 instructions with the same targets, so the exchange is no mistake.
'''
t=t.replace(b,y+b); open(p,'w').write(t)
P
python3 $L/tools/predsay.py $K | tail -3; bash $L/tools/sel.sh $K | tail -3

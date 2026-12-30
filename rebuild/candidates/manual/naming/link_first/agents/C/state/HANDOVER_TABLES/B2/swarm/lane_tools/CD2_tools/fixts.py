import os
p=os.environ['KITS']+'/C_TABSWITCH_1/README.md'; t=open(p).read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
r("- Plan C2, G1 (one entry per class): **0** of 541 entries closed.\n","")
r("- RS6, group G028: the entries of 74 of its 115 rows closed.","- RS6 group G028 (rows that need `#define FABLE_RETAIL_CLEVELSCRIPTBASE`): **74** of its 115 rows. 37 more are in C_SCRIPTTAB_06, 0x00CE6C40 and 0x00D03580 have the line since C_SCRIPTTAB_01, and two are left out (section 4).")
r("; 0 rows also lose a destructor line that retail's class does not have. No own"," . No own".replace(" .","."))
r("The local classes left out virtual functions, so 76 slots","The 74 rows set the switch that gives `CLevelScriptBase<T>` the destructor retail has; in 42 of them the local class also left out virtual functions, so 76 slots")
r("- The rows keep a local class;","- Left out: 0x00DFA0B0 and 0x00E00610 (`LEFT.tsv`). Slot 0 of their class table is 0x00E00660, whose landed row has a made-up name of another class; its name comes first, in a kit of its own.\n- The rows keep a local class;")
open(p,'w').write(t)

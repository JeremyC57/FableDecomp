# mktabs.py KIT : tabs.tsv (table, ??_7 name, slots, rows) from r/KIT/vt6/now_*.txt, action classes only
import re,sys,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%sys.argv[1]; T={}; O={}
for a in open(R+'in.txt').read().split():
    f=R+'vt6/now_%s.txt'%a
    if not os.path.exists(f): print('no log',a); continue
    for m in re.finditer(r'\.obj (\?\?_7(\S+?)@@6B@) retail (\w{8}) slots (\d+)',open(f).read()):
        (T if re.match(r'C(CreatureAction|CombatAction)',m[2]) else O).setdefault((m[3],m[1],m[4]),[]).append(a)
open(R+'tabs.tsv','w').write(''.join('%s\t%s\t%s\t%s\n'%(*k,','.join(v)) for k,v in sorted(T.items())))
print(sys.argv[1],'tables',len(T),'other',sorted(k[1] for k in O))

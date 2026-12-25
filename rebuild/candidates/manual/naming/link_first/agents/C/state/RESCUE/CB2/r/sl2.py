import sys,re; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import slotcnt as s
for f in sys.argv[1:]:
    t=open(f,encoding='latin-1').read().splitlines()
    for i,l in enumerate(t):
        if not re.search(r'(?://|\*).*\b\d+ slots?\b|\b\d+ slots',l) : continue
        c=' '.join(t[max(0,i-2):i+2]); A=[int(x,16) for x in re.findall(r'0x(01[0-9A-Fa-f]{6})\b',c)]; A=[a for a in A if s.iscol(a-4)]
        n=[int(x) for x in re.findall(r'\b(\d+) slots?\b',l)]
        if not A or not all(x in [s.count(a) for a in A] for x in n): print(f.split('/r/')[-1],i+1,l.strip()[:200],{hex(a):s.count(a) for a in A})

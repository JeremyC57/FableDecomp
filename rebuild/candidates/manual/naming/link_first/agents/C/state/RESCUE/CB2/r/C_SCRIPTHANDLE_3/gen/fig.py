import re,collections
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
C=collections.defaultdict(lambda:{'used':set(),'unused':set()})
for l in open(R+'copychk.txt'):
    if l.startswith('NEWDIFF'):
        q=l.rstrip('\n').split('\t'); C[q[0].split()[1]]['unused' if q[4]=='unused' else 'used'].add(q[1])
def tab(f):
    o=[];b=[]
    for l in open(f):
        m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\S+) slots \d+ (\w+)',l)
        if m: (o if m[3]=='OK' else b).append(m[2])
    return o,b
eq={l[:8] for l in open(R+'tall.out') if ' EQUAL ' in l}
tot=collections.Counter()
for a in open(R+'in.txt').read().split():
    ho,hb=tab(R+'vt6/head_%s.txt'%a); no,nb=tab(R+'vt6/now_%s.txt'%a)
    tot['used']+=len(C[a]['used']); tot['un']+=len(C[a]['unused'])
    print(a,'own','EQUAL' if a in eq else 'DIFF','| tables right HEAD %d/%d now %d/%d'%(len(ho),len(ho+hb),len(no),len(no+nb)),'wrong now',' '.join(sorted(set(nb))) or '-','| used wrong',' '.join(sorted(C[a]['used'])) or '-','| unused wrong',len(C[a]['unused']))
print(dict(tot))

"""split.py: ready_kit/KIT/<path> for the files that stand in more than one kit of the plan: only the changes of this kit and of the kits before it. Also HOW_KIT.tsv."""
from apply import *
import pickle
Z=pickle.load(open(ORD+'plan.pkl','rb'));J=Z['J'];SEQ=Z['SEQ']
def anc(k,s=None):
    s=set() if s is None else s
    for n in J[k]['needs']:
        if n not in s:s.add(n);anc(n,s)
    return s
def main():
    shutil.rmtree(ORD+'ready_kit',ignore_errors=True);own=C.defaultdict(list);n=0;H0=C.defaultdict(list)
    for l in open(ORD+'HOW.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3:H0[q[0]].append(q)
    for k in SEQ:
        if J[k]['kind']!='F':
            for f in J[k]['files']:own[f].append(k)
    O=[('kit','file','address','state','what')]
    for k in SEQ:
        for f in sorted(J[k]['files']) if J[k]['kind']!='F' else []:
            if len(own[f])==1:O+=[(k,*q[:4]) for q in H0[f]];continue
            A=anc(k);only={x for q in A|{k} for x in J[q]['items']};mine=set(map(adr,J[k]['items']));q=finish(f,only);n+=1
            if k==own[f][-1] and only>={x for y in own[f] for x in J[y]['items'] if f in ifiles(x)}:q=layer(f,finish(f))          # the last kit has all edits: the finished text of ready/
            if q['text'] is not None:wr(ORD+'ready_kit/'+k+'/'+f,q['text'])
            O+=[(k,*h) for h in q['H'] if h[1] in mine or h[1]=='-']
        if J[k]['kind']=='F' and k in PFILE:O+=[(k,*q[:4]) for f in J[k]['files'] for q in H0[f] if q[3].startswith(k+':')]
    tsv(ORD+'HOW_KIT.tsv',O);print('files in more than one kit: %d step texts in ready_kit/'%n)
main()

import re,os,glob
L=os.environ['L']; t=open(L+'/nv/nn/proof.txt').read().split('\n'); idx={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}; S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
def own(a):
    if a not in idx: return '(no landed row)'
    m=re.findall(r'^// Leaf:\s*(\S+)',open(idx[a],errors='replace').read(),re.M); return S.get(a) or (m[0] if m else '(none)')
A='00453e51 0047cf3f 004d97ce 00710900 0071ee70 00811be0 00820e20 008fddaa 008fe880 009825c0 00a87140 00bcbea0'.split()
R=[l.rstrip('\n').split('\t') for l in open(L+'/nv/nn/now.tsv')][1:]; O=['address\tlanded name\tnew name\tPDB\tclass tables stored in its body\tcalled by deleting destructor (address, landed name) in slot 0 of\tdirect calls in Fable.exe\tNONAME rows it cures']
for i in range(0,len(t)-5,6):
    a=t[i][:8]
    if a not in A: continue
    new=eval(t[i+1].split('new:')[1]); st=t[i+2].split('stores:')[1].split('calls:')[0].strip(); ca=t[i+3].split('callers:')[1].strip(); dd=eval(t[i+4].split('??_G:')[1])
    O.append('\t'.join((a,own(a),new[0][0],'+'.join(new[0][1]),st,' ; '.join(x[:8]+' '+own(x[:8])+' '+x[9:] for x in dd) or '-',ca,' '.join(sorted({r[0] for r in R if r[1][:8]==a and r[2]==new[0][0]})))))
open(L+'/out/noname3_plan.tsv','w').write('\n'.join(O)+'\n'); print('\n'.join(o.replace('\t','\n     ') for o in O[1:]))

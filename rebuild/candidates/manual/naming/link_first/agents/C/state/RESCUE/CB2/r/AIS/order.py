# order.py: slot -> name by the PDB order alone (base's list, new virtuals appended), against Fable.exe's own slots
import json,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/AIS/'; J=json.load(open(L+'need.json'))
sys.path.insert(0,L)
import need as N
def lst(c,memo={}):
    if c in memo: return memo[c]
    if c not in N.cls: return []
    b,ms,_=N.meth(c); l=list(lst(b[0])) if b else []
    for m in ms:
        if m[2] in (4,6) and not m[0].startswith('~'): l.append(m[0])
        if m[0].startswith('~') and m[2]==4 and not l: l.append('~')
    memo[c]=l; return l
if __name__=='__main__':
    ok=0
    for c,r in J.items():
        l=lst(c); 
        if l[:1]!=['~']: l=['~']+l
        pv={m[0] for m in r['virt']}; own={int(s) for s in r['own'] if int(s)}
        ps={i for i,n in enumerate(l) if n in pv and i}
        if len(l)!=r['slots'] or ps!=own: print(c,r['base'],'exe slots',r['slots'],'PDB',len(l),'only exe',[(i,l[i] if i<len(l) else None,r['own'][str(i)]) for i in sorted(own-ps)],'only PDB',[(i,l[i]) for i in sorted(ps-own)])
        else: ok+=1
    print('same list and same own slots',ok,'of',len(J))

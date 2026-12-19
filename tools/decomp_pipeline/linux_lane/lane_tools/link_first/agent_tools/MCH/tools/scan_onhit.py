import sys,os,re
sys.path.insert(0,os.path.dirname(__file__))
import xdis
d=xdis.d
for nm,va,vs,ro,rs in xdis.secs:
    if nm=='.text': break
text=d[ro:ro+rs]
for m in re.finditer(rb'\xff[\x90-\x97]\x04\x01\x00\x00',text):
    a=va+m.start()
    # disasm back 40 bytes trying alignments
    best=None
    for back in range(40,20,-1):
        ins=list(xdis.md.disasm(text[m.start()-back:m.start()+6],a-back))
        if ins and ins[-1].address==a: best=ins;break
    if not best: continue
    tail=best[-8:]
    s=' | '.join('%s %s'%(i.mnemonic,i.op_str) for i in tail)
    if 'mov byte ptr [esp' in s and ('lea' in s):
        print('%08x  %s'%(a,s))

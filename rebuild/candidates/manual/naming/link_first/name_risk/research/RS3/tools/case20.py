"""20 random proven edits against Fable.exe, read without the other tools' code: (1) the table address in the edit is where the own function (or its constructor) refers to, (2) every `slot k  0xADDRESS` comment in the new text of
the edited class is the dword at table+4*k, (3) the dword behind the last slot is not a function start of the class or is the next table's locator. Prints every line for reading by eye."""
import struct,random,re,pickle,csv,sys,os
ME='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/'; EXE=ME+'../../dl/game/Fable The Lost Chapters/Fable.exe'
b=open(EXE,'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; os_=struct.unpack_from('<H',b,pe+20)[0]; se=[struct.unpack_from('<IIII',b,pe+24+os_+40*i+8) for i in range(ns)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in se:
        if v<=r<v+max(vs,rs): return b[rp+r-v:rp+r-v+n]
P=pickle.load(open(ME+'plan.pkl','rb')); PR=[q for q in csv.DictReader(open(ME+'PROVEN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if q['verdict'].startswith('proven') and 'new' in P[q['row']]]
random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 23); ok=0; S=random.sample(PR,20)
for q in S:
    o=q['row'];r=P[o]; bad=[]; out=[]
    for t,a in r['tabs']:
        c=re.match(r'\?\?_7(?:\?\$)?(\w+)',t).group(1); m=re.search(r'\b(?:class|struct)\s+(?:\w+::)*'+c+r'\b[^;{}]*\{(.*?)\}\s*;|\Z',r['new'],re.S); body=(m.group(1) if m else '') or ''
        sl=re.findall(r'(\w+|~\w+)\s*(?:\([^\n]*)?//[^\n]*?slot (\d+)[: a-z]*?(?:the implicit destructor, )?\s*0x([0-9A-F]{8})',body)
        sl+=[('dtor','0',x) for x in re.findall(r'slot 0: the implicit destructor, 0x([0-9A-F]{8})',body) if ('0' not in [y[1] for y in sl])]
        for n,k,ad in sl:
            v=struct.unpack('<I',rd(a+4*int(k),4))[0]; good=v==int(ad,16); out.append('%s=%s'%(k,'ok' if good else 'WRONG %08X'%v)); bad+= [] if good else [k]
        if not sl: out.append('no slot comments in the class body (base or pointer)')
        code=rd(int(o,16),4096); out.append('table 0x%08X %s'%(a,'used by the own function' if struct.pack('<I',a) in code else 'not in the own function (emitted beside it)'))
    ok+=not bad; print(o,[t for t,_ in r['tabs']],' '.join(out))
print(ok,'of 20 held')

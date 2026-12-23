"""check20.py: 20 random entries, independent of coffu/facts: objdump of the calling row's retail bytes must show a call/jmp/reference to the home address"""
import sys,random,subprocess,struct; sys.path.insert(0,'.')
from base import *
B=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',B,60)[0]; n=struct.unpack_from('<H',B,pe+6)[0]; o=pe+24+struct.unpack_from('<H',B,pe+20)[0]
SEC=[struct.unpack_from('<IIII',B,o+40*i+8) for i in range(n)]
def off(va):
    for vs,rva,rs,po in SEC:
        if rva<=va-0x400000<rva+vs: return po+va-0x400000-rva
E=[r for r in tsv(ME+'/data/entries.tsv') if r['real']]
random.seed(7)
ok=0
for r in random.sample(E,20):
    u=random.choice(r['real'].split()); va=int(u,16); L=int(ent[u].get('Length') or ent[u].get('Size') or 4096)
    open(ME+'/tmp/x.bin','wb').write(B[off(va):off(va)+L])
    d=subprocess.run(['objdump','-D','-b','binary','-m','i386','-Mintel','--adjust-vma=0x%x'%va,ME+'/tmp/x.bin'],capture_output=True,text=True).stdout
    h=[l.split('\t')[-1].strip() for l in d.split('\n') if '0x'+r['home'].lstrip('0') in l]
    ok+=bool(h); print(u,r['home'],h[:1],r['U'][:60],'->',r['P'][:60])
print(ok,'of 20')

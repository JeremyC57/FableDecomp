"""Every RTTI locator of Fable.exe: places in the file that hold its address, before and after the rule 'aligned and outside .text'."""
import struct,re,array,collections
p='/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe'; d=open(p,'rb').read()
o=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,o+6)[0]; so=o+24+struct.unpack_from('<H',d,o+20)[0]
sec=[(d[so+40*i:so+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,so+40*i+8) for i in range(n)]
def va(f):
    for s in sec:
        if s[4]<=f<s[4]+s[3]: return 0x400000+s[2]+f-s[4],s[0]
    return None,None
off=[array.array('I',d[k:k+(len(d)-k)//4*4]) for k in range(4)]
td={va(m.start())[0]-8:m[0][4:-1].decode('latin1') for m in re.finditer(rb'\.\?A[VU][^\0]{1,400}\0',d) if va(m.start())[0]}
col={}
for i in range(3,len(off[0])):
    x=off[0][i]
    if x in td and off[0][i-3]==0 and off[0][i-2]==0: col[va(4*(i-3))[0]]=td[x]
hits=collections.defaultdict(list)
for k in range(4):
    for i,x in enumerate(off[k]):
        if x in col: hits[x].append(va(4*i+k))
old=collections.defaultdict(set); new=collections.defaultdict(set)
for c,t in col.items():
    for v,s in hits[c]:
        if v is None: continue
        old[t].add(v+4)
        if v%4==0 and s!='.text': new[t].add(v+4)
names=set(col.values())
print(len(td),'type descriptors,',len(col),'main locators,',len(names),'classes')
print('one table: before',sum(len(old[t])==1 for t in names),'after',sum(len(new[t])==1 for t in names))
print('several: before',sum(len(old[t])>1 for t in names),'after',sum(len(new[t])>1 for t in names))
print('none: before',sum(not old[t] for t in names),'after',sum(not new[t] for t in names))
ch=[t for t in names if old[t]!=new[t]]; print('changed',len(ch),ch[:12]); print('sections kept',collections.Counter(s for c in col for v,s in hits[c] if v and v%4==0 and s!='.text'))
print('aligned but in .text',sum(1 for c in col for v,s in hits[c] if v and v%4==0 and s=='.text'))

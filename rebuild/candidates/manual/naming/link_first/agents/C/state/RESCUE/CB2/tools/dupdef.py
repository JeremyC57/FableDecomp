# dupdef.py OBJ.. : functions of an object that the linker cannot fold (strong, no pick-any) and that are the Leaf of a row of the catalog
import struct,sys,re,csv
W='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/oracles/'
leaf={}
for l in open(W+'self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and p[1]: leaf.setdefault(p[1],p[0])
for l in open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tmp/leafmap.tsv'):   # '// Leaf:' lines of the landed rows
    p=l.rstrip('\n').split('\t'); leaf.setdefault(p[0],p[1])
def strong(f):
    d=open(f,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; st,k=struct.unpack_from('<II',d,8); sb=st+18*k; opt=struct.unpack_from('<H',d,16)[0]; i=0; out=[]
    while i<k:
        o=st+18*i; v,se,t,c,a=struct.unpack_from('<IhHBB',d,o+8)
        if c==2 and se>0:
            q=20+opt+40*(se-1); ch=struct.unpack_from('<I',d,q+36)[0]; n=(d[sb+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')).decode()
            pick=0
            if ch&0x1000:
                j=0
                while j<k:
                    o2=st+18*j; s2,c2,a2=struct.unpack_from('<h',d,o2+12)[0],d[o2+16],d[o2+17]
                    if s2==se and c2==3 and a2: pick=d[o2+18+14]; break
                    j+=1+a2
            if ch&0x20 and pick in (0,1): out.append((n,struct.unpack_from('<I',d,q+16)[0]))
        i+=1+a
    return out
if __name__=='__main__':
    for f in sys.argv[1:]:
        try: x=strong(f)
        except FileNotFoundError: print(f,'no object'); continue
        print(re.sub(r'.*/','',f),' '.join('%s(%d)'%(leaf.get(n,'-:'+n[:40]),z) for n,z in x))

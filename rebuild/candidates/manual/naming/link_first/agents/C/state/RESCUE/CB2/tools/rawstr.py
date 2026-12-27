"""rawstr.py WORD.. : whole strings of the three raw PDB files that hold WORD, with the kind of the symbol record in front (0x110c S_LDATA32, 0x110d S_GDATA32, 0x110e S_PUB32, 0x150e static member of a class record)"""
import mmap,re,sys,struct
B='/tmp/claude-0/s/912842151751/scratchpad/pdb/debug tlc/'
for n in ('Ego_r.pdb','FableWin.pdb','Ego_d.pdb'):
    f=open(B+n,'rb'); m=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)
    for w in sys.argv[1:]:
        s={}
        for q in re.finditer(re.escape(w.encode()),m):
            a=q.start()
            while a>0 and 32<m[a-1]<127: a-=1
            k=next((hex(struct.unpack_from('<H',m,a-d)[0]) for d in (12,6,8) if struct.unpack_from('<H',m,a-d)[0] in (0x110c,0x110d,0x110e,0x150e)),'-'); e=m.find(b'\0',q.start()); s.setdefault((m[a:min(e,a+170)].decode('latin-1'),k),0)
        print('==',n,w); [print('  ',k,x) for x,k in sorted(s,key=lambda z:len(z[0]))[:7]]

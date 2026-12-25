"""dok.py: writes in/C_DEFTAB_6/DIFFCOPY_OK.txt: one measured line per unused differing copy"""
import sys,os,glob,hashlib
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; LT=S+'wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator',LT+'/coordinator/kit',LT]; from objeq_rename import coff
O={l.strip().lower():i for i,l in enumerate(open('rebuild/oracles/link_order.txt'))}
def sig(o): # every section but the debug ones: bytes and relocation names
    q,y=coff(o); return sorted((z['name'],z['raw'].hex(),str([(x[0],y[x[1]]['name']) for x in z['rel']])) for z in q if not str(z['name']).startswith(('.debug','.drectve')))
def copy(o,s):
    q,y=coff(o)
    for v in y.values():
        if v['name']==s and v['sec']>0:
            z=q[v['sec']-1]; r=[(x[0],y[x[1]]['name']) for x in z['rel']]; u=sum(y[x[1]]['name']==s for k,w in enumerate(q) if k!=v['sec']-1 and not str(w['name']).startswith('.debug') for x in w['rel']); return z['raw'],r,u
import struct
b=open('/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n_=struct.unpack_from('<H',b,pe+6)[0]; o_=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[(struct.unpack_from('<I',b,o_+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,o_+i*40+16)[0],struct.unpack_from('<I',b,o_+i*40+20)[0]) for i in range(n_)]
def place(a): # the call of 0x0042D9E0 in the row's own bytes
    for v,z,r in SEC:
        if v<=a<v+z:
            d=b[r+a-v:r+a-v+64]
            for k in range(40):
                if d[k]==0xe8 and (a+k+5+struct.unpack_from('<i',d,k+1)[0])&0xffffffff==0x42d9e0: return a+k
H='0044c0c0'; s='??0CSubDefClassBase@@QAE@XZ'; T=[]
for a in '00f263d0 00f280e0 00f28850 00f336f0 00f33dc0 00f34c30 00f35430'.split():
    h=L+f'homeobj/{a}.obj'; n=L+f'qk/O_CL8/c/{a}.n.obj'; c=copy(h,s); d=copy(n,s)
    assert c[2]==0 and d[2]==0 and sig(h)==sig(n) and O[H]<O[a] and c[:2]==d[:2] and [x[1] for x in c[1]]==['??0CDefClassBase@@AAE@XZ','??_7CSubDefClassBase@@6B@'],a
    x=[v for v in open(L+f'qk/O_CL7/c/{a}.out').read().split('\n') if 'callee ??0CDefClassBase@@AAE@XZ' in v]; assert x and '??0CSubDefClassBase' in x[0]
    own=[l[9:].strip() for l in open(glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')[0]) if l.startswith('// Leaf:')][0]
    T.append(f'- home 0x{H.upper()} {s}: 0x{a.upper()} ({own}). (a) 0 references to it in the object. (b) At HEAD under this name, {len(c[0])} bytes, sha1 {hashlib.sha1(c[0]).hexdigest()}; the object is equal before and after the header edit of this kit (all sections and relocation names). (c) Same body: call ??0CDefClassBase@@AAE@XZ 0x0042D9E0, store ??_7CSubDefClassBase@@6B@, return this; the home has 0x0042D9E0 expanded. (d) rebuild/oracles/link_order.txt: home on line {O[H]+1}, this object on line {O[a]+1}. (e) Fable.exe calls 0x0042D9E0 at 0x{place(int(a,16)):08X} and has the rest of the constructor in place, so its unit saw ??0CDefClassBase only as a call, and a copy made there has this form. Removal tried: with the constructor only declared, the row calls 0x0044C0C0 instead and no longer matches.')
open(L+'in/C_DEFTAB_6/DIFFCOPY_OK.txt','w').write('Unused copies that differ from a home of this kit and stay (owner, 2026-12-23, "Allow unused copies"). VC7.1 writes a copy of the constructor wherever it expands it; also tried on 0x007D10C0: __forceinline, novtable, throw(), an implicit constructor. The search compiled all 194 landed rows that hold a class CSubDefClassBase of their own, switch the inline constructor on, or read the header without an entry in the symbol cache.\n order_link.py 0044c0c0:<each of the seven> says that every pair stands right. 0x0044C0C0 and 0x007D10C0 have the whole constructor in place.\n'+'\n'.join(T)+'\n'); print(len(T)); print(T[0])

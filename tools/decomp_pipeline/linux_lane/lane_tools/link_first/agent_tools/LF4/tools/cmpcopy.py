# cmpcopy.py : for each wrong binding in my list, compare the bound object's copy of the caller spelling with retail at the target
import sys, os, collections
S=os.environ['S']; LP=os.environ['LP']
sys.path.insert(0,S+'/wt_lf4/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
EXE=open(os.environ['FABLE_EXE'],'rb').read()
import struct
pe=struct.unpack_from('<I',EXE,0x3c)[0]; ns=struct.unpack_from('<H',EXE,pe+6)[0]; oh=struct.unpack_from('<H',EXE,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+oh+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',EXE,o+8); secs.append((0x400000+va,vs,ro))
def rd(a,n):
    for va,vs,ro in secs:
        if va<=a<va+vs: return EXE[ro+a-va:ro+a-va+n]
mine=set(l.split('\t')[0] for l in open(sys.argv[1]))
cache={}
out=open(sys.argv[2],'w')
for l in open(LP+'/coffonly/wrong_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[2] not in mine: continue
    kind,sym,tgt,tself,bo=q[:5]; p=f'{LP}/obj/{bo}.obj'; res='noobj'; n=0; sel=''
    if os.path.exists(p):
        if p not in cache: cache[p]=pk_all.coff(p)
        syms,ss,raw,relocs=cache[p]; fs=pk_all.functions(syms,ss)
        if sym in fs:
            sec,st,en,cls=fs[sym]; b=bytearray(raw(sec)[st:en]); n=len(b); sel=str(ss[sec]['sel'])
            r=bytearray(rd(int(tgt,16),n) or b'')
            for off,_,ty in relocs(sec):
                if st<=off<en-3:
                    for k in range(4): b[off-st+k]=0; r[off-st+k]=0 if off-st+k<len(r) else 0
            res='SAME' if b==r else 'DIFF'
            # next retail byte after: if function continues (not cc/90/next) mark
        else: res='nosym'
    out.write('\t'.join([tgt,kind,res,str(n),sel,bo,sym])+'\n')

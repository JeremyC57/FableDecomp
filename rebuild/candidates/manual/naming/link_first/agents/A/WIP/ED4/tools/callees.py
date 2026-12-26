"""callees.py KEEPFOLDER KIT [ADDR...] : HAND lines (owner old new target) for every call or address in the row's own function whose name differs between HEAD's object and the new one; from the kit's _work/obj. The self pair is prep's."""
import sys,os,re,struct
sys.argv,a_=['x'],sys.argv; src=open(os.environ['L']+'/tools/dcmp.py').read(); exec(src[:src.index("p,c=sys.argv")])
d,k=a_[1:3]; O=os.environ.get('OBJD') or os.environ['KITS']+'/%s/_work/obj/'%k; rows=a_[3:] or open(d+'/rows.txt').read().split(); H=['owner\told\tnew\ttarget']
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(n)]
def rd(a,l):
    for vs,va,rs,rp in SC:
        if va+0x400000<=a<va+0x400000+rs: return E[rp+a-0x400000-va:][:l]
def leaf(o,a,names):
    s,y=coff(o)
    for i,x in y.items():
        if x['sec']>0 and x['name'] in names:
            return {ra:(y[j]['name'],t) for ra,j,t in s[x['sec']-1]['rel'] if 'except_list' not in y[j]['name']}
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
import glob,subprocess
for a in rows:
    new=re.search(r'// Leaf: ([?_@]\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read())[1]
    f_=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; old=re.search(r'// Leaf: ([?_@]\S+)',subprocess.run(['git','show','HEAD:'+f_],capture_output=True).stdout.decode(errors='replace'))
    A=leaf(O+a+'.head.obj',a,{SS.get(a),old[1]} if old else {SS.get(a),new}); B=leaf(O+a+'.new.obj',a,{new})
    if A is None or B is None or set(A)!=set(B): print('LOOK',a,A,B); continue
    for ra in sorted(A):
        if A[ra][0]!=B[ra][0] and not A[ra][0].startswith("$L"):
            v=struct.unpack('<I',rd(int(a,16)+ra,4))[0]; t=(v+int(a,16)+ra+4)&0xffffffff if A[ra][1]==20 else v
            l='\t'.join((a,A[ra][0],B[ra][0],'%08x'%t)); H.append(l) if l not in H else 0
open(d+'/HAND.tsv','w').write('\n'.join(H)+'\n'); print(len(H)-1,'lines')

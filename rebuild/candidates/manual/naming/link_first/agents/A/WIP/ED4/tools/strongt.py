"""strongt.py KEEPFOLDER OBJDIR : rows whose own function is a template or class-inline name and is defined strongly (no pick-any COMDAT): step 7b (owner link) must run on such a kit"""
import sys,os,struct,re,subprocess
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
F,O=sys.argv[1:3]
for a in open(F+'/rows.txt').read().split():
    p='%s/%s.new.obj'%(O,a)
    if not os.path.exists(p): continue
    S,y=coff(p); D=open(p,'rb').read(); nsym=struct.unpack_from('<I',D,12)[0]; ps=struct.unpack_from('<I',D,8)[0]
    for i,v in y.items():
        if v['sec']>0 and v['cls']==2 and v['typ']==0x20:
            ch=S[v['sec']-1]['ch']; sel=0
            if ch&0x1000:
                for j,u in y.items():
                    if u['sec']==v['sec'] and u['naux'] and u['cls']==3: sel=D[ps+18*(j+1)+14]; break
            if sel in(0,1) and '?$' in v['name'] and '<' in re.sub(r'\(.*','',subprocess.run(['llvm-undname',v['name']],capture_output=True,text=True).stdout.strip().split('\n')[-1]).split(' ')[-1]: print(a,'selection',sel,v['name'][:150])

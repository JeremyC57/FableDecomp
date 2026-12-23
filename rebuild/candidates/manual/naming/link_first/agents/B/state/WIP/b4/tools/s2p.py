"""s2p.py KDIR ROWS : rows whose own function changes from a strong definition to a pick-any COMDAT (HEAD object against new object)"""
import sys,os,struct
sys.path.insert(0,'/opt/fable_lane/p9_b4/w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
B='/opt/fable_lane/p9_b4/'; D=B+sys.argv[1]; own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:3] for l in open(D+'/own.tsv')}
def kind(p,name):
    d=open(p,'rb').read(); secs,syms=coff(p); psym=struct.unpack_from('<I',d,8)[0]
    sel={}
    for i,s in syms.items():
        if s['cls']==3 and s['naux'] and s['value']==0 and s['sec']>0: sel.setdefault(s['sec'],d[psym+18*(i+1)+14])
    for s in syms.values():
        if s['name']==name and s['sec']>0: return 'plain' if not secs[s['sec']-1]['ch']&0x1000 else {1:'nodup',2:'pickany'}.get(sel.get(s['sec']),str(sel.get(s['sec'])))+(' static' if s['cls']==3 else '')
    return 'absent'
out=[]
for a in open(B+sys.argv[2]).read().split():
    h,n=own[a]; x,y=(kind(D+'/out/_work/obj/%s.%s.obj'%(a,t),s) for t,s in(('head',h),('new',n))); 
    if x!=y: out.append((a,x,y)); print(a,x,'->',y)
print('Homes: '+', '.join('0x'+a.upper() for a,x,y in out if x in('nodup','plain') and y.startswith('pickany')))

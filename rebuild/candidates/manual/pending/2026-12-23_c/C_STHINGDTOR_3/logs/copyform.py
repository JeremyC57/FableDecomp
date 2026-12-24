# copyform.py OBJDIR ROWS OUT: size and equality with Fable.exe (0x004AB170, call targets left out) of the ??_GCScriptThing copy in each row's object before (ROW.head.obj) and after (ROW.new.obj)
# needs LT = tools/decomp_pipeline/linux_lane/lane_tools of the tree
import os,sys
sys.path[:0]=[os.environ['LT']+'/pk_all']; import pk_all as P
O,R,OUT=sys.argv[1:4]; N='??_GCScriptThing@@UAEPAXI@Z'; H=0x4ab170; o=open(OUT,'w'); o.write('row\tbytes_before\tequal_before\tbytes_after\tequal_after\n')
for a in open(R).read().split():
    r=[a]
    for v in ('head','new'):
        sy,se,raw,rel=P.coff(f'{O}/{a}.{v}.obj'); s,x,y,c=P.functions(sy,se)[N]; b=bytearray(raw(s)[x:y]); e=P.rd(H,len(b))
        for off,n,t in rel(s):
            if x<=off<y: b[off-x:off-x+4]=e[off-x:off-x+4]
        r+=[str(len(b)),'yes' if b==e else 'no']
    o.write('\t'.join(r)+'\n')

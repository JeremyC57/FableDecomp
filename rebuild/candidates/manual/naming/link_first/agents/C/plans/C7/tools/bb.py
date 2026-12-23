"""bb.py: brebind.py (libclang rebinds, bodiless declarations, shared-header includes, guarded header opt-ins) on a text, in my private tree ov/."""
import os,sys
ME='/tmp/claude-0/s/912842151751/scratchpad/research/C7'; OV=ME+'/ov'
os.environ.update(FABLE_ROOT=OV,FABLE_P5_WORK=ME+'/tmp/p5work',FABLE_PYLIB=ME+'/tools/pylib',HPORT_PRELUDES='1',FABLE_LIBCLANG='/usr/lib/llvm-18/lib/libclang-18.so.1')
os.makedirs(ME+'/tmp/p5work/hport_out',exist_ok=True)
sys.path.insert(0,ME+'/tools/p5/hport'); import brebind as B
_a,_n=sys.argv,0
OPT=[]
def reb(rel,txt,pairs,h,flags,hdrs=True):
    """text with the calls of X rebound to P. rel: path below the root. Raises B.Left"""
    p=OV+'/'+rel; old=open(p,'rb').read(); o=lambda n: ME+'/tmp/p5work/hport_out/'+os.path.basename(rel)+'_'+n
    try:
        open(p,'w',encoding='latin1',newline='').write(txt)
        try: t,i=B.plan(p,pairs,h)
        except B.Left as e:
            if e.reason not in('needs_shared_header_include','local_model_of_a_header_class'): raise
            t,i=B.with_header(p,rel,txt,e.detail,pairs,h,flags,o)
        if i['headers']:
            if not hdrs: raise B.Left('header_opt_in','')
            for hf in list(i['headers']):      # an opt-in that an earlier attempt already wrote is not written twice
                c=open(hf,errors='replace').read(); i['headers'][hf]=[x for x in i['headers'][hf] if '#ifdef %s\n    // hport opt-in (add-only, off by default): the retail declaration this header lacks (PDB spelling %s).'%(x[1],x[4]) not in c]
            i['headers']={k:v for k,v in i['headers'].items() if v}
            B.apply_headers(i['headers']); 
            for hf,items in i['headers'].items():
                for ln,op,acc,decl,P,l0,ofwd in items: OPT.append((os.path.relpath(hf,OV),op,acc,decl,P,rel)); open(ME+'/data/optins.tsv','a').write('\t'.join(map(str,OPT[-1]))+'\n')
        return t,'%s%s'%('/'.join(i['modes']),' '+'/'.join(i['decls']))
    finally: open(p,'wb').write(old)

import re,os,sys,subprocess
L=os.environ['L']; src=open(L+'/v12/mx/src/005faba0.cpp').read()
def t(tag,txt,v=1):
    f='s_%s.cpp'%re.sub(r'\W','_',tag); open(f,'w').write(txt); r=subprocess.run([sys.executable,'run.py',f],capture_output=True,text=True).stdout
    print('==',tag,re.findall(r"\('(\w+ ?a?t? ?\w*)', (\d+)\)",r) or r[:400],flush=True)
    if v and os.path.exists(f[:-4]+'.obj'):
        r=subprocess.run([sys.executable,L+'/t/homes.py',f[:-4]+'.obj'],capture_output=True,text=True).stdout
        for l in r.split('\n'): print('  ',re.sub(r'^\S+ DIFFERS ','',l)[:80],l[-70:])
def add(D,s=src): i=s.index('#define FABLE_'); return s[:i]+''.join('#define FABLE_RETAIL_%s\n'%d for d in D)+s[i:]
if __name__=='__main__':
    t('end_s',src+'\n#pragma optimize("s", on)\n'); t('end_sy',src+'\n#pragma optimize("y", off)\n#pragma optimize("s", on)\n')
    for d in ('STLP_CUISTATE_MAP_OWNERS_PASS28','CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY','CCOUNTEDPOINTER_CCOMPONENT_RELEASEDATA_SIZE_BODY'): t(d,add([d]))

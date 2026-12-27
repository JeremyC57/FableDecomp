# swlist.py KIT : new switches of the changed headers (not at HEAD) and the rows (e/) and headers that set them -> list of (header, switch, rows)
import os,re,sys,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'
def swl(K):
    R=S+'lanes/CB2/r/'+K+'/'; out=[]; new=[]; E={f[-12:-4]:open(f,errors='replace').read() for f in glob.glob(R+'e/*.cpp')}
    for f in sorted(glob.glob(R+'inc/*/*.h')):   # 2026-12-26: every header folder, not engine/ alone (boost/scoped_ptr.h was missing in a README)
        h=os.path.relpath(f,R+'inc'); t=open(f,errors='replace').read(); p=subprocess.run(['git','-C',S+'wt_cb2_h','show','origin/FullDecomp-C:rebuild/include/'+h],capture_output=True)
        o=p.stdout.decode('latin-1') if p.returncode==0 else None
        if o is None: new.append(h)
        for m in sorted({x for l in re.findall(r'#\s*(?:ifdef|ifndef|elif|if)\b(.*)',t) for x in re.findall(r'\bFABLE_RETAIL_\w+',l.split('//')[0])}-set(re.findall(r'\bFABLE_RETAIL_\w+',o or ''))):
            if re.search(r'#define %s\b'%m,t) and not re.search(r'#(?:ifdef|(?:el)?if defined\() ?%s\b'%m,t): continue
            out.append((h,m,sorted(a for a,x in E.items() if re.search(r'#define %s\b'%m,x))))
    return out,new
if __name__=='__main__':
    o,n=swl(sys.argv[1]); print('new headers',n)
    for q in o: print(q[0],q[1],len(q[2]),*q[2][:6])

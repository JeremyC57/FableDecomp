# lcl.py KIT : per row of e/: classes with a body in the row source at HEAD and with the kit; headers added -> TSV row, gone, kept, new, added headers
import re,sys,subprocess,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'
def cls(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S); return set(m[1] for m in re.finditer(r'\b(?:class|struct)\s+(?:__declspec\(novtable\)\s+)?(\w+)\s*(?::[^;{(]*)?\{',t))
def inc(t): return set(re.findall(r'#include "([^"]+)"',t))
def run(K):
    out=[]; W=S+'wt_cb2_h'; ls=subprocess.check_output(['git','-C',W,'ls-files','rebuild/src/compiled'],text=True).split(); P={p[-12:-4]:p for p in ls if p.endswith('.cpp')}
    for f in sorted(glob.glob(S+'lanes/CB2/r/%s/e/*.cpp'%K)):
        a=f[-12:-4]; n=open(f,errors='replace').read(); h=subprocess.run(['git','-C',W,'show','HEAD:'+P[a]],capture_output=True).stdout.decode('latin-1')
        out.append((a,sorted(cls(h)-cls(n)),sorted(cls(h)&cls(n)),sorted(cls(n)-cls(h)),sorted(inc(n)-inc(h))))
    return out
if __name__=='__main__':
    for q in run(sys.argv[1]): print('\t'.join([q[0]]+[' '.join(x) or '-' for x in q[1:]]))

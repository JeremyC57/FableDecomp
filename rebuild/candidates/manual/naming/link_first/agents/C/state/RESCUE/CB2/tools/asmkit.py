# asmkit.py KIT RUN : table tool result (tt/RUN/out) -> r/KIT/e and r/KIT/inc; class assertions keep the line number that they have at HEAD
import sys,os,re,shutil,subprocess,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K,T=sys.argv[1:3]; R=L+'r/'+K+'/'; O=L+'tt/'+T+'/out/'
for d in ('e','inc/engine'): shutil.rmtree(R+d,ignore_errors=True); os.makedirs(R+d)
rows={r for l in open(L+'tt/%s.tsv'%T) for r in l.rstrip('\n').split('\t')[3].split(',')}; rows|={f[-12:-4] for f in glob.glob(O+'src/*.cpp')}
for r in sorted(rows):
    if os.path.exists(O+'src/%s.cpp'%r): shutil.copy(O+'src/%s.cpp'%r,R+'e/')
def head(h):
    p=subprocess.run(['git','-C',S+'wt_cb2_h','show','HEAD:rebuild/include/engine/'+h],capture_output=True); return p.stdout.decode('latin-1').replace('\r\n','\n') if p.returncode==0 else None
rx=re.compile(r'FABLE_STATIC_ASSERT(?:_AT\(\s*(\d+)\s*,\s*|\()')
n=c=0
for f in sorted(glob.glob(O+'hdr/engine/*.h')):
    h=os.path.basename(f); raw=open(f,encoding='latin-1',newline='').read(); cr='\r\n' in raw; t=raw.replace('\r\n','\n'); o=head(h)
    if o is not None:
        want={}
        for i,l in enumerate(o.split('\n'),1):
            m=rx.search(l)
            if m and '#define' not in l: want.setdefault(re.sub(r'\s','',l[m.end():].split(';')[0]),[]).append(m[1] or str(i))
        out=[]
        for l in t.split('\n'):
            m=rx.search(l)
            if m and '#define' not in l:
                q=want.get(re.sub(r'\s','',l[m.end():].split(';')[0]))
                if q: x=q.pop(0); l2=l[:m.start()]+'FABLE_STATIC_ASSERT_AT(%s, '%x+l[m.end():]; c+=l2!=l; l=l2
            out.append(l)
        t='\n'.join(out)
        if any(want.values()): print('ASSERT GONE',h,want)
    open(R+'inc/engine/'+h,'w',encoding='latin-1',newline='').write(t.replace('\n','\r\n') if cr else t); n+=1
print(len(os.listdir(R+'e')),'rows',n,'headers',c,'assert lines set to their old number')

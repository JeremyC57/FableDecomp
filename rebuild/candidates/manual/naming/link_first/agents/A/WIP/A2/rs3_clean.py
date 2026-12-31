"""rs3_clean.py INDIR OUTDIR : drops whitespace-only lines and doubled access labels that the RS3 edits inserted; collapses repeated forward declarations"""
import os,re,sys,glob,subprocess
I,O=sys.argv[1:3]; os.makedirs(O,exist_ok=True); n=0; lab=('public:','protected:','private:')
for p in sorted(glob.glob(I+'/*.cpp')):
    a=os.path.basename(p)[:-4]; f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; h=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8','surrogateescape').replace('\r\n','\n').split('\n'); o=[]; fw=set()
    for x in open(p,errors='surrogateescape').read().split('\n'):
        if x and not x.strip() and x not in h: n+=1; continue
        if re.match(r'class \w+;$',x):
            if x in fw: n+=1; continue
            fw.add(x)
        if x.strip() in lab:
            if o and o[-1].strip() in lab: o[-1]=x; n+=1; continue
            j=next((y for y in reversed(o) if re.match(r'\s*(public|protected|private):\s*$',y) or 'class ' in y or 'struct ' in y),'')
            if j.strip()==x.strip(): n+=1; continue
            if 'public:' in j and x.strip()=='public:' and not re.search(r'protected:|private:',j): n+=1; continue
        o.append(x)
    open(O+'/%s.cpp'%a,'w',errors='surrogateescape').write('\n'.join(o))
print(n,'lines out')

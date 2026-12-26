"""stale4.py KIT...: CB4 drafts (in/KIT/src, hdr) whose file at HEAD has changed after the draft's first writing time (min mtime of the kit's rows.txt/draft): commit date of HEAD's file v. mtime of the draft"""
import os,sys,glob,subprocess
C=os.environ['S']+'/lanes/CB4/in/'
allf=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); M={f[-12:-4]:f for f in allf}
for k in sys.argv[1:]:
    for f in sorted(glob.glob(C+k+'/src/*.cpp'))+sorted(glob.glob(C+k+'/hdr/**/*.h',recursive=True)):
        t=os.path.getmtime(f); b=os.path.basename(f)[:-4]; g=M.get(b) if f.endswith('.cpp') else 'rebuild/include/'+f.split('/hdr/')[1]
        if not g: print(k,b,'no file at HEAD'); continue
        r=subprocess.run(['git','log','-1','--format=%ct %h %s','--',g],capture_output=True,text=True).stdout.strip().split(' ',2)
        if len(r)>1 and int(r[0])>t: print(k,f.split('/')[-1],r[1],r[2][:110])
    print(k,'read')

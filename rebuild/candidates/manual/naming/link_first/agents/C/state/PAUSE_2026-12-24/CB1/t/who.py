# who.py SECTION...: owner-C lines of callers_A.txt and the kit of mine that holds each row (patch k/*.patch file names, kits' rows.txt)
import re,os,glob,sys
L=os.environ['L'];S=os.environ['S']
K={}
for p in glob.glob(L+'/k/*.patch')+glob.glob(L+'/k/*/*.patch'):
    for m in re.finditer(r'^diff --git a/\S+_([0-9a-f]{8})\.cpp',open(p,errors='replace').read(),re.M): K.setdefault(m[1],set()).add(os.path.basename(p)[:-6])
for k in glob.glob(S+'/codex_review/kits/*/rows.txt'):
    for l in open(k):
        a=re.sub('^0x','',l.split()[0].lower()) if l.split() else ''
        if a: K.setdefault(a,set()).add('*'+k.split('/')[-2])
sec=None
for l in open(S+'/research/callers_A.txt'):
    if l.startswith('##'):
        sec=l.split()[1]
        if sec in sys.argv[1:]: print(l.rstrip()[:90])
        continue
    if sec in sys.argv[1:] and (' owner C ' in l or 'owner -' in l):
        q=l.split(); print('  ',q[0],q[1][:110],' '.join(q[2:]),'->',','.join(sorted(K.get(q[0],['NONE']))))

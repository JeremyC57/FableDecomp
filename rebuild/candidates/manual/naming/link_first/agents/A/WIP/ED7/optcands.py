"""optcands.py : for every home of the cure table the opt-in macros of the shared headers whose block names the home's address -> $L/cure/OPT.tsv (home, pairs, macro, header, pragma y/n)"""
import os,re,glob,collections,subprocess
L=os.environ['L']; os.chdir(os.environ['W']); homes=collections.Counter(); nm={}
for l in list(open(L+'/used_copies.tsv'))[1:]:
    q=l.rstrip('\n').split('\t')
    if len(q)>6 and q[6].isdigit() and int(q[6])>0 and q[4].startswith(('not in retail','shape only')) and 'CSpawnedFuncBase@' not in q[2]: homes[q[0]]+=1; nm[q[0]]=q[2]
C=collections.defaultdict(set)
for f in subprocess.run(['git','ls-tree','-r','--name-only','HEAD','rebuild/include'],capture_output=True,text=True).stdout.split():
    if not f.endswith('.h'): continue
    t=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8','replace').split('\n'); st=[]; start=[]
    for i,x in enumerate(t):
        m=re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)',x)
        if m:
            k,a=m[1],m[2].split('//')[0]
            if k in('if','ifdef','ifndef'): st.append([] if k=='ifndef' or '!defined' in a and a.count('defined')==1 else [z for z in re.findall(r'(!?)\s*(?:defined\s*\(?\s*)?(FABLE_RETAIL_\w+)',a) if not z[0]]); start.append(i)
            elif k in('elif','else') and st: st[-1]=re.findall(r'(!?)\s*(?:defined\s*\(?\s*)(FABLE_RETAIL_\w+)',a) if k=='elif' else []
            elif st: st.pop(); start.pop()
            continue
        for h in re.findall(r'\b(?:0x)?(00[0-9a-fA-F]{6})\b',x):
            h=h.lower()
            if h in homes:
                for lv in st[-2:]:
                    for z in lv:
                        if z[0]!='!': C[h].add((z[1],f))
def prag(m,f):
    t=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode('utf-8','replace'); i=[x.start() for x in re.finditer(r'^\s*#\s*(?:if|elif)[^\n]*\b%s\b'%m,t,re.M)]
    return any('#pragma optimize' in t[k:k+2500] for k in i)
out=open(L+'/cure/OPT.tsv','w')
for h,n in homes.most_common():
    for m,f in sorted(C[h]): out.write('%s\t%d\t%s\t%s\t%s\t%s\n'%(h,n,m,f,'y' if prag(m,f) else 'n',nm[h][:80]))
out.close(); print(len(homes),'homes,',sum(homes.values()),'pairs; with a macro',len(C),'homes,',sum(homes[h] for h in C),'pairs')

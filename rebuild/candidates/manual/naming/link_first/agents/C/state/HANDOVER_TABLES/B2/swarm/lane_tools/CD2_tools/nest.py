import csv,os,re,sys
L=os.environ['L'];R=set(open(L+'/g00.txt').read().split())
for r in csv.DictReader(open(os.environ['RS']+'/RS1/EDITS.tsv'),delimiter='\t',quoting=3):
    a=r['retail_address']
    if r['group']!='G00_NAMES' or a not in R: continue
    m=re.match(r'(\?\?_G|\?\w+@)(\w+)@(\w+)@NScript@@',r['new'])
    if not m: print(a,'own',r['new'][:60]); continue
    meth,c,o=m.groups(); h=f'rebuild/include/engine/{o}.h'
    if not os.path.exists(h): print(a,'NOHDR',o); continue
    T=open(h,errors='replace').read().replace('\r','').split('\n'); st=[]
    for i,l in enumerate(T):
        s=l.strip()
        if re.match(r'#\s*if',s): st.append(s[:90])
        elif re.match(r'#\s*else',s) and st: st[-1]='!('+st[-1]+')'
        elif re.match(r'#\s*endif',s) and st: st.pop()
        if re.search(r'class (?:\w+::)*%s\b[^;]*\{'%c,l) or (re.search(r'class (?:\w+::)*%s\b[^;{]*$'%c,l)):
            d=0; b=[]; 
            for k in range(i,len(T)):
                b.append(T[k]); d+=T[k].count('{')-T[k].count('}')
                if d<=0 and '{' in ''.join(b): break
            B='\n'.join(b); mm=meth[1:-1] if meth!='??_G' else '~'
            q=re.search(r'[^\n]*%s[^\n]*'%re.escape(mm),B)
            print(a,mm,c,'line',i+1,'cond',[x for x in st if 'NSCRIPT' not in x and '_H' not in x[-3:]],'len',len(b),'| meth:',q and q.group(0).strip()[:70],'| parent:',(re.search(r'[^\n]*\bParentClass;',B) or re.search('$','')).group(0).strip()[:60])
    if not re.search(r'class (?:\w+::)*%s\b[^;]*\{'%c,'\n'.join(T)): print(a,meth,c,'FWD ONLY' if re.search(r'class %s;'%c,'\n'.join(T)) else 'ABSENT',o)

"""sort.py : helpers.tsv sorted by the form of the helper in the text -> sorted.tsv: row, helper, form, number of uses in the text, the definition's first 160 characters"""
import os,re,collections; W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; C=collections.Counter(); R=collections.defaultdict(set); out=[]; ex={}
for l in open(O+'helpers.tsv'):
    a,n,k,s,me=l.rstrip('\n').split('\t'); f=re.match(r'\?(\w+)@@',n)[1]; x=re.sub(r'//[^\n]*','',open(W+'rebuild/src/compiled/'+s,errors='replace').read()); U=len(re.findall(r'\b%s\b'%f,x))
    m=re.search(r'(^|\n|[;{}])([^;{}\n#]*(?:\n[^;{}#\n]*)?\b%s\s*\([^;{}]*\)\s*)\{'%re.escape(f),x)
    if not m: form='not in the text (header or macro)'; d=''
    else:
        h=m[2]; d=' '.join((h+x[m.end()-1:m.end()+200]).split())[:170]
        form='inline' if re.search(r'\binline\b|FORCEINLINE|__forceinline',h) else 'template' if 'template' in h else 'plain'
        if form=='plain' and re.match(r'\s*extern\s+"C"',h): form='plain extern C'
    if form=='plain': form='plain, used in the text' if U>1 else 'plain, used by nothing'
    C[form]+=1; R[form].add(a); out.append((a,f,form,str(U),d)); ex.setdefault(form,[]).append((a,f,d))
open(O+'sorted.tsv','w').write(''.join('\t'.join(q)+'\n' for q in sorted(out)))
for k,v in C.most_common(): print(v,'helpers in',len(R[k]),'rows:',k)
import random; random.seed(3)
for k in ex: print('==',k); [print('  ',*q) for q in random.sample(ex[k],min(9,len(ex[k])))]

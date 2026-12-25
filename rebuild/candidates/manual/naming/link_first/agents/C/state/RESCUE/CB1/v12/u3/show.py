import sys,re,subprocess
fs={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled/00'],capture_output=True,text=True).stdout.split()}
for a in sys.argv[1:]:
    s=subprocess.run(['git','show','HEAD:'+fs[a]],capture_output=True).stdout.decode('latin-1').replace('\r','')
    L=s.split('\n'); print('=====',a,fs[a].split('/')[-1])
    i=0
    while i<len(L) and (L[i].startswith('//') or not L[i].strip()): i+=1
    print('\n'.join(x[:170] for x in L[:i] if 'Header debt' not in x)); print('--')
    # last lines: all definitions outside a class
    out=[];d=0;keep=False
    for x in L[i:]:
        if x.startswith('#'): out.append(x); continue
        if re.match(r'^(?!class|struct|template|enum|namespace|extern|typedef|\}|//|\s).*',x) and x.strip(): keep=True
        if keep: out.append(x[:200])
        if x.startswith('}'): keep=False
    print('\n'.join(out))

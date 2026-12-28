import re
t=open('gen2.py').read()
a="        n[bool(C_),bool(m)]+=1";assert t.count(a)==1
t=t.replace(a,"""        for o_,x_,*_ in OC.get(f,()):                                          # the library's thin rows with a path from the row's own folder
            m_=re.search(r'#include "(?:\\.\\./)+((?:00|01)/\\w\\w/\\w+_(\\w{8})\\.cpp)"',x_)
            if m_ and m_[2] in SXF:
                y_=re.sub(r'#include "(?:\\.\\./)+(?=(?:00|01)/)','#include "../src/compiled/',x_)
                C_.insert(0,(o_,y_,flg_of(m_[2])))
"""+a)
t=t.replace("        if not th and not m:continue","        if not th and not m and f not in OC:continue")
t=t.replace("def main():\n","OC=pickle.load(open(BD+'cand1.pkl','rb')) if os.path.exists(BD+'cand1.pkl') else {}\nOC={f:[z for z in v if re.search(r'#include \"(?:\\.\\./)+0[01]/',z[1])] for f,v in OC.items()};OC={f:v for f,v in OC.items() if v}\ndef main():\n",1)
open('gen2.py','w').write(t)
e=open('engine.py').read();m=re.search(r'(?m)^def lack\(x\):.*\n',e);print(m[0])

import shutil
# engine/CSalOpenALReverb.h with the three opt-ins (hov holds the edited text, made from HEAD's)
p='/opt/fable_lane/p9_b4/w2/rebuild/include/engine/CSalOpenALReverb.h'; b=open(p,newline='',encoding='utf-8').read(); n=open('/opt/fable_lane/p9_b4/hov/engine/CSalOpenALReverb.h',encoding='utf-8').read()
import subprocess,difflib
h=b.replace('\r\n','\n'); d=[l for l in difflib.ndiff(h.split('\n'),n.split('\n')) if l[:1]=='-']; assert not d,d   # add-only
open(p,'w',newline='',encoding='utf-8').write(n.replace('\n','\r\n') if '\r\n' in b else n)

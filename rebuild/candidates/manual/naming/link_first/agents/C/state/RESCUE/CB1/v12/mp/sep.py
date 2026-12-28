import re,os,glob
from sw import t
L=os.environ['L'];H=glob.glob(L+'/v12/kt/head_*')[0]
def cut(s,*names):
    for n in names:
        i=re.search(r'^(?:bool|void) CTCInventoryMap::%s\('%n,s,re.M).start(); j=s.index('\n}\n',i)+3; s=s[:i]+s[j:]
    return s
if __name__=='__main__':
    a=open(L+'/v12/tl/src/005fe840.cpp').read(); b=open(glob.glob(H+'/rebuild/src/compiled/00/60/*_00603000.cpp')[0]).read()
    t('a',cut(a,'IsThingAsPosBeingDrawn','GetRelativePosOnMiniMap')); t('b',cut(b,'IsThingAsPosBeingDrawn','GetRelativePosOnMiniMap'))

#!/usr/bin/env python3
"""swapbody.py ADDR OUT [T] : row source with its explicit GetSubDef<T> specialization (+ auto_inline pragmas, + local CDefinitionManager) removed and
the shared-header body opt-ins defined before the first #include/#define"""
import sys,re,os,glob
a,out=sys.argv[1:3]
s=open(glob.glob(os.environ['W']+f'/rebuild/src/compiled/00/{a[2:4]}/*_{a}.cpp')[0]).read()
s2=re.sub(r'(?:^//[^\n]*\n)*(?:#pragma auto_inline\(off\)\n)?template ?<>\s*(?:inline )?(?:__declspec\(noinline\) )?\n?bool CDefClassBase::GetSubDef<\w+>\(.*?\n}\n(?:#pragma auto_inline\(on\)\n)?','',s,count=1,flags=re.S|re.M)
assert s2!=s
i=re.search(r'^#(define|include)',s2,re.M).start()
s2=s2[:i]+'#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY\n#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY\n'+s2[i:]
open(out,'w').write(s2)

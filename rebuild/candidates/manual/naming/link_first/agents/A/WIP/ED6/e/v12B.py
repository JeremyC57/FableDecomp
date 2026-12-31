import glob,re
V=[]
for f in sorted(glob.glob('w/12B/rebuild/src/compiled/01/2*/*.cpp')):
    a=f[-12:-4]; t=open(f,encoding='latin1').read(); m=re.search(r'(?m)^(extern const )?(C(?:Char|Wide)String) (\w+)\(L?"((?:[^"\\]|\\.)*)"(, -1)?\); ',t)
    if not m or a=='0121ab3f': continue
    s=m[0]; L='L' if m[2]=='CWideString' else ''
    V.append((a,'other text',s,s.replace('"'+m[4]+'"','"'+m[4]+'x"')))
    V.append((a,'a second object',s,'%s Second(%s"x"%s);\n'%(m[2],L,m[5] or '')+s))
    if m[5]: V.append((a,'length 1',s,s.replace(', -1',', 1')))
    if not m[1]: V.append((a,'static',s,'static '+s))

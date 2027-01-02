from ovl import *
I='            if (!(flags & 8)) {\n                if (%s) {\n%s                }\n            }\n'
c1='Data->TouchedFrame != GraphicInfo->GetBank()->GetCurrentFrame()'; c2='mipmap_level <= (unsigned long)Data->TouchedMipmapLevel'
s1='                    Data->TouchedFrame = GraphicInfo->GetBank()->GetCurrentFrame();\n'; s2='                    Data->ManagedTexture.TouchTexture();\n'; s3='                    if (mipmap_level <= (unsigned long)Data->CurrentMipmapLevel)\n                        Data->TouchResource();\n'; s4='                    if ((unsigned long)Data->TouchedMipmapLevel > mipmap_level)\n                        Data->TouchedMipmapLevel = (signed char)mipmap_level;\n'
v('without s4',(touch,I%(c1+' || '+c2,s1+s2+s3)))
v('without s3',(touch,I%(c1+' || '+c2,s1+s2+s4)))
v('without s2',(touch,I%(c1+' || '+c2,s1+s3+s4)))
v('without s1',(touch,I%(c1+' || '+c2,s2+s3+s4)))
v('without c2',(touch,I%(c1,s1+s2+s3+s4)))
v('without c1',(touch,I%(c2,s1+s2+s3+s4)))
v('s4 only',(touch,I%('mipmap_level',s4)))
v('s3 only',(touch,I%('mipmap_level',s3)))
v('s1 only',(touch,I%('mipmap_level',s1)))

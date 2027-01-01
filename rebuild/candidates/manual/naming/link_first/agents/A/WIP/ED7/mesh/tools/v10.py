from v8 import *
O=['SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23','MAGNITUDE_SQRTF','DOT_ORIGINAL_SCOPE_PASS23']; B=mag(lod(H),None); hr=lambda t: fl(t,V['hr_sep'])
if __name__=='__main__':
    go('hdr new, hr',sw(hr(B),O)); del os.environ['FABLE_HDR_OVERLAY']
    go('hdr head',sw(B,O)); go('hdr head, hr',sw(hr(B),O)); go('hdr head, lod old',sw(mag(H,None),O))

n=$1; shift; f=$(ls rebuild/src/compiled/*/*/*_00b2d330.cpp); python3 - $f $T/$n.cpp "$*" <<'P'
import sys; t=open(sys.argv[1]).read(); d=''.join('#define FABLE_RETAIL_%s\n'%x for x in ('STATICBLOCKS_TEXTURE_HELPERS CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_GET CIVCOUNTEDPOINTER_RESET_ADOPT CRESOURCELIST CRESOURCE_TOUCHRESOURCE CGRAPHICINFOFRAME_GETFRAME CGRAPHICINFO_SPRITE CGRAPHICINFO_PASS22_SPRITE CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP '+sys.argv[3]).split()); i=t.index('#define'); open(sys.argv[2],'w').write(t[:i]+d+t[i:])
P
bash $K/cc.sh $T/$n.cpp $T/$n.obj 2>&1 | cut -c1-260 | sed 's/.*t.g/g/'; python3 $K/chk.py $T/$n.obj "00b2d330=UpdateDiskCacheTexture" "0041c260=GetFrame@CGraphicInfoFrame" 2>&1 | grep "|\|Error" | cut -c1-150

# the three new headers as one throwaway commit of the own clone (push address no_push): the builder takes no new header
cd /opt/fable_lane/p9_b4/w2; [ "$(git remote get-url --push origin)" = no_push ] || exit 1
cp ../hd4n/*.h rebuild/include/engine/; git add rebuild/include/engine/CEnumPins.h rebuild/include/engine/CMemAllocator.h rebuild/include/engine/CRendererInputPin.h
git -c user.name=b4 -c user.email=b4@localhost commit -q -m "THROWAWAY (never pushed): new headers"

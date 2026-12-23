#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CMOVIE_MEMBERS
#include "engine/CMovie.h"

#include <stdio.h>
#include <string.h>

int main()
{
    unsigned char movieBytes[sizeof(NUISystem::CMovie)];
    unsigned char before[sizeof(movieBytes)];
    memset(movieBytes, 0, sizeof(movieBytes));
    NUISystem::CMovie& movie =
        *reinterpret_cast<NUISystem::CMovie*>(movieBytes);

    if (movie.NUISystem::CMovie::IsPlaying())
        return 1;

    // Only the flag at +0x15c counts: with every other byte set it must still read false.
    memset(movieBytes, 1, sizeof(movieBytes));
    movieBytes[0x15c] = 0;
    if (movie.NUISystem::CMovie::IsPlaying())
        return 2;

    memset(movieBytes, 0, sizeof(movieBytes));
    movieBytes[0x15c] = 1;
    memcpy(before, movieBytes, sizeof(movieBytes));
    if (!movie.NUISystem::CMovie::IsPlaying())
        return 3;
    if (memcmp(before, movieBytes, sizeof(movieBytes)) != 0)
        return 4;

    printf("FABLETLC_CMOVIE_IS_PLAYING PASS\n");
    return 0;
}

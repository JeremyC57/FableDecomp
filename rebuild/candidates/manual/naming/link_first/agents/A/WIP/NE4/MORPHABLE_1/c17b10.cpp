#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#include "libpk/PKCTRMorphable.h"

PKCTRMorphable::~PKCTRMorphable()
{
    if (Implementation) {
        delete Implementation;
        Implementation = 0;
    }
}

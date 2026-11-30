/* Scoped contract profile only; canonical allocator is never overridden. */
#include "game_draft.h"
#include "sf/recovered.h"
void sf_hog_close_free_guest(uint32 word){sf_hog_open_free_guest(word);}

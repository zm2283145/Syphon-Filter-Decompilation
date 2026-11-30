/* Host-only native dependency forwarding. */
#include "game_draft.h"
#include "sf/recovered.h"
void sf_hog_close_free(uint32_t word){sf_hog_close_free_guest(word);}

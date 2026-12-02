#include "map.h"

#define MAP_NAME Map
#define MAP_TYPE void*
#define MAP_NULLV 0
#undef MAP_FREEFUN
#define MAP_TYPEDEFS 1
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_TYPEDEFS

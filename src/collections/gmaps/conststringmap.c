#include "conststringmap.h"

#define MAP_NAME ConstStringMap
#define MAP_TYPE ConstString
#define MAP_NULLV (ConstString){0}
#define MAP_FREEFUN ConstString_free
#define MAP_TYPEDEFS 1
#include "gmap.c.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN
#undef MAP_TYPEDEFS

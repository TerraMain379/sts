#pragma once

#define MAP_NAME StringMap
#define MAP_TYPE String
#define MAP_NULLV (String){0}
#define MAP_FREEFUN String_free
#define MAP_TYPEDEFS true
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN
#undef MAP_TYPEDEFS

#include "prints.h"
dec_prints(StringMap);

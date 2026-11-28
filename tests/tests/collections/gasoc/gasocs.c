#include "gasocs.h"

#define ASOC_NAME Asoc1
#define ASOC_VALUE_TYPE Struct1
#define ASOC_VALUE_NULLV (Struct1) { .v1 = 0, .v2 = '\0', .v3 = 0.0f }
#define ASOC_VALUE_FREEFUN Struct1_free
#define ASOC_KEY_TYPE char
#define ASOC_KEY_NULLV '\0'
#undef ASOC_KEY_FREEFUN
#define ASOC_KEY_HASHFUN charhash
#define ASOC_KEY_EQLSFUN chareql
#define ASOC_KEY_COPYFUN charcopy
#define ASOC_TYPEDEFS true
#undef ASOC_VALUE_BEFORE_KEY
#undef ASOC_ONLY_2_POW_CAPACITY
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET
#include "gasoc.c.h"
#undef ASOC_NAME
#undef ASOC_VALUE_TYPE
#undef ASOC_VALUE_NULLV
#undef ASOC_VALUE_FREEFUN
#undef ASOC_KEY_TYPE
#undef ASOC_KEY_NULLV
#undef ASOC_KEY_FREEFUN
#undef ASOC_KEY_HASHFUN
#undef ASOC_KEY_EQLSFUN
#undef ASOC_KEY_COPYFUN
#undef ASOC_TYPEDEFS
#undef ASOC_VALUE_BEFORE_KEY
#undef ASOC_ONLY_2_POW_CAPACITY
#undef ASOC_PREPARE_ELEMENT_IN_BUCKET

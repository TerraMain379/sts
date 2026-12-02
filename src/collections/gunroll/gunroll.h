#include "utils.h"

// #define UNROLL_NAME ...
// #define UNROLL_VALUE_TYPE ...
// #define UNROLL_VALUE_NULLV ...
// #define UNROLL_VALUE_FREEFUN ...
// #define UNROLL_TYPEDEFS ... (true/false)
// #define UNROLL_CHUNK_SIZE ... (1 and bigger)
// #define UNROLL_COMPACT_FULLNESS_LIMIT ... (1-size or size by default)
// #include "gunroll.h"
// #undef UNROLL_NAME
// #undef UNROLL_VALUE_TYPE
// #undef UNROLL_VALUE_NULLV
// #undef UNROLL_VALUE_FREEFUN
// #undef UNROLL_TYPEDEFS
// #undef UNROLL_CHUNK_SIZE
// #undef UNROLL_COMPACT_FULLNESS_LIMIT

#ifndef UNROLL_COMPACT_FULLNESS_LIMIT
  #define UNROLL_COMPACT_FULLNESS_LIMIT UNROLL_CHUNK_SIZE
#endif

// logic for generate names for structs
#define UNROLL_FUNCTION(fun) _FUNCTION(UNROLL_NAME, fun)
#define UNROLL_CHUNK CONCAT(UNROLL_NAME, chunk)


#ifdef TYPEDEFS
  typedef struct NAME NAME;
#endif


struct UNROLL_CHUNK {
  weak struct UNROLL_CHUNK* nextChunk;
  size_t size;
  UNROLL_VALUE_TYPE data[UNROLL_CHUNK_SIZE];
};

struct UNROLL_NAME {
  size_t size;
  size_t chunksCount;
  struct UNROLL_CHUNK* firstChunk;
  struct UNROLL_CHUNK* lastChunk;
};


void UNROLL_FUNCTION(init)(struct UNROLL_NAME* unroll);

type_errno(struct UNROLL_CHUNK*) UNROLL_FUNCTION(searchChunk)(struct UNROLL_NAME* unroll, size_t index, size_t* const retMinIndex, struct UNROLL_CHUNK** retPrevChunk);
type_errno(struct UNROLL_CHUNK*) UNROLL_FUNCTION(addChunk)(struct UNROLL_NAME* unroll);

type_errno(UNROLL_VALUE_TYPE*) UNROLL_FUNCTION(getPtr)(struct UNROLL_NAME* unroll, size_t index);
type_errno(UNROLL_VALUE_TYPE) UNROLL_FUNCTION(get)(struct UNROLL_NAME* unroll, size_t index);
type_errno(owner UNROLL_VALUE_TYPE) UNROLL_FUNCTION(set)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value);
void_errno UNROLL_FUNCTION(setAndFree)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value);
void_errno UNROLL_FUNCTION(add)(struct UNROLL_NAME* unroll, owner UNROLL_VALUE_TYPE value);
void_errno UNROLL_FUNCTION(insert)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value);
type_errno(owner UNROLL_VALUE_TYPE) UNROLL_FUNCTION(remove)(struct UNROLL_NAME* vec, size_t index);
void_errno UNROLL_FUNCTION(removeAndFree)(struct UNROLL_NAME* vec, size_t index);

void UNROLL_FUNCTION(compact)(struct UNROLL_NAME* unroll);
void UNROLL_FUNCTION(freeElements)(struct UNROLL_NAME* unroll);
void UNROLL_FUNCTION(free)(freeowner struct UNROLL_NAME* unroll);
void UNROLL_FUNCTION(delete)(freeowner struct UNROLL_NAME* unroll);


#undef UNROLL_FUNCTION
#undef UNROLL_CHUNK

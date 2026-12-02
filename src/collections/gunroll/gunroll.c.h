#include "utils.h"
#include "allocator.h"

// #define UNROLL_NAME ...
// #define UNROLL_VALUE_TYPE ...
// #define UNROLL_VALUE_NULLV ...
// #define UNROLL_VALUE_FREEFUN ...
// #define UNROLL_TYPEDEFS ... (true/false)
// #define UNROLL_CHUNK_SIZE ... (1 and bigger)
// #define UNROLL_COMPACT_FULLNESS_LIMIT ... (1-size or size by default)
// #include "gunroll.c.h"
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


void UNROLL_FUNCTION(init)(struct UNROLL_NAME* unroll) {
  unroll->size = 0;
  unroll->chunksCount = 1;
  struct UNROLL_CHUNK* chunk = A_xloc(sizeof(struct UNROLL_CHUNK));
  chunk->size = 0;
  chunk->nextChunk = null;
  unroll->firstChunk = chunk;
  unroll->lastChunk = chunk;
}

type_errno(struct UNROLL_CHUNK*) UNROLL_FUNCTION(searchChunk)(struct UNROLL_NAME* unroll, size_t index, size_t* retMinIndex, struct UNROLL_CHUNK** retPrevChunk) {
  if (index >= unroll->size) {
    errno = 1; return null;
  }
  *retMinIndex = 0;
  for (
    struct UNROLL_CHUNK* chunk = unroll->firstChunk;
    chunk != null;
    chunk = chunk->nextChunk
  ) {
    // TODO: add break at empty chunk or maxIndex == 0
    size_t maxIndex = *retMinIndex + chunk->size;
    if (maxIndex > index) {
      errno = 0; return chunk;
    }
    *retMinIndex = maxIndex;
    *retPrevChunk = chunk;
  }
  errno = 1; return null;
}
struct UNROLL_CHUNK* UNROLL_FUNCTION(addChunk)(struct UNROLL_NAME* unroll) {
  struct UNROLL_CHUNK* chunk = A_xloc(sizeof(struct UNROLL_CHUNK));
  chunk->size = 0;
  chunk->nextChunk = null;
  unroll->lastChunk->nextChunk = chunk;
  unroll->chunksCount++;
  return chunk;
}

type_errno(UNROLL_VALUE_TYPE*) UNROLL_FUNCTION(getPtr)(struct UNROLL_NAME* unroll, size_t index) {
  size_t minIndex = 0;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &minIndex, &prevChunk);
  if (errno == 1) return null;
  errno = 0; return &chunk->data[index - minIndex];
}
type_errno(UNROLL_VALUE_TYPE) UNROLL_FUNCTION(get)(struct UNROLL_NAME* unroll, size_t index) {
  return *UNROLL_FUNCTION(getPtr(unroll, index));
}
type_errno(owner UNROLL_VALUE_TYPE) UNROLL_FUNCTION(set)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value) {
  size_t minIndex = 0;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &minIndex, &prevChunk);
  if (errno == 1) return UNROLL_VALUE_NULLV;
  owner UNROLL_VALUE_TYPE oldValue = chunk->data[index - minIndex];
  chunk->data[index - minIndex] = value;
  errno = 0; return oldValue;
}
void_errno UNROLL_FUNCTION(setAndFree)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value) {
  size_t minIndex = 0;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &minIndex, &prevChunk);
  if (errno == 1) return;
  #ifdef UNROLL_VALUE_FREEFUN
    UNROLL_VALUE_FREEFUN(&chunk->data[index - minIndex]);
  #endif
  chunk->data[index - minIndex] = value;
  errno = 0; return;
}
void_errno UNROLL_FUNCTION(add)(struct UNROLL_NAME* unroll, owner UNROLL_VALUE_TYPE value) {
  struct UNROLL_CHUNK* chunk = unroll->lastChunk;
  // while (chunk->size == 0 && chunk != unroll->firstChunk) { // TODO: remove loop, if this have by contract
  //   chunk = chunk->prevChunk;
  // }
  if (chunk->size == UNROLL_CHUNK_SIZE) {
    chunk = chunk->nextChunk;
    if (chunk == null) chunk = UNROLL_FUNCTION(addChunk)(unroll);
  }
  chunk->data[chunk->size] = value;
  chunk->size++;
  unroll->size++;
}
void_errno UNROLL_FUNCTION(insert)(struct UNROLL_NAME* unroll, size_t index, owner UNROLL_VALUE_TYPE value) {
  size_t retMinIndex;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &retMinIndex, &prevChunk);
  if (errno != 0) {
    if (index == unroll->size) {
      UNROLL_FUNCTION(add)(unroll, value);
      errno = 0; return;
    }
    return;
  }
  if (chunk->size == UNROLL_CHUNK_SIZE) {
    owner UNROLL_VALUE_TYPE shiftingValue = chunk->data[UNROLL_CHUNK_SIZE-1];
    struct UNROLL_CHUNK* shiftingChunk = chunk->nextChunk;
    while (shiftingChunk != null) {
      if (shiftingChunk->size == UNROLL_CHUNK_SIZE) {
        UNROLL_VALUE_TYPE nextShiftingValue = shiftingChunk->data[UNROLL_CHUNK_SIZE-1];
        Utils_insert(shiftingChunk->data, 0, UNROLL_CHUNK_SIZE-1, shiftingValue);
        shiftingChunk->size++;
        shiftingValue = nextShiftingValue;
        shiftingChunk = shiftingChunk->nextChunk;
      }
      else {
        Utils_insert(shiftingChunk->data, 0, shiftingChunk->size, shiftingValue);
        shiftingChunk->size++;
        break;
      }
    }
    Utils_insert(chunk->data, index - retMinIndex, UNROLL_CHUNK_SIZE-1, value);
  }
  else {
    Utils_insert(chunk->data, index - retMinIndex, chunk->size, value);
    chunk->size++;
  }
  unroll->size++;
  errno = 0; return;
}
type_errno(owner UNROLL_VALUE_TYPE) UNROLL_FUNCTION(remove)(struct UNROLL_NAME* unroll, size_t index) {
  size_t retMinIndex;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &retMinIndex, &prevChunk);
  if (errno != 0) return UNROLL_VALUE_NULLV;
  owner UNROLL_VALUE_TYPE oldValue = chunk->data[index - retMinIndex];
  Utils_remove(chunk->data, index - retMinIndex, chunk->size);
  chunk->size--;
  return oldValue;
}
void_errno UNROLL_FUNCTION(removeAndFree)(struct UNROLL_NAME* unroll, size_t index) {
  size_t retMinIndex;
  struct UNROLL_CHUNK* prevChunk = null;
  type_errno(struct UNROLL_CHUNK*) chunk = UNROLL_FUNCTION(searchChunk)(unroll, index, &retMinIndex, &prevChunk);
  if (errno != 0) return;
  #ifdef UNROLL_VALUE_FREEFUN
    UNROLL_VALUE_FREEFUN(&chunk->data[index - retMinIndex]);
  #endif
  Utils_remove(chunk->data, index - retMinIndex, chunk->size);
  chunk->size--;
  unroll->size--;
  if (chunk->size == 0) {
    prevChunk->nextChunk = chunk->nextChunk;
    A_free(chunk);
    unroll->chunksCount--;
  }
  errno = 0; return;
}

void UNROLL_FUNCTION(compact)(struct UNROLL_NAME* unroll) {
  struct UNROLL_CHUNK* chunk = unroll->firstChunk;
  // #if UNROLL_COMPACT_FULLNESS_LIMIT == UNROLL_CHUNK_SIZE
  //
  // #endif
  struct UNROLL_CHUNK* nextChunk = chunk->nextChunk;
  while (chunk != null) {
    if (chunk->size < UNROLL_COMPACT_FULLNESS_LIMIT) {
      size_t copyLen = UNROLL_CHUNK_SIZE - chunk->size;
      if (copyLen > nextChunk->size) {
        copyLen = nextChunk->size;
        Utils_memcpy(&chunk->data[chunk->size], nextChunk->data, copyLen);
        
        chunk->size += copyLen;
        
        chunk->nextChunk = nextChunk->nextChunk;
        nextChunk = chunk->nextChunk;
        A_free(nextChunk);
        unroll->chunksCount--;
      }
      else {
        Utils_memcpy(&chunk->data[chunk->size], nextChunk->data, copyLen);
        Utils_memmove(nextChunk->data, &nextChunk->data[copyLen], nextChunk->size - copyLen);

        chunk->size = UNROLL_CHUNK_SIZE;
        nextChunk->size -= copyLen;
        if (nextChunk->size == 0) {
          chunk = nextChunk->nextChunk;
          A_free(nextChunk);
          unroll->chunksCount--;
          nextChunk = chunk->nextChunk;
        }
        else {
          chunk = nextChunk;
          nextChunk = chunk->nextChunk;
        }
      }
    }
    else {
      chunk = nextChunk;
      nextChunk = chunk->nextChunk;
    }
  }
}
void UNROLL_FUNCTION(freeElements)(struct UNROLL_NAME* unroll) {
  #ifdef UNROLL_VALUE_FREEFUN
    struct UNROLL_CHUNK* chunk = unroll->firstChunk;
    while (chunk != null) {
      size_t size = chunk->size;
      for (size_t i = 0; i < size; i++) {
        UNROLL_VALUE_FREEFUN(&chunk->data[i]);
      }
      chunk = chunk->nextChunk;
    }
  #endif
}
void UNROLL_FUNCTION(free)(freeowner struct UNROLL_NAME* unroll) {
  struct UNROLL_CHUNK* chunk = unroll->firstChunk;
  while (chunk != null) {
    A_free(chunk);
    chunk = chunk->nextChunk;
  }
}
void UNROLL_FUNCTION(delete)(freeowner struct UNROLL_NAME* unroll) {
  UNROLL_FUNCTION(free)(unroll);
  unroll->size = 0;
  unroll->chunksCount = 0;
  unroll->firstChunk = null;
  unroll->lastChunk = null;
}

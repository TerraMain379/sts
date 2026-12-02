#pragma once

#include "utils.h"
#include "strings.h"
#include "unicode.h"

typedef struct Iter {
  const weak char* start;
  const weak char* curr;
  size_t size;
  Unicode_UCharInfo currUInfo;
  bool currUInfoIsValid;
} Iter;

Iter Iter_create(const weak char* str, size_t size);
Iter Iter_new(const weak ViewString vstring);
Iter Iter_copy(const Iter* iter);
void Iter_delete(freeowner Iter* iter);

char Iter_currChar(Iter* iter);
char Iter_nextChar(Iter* iter);

uchar Iter_currUChar(Iter* iter);
uchar Iter_nextUChar(Iter* iter);

void Iter_unsafeBackChar(Iter* iter);
void Iter_unsafeBackUChar(Iter* iter);


// iter: Iter*
#define Iter_foreachChars(c, iter) \
  for ( \
    (c) = Iter_currChar(iter); \
    (c) != '\0'; \
    (c) = Iter_nextChar(iter) \
  )
#define Iter_foreachUChars(uc, iter) \
  for ( \
    (uc) = Iter_currUChar(iter); \
    (uc) != 0; \
    (uc) = Iter_nextUChar(iter) \
  )

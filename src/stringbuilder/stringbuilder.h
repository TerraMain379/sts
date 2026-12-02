#pragma once

#include "strings.h"
#include "utils.h"

typedef struct StringBuilder {
  char* buffer;
  size_t size;
  size_t capacity;
} StringBuilder;

void StringBuilder_init(StringBuilder* builder);
void StringBuilder_free(freeowner StringBuilder* builder);
void StringBuilder_delete(StringBuilder* builder);
void StringBuilder_setCapacity(StringBuilder* builder, size_t capacity);

void StringBuilder_addChar(StringBuilder* builder, char c);
void StringBuilder_addCharBuffer(StringBuilder* builder, const char* str);
void StringBuilder_addString(StringBuilder* builder, const ViewString vs);

ViewString StringBuilder_get(const StringBuilder* builder);
String StringBuilder_take(freeowner StringBuilder* builder);

#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <errno.h>
#include "memtypes.h"

// macros for annotating return types with errno
#define void_errno void
#define type_errno(type) type

// macro for annotating functions that never return control (error handlers, program termination)
#define void_stop void
// `return` stub macro for unreachable code after after functions marked `void_stop`; suppresses analyzer warnings
#define non_call_return return

#define null NULL
#define take

// stdlib function exports
void Utils_memmove(void* dest, const void* src, size_t len);
void Utils_memcpy(void* dest, const void* src, size_t len);
void Utils_memset(void* ptr, int value, size_t length);
int Utils_atoi(const char* string);
type_errno(long) Utils_strtol(const char* string, int basis, char** retEndPtr);
size_t Utils_getLen(const char* str);

// custom universal functions
void Utils_strcpy(char* dest, size_t destSize, const char* src, const size_t srcSize);

#define Utils_preInsert(array, index, len) do { \
  for (size_t i = len; i > index; i--) { \
    array[i] = array[i-1]; \
  } \
} while (0);
#define Utils_insert(array, index, len, value) do { \
  for (size_t i = len; i > index; i--) { \
    array[i] = array[i-1]; \
  } \
  array[index] = value; \
} while (0);
#define Utils_remove(array, index, len) do { \
  for (size_t i = index; i < len-1; i++) { \
    array[i] = array[i+1]; \
  } \
} while (0);

#define _CONCAT(a, b) a ## _ ## b
#define CONCAT(a, b) _CONCAT(a, b)
#define _FUNCTION(a, b) CONCAT(a, b)


#define foreach(iterableType, variable, iterable) CONCAT(iterableType, foreach)(variable, iterable)

// char c; foreach(Iter, c, iter) {
//   printf("");
// }

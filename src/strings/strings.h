#pragma once

#include "utils.h"
#include "alloca.h"

typedef struct ViewString {
  const weak char* buffer;
  size_t size;
} ViewString;

typedef struct ConstString /* extends ViewString */ {
  const char* buffer;
  size_t size;
  bool bufferOnHeap;
} ConstString;

typedef struct String /* extends ConstString */ {
  char* buffer;
  size_t size;
  bool bufferOnHeap;
} String;

ViewString ViewString_new(const weak char* buffer, size_t size);
ViewString ViewString_of(const weak char* buffer); // use buffer

ConstString ConstString_new(const owner char* buffer, size_t size, bool bufferOnHeap);
ConstString ConstString_of(const owner char* buffer); // use buffer; bufferOnHeap = true
ConstString ConstString_ofStack(const owner char* buffer); // use buffer; bufferOnHeap = false
type_errno(ConstString) ConstString_by(const char* buffer); // copy buffer; bufferOnHeap = true
ConstString ConstString_copy(const ViewString vstring); // bufferOnHeap = true
ConstString ConstString_copyPtr(const ViewString* vstring);
ConstString ConstString_copyConstString(const ConstString cstring);
ConstString ConstString_copyConstStringPtr(const ConstString* cstring);

String String_new(owner char* buffer, size_t size, bool bufferOnHeap);
String String_of(owner char* buffer); // use buffer; bufferOnHeap = true
String String_ofStack(owner char* buffer); // use buffer; bufferOnHeap = false
type_errno(String) String_by(const char* buffer); // copy buffer; bufferOnHeap = true
String String_copy(const ViewString string); // bufferOnHeap = true
String String_copyPtr(const ViewString* string);
String String_copyString(const String string);
String String_copyStringPtr(const String* string);

ViewString ConstString_to(const ConstString cstring);
ViewString String_to(const String string);
ConstString String_toConst(const String string);

void ViewString_free(ViewString* vstring);
void ViewString_delete(ViewString* vstring);
void ConstString_free(ConstString* cstring);
void ConstString_delete(ConstString* cstring);
void String_free(String* string);
void String_delete(String* string);

bool ViewStrings_equals(const ViewString vstring1, const ViewString vstring2);
bool ConstStrings_equals(const ConstString cstring1, const ConstString cstring2);
bool Strings_equals(const String string1, const String string2);
String ViewStrings_toJson(const ViewString vs, bool forging); // implementation in stringbuilder.c


static inline bool Chars_isLetter(const char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}
static inline bool Chars_isNameStart(const char c) {
  return Chars_isLetter(c) || c == '_';
}
static inline bool Chars_isDigit(const char c) {
  return c >= '0' && c <= '9';
}
static inline bool Chars_isVoid(const char c) {
  return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}


#define String_moveToStack(string) do { \
  char* buffer = alloca((string).size + 1); \
  Utils_strcpy(buffer, (string).size + 1, (string).buffer, (string).size + 1); \
  A_free((string).buffer); \
  (string).buffer = buffer; \
  (string).bufferOnHeap = false; \
} while (false); \


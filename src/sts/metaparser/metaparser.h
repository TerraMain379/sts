#pragma once

#include <setjmp.h>

#include "metablocks.h"
#include "utils.h"
#include "iter.h"
#include "viewstringlist.h"
#include "stringlist.h"

typedef struct Sts_MetaParser_Arguments {
  struct {
    ConstString filename;
  } metadata;
  // TODO: write params for parser
} Sts_MetaParser_ParseArgs;

void Sts_MetaParser_ParseArgs_init(Sts_MetaParser_ParseArgs* args);
void Sts_MetaParser_ParseArgs_free(Sts_MetaParser_ParseArgs* args);


typedef struct Sts_MetaParser_ResolveArgs {

} Sts_MetaParser_ResolveArgs;

void Sts_MetaParser_ResolveArgs_init(Sts_MetaParser_ResolveArgs* args);
void Sts_MetaParser_ResolveArgs_free(Sts_MetaParser_ResolveArgs* args);

void_errno Sts_MetaParser_parse(Sts_MetaDeclarationFile* decFile, Iter iter, Sts_MetaParser_ParseArgs args);
type_errno(Sts_MetaFile*) Sts_MetaParser_resolve(owner Sts_MetaDeclarationFile decFile, Sts_MetaParser_ResolveArgs args);


#define PLIST_NAME Sts_MetaNamespaceDeclarationList
#define PLIST_TYPE weak Sts_MetaNamespaceDeclaration
#undef PLIST_FREEFUN
#define PLIST_BASE_LIST List
#include "plist.h"
#undef PLIST_NAME
#undef PLIST_TYPE
#undef PLIST_BASE_LIST


typedef struct Sts_MetaParser_Context {
  borrow Sts_MetaDeclarationFile* decFile;
  Iter iter;
  borrow ConstString filename;
  jmp_buf errjmp;
  ViewStringList linkNamesBuffer;
  Sts_MetaNamespaceDeclarationList namespacesBuffer;
} Sts_MetaParser_Context;
size_t Sts_MetaParser_Context_pushLinkNames(Sts_MetaParser_Context* context, const StringList pushLinks);
void Sts_MetaParser_Context_popLinkNames(Sts_MetaParser_Context* context, size_t linkNamesNumber);

void Sts_MetaParser_Context_pushNamespace(Sts_MetaParser_Context* context, weak Sts_MetaNamespaceDeclaration* namespace);
void Sts_MetaParser_Context_popNamespace(Sts_MetaParser_Context* context);
weak Sts_MetaNamespaceDeclaration* Sts_MetaParser_Context_getCurrNamespace(Sts_MetaParser_Context* context);


bool Sts_MetaDeclarationValue_checkForLink(Sts_MetaDeclarationValue* decValue, Sts_MetaParser_Context* context);
Sts_MetaDeclarationValue Sts_MetaDeclarationValue_byName1(String name, Sts_MetaParser_Context* context);

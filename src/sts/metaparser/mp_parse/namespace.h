#pragma once

#include "metaparser.h"

void Namespace_parseNamespace(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* parentNamespaceDec);
void Namespace_parseNamespaceBody(Sts_MetaParser_Context* ctx, Sts_MetaNamespaceDeclaration* namespaceDec, bool isRootSpace);

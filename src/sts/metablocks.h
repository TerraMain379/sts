#pragma once

#include "utils.h"
#include "prints.h"
#include "sources.h"
#include "stss.h"
#include "map.h"
#include "stringlist.h"
#include "metadeclarationblocks.h"

#define typedef_struct(name) typedef struct name name; dec_prints(name);
#define typedef_enum(name) typedef enum name name; dec_prints(name);
#define typedef_gmap(name) typedef struct name name; typedef struct name##_element name##_element; dec_prints(name);
#define typedef_glist(name) typedef struct name name; dec_prints(name);
#define typedef_pmap(name) ;
#define typedef_plist(name) ;
  typedef_struct(Sts_MetaRegex);
  typedef_gmap(Sts_MetaRegexLinks);
  typedef_struct(Sts_MetaEvent);
  typedef_gmap(Sts_MetaEvents);
  typedef_struct(Sts_MetaElementVariable);
  typedef_gmap(Sts_MetaElementVariables);
  typedef_enum(Sts_MetaStaticParamType);
  typedef_struct(Sts_MetaElementStaticParam);
  typedef_gmap(Sts_MetaElementStaticParams);
  typedef_struct(Sts_MetaElement);
  typedef_struct(Sts_MetaToken);
  typedef_pmap(Sts_OwnedMetaTokens);
  typedef_pmap(Sts_MetaTokens);
  typedef_struct(Sts_MetaZone);
  typedef_pmap(Sts_OwnedMetaZonesMap);
  typedef_plist(Sts_MetaZones);

  typedef_struct(Sts_MetaZone);
  typedef_struct(Sts_MetaToken);
  typedef_struct(Sts_MetaFile);
#undef typedef_struct
#undef typedef_enum
#undef typedef_gmap
#undef typedef_glist
#undef typedef_pmap
#undef typedef_plist


struct Sts_MetaRegex {
  String regex;
};
void Sts_MetaRegex_init(Sts_MetaRegex* metaRegex, owner String regex);
void Sts_MetaRegex_free(Sts_MetaRegex* metaRegex);

#define MAP_NAME Sts_MetaRegexLinks
#define MAP_TYPE owner Sts_MetaRegex
#define MAP_NULLV (Sts_MetaRegex) {0}
#define MAP_FREEFUN Sts_MetaRegex_free
#undef MAP_TYPEDEFS
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN


struct Sts_MetaEvent {
  String code;
};
void Sts_MetaEvent_init(Sts_MetaEvent* event, owner String code);
void Sts_MetaEvent_free(Sts_MetaEvent* event);

#define MAP_NAME Sts_MetaEvents
#define MAP_TYPE owner Sts_MetaEvent
#define MAP_NULLV (Sts_MetaEvent) {0}
#define MAP_FREEFUN Sts_MetaEvent_free
#undef MAP_TYPEDEFS
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN


struct Sts_MetaElementVariable {
  owner Stss_Type type;
  owner Stss_UntypeValue* value;
};
void Sts_MetaElementVariable_init(Sts_MetaElementVariable* variable);
void Sts_MetaElementVariable_free(Sts_MetaElementVariable* variable);

#define MAP_NAME Sts_MetaElementVariables
#define MAP_TYPE owner Sts_MetaElementVariable
#define MAP_NULLV (Sts_MetaElementVariable) {0};
#define MAP_FREEFUN Sts_MetaElementVariable_free
#undef MAP_TYPEDEFS
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN

struct Sts_MetaElementStaticParam {
  owner Stss_Type type;
  owner Stss_UntypeValue* value;
};
void Sts_MetaElementStaticParam_init(Sts_MetaElementStaticParam* staticParam);
void Sts_MetaElementStaticParam_free(Sts_MetaElementStaticParam* staticParam);

#define MAP_NAME Sts_MetaElementStaticParams
#define MAP_TYPE owner Sts_MetaElementStaticParam
#define MAP_NULLV (Sts_MetaElementStaticParam) {0};
#define MAP_FREEFUN Sts_MetaElementStaticParams_free
#undef MAP_TYPEDEFS
#include "gmap.h"
#undef MAP_NAME
#undef MAP_TYPE
#undef MAP_NULLV
#undef MAP_FREEFUN


#define extends__Sts_MetaElement \
  String name; \
  Sts_MetaElementStaticParams params; \
  Sts_MetaElementVariables variables; \
  Sts_MetaEvents events;
struct Sts_MetaElement {
  extends__Sts_MetaElement;
};
void Sts_MetaElement_init(Sts_MetaElement* element, owner String name);
void Sts_MetaElement_free(Sts_MetaElement* element);


struct Sts_MetaToken {
  extends__Sts_MetaElement;
};
void Sts_MetaToken_init(Sts_MetaToken* token, owner String name);
void Sts_MetaToken_free(Sts_MetaToken* token);

#define PMAP_NAME Sts_OwnedMetaTokens
#define PMAP_TYPE Sts_MetaToken
#define PMAP_FREEFUN Sts_MetaToken_free
#define PMAP_BASE_MAP Map
#include "pmap.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_FREEFUN
#undef PMAP_BASE_MAP
dec_prints(Sts_OwnedMetaTokens);

#define PMAP_NAME Sts_MetaTokens
#define PMAP_TYPE weak Sts_MetaToken
#undef PMAP_FREEFUN
#define PMAP_BASE_MAP Map
#include "pmap.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_BASE_MAP
dec_prints(Sts_MetaTokens);


void Sts_MetaZone_init(Sts_MetaZone* zone, owner String name);
void Sts_MetaZone_free(Sts_MetaZone* zone);

#define PMAP_NAME Sts_OwnedMetaZonesMap
#define PMAP_TYPE Sts_MetaZone
#define PMAP_FREEFUN Sts_MetaZone_free
#define PMAP_BASE_MAP Map
#include "pmap.h"
#undef PMAP_NAME
#undef PMAP_TYPE
#undef PMAP_FREEFUN
#undef PMAP_BASE_MAP
dec_prints(Sts_OwnedMetaZonesMap);

#define PLIST_NAME Sts_MetaZones
#define PLIST_TYPE weak Sts_MetaZone
#undef PLIST_FREEFUN
#define PLIST_BASE_LIST List
#include "plist.h"
#undef PLIST_NAME
#undef PLIST_TYPE
#undef BLIST_ASE_LIST
dec_prints(Sts_MetaZones);

struct Sts_MetaZone {
  extends__Sts_MetaElement;

  Sts_MetaTokens tokens;
  Sts_MetaZones expandZones;
};


struct Sts_MetaFile {
  Sts_MetaDeclarationFile declarationFile;
  Sts_MetaRegexLinks regexes;
  Sts_OwnedMetaZonesMap zones;
  Sts_OwnedMetaTokens tokens;

  weak Sts_MetaZone* mainZone;

  struct {
    String name;
    Sources sources;
  } properties;
};
void Sts_MetaFile_init(Sts_MetaFile* metaFile);
void Sts_MetaFile_free(Sts_MetaFile* metaFile);


void_errno Sts_MetaFile_regZone(Sts_MetaFile* metaFile, owner Sts_MetaZone* zone);
Sts_MetaZone* Sts_MetaFile_getZone(Sts_MetaFile* metaFile, const ViewString name);
Sts_MetaZone* Sts_MetaFile_getOrCreateZone(Sts_MetaFile* metaFile, const ViewString name);
void_errno Sts_MetaFile_delZone(Sts_MetaFile* metaFile, const ViewString name);

void_errno Sts_MetaFile_regToken(Sts_MetaFile* metaFile, owner Sts_MetaToken* token);
Sts_MetaToken* Sts_MetaFile_getToken(Sts_MetaFile* metaFile, const ViewString name);
void_errno Sts_MetaFile_delToken(Sts_MetaFile* metaFile, const ViewString name);

#ifndef __BE_BE_CORE_H__
#define __BE_BE_CORE_H__

#include <be/be_engine.h>
#include <be/be_layer.h>

#include <core/memory.h>
#include <ntt/ntt.h>

typedef struct {
    NttComponentHeaderList cmp_headers;
} BeCore;

typedef struct {
    usz max_cmp_types;
} BeCoreInfo;

#define BE_CORE_LAYER_SPEC BE_LAYER_SPEC(be_core)
#define BE_CORE_INFO_LAYER_SPEC BE_LAYER_CONTEXT_ONLY(be_core_info)

BeCore *be_core_on_attach(BeEngine *be);
void be_core_on_update(BeEngine *be, BeCore *core);
void be_core_on_suspend(BeEngine *be, BeCore *core);
void be_core_on_activate(BeEngine *be, BeCore *core);
void be_core_on_detach(BeEngine *be, BeCore *core);

typedef struct {
    usz cmp_stride;
    usz max_cmp_count;
} BeComponentDescription;

typedef struct {
    NttSystem init;
    NttSystem update;
    NttSystem shutdown;
} BeSystemDescription;

typedef struct {
    BeSystemDescription system;
    MM_ARRAY_MEMBERS(usz);
} BeEntityDescription;

#define BE_CMP_DESC_INIT(id, type, count) [id] = { sizeof(type), count }
#define BE_ENTITY_DESC_INIT(id, ...) [id] = { __VA_ARGS__ }

#define BE_CMP_IDS(...) .data = (usz[]) {__VA_ARGS__}, .cap = sizeof((usz[]) {__VA_ARGS__}), .count = sizeof((usz[]) {__VA_ARGS__})
#define BE_SYSTEM_DESC(name) { NTT_SYSTEM(sys_##name##_init), NTT_SYSTEM(sys_##name##_update), NTT_SYSTEM(sys_##name##_shutdown), }

void be_core_add_component_type(BeEngine *be, BeCore *core, BeComponentDescription desc);

#endif /* __BE_BE_CORE_H__ */

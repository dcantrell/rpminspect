/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

/*
 * Internal structures used for passing context information to callbacks
 */

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef _LIBRPMINSPECT_CALLBACKS_H
#define _LIBRPMINSPECT_CALLBACKS_H

#include "parser.h"
#include "types.h"

/* Context structure for add_ignores() and add_ignores_cb() in lib/init.c. */
typedef struct {
    string_list_map_t **inspection_ignores;
    const char *inspection;
} add_ignores_cb_data;

/* Context structure for tabledict() and tabledict_cb() in lib/init.c. */
typedef struct {
    bool required;
    bool single;
    string_map_t **table;
} tabledict_cb_data;

/* Context structure for lic_cb() in lib/inspect_license.c. */
typedef struct {
    struct rpminspect *ri;
    parser_plugin *p;
    parser_context *db;
    const char *lic;
    bool valid;
} lic_cb_data;

#endif /* _LIBRPMINSPECT_CALLBACKS_H */

#ifdef __cplusplus
}
#endif

/*
 * Local Variables:
 * mode: c
 * c-file-style: "python"
 * c-basic-offset: 4
 * indent-tabs-mode: nil
 * End:
 */
/* vim: set ts=4 sw=4 sts=4 et cindent: */

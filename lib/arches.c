/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <fnmatch.h>

#include "rpminspect.h"

/*
 * Initialize the 'arches' list if the user did not specify it.
 * Contains a list of all architectures represented by the builds
 * specified.
 */
void init_arches(struct rpminspect *ri)
{
    rpmpeer_entry_t *peer = NULL;
    bool found = false;
    const char *arch = NULL;

    assert(ri != NULL);

    if (ri->arches) {
        return;
    }

    TAILQ_FOREACH(peer, ri->peers, items) {
        if (!peer->after_hdr) {
            continue;
        }

        arch = get_rpm_header_arch(peer->after_hdr);

        if (arch == NULL) {
            continue;
        }

        found = list_contains(ri->arches, arch);

        if (!found) {
            ri->arches = list_add(ri->arches, arch);
        }
    }

    return;
}

/*
 * Checks an RPM architecture against the user-specified list.
 * If the user did not specify a list of architectures, return
 * true.  If the user specified a list, only return true if the
 * RPM architecture is in the specified list.  The function
 * returns false if the architecture is not allowed.
 */
bool allowed_arch(const struct rpminspect *ri, const char *rpmarch)
{
    string_entry_t *arch = NULL;

    assert(ri != NULL);
    assert(rpmarch != NULL);

    if (ri->arches == NULL) {
        return true;
    }

    if (list_contains(ri->arches, rpmarch)) {
        return true;
    }

    TAILQ_FOREACH(arch, ri->arches, items) {
        if (!fnmatch(arch->data, rpmarch, 0)) {
            return true;
        }
    }

    return false;
}

/*
 * Local Variables:
 * mode: c
 * c-file-style: "ellemtel"
 * c-basic-offset: 4
 * indent-tabs-mode: nil
 * End:
 */
/* vim: set ts=4 sw=4 sts=4 et cindent: */

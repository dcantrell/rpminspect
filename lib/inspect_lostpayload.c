/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

/**
 * @file inspect_lostpayload.c
 * @author Dave Cantrell &lt;dcantrell@burdell.org&gt;
 * @date 2019-2020
 * @brief 'lostpayload' inspection
 * @copyright LGPL-3.0-or-later
 */

#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <libgen.h>
#include "rpminspect.h"

/**
 * @brief Perform the 'lostpayload' inspection.
 *
 * Check all binary RPMs in the before and after builds for any
 * packages that lose their payloads from the before build to the
 * after build.
 *
 * @param ri Pointer to the struct rpminspect for the program.
 */
bool inspect_lostpayload(struct rpminspect *ri)
{
    bool good = true;
    bool messaged = false;
    bool rebase = false;
    rpmpeer_entry_t *peer = NULL;
    struct result_params params;

    assert(ri != NULL);
    assert(ri->peers != NULL);

    /* Check if this is a rebase comparison */
    rebase = is_rebase(ri);

    init_result_params(&params);
    params.header = NAME_LOSTPAYLOAD;

    /*
     * The lostpayload inspection looks for any packages missing payloads.
     * These could be packages that lost their payloads from the before
     * build to the after build.
     */

    /* Check the binary peers */
    TAILQ_FOREACH(peer, ri->peers, items) {
        /* Expected empty RPM packages are ignored here */
        if (peer->after_hdr && list_contains_glob(ri->expected_empty_rpms, headerGetString(peer->after_hdr, RPMTAG_NAME))) {
            continue;
        }

        /*
         * Subpackages may disappear in subsequent builds.  Sometimes this
         * is intentional, sometimes not.
         */
        if (peer->before_rpm != NULL && peer->after_rpm == NULL) {
            params.file = headerGetString(peer->before_hdr, RPMTAG_NAME);
            params.arch = get_rpm_header_arch(peer->before_hdr);

            xasprintf(&params.msg, _("Existing subpackage %s is now missing on %s"), params.file, params.arch);
            params.noun = _("missing subpackage ${FILE} on ${ARCH}");
            params.remedy = REMEDY_LOSTPAYLOAD;

            if (rebase) {
                params.severity = RESULT_INFO;
                params.waiverauth = NOT_WAIVABLE;
                params.verb = VERB_OK;
                good = true;
            } else {
                params.severity = RESULT_VERIFY;
                params.waiverauth = WAIVABLE_BY_ANYONE;
                params.verb = VERB_FAILED;
                good = false;
            }

            add_result(ri, &params);
            free(params.msg);
            messaged = true;
            continue;
        }

        if (peer->after_files == NULL || TAILQ_EMPTY(peer->after_files)) {
            /* %ghost only packages with no prior payload lost nothing */
            if ((peer->before_files == NULL || TAILQ_EMPTY(peer->before_files)) && payload_only_ghosts(peer->after_hdr)) {
                continue;
            }

            params.file = headerGetString(peer->after_hdr, RPMTAG_NAME);
            params.arch = get_rpm_header_arch(peer->after_hdr);

            if (peer->before_files == NULL || TAILQ_EMPTY(peer->before_files)) {
                xasprintf(&params.msg, _("Package %s on %s continues to be empty (no payloads)"), params.file, params.arch);
                params.noun = _("existing empty subpackage ${FILE} on ${ARCH}");
                params.remedy = 0;
            } else {
                xasprintf(&params.msg, _("Package %s on %s became empty (no payloads)"), params.file, params.arch);
                params.noun = _("subpackage ${FILE} on ${ARCH} now has empty payload");
                params.remedy = REMEDY_LOSTPAYLOAD;
            }

            if (rebase) {
                params.severity = RESULT_INFO;
                params.waiverauth = NOT_WAIVABLE;
                params.verb = VERB_OK;
                good = true;
            } else {
                params.severity = RESULT_VERIFY;
                params.waiverauth = WAIVABLE_BY_ANYONE;
                params.verb = VERB_FAILED;
                good = false;
            }

            add_result(ri, &params);
            free(params.msg);
            messaged = true;
        }
    }

    if (!messaged) {
        init_result_params(&params);
        params.header = NAME_LOSTPAYLOAD;
        params.severity = RESULT_OK;
        params.verb = VERB_OK;
        add_result(ri, &params);
    }

    return good;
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

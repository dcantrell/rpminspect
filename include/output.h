/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef _LIBRPMINSPECT_OUTPUT_H
#define _LIBRPMINSPECT_OUTPUT_H

/**
 * @defgroup OUTPUT_FORMATS
 *
 * Output formats are reference by a constant.
 *
 * @{
 */

/**
 * @def FORMAT_TEXT
 *
 * Constant for the text output format (the default).
 */
#define FORMAT_TEXT    0

/**
 * @def FORMAT_JSON
 *
 * Constant for the JSON output format.
 */
#define FORMAT_JSON    1

/**
 * @def FORMAT_XUNIT
 *
 * Constant for the XUnit output format.
 */
#define FORMAT_XUNIT   2

/**
 * @def FORMAT_SUMMARY
 *
 * Constant for the summary output format.
 */
#define FORMAT_SUMMARY 3

/** @} */

#endif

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

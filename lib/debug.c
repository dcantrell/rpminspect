/*
 * Copyright The rpminspect Project Authors
 * SPDX-License-Identifier: LGPL-3.0-or-later
 */

/**
 * @file debug.c
 * @author Dave Cantrell &lt;dcantrell@burdell.org&gt;
 * @date 2020-2021
 * @brief Debugging utility functions.
 * @copyright LGPL-3.0-or-later
 */

#include <stdio.h>
#include <assert.h>
#include "rpminspect.h"
#include "uthash.h"

/*
 * Given an inspection, print any per-inspection ignores.
 */
static void dump_inspection_ignores(const string_list_map_t *ignores, const char *key)
{
    string_list_map_t *mapentry = NULL;
    string_entry_t *entry = NULL;

    if (ignores == NULL || key == NULL) {
        return;
    }

    HASH_FIND_STR(ignores, key, mapentry);

    if (mapentry != NULL && mapentry->value != NULL && !TAILQ_EMPTY(mapentry->value)) {
        printf("    ignore:\n");

        TAILQ_FOREACH(entry, mapentry->value, items) {
            printf("        - %s\n", entry->data);
        }
    }

    return;
}

/**
 * @brief Set the global debugging mode.
 *
 * Pass true to enable debugging messages, false to disable.  Usually
 * used in a frontend program after reading in configuration files but
 * before collecting builds and running inspections.
 *
 * @param debug True to enable debugging messages, false to disable.
 */
void set_debug_mode(bool debug)
{
    debug_mode = debug;
    return;
}

/**
 * In debug mode, dump the current configuration settings that are in
 * effect for this run of rpminspect.  The configuration is displayed
 * on stderr in YAML structure.
 *
 * @param ri The main struct rpminspect for the program.
 */
void dump_cfg(const struct rpminspect *ri)
{
    int i = 0;
    string_entry_t *entry = NULL;
    string_map_t *hentry = NULL;
    string_map_t *tmp_hentry = NULL;
    string_list_map_t *mapentry = NULL;
    string_list_map_t *tmp_mapentry = NULL;
    deprule_ignore_map_t *drentry = NULL;
    deprule_ignore_map_t *tmp_drentry = NULL;
    desktop_skips_t *ds = NULL;
    desktop_skips_t *tmp_ds = NULL;
    bool skip_exec = false;
    bool skip_icon = false;

    assert(ri != NULL);

    printf("# rpminspect configuration\n\n---\n");

    /* common */

    if (ri->workdir || ri->profiledir) {
        printf("common:\n");

        if (ri->workdir) {
            printf("    workdir: %s\n", ri->workdir);
        }

        if (ri->profiledir) {
            printf("    profiledir: %s\n", ri->profiledir);
        }

        if (ri->remedyfile) {
            printf("    remedyfile: %s\n", ri->remedyfile);
        }
    }

    /* environment */
    if (ri->have_environment) {
        printf("environment:\n");
        printf("    product_release: %s\n", ri->product_release);
    }

    /* koji */

    if (ri->kojihub || ri->kojiursine || ri->kojimbs) {
        printf("koji:\n");

        if (ri->kojihub) {
            printf("    hub: %s\n", ri->kojihub);
        }

        if (ri->kojiursine) {
            printf("    download_ursine: %s\n", ri->kojiursine);
        }

        if (ri->kojimbs) {
            printf("    download_mbs: %s\n", ri->kojimbs);
        }
    }

    /* commands */

    printf("commands:\n");

    if (ri->commands.msgunfmt) {
        printf("    msgunfmt: %s\n", ri->commands.msgunfmt);
    }

    if (ri->commands.desktop_file_validate) {
        printf("    desktop-file-validate: %s\n", ri->commands.desktop_file_validate);
    }

    if (ri->commands.abidiff) {
        printf("    abidiff: %s\n", ri->commands.abidiff);
    }

    if (ri->commands.kmidiff) {
        printf("    kmidiff: %s\n", ri->commands.kmidiff);
    }

#ifdef _WITH_ANNOCHECK
    if (ri->commands.annocheck) {
        printf("    annocheck: %s\n", ri->commands.annocheck);
    }
#endif

    if (ri->commands.udevadm) {
        printf("    udevadm: %s\n", ri->commands.udevadm);
    }

    /* vendor */

    printf("vendor:\n");

    if (ri->vendor_data_dir) {
        printf("    vendor_data_dir: %s\n", ri->vendor_data_dir);
    }

    if (ri->licensedb && !TAILQ_EMPTY(ri->licensedb)) {
        printf("    licensedb:\n");

        TAILQ_FOREACH(entry, ri->licensedb, items) {
            printf("        - %s\n", entry->data);
        }
    }

    printf("    favor_release: %s\n", (ri->favor_release == FAVOR_NONE) ? "none" : (ri->favor_release == FAVOR_OLDEST) ? "oldest" : (ri->favor_release == FAVOR_NEWEST) ? "newest" : "?");

    /* inspections */

    printf("inspections:\n");

    for (i = 0; inspections[i].name != NULL; i++) {
        printf("    %s: %s\n", inspections[i].name, (ri->tests & inspections[i].flag) ? "on" : "off");
    }

    /* products */

    if (ri->products) {
        printf("products:\n");

        HASH_ITER(hh, ri->products, hentry, tmp_hentry) {
            printf("    %s: %s\n", hentry->key, hentry->value);
        }
    }

    /* macrofiles */

    if (ri->macrofiles && !TAILQ_EMPTY(ri->macrofiles)) {
        printf("macrofiles:\n");

        TAILQ_FOREACH(entry, ri->macrofiles, items) {
            printf("    - %s\n", entry->data);
        }
    }

    /* ignore */

    if (ri->ignores && !TAILQ_EMPTY(ri->ignores)) {
        printf("ignore:\n");

        TAILQ_FOREACH(entry, ri->ignores, items) {
            printf("    - %s\n", entry->data);
        }
    }

    /* security_path_prefix */

    if (ri->security_path_prefix && !TAILQ_EMPTY(ri->security_path_prefix)) {
        printf("security_path_prefix:\n");

        TAILQ_FOREACH(entry, ri->security_path_prefix, items) {
            printf("    - %s\n", entry->data);
        }
    }

    /* badwords */

    if (ri->badwords && !TAILQ_EMPTY(ri->badwords)) {
        printf("badwords:\n");

        TAILQ_FOREACH(entry, ri->badwords, items) {
            printf("    - %s\n", entry->data);
        }
    }

    /* metadata */

    if (ri->vendor || (ri->buildhost_subdomain && !TAILQ_EMPTY(ri->buildhost_subdomain))) {
        printf("metadata:\n");

        if (ri->vendor) {
            printf("    vendor: %s\n", ri->vendor);
        }

        if (ri->buildhost_subdomain && !TAILQ_EMPTY(ri->buildhost_subdomain)) {
            printf("    buildhost_subdomain:\n");

            TAILQ_FOREACH(entry, ri->buildhost_subdomain, items) {
                printf("        - %s\n", entry->data);
            }
        }
    }

#ifdef _HAVE_MODULARITYLABEL
    /* modularity */

    if (ri->modularity_static_context != STATIC_CONTEXT_NULL) {
        printf("modularity:\n");
        printf("    static_context: ");

        if (ri->modularity_static_context == STATIC_CONTEXT_REQUIRED) {
            printf("required");
        } else if (ri->modularity_static_context == STATIC_CONTEXT_FORBIDDEN) {
            printf("forbidden");
        } else if (ri->modularity_static_context == STATIC_CONTEXT_RECOMMEND) {
            printf("recommend");
        }

        printf("\n");
    }
#endif

    /* elf */

    HASH_FIND_STR(ri->inspection_ignores, NAME_ELF, mapentry);

    if (ri->elf_path_include_pattern || ri->elf_path_exclude_pattern || mapentry != NULL) {
        printf("elf:\n");

        if (ri->elf_path_include_pattern) {
            printf("    include_path: %s\n", ri->elf_path_include_pattern);
        }

        if (ri->elf_path_exclude_pattern) {
            printf("    exclude_path: %s\n", ri->elf_path_exclude_pattern);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_ELF);
    }

    /* emptyrpm */

    if (ri->expected_empty_rpms && !TAILQ_EMPTY(ri->expected_empty_rpms)) {
        printf("emptyrpm:\n");
        printf("    expected_empty:\n");

        TAILQ_FOREACH(entry, ri->expected_empty_rpms, items) {
            printf("        - %s\n", entry->data);
        }
    }

    /* manpage */

    HASH_FIND_STR(ri->inspection_ignores, NAME_MANPAGE, mapentry);

    if (ri->manpage_path_include_pattern || ri->manpage_path_exclude_pattern || mapentry != NULL) {
        printf("manpage:\n");

        if (ri->manpage_path_include_pattern) {
            printf("    include_path: %s\n", ri->manpage_path_include_pattern);
        }

        if (ri->manpage_path_exclude_pattern) {
            printf("    exclude_path: %s\n", ri->manpage_path_exclude_pattern);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_MANPAGE);
    }

    /* xml */

    HASH_FIND_STR(ri->inspection_ignores, NAME_XML, mapentry);

    if (ri->xml_path_include_pattern || ri->xml_path_exclude_pattern || mapentry != NULL) {
        printf("xml:\n");

        if (ri->xml_path_include_pattern) {
            printf("    include_path: %s\n", ri->xml_path_include_pattern);
        }

        if (ri->xml_path_exclude_pattern) {
            printf("    exclude_path: %s\n", ri->xml_path_exclude_pattern);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_XML);
    }

    /* desktop */

    HASH_FIND_STR(ri->inspection_ignores, NAME_DESKTOP, mapentry);

    if (ri->desktop_entry_files_dir || ri->desktop_skips || mapentry != NULL) {
        printf("desktop:\n");

        if (ri->desktop_entry_files_dir) {
            printf("    desktop_entry_files_dir: %s\n", ri->desktop_entry_files_dir);
        }

        if (ri->desktop_skips) {
            /* determine which skip lists we have */
            HASH_ITER(hh, ri->desktop_skips, ds, tmp_ds) {
                assert(ds->path != NULL);

                if (ds->flags & SKIP_EXEC) {
                    skip_exec = true;
                }

                if (ds->flags & SKIP_ICON) {
                    skip_icon = true;
                }

                if (skip_exec && skip_icon) {
                    break;
                }
            }

            /* Exec= skips list */
            if (skip_exec) {
                printf("    skip_exec_check:\n");

                HASH_ITER(hh, ri->desktop_skips, ds, tmp_ds) {
                    if (ds->flags & SKIP_EXEC) {
                        printf("        - %s\n", ds->path);
                    }
                }
            }

            /* Icon= skips list */
            if (skip_icon) {
                printf("    skip_icon_check:\n");

                HASH_ITER(hh, ri->desktop_skips, ds, tmp_ds) {
                    if (ds->flags & SKIP_ICON) {
                        printf("        - %s\n", ds->path);
                    }
                }
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_DESKTOP);
    }

    /* changedfiles */

    HASH_FIND_STR(ri->inspection_ignores, NAME_CHANGEDFILES, mapentry);

    if ((ri->header_file_extensions && !TAILQ_EMPTY(ri->header_file_extensions)) || mapentry != NULL) {
        printf("changedfiles:\n");

        if (ri->header_file_extensions && !TAILQ_EMPTY(ri->header_file_extensions)) {
            printf("    header_file_extensions:\n");

            TAILQ_FOREACH(entry, ri->header_file_extensions, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_CHANGEDFILES);
    }

    /* addedfiles */

    HASH_FIND_STR(ri->inspection_ignores, NAME_ADDEDFILES, mapentry);

    if ((ri->forbidden_path_prefixes && !TAILQ_EMPTY(ri->forbidden_path_prefixes))
        || (ri->forbidden_path_suffixes && !TAILQ_EMPTY(ri->forbidden_path_suffixes))
        || (ri->forbidden_directories && !TAILQ_EMPTY(ri->forbidden_directories))
        || mapentry != NULL) {
        printf("addedfiles:\n");

        if (ri->forbidden_path_prefixes && !TAILQ_EMPTY(ri->forbidden_path_prefixes)) {
            printf("    forbidden_path_prefixes:\n");

            TAILQ_FOREACH(entry, ri->forbidden_path_prefixes, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->forbidden_path_suffixes && !TAILQ_EMPTY(ri->forbidden_path_suffixes)) {
            printf("    forbidden_path_suffixes:\n");

            TAILQ_FOREACH(entry, ri->forbidden_path_suffixes, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->forbidden_directories && !TAILQ_EMPTY(ri->forbidden_directories)) {
            printf("    forbidden_directories:\n");

            TAILQ_FOREACH(entry, ri->forbidden_directories, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_ADDEDFILES);
    }

    /* movedfiles */

    HASH_FIND_STR(ri->inspection_ignores, NAME_MOVEDFILES, mapentry);

    if (mapentry != NULL) {
        printf("movedfiles:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_MOVEDFILES);
    }

    /* removedfiles */

    HASH_FIND_STR(ri->inspection_ignores, NAME_REMOVEDFILES, mapentry);

    if (mapentry != NULL) {
        printf("removedfiles:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_REMOVEDFILES);
    }

    /* ownership */

    HASH_FIND_STR(ri->inspection_ignores, NAME_OWNERSHIP, mapentry);

    if ((ri->bin_paths && !TAILQ_EMPTY(ri->bin_paths))
        || ri->bin_owner
        || ri->bin_group
        || (ri->forbidden_owners && !TAILQ_EMPTY(ri->forbidden_owners))
        || (ri->forbidden_groups && !TAILQ_EMPTY(ri->forbidden_groups))
        || mapentry != NULL) {
        printf("ownership:\n");

        if (ri->bin_paths && !TAILQ_EMPTY(ri->bin_paths)) {
            printf("    bin_paths:\n");

            TAILQ_FOREACH(entry, ri->bin_paths, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->bin_owner) {
            printf("    bin_owner: %s\n", ri->bin_owner);
        }

        if (ri->bin_group) {
            printf("    bin_group: %s\n", ri->bin_group);
        }

        if (ri->forbidden_owners && !TAILQ_EMPTY(ri->forbidden_owners)) {
            printf("    forbidden_owners:\n");

            TAILQ_FOREACH(entry, ri->forbidden_owners, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->forbidden_groups && !TAILQ_EMPTY(ri->forbidden_groups)) {
            printf("    forbidden_groups:\n");

            TAILQ_FOREACH(entry, ri->forbidden_groups, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_OWNERSHIP);
    }

    /* shellsyntax */

    HASH_FIND_STR(ri->inspection_ignores, NAME_SHELLSYNTAX, mapentry);

    if ((ri->shells && !TAILQ_EMPTY(ri->shells)) || mapentry != NULL) {
        printf("shellsyntax:\n    shells:\n");

        TAILQ_FOREACH(entry, ri->shells, items) {
            printf("        - %s\n", entry->data);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_SHELLSYNTAX);
    }

    /* filesize */

    HASH_FIND_STR(ri->inspection_ignores, NAME_FILESIZE, mapentry);

    if (ri->size_threshold || mapentry != NULL) {
        printf("filesize:\n    size_threshold: ");

        if (ri->size_threshold == -1) {
            printf("info");
        } else {
            printf("%ld", ri->size_threshold);
        }

        printf("\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_FILESIZE);
    }

    /* lto */

    HASH_FIND_STR(ri->inspection_ignores, NAME_LTO, mapentry);

    if ((ri->lto_symbol_name_prefixes && !TAILQ_EMPTY(ri->lto_symbol_name_prefixes)) || mapentry != NULL) {
        printf("lto:\n    lto_symbol_name_prefixes:\n");

        TAILQ_FOREACH(entry, ri->lto_symbol_name_prefixes, items) {
            printf("        - %s\n", entry->data);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_LTO);
    }

    /* specname */

    printf("specname:\n");
    printf("    match: %s\n", (ri->specmatch == MATCH_FULL) ? "full" : (ri->specmatch == MATCH_PREFIX) ? "prefix" : (ri->specmatch == MATCH_SUFFIX) ? "suffix" : "?");
    printf("    primary: %s\n", (ri->specprimary == PRIMARY_NAME) ? "name" : (ri->specprimary == PRIMARY_FILENAME) ? "filename" : "?");

    HASH_FIND_STR(ri->inspection_ignores, NAME_SPECNAME, mapentry);

    if (mapentry != NULL) {
        dump_inspection_ignores(ri->inspection_ignores, NAME_SPECNAME);
    }

    /* annocheck */

    HASH_FIND_STR(ri->inspection_ignores, NAME_ANNOCHECK, mapentry);

    if (ri->annocheck || mapentry != NULL) {
        printf("annocheck:\n");
        printf("    failure_severity: %s\n", strseverity(ri->annocheck_failure_severity));

        if (ri->annocheck_profile != NULL) {
            printf("    profile: %s\n", ri->annocheck_profile);
        }

        printf("    jobs:\n");

        HASH_ITER(hh, ri->annocheck, hentry, tmp_hentry) {
            printf("        %s: %s\n", hentry->key, hentry->value);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_ANNOCHECK);
    }

    /* javabytecode */

    HASH_FIND_STR(ri->inspection_ignores, NAME_JAVABYTECODE, mapentry);

    if (ri->jvm || mapentry != NULL) {
        printf("javabytecode:\n");

        HASH_ITER(hh, ri->jvm, hentry, tmp_hentry) {
            printf("    %s: %s\n", hentry->key, hentry->value);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_JAVABYTECODE);
    }

    /* pathmigration */

    HASH_FIND_STR(ri->inspection_ignores, NAME_PATHMIGRATION, mapentry);

    if (ri->pathmigration
        || (ri->pathmigration_excluded_paths && !TAILQ_EMPTY(ri->pathmigration_excluded_paths))
        || mapentry != NULL) {
        printf("pathmigration:\n");

        if (ri->pathmigration) {
            printf("    migrated_paths:\n");

            HASH_ITER(hh, ri->pathmigration, hentry, tmp_hentry) {
                printf("        %s: %s\n", hentry->key, hentry->value);
            }
        }

        if (ri->pathmigration_excluded_paths && !TAILQ_EMPTY(ri->pathmigration_excluded_paths)) {
            printf("    excluded_paths:\n");

            TAILQ_FOREACH(entry, ri->pathmigration_excluded_paths, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_PATHMIGRATION);
    }

    /* politics */

    HASH_FIND_STR(ri->inspection_ignores, NAME_POLITICS, mapentry);

    if (mapentry != NULL) {
        printf("politics:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_POLITICS);
    }

    /* files */

    HASH_FIND_STR(ri->inspection_ignores, NAME_FILES, mapentry);

    if (ri->forbidden_paths && !TAILQ_EMPTY(ri->forbidden_paths)) {
        printf("files:\n");
        printf("    forbidden_paths:\n");

        TAILQ_FOREACH(entry, ri->forbidden_paths, items) {
            printf("        - %s\n", entry->data);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_FILES);
    }

    /* abidiff */

    HASH_FIND_STR(ri->inspection_ignores, NAME_ABIDIFF, mapentry);

    if (ri->abidiff_suppression_file || ri->abidiff_debuginfo_path || ri->abidiff_extra_args || mapentry != NULL) {
        printf("abidiff:\n");

        if (ri->abidiff_suppression_file) {
            printf("    suppression_file: %s\n", ri->abidiff_suppression_file);
        }

        if (ri->abidiff_debuginfo_path) {
            printf("    debuginfo_path: %s\n", ri->abidiff_debuginfo_path);
        }

        if (ri->abidiff_extra_args) {
            printf("    extra_args: %s\n", ri->abidiff_extra_args);
        }

        printf("    security_level_threshold: %ld\n", ri->abi_security_threshold);
        dump_inspection_ignores(ri->inspection_ignores, NAME_ABIDIFF);
    } else {
        printf("abidiff:\n");
        printf("    security_level_threshold: %ld\n", ri->abi_security_threshold);
    }

    /* kmidiff */

    HASH_FIND_STR(ri->inspection_ignores, NAME_KMIDIFF, mapentry);

    if (ri->kmidiff_suppression_file
        || ri->kmidiff_debuginfo_path
        || ri->kmidiff_extra_args
        || (ri->kernel_filenames && !TAILQ_EMPTY(ri->kernel_filenames))
        || ri->kabi_dir
        || ri->kabi_filename
        || mapentry != NULL) {
        printf("kmidiff:\n");

        if (ri->kmidiff_suppression_file) {
            printf("    suppression_file: %s\n", ri->kmidiff_suppression_file);
        }

        if (ri->kmidiff_debuginfo_path) {
            printf("    debuginfo_path: %s\n", ri->kmidiff_debuginfo_path);
        }

        if (ri->kmidiff_extra_args) {
            printf("    extra_args: %s\n", ri->kmidiff_extra_args);
        }

        if (ri->kernel_filenames && !TAILQ_EMPTY(ri->kernel_filenames)) {
            printf("    kernel_filenames:\n");

            TAILQ_FOREACH(entry, ri->kernel_filenames, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->kabi_dir) {
            printf("    kabi_dir: %s\n", ri->kabi_dir);
        }

        if (ri->kabi_filename) {
            printf("    kabi_filename: %s\n", ri->kabi_filename);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_KMIDIFF);
    }

    /* patches */

    if ((ri->automacros && !TAILQ_EMPTY(ri->automacros)) || (ri->patch_ignore_list && !TAILQ_EMPTY(ri->patch_ignore_list))) {
        printf("patches:\n");

        if (ri->automacros && !TAILQ_EMPTY(ri->automacros)) {
            printf("    automacros:\n");

            TAILQ_FOREACH(entry, ri->automacros, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->patch_ignore_list && !TAILQ_EMPTY(ri->patch_ignore_list)) {
            printf("    ignore_list:\n");

            TAILQ_FOREACH(entry, ri->patch_ignore_list, items) {
                printf("        - %s\n", entry->data);
            }
        }
    }

    /* badfuncs */

    HASH_FIND_STR(ri->inspection_ignores, NAME_BADFUNCS, mapentry);

    if ((ri->bad_functions && !TAILQ_EMPTY(ri->bad_functions)) || ri->bad_functions_allowed || mapentry != NULL) {
        printf("badfuncs:\n");

        if (ri->bad_functions && !TAILQ_EMPTY(ri->bad_functions)) {
            printf("    forbidden:\n");

            TAILQ_FOREACH(entry, ri->bad_functions, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->bad_functions_allowed) {
            printf("    allowed:\n");

            HASH_ITER(hh, ri->bad_functions_allowed, mapentry, tmp_mapentry) {
                if (mapentry->key == NULL || (mapentry->value == NULL || TAILQ_EMPTY(mapentry->value))) {
                    continue;
                }

                printf("        %s\n", mapentry->key);

                if (mapentry->value && !TAILQ_EMPTY(mapentry->value)) {
                    TAILQ_FOREACH(entry, mapentry->value, items) {
                        printf("            - %s\n", entry->data);
                    }
                }
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_BADFUNCS);
    }

    /* runpath */

    HASH_FIND_STR(ri->inspection_ignores, NAME_RUNPATH, mapentry);

    if ((ri->runpath_allowed_paths && !TAILQ_EMPTY(ri->runpath_allowed_paths))
        || (ri->runpath_allowed_origin_paths && !TAILQ_EMPTY(ri->runpath_allowed_origin_paths))
        || (ri->runpath_origin_prefix_trim && !TAILQ_EMPTY(ri->runpath_origin_prefix_trim))
        || mapentry != NULL) {
        printf("runpath:\n");

        if (ri->runpath_allowed_paths && !TAILQ_EMPTY(ri->runpath_allowed_paths)) {
            printf("    allowed_paths:\n");

            TAILQ_FOREACH(entry, ri->runpath_allowed_paths, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->runpath_allowed_origin_paths && !TAILQ_EMPTY(ri->runpath_allowed_origin_paths)) {
            printf("    allowed_origin_paths:\n");

            TAILQ_FOREACH(entry, ri->runpath_allowed_origin_paths, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->runpath_origin_prefix_trim && !TAILQ_EMPTY(ri->runpath_origin_prefix_trim)) {
            printf("    origin_prefix_trim:\n");

            TAILQ_FOREACH(entry, ri->runpath_origin_prefix_trim, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_RUNPATH);
    }

    /* types */

    HASH_FIND_STR(ri->inspection_ignores, NAME_TYPES, mapentry);

    if (mapentry != NULL) {
        printf("types:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_TYPES);
    }

    /* unicode */

    HASH_FIND_STR(ri->inspection_ignores, NAME_UNICODE, mapentry);

    if (ri->unicode_exclude
        || (ri->unicode_excluded_mime_types && !TAILQ_EMPTY(ri->unicode_excluded_mime_types))
        || (ri->unicode_forbidden_codepoints && !TAILQ_EMPTY(ri->unicode_forbidden_codepoints))
        || mapentry != NULL) {
        printf("unicode:\n");

        if (ri->unicode_exclude) {
            printf("    exclude: [SET]\n");
        }

        if (ri->unicode_excluded_mime_types && !TAILQ_EMPTY(ri->unicode_excluded_mime_types)) {
            printf("    excluded_mime_types:\n");

            TAILQ_FOREACH(entry, ri->unicode_excluded_mime_types, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (ri->unicode_forbidden_codepoints && !TAILQ_EMPTY(ri->unicode_forbidden_codepoints)) {
            printf("    forbidden_codepoints:\n");

            TAILQ_FOREACH(entry, ri->unicode_forbidden_codepoints, items) {
                printf("        - %s\n", entry->data);
            }
        }

        if (mapentry != NULL) {
            dump_inspection_ignores(ri->inspection_ignores, NAME_UNICODE);
        }
    }

    /* rpmdeps */

    if (ri->deprules_ignore) {
        printf("rpmdeps:\n");
        printf("    ignore:\n");

        HASH_ITER(hh, ri->deprules_ignore, drentry, tmp_drentry) {
            printf("        %s: %s\n", get_deprule_desc(drentry->type), (drentry->pattern == NULL) ? "" : drentry->pattern);
        }
    }

    /* virus */

    HASH_FIND_STR(ri->inspection_ignores, NAME_VIRUS, mapentry);

    if (mapentry != NULL || ri->virus_archive_member_ignore != NULL) {
        printf("virus:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_VIRUS);

        if (ri->virus_archive_member_ignore != NULL) {
            printf("    archive_member_ignore:\n");

            HASH_ITER(hh, ri->virus_archive_member_ignore, mapentry, tmp_mapentry) {
                printf("        %s:\n", mapentry->key);

                TAILQ_FOREACH(entry, mapentry->value, items) {
                    printf("            - %s\n", entry->data);
                }
            }
        }
    }

#ifdef _WITH_LIBCAP
    /* capabilities */

    HASH_FIND_STR(ri->inspection_ignores, NAME_CAPABILITIES, mapentry);

    if (mapentry != NULL) {
        printf("capabilities:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_CAPABILITIES);
    }
#endif

    /* config */

    HASH_FIND_STR(ri->inspection_ignores, NAME_CONFIG, mapentry);

    if (mapentry != NULL) {
        printf("config:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_CONFIG);
    }

    /* doc */

    HASH_FIND_STR(ri->inspection_ignores, NAME_DOC, mapentry);

    if (mapentry != NULL) {
        printf("doc:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_DOC);
    }

#ifdef _WITH_LIBKMOD
    /* kmod */

    HASH_FIND_STR(ri->inspection_ignores, NAME_KMOD, mapentry);

    if (mapentry != NULL) {
        printf("kmod:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_KMOD);
    }
#endif

    /* permissions */

    HASH_FIND_STR(ri->inspection_ignores, NAME_PERMISSIONS, mapentry);

    if (mapentry != NULL) {
        printf("permissions:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_PERMISSIONS);
    }

    /* symlinks */

    HASH_FIND_STR(ri->inspection_ignores, NAME_SYMLINKS, mapentry);

    if (mapentry != NULL) {
        printf("symlinks:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_SYMLINKS);
    }

    /* upstream */

    HASH_FIND_STR(ri->inspection_ignores, NAME_UPSTREAM, mapentry);

    if (mapentry != NULL) {
        printf("upstream:\n");
        dump_inspection_ignores(ri->inspection_ignores, NAME_UPSTREAM);
    }

    /* debuginfo */

    HASH_FIND_STR(ri->inspection_ignores, NAME_DEBUGINFO, mapentry);

    if (ri->debuginfo_sections || mapentry != NULL) {
        printf("debuginfo:\n");

        if (ri->debuginfo_sections) {
            printf("    debuginfo_sections: %s\n", ri->debuginfo_sections);
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_DEBUGINFO);
    }

    /* udevrules */

    HASH_FIND_STR(ri->inspection_ignores, NAME_UDEVRULES, mapentry);

    if ((ri->udev_rules_dirs && !TAILQ_EMPTY(ri->udev_rules_dirs))
        || mapentry != NULL) {
        printf("udevrules:\n");

        if (ri->udev_rules_dirs && !TAILQ_EMPTY(ri->udev_rules_dirs)) {
            printf("    udev_rules_dirs:\n");

            TAILQ_FOREACH(entry, ri->udev_rules_dirs, items) {
                printf("        - %s\n", entry->data);
            }
        }

        dump_inspection_ignores(ri->inspection_ignores, NAME_UDEVRULES);
    }

    /* changelog */

    if (ri->changelog_forbidden && !TAILQ_EMPTY(ri->changelog_forbidden)) {
        printf("changelog:\n");
        printf("    forbidden:\n");

        TAILQ_FOREACH(entry, ri->changelog_forbidden, items) {
            printf("        - %s\n", entry->data);
        }
    }

    printf("\n\n");
    return;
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

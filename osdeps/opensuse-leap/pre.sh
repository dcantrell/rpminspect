#!/bin/sh
PATH=/bin:/usr/bin:/sbin:/usr/sbin

# The container image can carry libcurl-mini4 while the repositories
# only carry an older libcurl4 and libcurl-devel.  Both packages ship
# libcurl.so.4 and conflict, so swap them in one transaction.  We do
# not remove libcurl-mini4 on its own because zypper needs libcurl.
if rpm -q libcurl-mini4 >/dev/null 2>&1 ; then
    zypper install -y --allow-downgrade --allow-name-change -- libcurl4 -libcurl-mini4
fi

exit 0

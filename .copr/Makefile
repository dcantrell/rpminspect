# Copyright (C) 2019 Dave Cantrell <dcantrell@burdell.org>
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

# Set the top level source directory
topdir := $(shell realpath $(dir $(lastword $(MAKEFILE_LIST)))/..)

# Figure out if we need to run dnf or yum
_HAVE_DNF := $(shell ls -1 /usr/bin/dnf 2>/dev/null)
ifeq ($(_HAVE_DNF),)
PKG_CMD = yum
else
PKG_CMD = dnf
endif

# Determine if git needs to be installed
_HAVE_GIT := $(shell ls -1 /usr/bin/git 2>/dev/null)

# Pass BUILDTYPE=release to generate a release SRPM
BUILDTYPE ?= copr

# Spec file and template
SPEC_TEMPLATE = $(shell ls -1 $(topdir)/*.spec.in)
SPEC = $(topdir)/$(shell basename $(SPEC_TEMPLATE) .in)

# Replace placeholders in the spec file template
RPMDATE = $(shell date +'%a %b %d %Y')
RPMAUTHOR = $(shell git log | tac | grep ^Author: | head -n 1 | cut -d ' ' -f 2,3,4)

# Various things we need to generate a tarball
PKG = $(shell grep ^Name: "$(SPEC_TEMPLATE)" | awk '{ print $$2; }')
VER = $(shell grep 'version :' $(topdir)/meson.build | grep -E "'[0-9]+\.[0-9]+'" | cut -d "'" -f 2)

ifeq ($(BUILDTYPE),copr)
GITSNAP          := $(shell date +'%Y%m%d%H%M')git$(shell git rev-parse --short HEAD)
TARBALL_BASENAME := $(PKG)-$(VER)-$(GITSNAP)

# First try to take a snapshot on HEAD + staged commits.  Fall back on
# HEAD if the tree is clean.  This lets local development use the
# 'make copr-srpm' target to create an SRPM for scratch building.
TAG              := $(shell git stash create)
else
TAG              := $(shell git tag -l | sort -V | tail -n 1)
endif

# Backup case for a clean tree or no tags defined
ifeq ($(TAG),)
TAG              := HEAD
endif

ifeq ($(BUILDTYPE),release)
TARBALL_BASENAME = $(PKG)-$(VER)
endif

srpm:
	sed -e 's|%%VERSION%%|$(VER)|g' < "$(SPEC_TEMPLATE)" > "$(SPEC)"
	sed -i -e 's|%%GPGKEYRING%%|gpgkey-$(GPGKEY).gpg|g' "$(SPEC)"
ifeq ($(BUILDTYPE),copr)
	sed -i -e '/^Release:/ s/%autorelease$$/1.1.$(GITSNAP)/' "$(SPEC)"
	sed -i -e 's|^%meson -D tests=false|& -D version_suffix=-1.1.$(GITSNAP)|' "$(SPEC)"
	sed -i -e 's|^Source0:.*$$|Source0: $(TARBALL_BASENAME).tar.gz|g' "$(SPEC)"
	sed -i -e 's|^%autosetup.*$$|%autosetup -n $(TARBALL_BASENAME)|g' "$(SPEC)"
	sed -i -e '/^Source1:.*$$/d' "$(SPEC)"
	sed -i -e '/^Source2:.*$$/d' "$(SPEC)"
	sed -i -e '/^%{gpgverify}.*$$/d' "$(SPEC)"
	echo "* $(RPMDATE) $(RPMAUTHOR) - $(VER)-$(GITSNAP)" >> "$(SPEC)"
	echo "- Build $(PKG)-$(VER)-$(GITSNAP) snapshot" >> "$(SPEC)"
endif
	rm -f "$(TARBALL_BASENAME)".tar.gz.asc
ifeq ($(_HAVE_GIT),)
	$(PKG_CMD) install -y git
endif
	git archive \
		--format=tar \
		--output='$(topdir)/$(TARBALL_BASENAME).tar' \
		--prefix='$(TARBALL_BASENAME)/' $(TAG) $(topdir)
	gzip -9f $(topdir)/$(TARBALL_BASENAME).tar
ifeq ($(BUILDTYPE),release)
	gpg --detach-sign --armor "$(TARBALL_BASENAME)".tar.gz
	gpg --export -a $(GPGKEY) > gpgkey-$(GPGKEY).gpg
endif
	rpmbuild \
		-bs --nodeps \
		--define "_sourcedir $(topdir)" \
		--define "_srcrpmdir $(outdir)" \
		--define "_rpmdir $(outdir)" "$(SPEC)"

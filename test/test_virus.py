#
# Copyright The rpminspect Project Authors
# SPDX-License-Identifier: GPL-3.0-or-later
#

import os
import shutil
import tarfile
import tempfile
import yaml

from baseclass import ProvidedSourceFile, TestSRPM, TestRPMs, TestKoji
from baseclass import TestCompareSRPM, TestCompareRPMs, TestCompareKoji


# package that does not contain a virus (OK)
class HasNoVirusSRPM(TestSRPM):
    def setUp(self):
        super().setUp()

        self.rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


class HasNoVirusRPMs(TestRPMs):
    def setUp(self):
        super().setUp()

        self.rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


class HasNoVirusKoji(TestKoji):
    def setUp(self):
        super().setUp()

        self.rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


class HasNoVirusCompareSRPM(TestCompareSRPM):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )
        self.after_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


class HasNoVirusCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )
        self.after_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


class HasNoVirusCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )
        self.after_rpm.add_simple_library(
            libraryName="whte_rbt.obj", installPath="usr/lib/whte_rbt.obj"
        )

        self.inspection = "virus"
        self.result = "OK"

    def runTest(self):
        super().runTest()


# package that contains a virus (BAD)
class HasVirusSRPM(TestSRPM):
    def setUp(self):
        super().setUp()

        self.rpm.add_fake_virus("usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755")

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasVirusRPMs(TestRPMs):
    def setUp(self):
        super().setUp()

        self.rpm.add_fake_virus("usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755")

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasVirusKoji(TestKoji):
    def setUp(self):
        super().setUp()

        self.rpm.add_fake_virus("usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755")

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasVirusCompareSRPM(TestCompareSRPM):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasVirusCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasVirusCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()

        self.before_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus(
            "usr/lib/whte_rbt.obj", "whte_rbt.pas", mode="0755"
        )

        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"

    def runTest(self):
        super().runTest()


class HasKnownVirusSkipRPMs(TestRPMs):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.inspection = "virus"
        self.result = "OK"


class HasKnownVirusSkipCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.after_rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.inspection = "virus"
        self.result = "OK"


class HasKnownVirusSkipKoji(TestKoji):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.inspection = "virus"
        self.result = "OK"


class HasKnownVirusSkipCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.after_rpm.add_fake_virus("usr/lib/wrskip.o", "wrskip.pas", mode="0755")
        self.inspection = "virus"
        self.result = "OK"


class HasKnownVirusInformRPMs(TestRPMs):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrinform.o", "wrinform.pas", mode="0755")
        self.inspection = "virus"
        self.result = "INFO"
        self.waiver_auth = "Not Waivable"


class HasKnownVirusInformCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus(
            "usr/lib/wrinform.o", "wrinform.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus("usr/lib/wrinform.o", "wrinform.pas", mode="0755")
        self.inspection = "virus"
        self.result = "INFO"
        self.waiver_auth = "Not Waivable"


class HasKnownVirusInformKoji(TestKoji):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrinform.o", "wrinform.pas", mode="0755")
        self.inspection = "virus"
        self.result = "INFO"
        self.waiver_auth = "Not Waivable"


class HasKnownVirusInformCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus(
            "usr/lib/wrinform.o", "wrinform.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus("usr/lib/wrinform.o", "wrinform.pas", mode="0755")
        self.inspection = "virus"
        self.result = "INFO"
        self.waiver_auth = "Not Waivable"


class HasKnownVirusVerifyRPMs(TestRPMs):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrverify.o", "wrverify.pas", mode="0755")
        self.inspection = "virus"
        self.result = "VERIFY"
        self.waiver_auth = "Security"


class HasKnownVirusVerifyCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus(
            "usr/lib/wrverify.o", "wrverify.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus("usr/lib/wrverify.o", "wrverify.pas", mode="0755")
        self.inspection = "virus"
        self.result = "VERIFY"
        self.waiver_auth = "Security"


class HasKnownVirusVerifyKoji(TestKoji):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrverify.o", "wrverify.pas", mode="0755")
        self.inspection = "virus"
        self.result = "VERIFY"
        self.waiver_auth = "Security"


class HasKnownVirusVerifyCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus(
            "usr/lib/wrverify.o", "wrverify.pas", mode="0755"
        )
        self.after_rpm.add_fake_virus("usr/lib/wrverify.o", "wrverify.pas", mode="0755")
        self.inspection = "virus"
        self.result = "VERIFY"
        self.waiver_auth = "Security"


class HasKnownVirusFailRPMs(TestRPMs):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"


class HasKnownVirusFailCompareRPMs(TestCompareRPMs):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.after_rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"


class HasKnownVirusFailKoji(TestKoji):
    def setUp(self):
        super().setUp()
        self.rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"


class HasKnownVirusFailCompareKoji(TestCompareKoji):
    def setUp(self):
        super().setUp()
        self.before_rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.after_rpm.add_fake_virus("usr/lib/wrfail.o", "wrfail.pas", mode="0755")
        self.inspection = "virus"
        self.result = "BAD"
        self.waiver_auth = "Security"


# Fake virus inside a tar archive.  Files inside the archive can be
# ignored with the archive_member_ignore setting in the virus section
# of the configuration file.
class ArchiveVirusMixin:
    ignores = None
    archive_ignores = None
    archive_name = "wrarch.tar"
    tar_mode = "w"

    def setUp(self):
        super().setUp()

        # build a tar archive that holds the fake virus and a clean file
        self.tmpdir = tempfile.mkdtemp()
        member = os.path.join(self.tmpdir, "member")
        eicar = r"X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
        archive = os.path.join(self.tmpdir, self.archive_name)

        with open(member, "w") as f:
            f.write(eicar)

        with open(os.path.join(self.tmpdir, "clean"), "w") as f:
            f.write("nothing to see here\n")

        with tarfile.open(archive, self.tar_mode) as tar:
            tar.add(member, arcname="some/dir/wrarch.com")
            tar.add(os.path.join(self.tmpdir, "clean"), arcname="some/dir/clean.txt")

        self.rpm.add_installed_file(
            "usr/share/vaporware/%s" % self.archive_name,
            ProvidedSourceFile(self.archive_name, archive),
            mode="0644",
        )
        self.inspection = "virus"

    def configFile(self):
        super().configFile()

        if self.ignores is None and self.archive_ignores is None:
            return

        with open(self.conffile, "r") as instream:
            cfg = yaml.full_load(instream)

        if cfg.get("virus") is None:
            cfg["virus"] = {}

        if self.ignores is not None:
            cfg["virus"]["ignore"] = self.ignores

        if self.archive_ignores is not None:
            cfg["virus"]["archive_member_ignore"] = self.archive_ignores

        with open(self.conffile, "w") as outstream:
            outstream.write(yaml.dump(cfg).replace("- ", "  - "))

    def tearDown(self):
        super().tearDown()
        shutil.rmtree(self.tmpdir, ignore_errors=True)


class ArchiveVirusBad:
    def setUp(self):
        super().setUp()
        self.result = "BAD"
        self.waiver_auth = "Security"


class ArchiveVirusOK:
    def setUp(self):
        super().setUp()
        self.result = "OK"


# nothing ignored (BAD)
class VirusInArchiveRPMs(ArchiveVirusBad, ArchiveVirusMixin, TestRPMs):
    pass


class VirusInArchiveKoji(ArchiveVirusBad, ArchiveVirusMixin, TestKoji):
    pass


# member matches a glob listed for the archive name (OK)
class ArchiveMemberIgnoredRPMs(ArchiveVirusOK, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"wrarch.tar": ["some/dir/*.com"]}


class ArchiveMemberIgnoredKoji(ArchiveVirusOK, ArchiveVirusMixin, TestKoji):
    archive_ignores = {"wrarch.tar": ["some/dir/*.com"]}


# a directory glob ignores everything below it (OK)
class ArchiveMemberIgnoredDirRPMs(ArchiveVirusOK, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"wrarch.tar": ["some/*"]}


class ArchiveMemberIgnoredDirKoji(ArchiveVirusOK, ArchiveVirusMixin, TestKoji):
    archive_ignores = {"wrarch.tar": ["some/*"]}


# the archive name can be a glob (OK)
class ArchiveNameGlobRPMs(ArchiveVirusOK, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"*.tar": ["some/dir/*.com"]}


class ArchiveNameGlobKoji(ArchiveVirusOK, ArchiveVirusMixin, TestKoji):
    archive_ignores = {"*.tar": ["some/dir/*.com"]}


# an archive name with a path matches the path in the package (OK)
# This is not tested with Koji builds because the source package holds
# the same archive at a different path and would still report BAD.
class ArchivePathGlobRPMs(ArchiveVirusOK, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"/usr/share/vaporware/*.tar": ["some/dir/*.com"]}


# globs listed for a different archive do not apply (BAD)
class ArchiveOtherNameRPMs(ArchiveVirusBad, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"other.tar": ["some/dir/*.com"]}


class ArchiveOtherNameKoji(ArchiveVirusBad, ArchiveVirusMixin, TestKoji):
    archive_ignores = {"other.tar": ["some/dir/*.com"]}


# no glob matches the member (BAD)
class ArchiveMemberNotMatchingRPMs(ArchiveVirusBad, ArchiveVirusMixin, TestRPMs):
    archive_ignores = {"wrarch.tar": ["other/*", "some/dir/*.txt"]}


class ArchiveMemberNotMatchingKoji(ArchiveVirusBad, ArchiveVirusMixin, TestKoji):
    archive_ignores = {"wrarch.tar": ["other/*", "some/dir/*.txt"]}


# the top level ignore list does not apply to files inside archives (BAD)
class ArchiveTopLevelIgnoreOnlyRPMs(ArchiveVirusBad, ArchiveVirusMixin, TestRPMs):
    ignores = ["some/dir/*.com"]


class ArchiveTopLevelIgnoreOnlyKoji(ArchiveVirusBad, ArchiveVirusMixin, TestKoji):
    ignores = ["some/dir/*.com"]


# The same fake virus inside a compressed tar archive.  The compression
# layer is not part of the path of the member inside the archive.
class ArchiveBzip2Mixin(ArchiveVirusMixin):
    archive_name = "wrarch.tar.bz2"
    tar_mode = "w:bz2"


# nothing ignored (BAD)
class VirusInBzip2ArchiveRPMs(ArchiveVirusBad, ArchiveBzip2Mixin, TestRPMs):
    pass


class VirusInBzip2ArchiveKoji(ArchiveVirusBad, ArchiveBzip2Mixin, TestKoji):
    pass


# member matches a glob listed for the archive name (OK)
class Bzip2ArchiveMemberIgnoredRPMs(ArchiveVirusOK, ArchiveBzip2Mixin, TestRPMs):
    archive_ignores = {"wrarch.tar.bz2": ["some/dir/*.com"]}


class Bzip2ArchiveMemberIgnoredKoji(ArchiveVirusOK, ArchiveBzip2Mixin, TestKoji):
    archive_ignores = {"wrarch.tar.bz2": ["some/dir/*.com"]}


# a directory glob ignores everything below it (OK)
class Bzip2ArchiveMemberIgnoredDirRPMs(ArchiveVirusOK, ArchiveBzip2Mixin, TestRPMs):
    archive_ignores = {"wrarch.tar.bz2": ["some/*"]}


class Bzip2ArchiveMemberIgnoredDirKoji(ArchiveVirusOK, ArchiveBzip2Mixin, TestKoji):
    archive_ignores = {"wrarch.tar.bz2": ["some/*"]}


# the archive name can be a glob (OK)
class Bzip2ArchiveNameGlobRPMs(ArchiveVirusOK, ArchiveBzip2Mixin, TestRPMs):
    archive_ignores = {"*.tar.bz2": ["some/dir/*.com"]}


class Bzip2ArchiveNameGlobKoji(ArchiveVirusOK, ArchiveBzip2Mixin, TestKoji):
    archive_ignores = {"*.tar.bz2": ["some/dir/*.com"]}


# no glob matches the member (BAD)
class Bzip2ArchiveMemberNotMatchingRPMs(ArchiveVirusBad, ArchiveBzip2Mixin, TestRPMs):
    archive_ignores = {"wrarch.tar.bz2": ["other/*", "some/dir/*.txt"]}


class Bzip2ArchiveMemberNotMatchingKoji(ArchiveVirusBad, ArchiveBzip2Mixin, TestKoji):
    archive_ignores = {"wrarch.tar.bz2": ["other/*", "some/dir/*.txt"]}

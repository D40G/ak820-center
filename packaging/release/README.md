# Multi-distribution release candidates

This starter adds CI and packaging only. It does not replace the project README,
GUI, protocol implementation, or existing local PKGBUILD. It is a candidate
workflow, not a set of verified binaries.

## Targets

- Ubuntu 22.04, 24.04 and 26.04; Debian 12 and 13: version-specific DEBs.
- Fedora 44 and 45: version-specific RPMs.
- Arch Linux: a rolling-release x86_64 package (also a candidate for CachyOS
  and EndeavourOS).
- Ubuntu 22.04-based x86_64 AppImage: GUI-first portable build. An old build
  baseline is intentional; do not promise universal compatibility.

The existing CLI uses hid_get_report_descriptor, introduced in HIDAPI 0.14.
For DEBs or AppImages using older HIDAPI, the CMake wrapper deliberately omits
ak820ctl rather than disabling its descriptor checks. GUI behavior is unchanged.
Modern HIDAPI builds include both executables. Check the package contents and
release notes before publishing. No ARM binaries are generated yet.

## Enable the workflow

Copy the two top-level directories from the kit into the experimental branch
of the existing Git clone. In particular, the root `.github` path is excluded
by the repository's current allowlist-style .gitignore, so stage the workflow
explicitly:

```
git add packaging/release
git add -f .github/workflows/linux-builds.yml
git diff --cached --check
git diff --cached --stat
git commit -m "Add experimental multi-distribution build workflow"
git push origin experimental
```

Enable Actions for your fork if GitHub asks. The workflow is read-only and
uploads candidate packages as Actions artifacts, never directly to a public
release. The workflow runs manually or when a tag of the form
`vX.Y.Z-experimental.N` is pushed. Run manually on the experimental branch first.

The AppImage job requires repository Actions variables LINUXDEPLOY_SHA256 and
LINUXDEPLOY_QT_SHA256. Review the upstream downloads from:

- https://github.com/linuxdeploy/linuxdeploy/releases/tag/continuous
- https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/tag/continuous

Set the SHA-256 values of the approved x86_64 AppImage tools. The script
verifies both before executing them. The upstream URLs are mutable; if their
contents change, the job stops until the new versions are approved. Hashing a
file from the same download source is a pin, not independent proof of trust.
For production, prefer immutable, audited tool releases and pin container
images by digest as well.

## Device access

Native package candidates install a new wired-only `70-ak820-center-wired.rules`
rule instead of the old `99-ajazz-ak820pro.rules`. This intentionally grants
active local-seat access with `uaccess`, not input-group membership. It still
matches every hidraw interface on those two wired product IDs. Test permissions
on real hardware, and review possible conflicts with existing manually installed
rules. Wireless CLI access is not automatically granted by this rule.

The AppImage build uploads the rule separately. To opt in on a typical
systemd/udev desktop, inspect the rule and install it once:

```
sudo install -Dm644 70-ak820-center-wired.rules /etc/udev/rules.d/70-ak820-center-wired.rules
sudo udevadm control --reload-rules
```

Unplug/reconnect the keyboard. Do not run the GUI as root or add yourself to
the `input` group as a workaround. The rule is a candidate and has not been
hardware tested. Do not delete existing rules without reviewing their origin.

## Release checklist

1. Ensure every relevant CI job passed for the same immutable Git tag.
2. Inspect native package dependencies, installed paths, and install/uninstall.
3. Test AppImage launch on clean older/newer desktops, X11/Wayland and TFT
   image/GIF decoding. Current source prioritizes host-installed layout XML;
   prefer the bundled XML on AppImage launch in a future source change.
4. Test real keyboard discovery, access, standby, macros, and other features.
5. Record exact dependency versions, comply with redistributed library
   licenses (including Qt LGPL obligations and corresponding source access),
   and review the AppImage's full bundled dependency inventory. The build
   includes some distro copyright notices, not a complete compliance bundle.
6. Publish a draft prerelease with only verified artifacts and SHA256SUMS.
   Native packages have distro-specific dependency baselines; do not advertise
   that a package for a particular release supports every derivative.

The initial version format is a prerelease label. DEB versions use
`1.1.0~experimental.2`; RPM uses `1.1.0-0.2.experimental` plus distro suffix;
Arch uses `1.1.0-0.2`. The existing local PKGBUILD is unmodified. Its Arch CI
copy is adjusted during the disposable build. For stable versions, revise the
version logic before tagging; the current scripts accept experimental tags only.

## Validation performed while preparing this starter

- Workflow YAML parsed.
- Both shell scripts syntax-checked with Bash.
- Existing R4 regression tests run on an extracted source copy with the known
  Qt identifier fix applied.
- CMake wrapper generated a test DEB using a mock GUI executable and mock
  HIDAPI package metadata; inspected executable, XML, desktop and rule paths.
- Actual Qt/HIDAPI application builds, container runs, AppImage creation,
  RPM/Arch packaging and physical hardware tests are not yet verified.

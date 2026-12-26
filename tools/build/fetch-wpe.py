"""Fetch the pinned WPE WebKit source archive into ignored local build dependencies.

The archive is extracted into third_party/wpewebkit without the top-level
wpewebkit-<version>/ directory. Symlinks in the archive (skia test data) are
skipped; no build input uses them.
"""
from pathlib import Path
import hashlib
import json
import tarfile
import urllib.request

ROOT = Path(__file__).resolve().parents[2]
VERSION = '2.54.0'
URL = 'https://wpewebkit.org/releases/wpewebkit-' + VERSION + '.tar.xz'
SHA256 = 'efa9bcc3cb891c2d88f50eec710d9ccee71cbdf1040420361eb98c17355eb452'
PREFIX = 'wpewebkit-' + VERSION + '/'
DEST = ROOT / 'third_party/wpewebkit'
ARCHIVE = ROOT / ('out/downloads/wpewebkit-' + VERSION + '.tar.xz')
STAMP = DEST / 'FETCH.json'
REQUIRED = ('Source/WebCore/CMakeLists.txt', 'Source/WTF/wtf/PageBlock.h')


def main():
    expected = {'version': VERSION, 'url': URL, 'sha256': SHA256}
    if STAMP.is_file():
        if json.loads(STAMP.read_text(encoding='utf-8')) != expected:
            raise SystemExit('Existing WPE source provenance does not match the pinned release.')
        if not all((DEST / name).is_file() for name in REQUIRED):
            raise SystemExit('Existing WPE source is incomplete.')
        print(DEST)
        return
    if DEST.exists() and (DEST / REQUIRED[0]).is_file():
        # Accept an already verified manual extraction of the pinned archive.
        if not ARCHIVE.is_file():
            raise SystemExit('Existing WPE source has no provenance stamp or pinned archive.')
        if hashlib.sha256(ARCHIVE.read_bytes()).hexdigest() != SHA256:
            raise SystemExit('Pinned WPE archive SHA256 mismatch.')
        STAMP.write_text(json.dumps(expected, indent=2) + '\n', encoding='utf-8')
        print(DEST)
        return
    if DEST.exists():
        raise SystemExit('Incomplete destination; inspect without overwriting: ' + str(DEST))
    ARCHIVE.parent.mkdir(parents=True, exist_ok=True)
    if not ARCHIVE.is_file():
        temporary = ARCHIVE.with_suffix('.part')
        with urllib.request.urlopen(URL, timeout=60) as stream, temporary.open('wb') as output:
            while data := stream.read(1024 * 1024):
                output.write(data)
        temporary.replace(ARCHIVE)
    if hashlib.sha256(ARCHIVE.read_bytes()).hexdigest() != SHA256:
        raise SystemExit('WPE WebKit release archive SHA256 mismatch.')
    DEST.mkdir()
    with tarfile.open(ARCHIVE) as archive:
        for member in archive.getmembers():
            if not member.name.startswith(PREFIX):
                if member.name == PREFIX[:-1]:
                    continue
                raise SystemExit('Unexpected archive member: ' + member.name)
            relative = Path(member.name[len(PREFIX):])
            if relative.is_absolute() or relative.drive or '..' in relative.parts:
                raise SystemExit('Unsafe archive path: ' + member.name)
            if member.issym() or member.islnk():
                continue
            if not relative.parts:
                continue
            path = DEST / relative
            if member.isdir():
                path.mkdir(parents=True, exist_ok=True)
            elif member.isfile():
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(archive.extractfile(member).read())
            else:
                raise SystemExit('Unsupported archive member: ' + member.name)
    if not all((DEST / name).is_file() for name in REQUIRED):
        raise SystemExit('Incomplete WPE source extraction.')
    STAMP.write_text(json.dumps(expected, indent=2) + '\n', encoding='utf-8')
    print(DEST)


if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""Package the built Win32 ASI with the verified four-mode Setup installer.
Usage: py -3 tools/build_release.py PATH_TO_BUILT_ASI [--output PATH_TO_ZIP]
       [--installer PATH_TO_BAT] [--replace]
No game executables or Python tools are distributed in the release ZIP.
"""
import argparse
import hashlib
from pathlib import Path
import struct
import os
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parent.parent
TEMPLATE = ROOT / 'installer' / 'Install.Setup.bat.template'
OLD_HASH = b'0710d14088112d89944c60f097f501bd65b1a9cc3b92a77321721029a8d5f0d8'

def package(asi_path, output, installer_path=None, replace=False):
    if asi_path.name.lower() != 'mafia.setupdisplay.asi':
        raise ValueError('Expected Mafia.SetupDisplay.asi')
    data = asi_path.read_bytes()
    if len(data) < 64 or data[:2] != b'MZ':
        raise ValueError('ASI is not a PE image')
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    if pe + 26 > len(data) or data[pe:pe+4] != b'PE\0\0':
        raise ValueError('Invalid PE header')
    machine = struct.unpack_from('<H', data, pe+4)[0]
    flags = struct.unpack_from('<H', data, pe+22)[0]
    magic = struct.unpack_from('<H', data, pe+24)[0]
    if machine != 0x14c or magic != 0x10b or not flags & 0x2000:
        raise ValueError('Expected an x86 PE32 DLL (.asi)')
    template = TEMPLATE.read_bytes()
    old = b"$asiHash='" + OLD_HASH + b"'"
    if template.count(old) != 1:
        raise ValueError('Unexpected installer template; checksum binding refused')
    digest = hashlib.sha256(data).hexdigest()
    installer = template.replace(old, b"$asiHash='" + digest.encode('ascii') + b"'", 1)
    destinations = [output] + ([installer_path] if installer_path is not None else [])
    resolved = [p.resolve() for p in destinations]
    if len(set(resolved)) != len(resolved) or asi_path.resolve() in resolved or TEMPLATE.resolve() in resolved:
        raise ValueError('Output paths must be distinct from each other, the input ASI and the template')
    for path in destinations:
        if path.exists() and not replace:
            raise FileExistsError(f'Output already exists: {path}')
        path.parent.mkdir(parents=True, exist_ok=True)
    # Stage and verify both artifacts before publishing. Replace old build outputs
    # only when explicitly requested. Do not modify the source template or ASI.
    staged = []
    try:
        def stage(path):
            fd, name = tempfile.mkstemp(prefix='.' + path.name + '.', suffix='.tmp', dir=path.parent)
            os.close(fd)
            temporary = Path(name)
            staged.append((temporary, path))
            return temporary

        temp_zip = stage(output)
        with zipfile.ZipFile(temp_zip, 'w', compression=zipfile.ZIP_DEFLATED) as z:
            z.writestr('Install.Setup.bat', installer)
            z.writestr('scripts/Mafia.SetupDisplay.asi', data)
        with zipfile.ZipFile(temp_zip) as z:
            if z.testzip() is not None or z.read('Install.Setup.bat') != installer or z.read('scripts/Mafia.SetupDisplay.asi') != data:
                raise RuntimeError('Release archive verification failed')
        if installer_path is not None:
            temp_bat = stage(installer_path)
            temp_bat.write_bytes(installer)
            if temp_bat.read_bytes() != installer:
                raise RuntimeError('Loose installer verification failed')
        for temporary, destination in staged:
            os.replace(temporary, destination)
    finally:
        for temporary, _ in staged:
            temporary.unlink(missing_ok=True)
    print(f'ASI_SHA256={digest}')
    if installer_path is not None:
        print(f'INSTALLER={installer_path}')
    print(f'RELEASE={output}')
    print('PACKAGE_VERIFIED=YES (not Windows runtime validation)')

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('asi', type=Path)
    p.add_argument('--output', type=Path, default=ROOT/'dist'/'Mafia.SetupDisplay.Test.zip')
    p.add_argument('--installer', type=Path, help='Also write the matching loose BAT')
    p.add_argument('--replace', action='store_true', help='Replace prior generated outputs')
    a = p.parse_args()
    package(a.asi, a.output, a.installer, a.replace)

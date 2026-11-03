#!/usr/bin/env python3
'''metal-bundle-inventory.py - METAL-6 (t-9df602) recon helper.

Lists user-space GPU driver bundles whose directory name contains MTL, Metal,
GLDriver or Compiler under a tree (default reference/apple-kexts), with:
  * path, CFBundleIdentifier, CFBundleExecutable and version keys from Info.plist
  * a summary of any IOKitPersonalities in that Info.plist
  * Mach-O container, slice architectures and file types of the executable
  * exported (extern, defined) and imported (undefined) symbol counts per
    slice from llvm-nm, plus exported Objective-C class names (capped)
It also reports every IOKitPersonalities key anywhere under the tree that
names a Metal/GL user-space component (MetalPluginName, IOGLBundleName, ...),
which is how an accelerator kext points user space at its per-GPU backend.

Metadata, symbol names and counts only. It never disassembles or dumps code.

Usage (this repo, Windows; VS2022 llvm-nm is picked up automatically):
  python tools/metal-bundle-inventory.py
  python tools/metal-bundle-inventory.py --json reference/recon-reports/metal-userspace-drivers.json
Usage (operator, full macOS install; nm needs the Xcode Command Line Tools):
  python3 tools/metal-bundle-inventory.py --root /System/Library/Extensions --nm nm
An executable reported as ABSENT on disk ships only inside the dyld shared
cache on that build and has to be extracted from the cache before counting.
Any other Mach-O images still on disk in Contents/MacOS of such a bundle (the
Intel GL/MTL bundles carry libigdmd.dylib there) are inventoried the same way,
with size and SHA-256, so identical copies across bundles can be told apart.

Exit codes: 0 ran, 2 root missing.
'''

import argparse
import hashlib
import json
import os
import plistlib
import re
import shutil
import struct
import subprocess
import sys

BUNDLE_SUFFIXES = ('.kext', '.bundle', '.plugin', '.framework')
DEFAULT_PATTERN = 'MTL|Metal|GLDriver|Compiler'
REF_KEY_RE = re.compile('Metal|MTL|GLBundle|GLESBundle|GLDriver|Compiler', re.IGNORECASE)
PLIST_CANDIDATES = (
    ('Contents', 'Info.plist'),
    ('Resources', 'Info.plist'),
    ('Versions', 'Current', 'Resources', 'Info.plist'),
    ('Versions', 'A', 'Resources', 'Info.plist'),
    ('Info.plist',),
)
VS_NM_CANDIDATES = (
    'C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/Llvm/x64/bin/llvm-nm.exe',
    'C:/Program Files/Microsoft Visual Studio/2022/Professional/VC/Tools/Llvm/x64/bin/llvm-nm.exe',
    'C:/Program Files/Microsoft Visual Studio/2022/Enterprise/VC/Tools/Llvm/x64/bin/llvm-nm.exe',
    'C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/Llvm/x64/bin/llvm-nm.exe',
)
INFO_KEYS = (
    'CFBundleIdentifier', 'CFBundleExecutable', 'CFBundleName', 'CFBundlePackageType',
    'CFBundleShortVersionString', 'CFBundleVersion', 'LSMinimumSystemVersion',
    'OSBundleRequired',
)
PERSONALITY_KEYS = (
    'CFBundleIdentifier', 'IOClass', 'IOProviderClass', 'IOMatchCategory',
    'IOPCIMatch', 'IOPCIPrimaryMatch', 'IOPCIClassMatch', 'IONameMatch',
    'IOPropertyMatch', 'IOProbeScore',
)
MH_FILETYPES = {
    0x1: 'MH_OBJECT', 0x2: 'MH_EXECUTE', 0x6: 'MH_DYLIB', 0x8: 'MH_BUNDLE',
    0xB: 'MH_KEXT_BUNDLE', 0xC: 'MH_FILESET',
}
OBJC_CLASS_PREFIX = '_OBJC_CLASS_$_'


def rel(path, base):
    return os.path.relpath(path, base).replace(os.sep, '/')


def scalar(value):
    if isinstance(value, (str, int, float, bool)):
        return value
    if isinstance(value, bytes):
        more = '...' if len(value) > 16 else ''
        return '<data %d bytes %s%s>' % (len(value), value[:16].hex(), more)
    if isinstance(value, list):
        if all(isinstance(item, (str, int, float, bool)) for item in value):
            return list(value)
        return '<array %d items>' % len(value)
    if isinstance(value, dict):
        return '<dict %d keys>' % len(value)
    return '<%s>' % type(value).__name__


def load_plist(path):
    try:
        with open(path, 'rb') as handle:
            data = plistlib.load(handle)
    except Exception as exc:  # malformed or unsupported plist
        return None, '%s: %s' % (type(exc).__name__, exc)
    if not isinstance(data, dict):
        return None, 'top-level object is %s, not dict' % type(data).__name__
    return data, None


def summarize_personalities(personalities):
    if not isinstance(personalities, dict):
        return []
    out = []
    for name in sorted(personalities, key=str):
        body = personalities[name]
        entry = {'name': str(name)}
        if isinstance(body, dict):
            for key in PERSONALITY_KEYS:
                if key in body:
                    entry[key] = scalar(body[key])
            hints = {}
            for key, value in body.items():
                if key not in PERSONALITY_KEYS and REF_KEY_RE.search(str(key)):
                    hints[str(key)] = scalar(value)
            if hints:
                entry['metal_gl_keys'] = hints
        out.append(entry)
    return out


def collect_refs(obj, keypath, pattern, out, depth=0):
    if depth > 8:
        return
    if isinstance(obj, dict):
        for key, value in obj.items():
            path = keypath + [str(key)]
            string_list = isinstance(value, list) and all(isinstance(item, str) for item in value)
            if isinstance(value, (dict, list)) and not string_list:
                collect_refs(value, path, pattern, out, depth + 1)
                continue
            key_hit = REF_KEY_RE.search(str(key)) is not None
            if string_list:
                value_hit = any(pattern.search(item) for item in value)
            else:
                value_hit = isinstance(value, str) and pattern.search(value) is not None
            if key_hit or value_hit:
                out.append(('/'.join(path), scalar(value)))
    elif isinstance(obj, list):
        for index, value in enumerate(obj):
            collect_refs(value, keypath + ['[%d]' % index], pattern, out, depth + 1)


def arch_name(cputype, cpusubtype):
    sub = cpusubtype & 0x00FFFFFF
    if cputype == 0x01000007:
        return 'x86_64h' if sub == 8 else 'x86_64'
    if cputype == 0x0100000C:
        return 'arm64e' if sub == 2 else 'arm64'
    if cputype == 0x0200000C:
        return 'arm64_32'
    if cputype == 0x7:
        return 'i386'
    if cputype == 0xC:
        return 'arm'
    return 'cputype_0x%08x' % cputype


def thin_header(handle, offset):
    handle.seek(offset)
    raw = handle.read(16)
    if len(raw) < 16:
        return None
    for endian in ('<', '>'):
        magic, cputype, cpusubtype, filetype = struct.unpack(endian + 'IIII', raw)
        if magic in (0xFEEDFACE, 0xFEEDFACF):
            return {
                'arch': arch_name(cputype, cpusubtype),
                'filetype': MH_FILETYPES.get(filetype, '0x%x' % filetype),
            }
    return None


def macho_slices(path):
    try:
        with open(path, 'rb') as handle:
            raw = handle.read(8)
            if len(raw) < 8:
                return None
            magic, nfat = struct.unpack('>II', raw)
            if magic in (0xCAFEBABE, 0xCAFEBABF) and 0 < nfat <= 32:
                wide = magic == 0xCAFEBABF
                stride = 32 if wide else 20
                entries = []
                for index in range(nfat):
                    handle.seek(8 + index * stride)
                    record = handle.read(stride)
                    if len(record) < stride:
                        break
                    if wide:
                        cputype, cpusubtype, offset, size = struct.unpack('>IIQQ', record[:24])
                    else:
                        cputype, cpusubtype, offset, size = struct.unpack('>IIII', record[:16])
                    entries.append((cputype, cpusubtype, offset, size))
                slices = []
                for cputype, cpusubtype, offset, size in entries:
                    header = thin_header(handle, offset) or {'filetype': 'unreadable'}
                    header['arch'] = arch_name(cputype, cpusubtype)
                    header['size'] = size
                    slices.append(header)
                return {'container': 'fat', 'slices': slices}
            header = thin_header(handle, 0)
            if header:
                header['size'] = os.path.getsize(path)
                return {'container': 'thin', 'slices': [header]}
    except OSError:
        return None
    return None


def resolve_nm(requested):
    if requested:
        if os.path.isfile(requested):
            return requested
        return shutil.which(requested)
    for candidate in VS_NM_CANDIDATES:
        if os.path.isfile(candidate):
            return candidate
    return shutil.which('llvm-nm') or shutil.which('nm')


def nm_version(nm):
    try:
        proc = subprocess.run([nm, '--version'], capture_output=True, encoding='utf-8',
                              errors='replace', timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return 'unknown'
    lines = [line.strip() for line in (proc.stdout + proc.stderr).splitlines() if line.strip()]
    for line in lines:
        if 'version' in line.lower():
            return line
    return lines[0] if lines else 'unknown'


def nm_symbol_name(line):
    text = line.strip()
    if not text or text.endswith(':'):
        return None
    head, _, rest = text.partition(' ')
    if len(head) == 1:
        return rest.strip() or None
    kind, _, name = rest.strip().partition(' ')
    if len(kind) == 1 and name.strip():
        return name.strip()
    return None


def run_nm(nm, path, arch, exported):
    flags = ['--extern-only', '--defined-only'] if exported else ['--undefined-only']
    cmd = [nm] + flags + ['--arch=' + arch, path]
    try:
        proc = subprocess.run(cmd, capture_output=True, encoding='utf-8', errors='replace',
                              timeout=600)
    except (OSError, subprocess.TimeoutExpired) as exc:
        return {'error': '%s: %s' % (type(exc).__name__, exc)}
    if proc.returncode != 0:
        lines = [line.strip() for line in proc.stderr.splitlines() if line.strip()]
        return {'error': 'exit %d: %s' % (proc.returncode, lines[-1] if lines else 'no stderr')}
    names = []
    for line in proc.stdout.splitlines():
        name = nm_symbol_name(line)
        if name:
            names.append(name)
    return {'count': len(names), 'names': names}


def find_file(base, candidates):
    for parts in candidates:
        path = os.path.join(base, *parts)
        if os.path.isfile(path):
            return path
    return None


def describe_bundle(bundle, root, nm, max_classes):
    record = {'path': rel(bundle, root), 'name': os.path.basename(bundle)}
    plist_path = find_file(bundle, PLIST_CANDIDATES)
    record['info_plist'] = rel(plist_path, bundle) if plist_path else None
    info = {}
    if plist_path:
        loaded, error = load_plist(plist_path)
        if error:
            record['info_plist_error'] = error
        else:
            info = loaded
    for key in INFO_KEYS:
        if key in info:
            record[key] = scalar(info[key])
    record['IOKitPersonalities'] = summarize_personalities(info.get('IOKitPersonalities'))
    hints = {}
    for key, value in info.items():
        if key != 'IOKitPersonalities' and REF_KEY_RE.search(str(key)):
            hints[str(key)] = scalar(value)
    if hints:
        record['metal_gl_keys'] = hints
    contents = os.path.join(bundle, 'Contents')
    listing = contents if os.path.isdir(contents) else bundle
    try:
        record['contents_entries'] = sorted(os.listdir(listing))
    except OSError as exc:
        record['contents_entries'] = ['<%s>' % exc]
    record['executable'] = None
    executable = info.get('CFBundleExecutable')
    if not isinstance(executable, str) or not executable:
        record['executable_status'] = 'no CFBundleExecutable'
        return record
    exe_path = find_file(bundle, (
        ('Contents', 'MacOS', executable),
        (executable,),
        ('Versions', 'Current', executable),
        ('Versions', 'A', executable),
    ))
    if not exe_path:
        record['executable_status'] = 'ABSENT on disk'
        macos_dir = os.path.join(bundle, 'Contents', 'MacOS')
        if os.path.isdir(macos_dir):
            try:
                record['macos_dir_entries'] = sorted(os.listdir(macos_dir))
            except OSError as exc:
                record['macos_dir_entries'] = ['<%s>' % exc]
            # The main executable may exist only in the dyld shared cache while
            # other Mach-O images (e.g. libigdmd.dylib) still ship on disk.
            images = []
            for name in record['macos_dir_entries']:
                path = os.path.join(macos_dir, name)
                if not os.path.isfile(path) or not macho_slices(path):
                    continue
                image = {'path': rel(path, bundle)}
                image.update(inventory_image(path, nm, max_classes))
                images.append(image)
            if images:
                record['macos_images'] = images
        return record
    record['executable'] = rel(exe_path, bundle)
    image = inventory_image(exe_path, nm, max_classes)
    record['executable_size'] = image.pop('size')
    record['executable_sha256'] = image.pop('sha256')
    record.update(image)
    if not record['macho']:
        record['executable_status'] = 'present, not Mach-O'
        return record
    record['executable_status'] = 'present'
    return record


def file_sha256(path):
    digest = hashlib.sha256()
    try:
        with open(path, 'rb') as handle:
            for chunk in iter(lambda: handle.read(1 << 20), b''):
                digest.update(chunk)
    except OSError as exc:
        return '<%s: %s>' % (type(exc).__name__, exc)
    return digest.hexdigest()


def inventory_image(path, nm, max_classes):
    '''Size, SHA-256, Mach-O slices and per-slice llvm-nm counts for one file.'''
    image = {'size': os.path.getsize(path), 'sha256': file_sha256(path)}
    macho = macho_slices(path)
    image['macho'] = macho
    if not macho:
        return image
    if not nm:
        image['symbols'] = {'error': 'no llvm-nm/nm found; pass --nm'}
        return image
    symbols = {}
    class_source = None
    for piece in macho['slices']:
        arch = piece['arch']
        exported = run_nm(nm, path, arch, True)
        imported = run_nm(nm, path, arch, False)
        entry = {}
        for label, result in (('exported', exported), ('imported', imported)):
            entry[label] = result['count'] if 'count' in result else result['error']
        if 'names' in exported:
            classes = sorted(name[len(OBJC_CLASS_PREFIX):] for name in exported['names']
                             if name.startswith(OBJC_CLASS_PREFIX))
            entry['exported_objc_classes'] = len(classes)
            if class_source is None or arch == 'x86_64':
                class_source = (arch, classes)
        symbols[arch] = entry
    image['symbols'] = symbols
    if class_source and max_classes > 0:
        image['objc_classes_arch'] = class_source[0]
        image['objc_classes'] = class_source[1][:max_classes]
        image['objc_classes_truncated'] = len(class_source[1]) > max_classes
    return image


def print_image(image, indent=''):
    macho = image.get('macho')
    if macho:
        field(indent + 'Mach-O', '%s: %s' % (macho['container'], ', '.join(
            '%s %s' % (piece['arch'], piece['filetype']) for piece in macho['slices'])))
    symbols = image.get('symbols')
    if isinstance(symbols, dict) and 'error' in symbols:
        field(indent + 'symbols', symbols['error'])
    elif symbols:
        for arch, entry in symbols.items():
            field(indent + 'symbols ' + arch, 'exported %s, imported %s, exported ObjC classes %s' % (
                entry['exported'], entry['imported'], entry.get('exported_objc_classes', '-')))
    if image.get('objc_classes'):
        more = ' (truncated)' if image.get('objc_classes_truncated') else ''
        field(indent + 'ObjC classes %s%s' % (image['objc_classes_arch'], more),
              ', '.join(image['objc_classes']))


def scan(root):
    bundles = []
    plists = []
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames.sort()
        for name in dirnames:
            if name.lower().endswith(BUNDLE_SUFFIXES):
                bundles.append(os.path.join(dirpath, name))
        for name in filenames:
            if name == 'Info.plist':
                plists.append(os.path.join(dirpath, name))
    return sorted(bundles), sorted(plists)


def field(label, value):
    print('    %-26s : %s' % (label, value))


def print_report(result):
    print('METAL user-space bundle inventory')
    print('root                : %s' % result['root'])
    print('name pattern        : %s (case-insensitive)' % result['pattern'])
    print('nm                  : %s' % (result['nm'] or 'NOT FOUND'))
    if result['nm_version']:
        print('nm version          : %s' % result['nm_version'])
    by_suffix = ', '.join('%s %d' % (key, value)
                          for key, value in sorted(result['bundle_dirs_by_suffix'].items()))
    print('bundle dirs scanned : %d (%s)' % (result['bundle_dirs_scanned'], by_suffix or 'none'))
    print('Info.plist scanned  : %d' % result['info_plists_scanned'])
    print('matching bundles    : %d' % len(result['matching_bundles']))
    for index, record in enumerate(result['matching_bundles'], 1):
        print()
        print('[%d] %s' % (index, record['path']))
        field('Info.plist', record['info_plist'] or 'MISSING')
        if 'info_plist_error' in record:
            field('Info.plist error', record['info_plist_error'])
        for key in INFO_KEYS:
            if key in record:
                field(key, record[key])
        personalities = record['IOKitPersonalities']
        field('IOKitPersonalities', len(personalities) if personalities else 'none')
        for entry in personalities:
            details = ', '.join('%s=%s' % (key, value) for key, value in entry.items()
                                if key not in ('name', 'metal_gl_keys'))
            print('      - %s%s' % (entry['name'], (' (' + details + ')') if details else ''))
            for key, value in sorted(entry.get('metal_gl_keys', {}).items()):
                print('          %s = %s' % (key, value))
        for key, value in sorted(record.get('metal_gl_keys', {}).items()):
            field('top-level ' + key, value)
        if 'nested_in' in record:
            field('nested in', ', '.join(record['nested_in']))
        field('Contents entries', ', '.join(record.get('contents_entries', [])) or 'none')
        field('executable', '%s (%s)' % (record['executable'] or record.get('CFBundleExecutable', '-'),
                                         record.get('executable_status', '-')))
        if 'macos_dir_entries' in record:
            field('Contents/MacOS entries', ', '.join(record['macos_dir_entries']) or 'empty')
        if record.get('executable_size') is not None:
            field('executable size', '%d bytes' % record['executable_size'])
        if record.get('executable_sha256'):
            field('executable sha256', record['executable_sha256'])
        print_image(record)
        for image in record.get('macos_images', []):
            field('Mach-O image', image['path'])
            field('  size', '%d bytes' % image['size'])
            field('  sha256', image['sha256'])
            print_image(image, '  ')
    print()
    refs = result['personality_references']
    print('IOKitPersonalities keys naming Metal/GL user-space components: %d' % len(refs))
    for ref in refs:
        print('  %s :: %s :: %s = %s' % (ref['plist'], ref['personality'], ref['key'], ref['value']))
    if not result['matching_bundles']:
        print()
        print('No bundle under this root matches. On a full macOS install run:')
        print('  python3 tools/metal-bundle-inventory.py --root /System/Library/Extensions --nm nm')


def main(argv=None):
    parser = argparse.ArgumentParser(
        description='Inventory Metal/GL user-space driver bundles (metadata and symbol counts only).')
    parser.add_argument('--root', default=os.path.join('reference', 'apple-kexts'),
                        help='tree to scan (default: reference/apple-kexts)')
    parser.add_argument('--nm', default=None,
                        help='nm binary (default: VS2022 llvm-nm, else llvm-nm or nm on PATH)')
    parser.add_argument('--pattern', default=DEFAULT_PATTERN,
                        help='case-insensitive regex for bundle names (default: %(default)s)')
    parser.add_argument('--max-classes', type=int, default=40,
                        help='exported ObjC class names to list per bundle, 0 hides them (default: 40)')
    parser.add_argument('--json', dest='json_out', default=None,
                        help='also write the full result to this JSON file')
    args = parser.parse_args(argv)

    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(errors='replace')
    root = os.path.abspath(args.root)
    if not os.path.isdir(root):
        print('error: root not found: %s' % root, file=sys.stderr)
        return 2
    pattern = re.compile(args.pattern, re.IGNORECASE)
    nm = resolve_nm(args.nm)
    bundles, plists = scan(root)
    suffix_counts = {}
    for bundle in bundles:
        suffix = os.path.splitext(bundle)[1].lower()
        suffix_counts[suffix] = suffix_counts.get(suffix, 0) + 1
    matches = [bundle for bundle in bundles if pattern.search(os.path.basename(bundle))]
    records = [describe_bundle(bundle, root, nm, args.max_classes) for bundle in matches]
    for record, bundle in zip(records, matches):
        parents = [rel(other, root) for other in matches
                   if other != bundle and bundle.startswith(other + os.sep)]
        if parents:
            record['nested_in'] = parents
    references = []
    for plist_path in plists:
        data, error = load_plist(plist_path)
        if error:
            continue
        personalities = data.get('IOKitPersonalities')
        if not isinstance(personalities, dict):
            continue
        for name in sorted(personalities, key=str):
            hits = []
            collect_refs(personalities[name], [], pattern, hits)
            for keypath, value in hits:
                references.append({'plist': rel(plist_path, root), 'personality': str(name),
                                   'key': keypath, 'value': value})
    result = {
        'root': root,
        'pattern': args.pattern,
        'nm': nm,
        'nm_version': nm_version(nm) if nm else None,
        'bundle_dirs_scanned': len(bundles),
        'bundle_dirs_by_suffix': suffix_counts,
        'info_plists_scanned': len(plists),
        'matching_bundles': records,
        'personality_references': references,
    }
    print_report(result)
    if args.json_out:
        os.makedirs(os.path.dirname(os.path.abspath(args.json_out)), exist_ok=True)
        with open(args.json_out, 'w', encoding='utf-8') as handle:
            json.dump(result, handle, indent=2)
        print('json written: %s' % os.path.abspath(args.json_out))
    return 0


if __name__ == '__main__':
    sys.exit(main())

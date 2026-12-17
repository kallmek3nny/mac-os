# How every number in this workspace was obtained

This is the honest method section. Each claim in the other documents traces to one of the
five steps below, and each step records what it verified rather than assuming it.

## 1. Getting the cache out of the cryptex

`os.dmg` in the cryptex is a raw APFS container (`NXSB` at byte 32), not a UDIF image and
not a VMDK. `tools/apfs_pull.py` opens it with dissect, walks the volume and copies
`/System/Library/dyld`.

The dyld cache files inside are stored with APFS decmpfs/LZBITMAP compression. dissect's
pure-Python LZBITMAP decoder raises `StopIteration` partway through the main cache file
(the token stream ends one nibble early), so the cache could not be copied at all with
stock tooling. Rather than patch a heuristic into the decoder, this workspace built
Corellium's reference `libzbitmap` (MIT, `sources/zblz/`) as a DLL and calls it through
`tools/apfs_decmpfs.py`. A chunk either decompresses to exactly the block size APFS
declares or the read fails.

Verification: the small `.map` file decompresses to valid dyld-cache text
(`mapping  EX  593MB 0x7FF800000000 -> …`), and all seven cache files matched their APFS
sizes byte for byte (4.9 GB).

## 2. Reading a dyld shared cache as an address space

`tools/dyldcache.py` is a version-tolerant cache reader. It merges the mapping tables of the
main file and all six subcaches into one address space, so `read(addr, len)` works across
file boundaries. It does not depend on `subCacheArray` offsets, which move between dyld
releases; it uses each file's own `dyld_cache_mapping_info` array.

The image list comes from `dyld_cache_image_text_info` (3258 images), because this build
zeroes the older `imagesOffset`/`imagesCount` fields.

Three findings that a "standard" parser gets wrong on this build:

* **Rebase pointers are relative to `sharedRegionStart`, not to the image base.**
  `dyld_chained_fixups.h` documents formats `64` (absolute) and `64_OFFSET` (relative to the
  image). This cache stores the 36-bit target as an offset from
  `dyld_cache_header.sharedRegionStart` (`0x7ff800000000`), which no header field announces.
  The tool *calibrates* rather than assumes: it decodes the ObjC class lists of twelve
  images under each candidate base and keeps the one whose results land in mapped memory and
  name real classes. Metal.framework: 0/8 with image-base-relative, 341/341 with
  sharedRegionStart.
* **Method lists use the "small" form with a shared selector-string base.** The entsize word
  is `0xc000000f`: bit 31 = small (12-byte entries), bit 30 = selector offsets are relative
  to a cache-wide string base, bit 29 = type offsets likewise. The base is
  `__objc_opt_ro + *(uint64_t *)(__objc_opt_ro + 40)` inside libobjc, which is what lldb
  does in `AppleObjCClassDescriptorV2::method_t::Read` and what
  `AppleObjCRuntimeV2::GetRelativeSelectorBaseAddr` sets up.
  Verification: with that base, **627 of 627** selector offsets in Metal.framework's
  `_MTLDevice` method list resolve to printable selector names, and the neighbouring fields
  of the same structure give 22 and 48. With the entry-relative interpretation the decode
  produces error-message fragments from `__cstring`, which is how the wrong reading is
  recognisable and not merely wrong.
* **Class `data` bits** hold the `class_ro_t` pointer with low flag bits, so it is masked
  before decoding.

## 3. Dumping the ObjC ABI

`tools/objc_dump.py` walks `__objc_classlist`, `__objc_protolist`, `__objc_catlist` and from
each class's `class_ro_t` reads name, instance size, base methods, protocols, ivars and
properties; class methods come from the metaclass reached through `isa`. Every decoded name
must be printable and every method list must agree with the layout its own flags imply, and
the stats block prints how many entries failed to decode. Current state: **0 failures**
across the eleven images in `abi/objc/SUMMARY.md`.

## 4. Regenerating headers

`tools/gen_headers.py` parses the type encodings (`v24@0:8i16`, `{MTLViewport=dddddd}`,
`^@`, `@"NSString"`, `[4Q]`, `b1`, …) into declarations. Unknown encodings are emitted as
comments, never dropped silently: 26 in Metal, 8 in the ICL driver, 3 in IOGPU.

## 5. Kernel-side selector tables

`tools/kext_abi.py` reads `SystemKernelExtensions.kc` as an `MH_FILESET`, finds each entry's
symbols, locates `__DATA,__const` arrays whose names look like method tables, and decodes
them as 24-byte `IOExternalMethodDispatch` records, resolving each handler pointer through
the collection's chained fixups to a symbol in the same entry. Any row that does not resolve
counts as a failure and a table with too many failures is refused rather than printed with
holes. Current state: `IOGPUFamily` 6 tables / 0 failures, `IOAcceleratorFamily2` 14 tables /
0 failures, `AppleIntelICLLPGraphicsFramebuffer` 1 table / 0 failures,
`AppleIntelICLGraphics` **no tables found** (open item).

## 6. Making the images disassemblable

Neither container can be handed to a disassembler directly. `tools/macho_splice.py` rebuilds
one image as a flat Mach-O: it re-lays every segment at a fresh page-aligned offset, rewrites
each `LC_SEGMENT_64`'s `vmsize`/`fileoff`/`filesize` and each section's `offset`, grows
segment extents to cover the sections the cache had shrunk them past, drops load commands
that name unreconstructible file offsets (code signature, `LC_DYSYMTAB`, dyld info, chained
fixups), and zeroes `LC_SYMTAB` rather than leave stale offsets. Verified by llvm-objdump and
IDA both parsing the result; a wrong segment field offset in the first version made objdump
reject the file with "section … greater than the segment's vmaddr plus vmsize", which is the
kind of failure that only shows up when a real tool reads the output.

## 7. Decompiling a handler

`tools/decompile.py` drives IDA 9.4 with Hex-Rays through `idalib`, headless. Two details
cost a round trip each and are worth knowing:

* the spliced image needs a **rebuilt symbol table** or every function is `sub_XXXX`, and a
  naive append fails because the original zeroed `LC_SYMTAB` is still first in the load
  commands — it has to be **dropped**, not blanked, and `ncmds` incremented for the new one
  (the first version wrote `ncmds` before the increment and IDA saw six commands where the
  file had seven);
* `idapro.open_database()`'s status polarity is not reliable across releases, so the driver
  checks `idaapi.get_input_file_path()` instead of trusting the return value.

Address-mode decompilation (`--ea`) works even with no symbols at all, which is the reliable
path for a spliced cache image.

## What is still only interface-level

Two function bodies have been decompiled (`docs/decompiled-iogpu.md`). Everything else is
still metadata: the documents describe what the interfaces *are* far more completely than
what the implementations *do*. The pipeline for bodies is now proven end to end, so the rest
is breadth rather than new tooling.

## A displacement scan is not a field search

Twice in this tree a structure named a field at a known offset and a scan for direct stores to that
offset found nothing:

* `+0x14` of the selector-10 structure, where the kernel tests bit `0x40` and the user-space caller
  reads it — no literal store of `0x40` to that displacement exists in the driver;
* `mPsoAddress`/`mPsoGpuAddress`/`mPsoBuffer` at `+0x1A0`/`+0x1A8`/`+0x1B8` of
  `MTLIGComputePipelineState`, where a scan of `mov [reg+disp32]` for all three found **zero** sites.

The scoring is a little too clean to be coincidence: only opcodes `0x48`/`0x4C` with `0x89`/`0x8B`/`0x8D`
and a `disp32` modrm were considered, so `lea`-computed bases, register-indexed addressing, and any access
through a temporary pointer are all invisible to it. An absence from this scan therefore means "not a
direct `disp32` store", which is much weaker than "no writer exists", and the two were written as if
synonyms in an earlier draft.

The correct reading is that the scan can *confirm* a writer but cannot *deny* one. When it comes back
empty the next step is a decompiled body — which is what closed the `0x10001` hazard — not a wider
pattern.

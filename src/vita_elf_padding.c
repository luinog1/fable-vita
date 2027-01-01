/*
 * Keep the first Vita ELF LOAD segment clear of a boundary-sensitive
 * vita-elf-create failure.
 *
 * The VitaSDK aligns the following data segment to 64 KiB and appends SCE
 * import metadata to the end of the first segment. If .text/.rodata finishes
 * too close to that boundary, vita-elf-create cannot fit the metadata and
 * reports that segment 1 overlaps. This retained 8 KiB read-only reserve
 * moves the next segment boundary without changing runtime behavior.
 *
 * The symbol is retained explicitly by -Wl,-u,fable_vita_elf_padding.
 */
#if defined(__GNUC__)
__attribute__((used, section(".rodata")))
#endif
const volatile unsigned char fable_vita_elf_padding[8192] = {0x56};

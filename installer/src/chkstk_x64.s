/* Windows x64 stack probing helper for a CRT-free build.
 * Entry: RAX = number of bytes the caller is about to allocate.
 * Contract: touch each intervening stack page, preserve RAX, return normally.
 * R10/R11 are volatile under the Windows x64 ABI and are used as scratch.
 */
        .text
        .globl __chkstk
        .def __chkstk; .scl 2; .type 32; .endef
__chkstk:
        movq    %rsp, %r10
        addq    $8, %r10          /* caller RSP before CALL pushed return address */
        movq    %rax, %r11        /* preserve allocation size in RAX */
        cmpq    $0x1000, %r11
        jb      2f
1:
        subq    $0x1000, %r10
        testb   $0, (%r10)        /* trigger/advance Windows guard page */
        subq    $0x1000, %r11
        cmpq    $0x1000, %r11
        jae     1b
2:
        testq   %r11, %r11
        je      3f
        subq    %r11, %r10
        testb   $0, (%r10)
3:
        retq

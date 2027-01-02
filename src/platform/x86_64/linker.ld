ENTRY(_start)
SECTIONS {
    . = 0xC0000000;          /* 加载基址 */
    .text : {
        *(.text._start)       /* 入口段排最前 */
        *(.text .text.*)
    }
}
image = 0x100000;
SECTIONS {
 . = image + 0x31000;
 .adapter : { *(.text*) *(.rodata*) }
 /DISCARD/ : { *(.comment*) *(.note*) *(.eh_frame*) }
}

/* Reserve application SRAM outside the SDK's zeroed BSS and its DFX preserve area. */
SECTIONS
{
    .bearpi_boot (NOLOAD) : ALIGN(4) { KEEP(*(.bearpi_boot)) }
    ASSERT(SIZEOF(.bearpi_boot) == 8, "Missing or unexpected BearPi boot record")
    ASSERT(ADDR(.bearpi_boot) >= __bss_end__ && ADDR(.bearpi_boot) + 8 <= g_system_stack_begin,
           "BearPi boot record outside the BSS-to-stack interval")
}
INSERT AFTER .bss;

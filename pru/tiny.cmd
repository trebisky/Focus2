MEMORY
{
    PAGE 0:
      PRU_IMEM      : org = 0x00000000 len = 0x00002000  /* 8KB Instruction RAM */
    PAGE 1:
      PRU_DMEM_0    : org = 0x00000000 len = 0x00002000  /* 8KB Data RAM 0 */
}

SECTIONS
{
    .text:_start    > PRU_IMEM, PAGE 0
    .text           > PRU_IMEM, PAGE 0
    .resource_table > PRU_DMEM_0, PAGE 1
    .data           > PRU_DMEM_0, PAGE 1
    .bss            > PRU_DMEM_0, PAGE 1
}

; *****************************************************************************
; Incrementally build up the focus controller, testing as we go.
; Tom Trebisky  12-26-2026
;
; OCP is "open core protocol" - a central interconnect in the am3358
; Fooling with the OCP master port allows the PRU to read/write
;  main system memory and/or peripherals via the main L3 bus
; The SYSCFG register is at offset 4 in PRUCFG
;  bit 4 is the "standby" bit, which must be zero for access
;
; This is all controlled by values in the pru DRAM
; - offset 0 is "command"
; - offset 4 is "count"
; - offset  8 is hi_delay (2500 typical)
; - offset 12 is lo_delay (250000 typical)
; - offset 16 is status we write
; - offset 20 is current count (for count command)
;      This counts down to zero
;
; command values are:
; - 0 is idle or halt
; - 1 is emit "count" pulses
; - anything else is emit endless pulses
; ****************************************************************************

	.asg "C4", CONST_PRUCFG
	.asg "C24", CONST_PRUDRAM

	.asg "0x44e07000", GPIO0
    .asg "0x4804c000", GPIO1
    .asg "0x481ac000", GPIO2
    .asg "0x481ae000", GPIO3

	; See page 4640-4666 in the reference manual
    .asg "0x138", GPIO_DATAIN
    .asg "0x190", GPIO_CLEARDATAOUT
    .asg "0x194", GPIO_SETDATAOUT

	; Here are the settings to send pulses
	; to a motor via P8_11
    .asg "GPIO1", GPIO
    .asg "13", PIN

	.global _start
	.sect ".text:_start"

_start:

    ; Enable OCP master port
    ;  - this is needed to access external/shared memory
    lbco &r0, CONST_PRUCFG, 4, 4
    clr r0, r0, 4  ; clear SYSCFG[STANDBY_INIT] to enable
    sbco &r0, CONST_PRUCFG, 4, 4

	; clear r10
	xor r10, r10, r10
    sbco &r10, CONST_PRUDRAM, 0, 4		; idle
    sbco &r10, CONST_PRUDRAM, 16, 4
    sbco &r10, CONST_PRUDRAM, 20, 4
    sbco &r10, CONST_PRUDRAM, 24, 4
    sbco &r10, CONST_PRUDRAM, 28, 4

    ldi32 r11, 0xbeef0000
    sbco &r11, CONST_PRUDRAM, 16, 4

   .eval GPIO + GPIO_SETDATAOUT, SET_REG
    ldi32 r3, SET_REG
    .eval GPIO + GPIO_CLEARDATAOUT, CLR_REG
    ldi32 r4, CLR_REG

    ldi32 r2, 1<<PIN

	; hi_delay of 2500 gives a 25 us pulse
	; lo_delay of 250000 gives 396 Hz (~400 Hz)
	; ldi32 r5, 2500		; hi delay
	; ldi32 r7, 250000;	; lo delay

; Loop waiting for non-zero command
_loop:
    ; sbco &r10, CONST_PRUDRAM, 24, 4
	; add  r10, r10, 1

    lbco &r10, CONST_PRUDRAM, 0, 4	; get command
	qbne  delays, r10, 0
    ldi32 r11, 0xbeef0000			; idle status
    sbco &r11, CONST_PRUDRAM, 16, 4
	jmp _loop

; Command is non-zero, fetch delays
delays:
    lbco &r5, CONST_PRUDRAM, 8, 4	; hi delay
    lbco &r7, CONST_PRUDRAM, 12, 4	; lo delay

; Handle "count" (cmd == 1 )
count:
	qbne  run, r10, 1
    ldi32 r11, 0xbeef0001			; busy (count) status
    sbco &r11, CONST_PRUDRAM, 16, 4

    lbco &r12, CONST_PRUDRAM, 4, 4	; get count

    ldi32 r10, 0xbeefbeef
    sbco &r10, CONST_PRUDRAM, 24, 4	; Debug

    sbco &r12, CONST_PRUDRAM, 28, 4	; Debug

cloop:
	qbne more, r12, 0				; count done ?
    ldi32 r10, 0xbaba0001
    sbco &r10, CONST_PRUDRAM, 24, 4	; Debug
	xor r10, r10, r10
    sbco &r10, CONST_PRUDRAM, 0, 4	; clear out command
    sbco &r12, CONST_PRUDRAM, 20, 4	; be tidy, make this zero
	jmp _loop
more:
    ldi32 r10, 0xbaba0002
    sbco &r10, CONST_PRUDRAM, 24, 4	; Debug
    sbco &r10, CONST_PRUDRAM, 28, 4	; Debug
    lbco &r10, CONST_PRUDRAM, 0, 4	; check command
	qbne _loop, r10, 1				; halt requested

    sbco &r12, CONST_PRUDRAM, 20, 4	; post count

    ; call pulse
    jal r29.w2, pulse

	sub r12, r12, 1
	jmp cloop

; Handle "run" (cmd == 2 or anything )
run:
    ldi32 r11, 0xbeef0002			; busy (run) status
    sbco &r11, CONST_PRUDRAM, 16, 4

    ; call pulse
    jal r29.w2, pulse

	jmp _loop

; ================================================

; Subroutine to send one pulse
;
; Commenting out the delay loop, I get pulses
; too narrow to measure with a 100 Mhz scope.
;  (using the Tektronix 7603 in 2013)
;  I see them, but their shape is distorted
;    by the probe and scope bandwidth

pulse:
    sbbo &r2, r3, 0, 4   ; set bit high

    ; Delay keeping pin high
    mov r0, r5
DEL1:
    sub r0, r0, 1
    qbne DEL1, r0, 0

    sbbo &r2, r4, 0, 4   ; set bit low

    ; Delay keeping pin low
    mov r0, r7
DEL2:
    sub r0, r0, 1
    qbne DEL2, r0, 0

    ; ret
    jmp r29.w2

; THE END

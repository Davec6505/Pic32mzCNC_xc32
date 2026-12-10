	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "main.c"
	.section	.text.coretimer_clk,"ax",@progbits
	.align	2
	.globl	coretimer_clk
.LVL0 = .
.LFB12 = .
	.loc 1 27 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	coretimer_clk
	.type	coretimer_clk, @function
coretimer_clk:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 28 5 view .LVU1
	.loc 1 29 5 view .LVU2
	.loc 1 30 5 view .LVU3
	.loc 1 30 15 is_stmt 0 view .LVU4
	lw	$2,%gp_rel(global_clk)($28)
	lui	$3,%hi(count.1)
	.loc 1 30 22 view .LVU5
	addiu	$2,$2,1
	lui	$7,%hi(m10_count.0)
	sw	$2,%gp_rel(global_clk)($28)
	.loc 1 33 5 is_stmt 1 view .LVU6
.LBB2 = .
	.loc 1 33 10 view .LVU7
.LVL1 = .
	.loc 1 33 23 view .LVU8
	addiu	$3,$3,%lo(count.1)
	addiu	$7,$7,%lo(m10_count.0)
	.loc 1 33 14 is_stmt 0 view .LVU9
	move	$4,$0
.LVL2 = .
	.loc 1 38 37 view .LVU10
	li	$9,1			# 0x1
	.loc 1 33 23 view .LVU11
	li	$8,8			# 0x8
.LVL3 = .
.L3:
	.loc 1 34 7 is_stmt 1 view .LVU12
	.loc 1 37 14 view .LVU13
	.loc 1 33 29 view .LVU14
	.loc 1 34 15 is_stmt 0 view .LVU15
	lw	$2,0($3)
	.loc 1 36 11 view .LVU16
	lw	$5,0($7)
	.loc 1 34 15 view .LVU17
	addiu	$2,$2,1
	.loc 1 36 11 view .LVU18
	sltu	$5,$2,$5
	.loc 1 38 37 view .LVU19
	sll	$6,$9,$4
	.loc 1 34 15 view .LVU20
	sw	$2,0($3)
.LVL4 = .
	.loc 1 33 23 is_stmt 1 view .LVU21
	.loc 1 36 9 view .LVU22
	.loc 1 36 11 is_stmt 0 view .LVU23
	bne	$5,$0,.L2
	addiu	$4,$4,1

	.loc 1 38 23 view .LVU24
	lbu	$2,%gp_rel(global_clk+4)($28)
	.loc 1 37 23 view .LVU25
	sw	$0,0($3)
	.loc 1 38 13 is_stmt 1 view .LVU26
	.loc 1 38 32 is_stmt 0 view .LVU27
	xor	$6,$6,$2
	andi	$6,$6,0x00ff
	sb	$6,%gp_rel(global_clk+4)($28)
.L2:
	.loc 1 33 23 view .LVU28
	addiu	$3,$3,4
	bne	$4,$8,.L3
	addiu	$7,$7,4

.LBE2 = .
	.loc 1 42 1 view .LVU29
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	coretimer_clk
.LFE12:
	.size	coretimer_clk, .-coretimer_clk
	.section	.rodata.main.str1.4,"aMS",@progbits,1
	.align	2
.LC0:
	.ascii	"CoreTimer ticks counted in 1s: %uL\015\012\000"
	.section	.text.main,"ax",@progbits
	.align	2
	.globl	main
.LFB13 = .
	.loc 1 48 16 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	main
	.type	main, @function
main:
	.frame	$sp,32,$31		# vars= 0, regs= 4/0, args= 16, gp= 0
	.mask	0x80070000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 50 4 view .LVU31
.LVL5 = .
	.loc 1 51 5 view .LVU32
	.loc 1 53 5 view .LVU33
	.loc 1 48 16 is_stmt 0 view .LVU34
	addiu	$sp,$sp,-32
.LCFI0 = .
	sw	$31,28($sp)
	sw	$16,16($sp)
	sw	$18,24($sp)
.LCFI1 = .
	.loc 1 53 5 view .LVU35
	jal	Config
.LVL6 = .
	sw	$17,20($sp)

	.loc 1 55 4 is_stmt 1 view .LVU36
	lui	$4,%hi(coretimer_clk)
	move	$5,$0
	jal	CORETIMER_CallbackSet
.LVL7 = .
	addiu	$4,$4,%lo(coretimer_clk)

	.loc 1 56 5 view .LVU37
	jal	CORETIMER_Start
.LVL8 = .
	lui	$16,%hi(msg)

	.loc 1 59 5 view .LVU38
	jal	CORETIMER_DelayMs
.LVL9 = .
	li	$4,100			# 0x64

	.loc 1 60 5 view .LVU39
	jal	TMR1_Start
	nop

.LVL10 = .
	.loc 1 62 5 view .LVU40
	jal	CORETIMER_DelayMs
.LVL11 = .
	li	$4,1000			# 0x3e8

	.loc 1 64 4 view .LVU41
	.loc 1 64 37 is_stmt 0 view .LVU42
	jal	strlen
.LVL12 = .
	addiu	$4,$16,%lo(msg)

	.loc 1 64 4 view .LVU43
	andi	$5,$2,0xffff
	jal	UART4_Write
.LVL13 = .
	addiu	$4,$16,%lo(msg)

	.loc 1 66 4 is_stmt 1 view .LVU44
	jal	CORETIMER_DelayMs
.LVL14 = .
	li	$4,1000			# 0x3e8

	.loc 1 68 4 view .LVU45
	.loc 1 68 20 is_stmt 0 view .LVU46
	mfc0	$17,$9,0
.LVL15 = .
	.loc 1 69 1 is_stmt 1 view .LVU47
	jal	CORETIMER_DelayMs
.LVL16 = .
	li	$4,1000			# 0x3e8

	.loc 1 70 1 view .LVU48
	.loc 1 70 15 is_stmt 0 view .LVU49
	mfc0	$6,$9,0
.LVL17 = .
	.loc 1 71 1 is_stmt 1 view .LVU50
	lui	$5,%hi(.LC0)
	subu	$6,$6,$17
.LVL18 = .
	.loc 1 71 1 is_stmt 0 view .LVU51
	addiu	$5,$5,%lo(.LC0)
	jal	sprintf
.LVL19 = .
	addiu	$4,$16,%lo(msg)

	.loc 1 72 1 is_stmt 1 view .LVU52
	.loc 1 72 34 is_stmt 0 view .LVU53
	jal	strlen
.LVL20 = .
	addiu	$4,$16,%lo(msg)

	.loc 1 72 1 view .LVU54
	andi	$5,$2,0xffff
	jal	UART4_Write
.LVL21 = .
	addiu	$4,$16,%lo(msg)

	.loc 1 51 13 view .LVU55
	move	$18,$0
	.loc 1 50 9 view .LVU56
	move	$16,$0
.LVL22 = .
	.loc 1 50 9 view .LVU57
	b	.L7
	lui	$17,%hi(PORTA)

.LVL23 = .
.L22:
	.loc 1 76 43 view .LVU58
	lw	$2,%lo(PORTA)($17)
	andi	$2,$2,0x80
	.loc 1 76 40 view .LVU59
	bne	$2,$0,.L8
	li	$2,128			# 0x80

	.loc 1 77 13 is_stmt 1 view .LVU60
	.loc 1 77 22 is_stmt 0 view .LVU61
	sw	$2,%lo(LATASET)($17)
.L9:
	.loc 1 85 7 is_stmt 1 view .LVU62
	.loc 1 85 11 is_stmt 0 view .LVU63
	jal	UART4_RX_ErrorsGet
	nop

.LVL24 = .
	.loc 1 85 10 view .LVU64
	beq	$2,$0,.L24
	li	$2,64			# 0x40

	.loc 1 86 9 is_stmt 1 view .LVU65
.L25:
	.loc 1 86 18 is_stmt 0 view .LVU66
	sw	$2,%lo(LATASET)($17)
	.loc 1 91 7 is_stmt 1 view .LVU67
	.loc 1 91 10 is_stmt 0 view .LVU68
	beq	$16,$0,.L21
	nop

.LVL25 = .
.L12:
	.loc 1 98 27 view .LVU69
	jal	UART4_TryWriteByte
.LVL26 = .
	move	$4,$18

	.loc 1 98 24 view .LVU70
	xori	$16,$2,0x1
	andi	$16,$16,0x00ff
.L7:
.LVL27 = .
	.loc 1 74 5 is_stmt 1 view .LVU71
	.loc 1 76 9 view .LVU72
	.loc 1 76 22 is_stmt 0 view .LVU73
	lbu	$2,%gp_rel(global_clk+4)($28)
	.loc 1 76 11 view .LVU74
	andi	$2,$2,0x4
	bne	$2,$0,.L22
	nop

.L8:
	.loc 1 79 14 is_stmt 1 view .LVU75
	.loc 1 79 29 is_stmt 0 view .LVU76
	lbu	$2,%gp_rel(global_clk+4)($28)
	.loc 1 79 16 view .LVU77
	andi	$2,$2,0x4
	bne	$2,$0,.L9
	nop

	.loc 1 79 48 view .LVU78
	lw	$2,%lo(PORTA)($17)
	andi	$2,$2,0x80
	beq	$2,$0,.L9
	li	$2,128			# 0x80

	.loc 1 80 13 is_stmt 1 view .LVU79
	.loc 1 80 22 is_stmt 0 view .LVU80
	sw	$2,%lo(LATACLR)($17)
	.loc 1 85 7 is_stmt 1 view .LVU81
	.loc 1 85 11 is_stmt 0 view .LVU82
	jal	UART4_RX_ErrorsGet
	nop

.LVL28 = .
	.loc 1 85 10 view .LVU83
	bne	$2,$0,.L25
	li	$2,64			# 0x40

	.loc 1 88 9 is_stmt 1 view .LVU84
.L24:
	.loc 1 88 18 is_stmt 0 view .LVU85
	sw	$2,%lo(LATACLR)($17)
	.loc 1 91 7 is_stmt 1 view .LVU86
	.loc 1 91 10 is_stmt 0 view .LVU87
	bne	$16,$0,.L12
	nop

.L21:
.LBB3 = .
	.loc 1 92 9 is_stmt 1 view .LVU88
	.loc 1 92 24 is_stmt 0 view .LVU89
	jal	UART4_ReadByte
	nop

.LVL29 = .
	.loc 1 93 9 is_stmt 1 view .LVU90
	.loc 1 93 12 is_stmt 0 view .LVU91
	bltz	$2,.L7
	nop

	.loc 1 94 11 is_stmt 1 view .LVU92
.LVL30 = .
	.loc 1 95 11 view .LVU93
	.loc 1 95 11 is_stmt 0 view .LVU94
.LBE3 = .
	.loc 1 98 7 is_stmt 1 view .LVU95
	.loc 1 94 21 is_stmt 0 view .LVU96
	b	.L12
	andi	$18,$2,0x00ff

	.set	macro
	.set	reorder
	.end	main
.LFE13:
	.size	main, .-main
	.section	.rodata.m10_count.0,"a"
	.align	2
	.type	m10_count.0, @object
	.size	m10_count.0, 32
m10_count.0:
	.word	1
	.word	10
	.word	25
	.word	50
	.word	100
	.word	200
	.word	250
	.word	500
	.section	.bss.count.1,"aw",@nobits
	.align	2
	.type	count.1, @object
	.size	count.1, 32
count.1:
	.space	32
	.globl	msg
	.section	.data.msg,"aw"
	.align	2
	.type	msg, @object
	.size	msg, 100
msg:
	.ascii	"GRBL Ready\015\012\000"
	.space	87
	.globl	global_clk
	.section	.sbss.global_clk,"aw",@nobits
	.align	2
	.type	global_clk, @object
	.size	global_clk, 8
global_clk:
	.space	8
	.section	.debug_frame,"",@progbits
.Lframe0:
	.4byte	.LECIE0-.LSCIE0
.LSCIE0:
	.4byte	0xffffffff
	.byte	0x1
	.ascii	"\000"
	.uleb128 0x1
	.sleb128 -4
	.byte	0x1f
	.byte	0xc
	.uleb128 0x1d
	.uleb128 0
	.align	2
.LECIE0:
.LSFDE0:
	.4byte	.LEFDE0-.LASFDE0
.LASFDE0:
	.4byte	.Lframe0
	.4byte	.LFB12
	.4byte	.LFE12-.LFB12
	.align	2
.LEFDE0:
.LSFDE2:
	.4byte	.LEFDE2-.LASFDE2
.LASFDE2:
	.4byte	.Lframe0
	.4byte	.LFB13
	.4byte	.LFE13-.LFB13
	.byte	0x4
	.4byte	.LCFI0-.LFB13
	.byte	0xe
	.uleb128 0x20
	.byte	0x4
	.4byte	.LCFI1-.LCFI0
	.byte	0x9f
	.uleb128 0x1
	.byte	0x90
	.uleb128 0x4
	.byte	0x92
	.uleb128 0x2
	.byte	0x91
	.uleb128 0x3
	.align	2
.LEFDE2:
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 3 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 4 "../incs/globals.h"
	.file 5 "../incs/peripheral/plib_coretimer.h"
	.file 6 "../incs/peripheral/uart4.h"
	.file 7 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/stdio.h"
	.file 8 "C:/Program Files/Microchip/xc32/v5.10/lib/gcc/pic32m/13.2.1/include/pic32m_builtins.h"
	.file 9 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/string.h"
	.file 10 "../incs/peripheral/tmr1.h"
	.file 11 "../incs/initialize.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x526
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF46
	.byte	0xc
	.4byte	.LASF47
	.4byte	.LASF48
	.4byte	.Ldebug_ranges0+0
	.4byte	0
	.4byte	0
	.4byte	.Ldebug_line0
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.4byte	.LASF0
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF1
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF2
	.uleb128 0x3
	.4byte	.LASF4
	.byte	0x2
	.byte	0x7e
	.byte	0x16
	.4byte	0x30
	.uleb128 0x4
	.byte	0x4
	.byte	0x5
	.ascii	"int\000"
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF3
	.uleb128 0x3
	.4byte	.LASF5
	.byte	0x2
	.byte	0xc7
	.byte	0x13
	.4byte	0x64
	.uleb128 0x2
	.byte	0x2
	.byte	0x5
	.4byte	.LASF6
	.uleb128 0x2
	.byte	0x8
	.byte	0x5
	.4byte	.LASF7
	.uleb128 0x3
	.4byte	.LASF8
	.byte	0x2
	.byte	0xff
	.byte	0x17
	.4byte	0x88
	.uleb128 0x5
	.4byte	0x72
	.uleb128 0x6
	.4byte	0x72
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.4byte	.LASF9
	.uleb128 0x7
	.4byte	.LASF10
	.byte	0x2
	.2byte	0x10d
	.byte	0x1c
	.4byte	0x9c
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.4byte	.LASF11
	.uleb128 0x7
	.4byte	.LASF12
	.byte	0x2
	.2byte	0x11b
	.byte	0x16
	.4byte	0x30
	.uleb128 0x5
	.4byte	0xa3
	.uleb128 0x6
	.4byte	0xa3
	.uleb128 0x8
	.4byte	.LASF13
	.byte	0x3
	.2byte	0x2c41
	.byte	0x1a
	.4byte	0xb0
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF14
	.byte	0x3
	.2byte	0x2c73
	.byte	0x1a
	.4byte	0xb0
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF15
	.byte	0x3
	.2byte	0x2c74
	.byte	0x1a
	.4byte	0xb0
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF16
	.uleb128 0x3
	.4byte	.LASF17
	.byte	0x2
	.byte	0x70
	.byte	0x16
	.4byte	0x30
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF18
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF19
	.uleb128 0x6
	.4byte	0x104
	.uleb128 0x9
	.byte	0x8
	.byte	0x4
	.byte	0x42
	.byte	0x9
	.4byte	0x138
	.uleb128 0xa
	.4byte	.LASF20
	.byte	0x4
	.byte	0x43
	.byte	0x17
	.4byte	0xb0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF21
	.byte	0x4
	.byte	0x44
	.byte	0x16
	.4byte	0x7e
	.byte	0x2
	.byte	0x23
	.uleb128 0x4
	.byte	0
	.uleb128 0xb
	.ascii	"clk\000"
	.byte	0x4
	.byte	0x45
	.byte	0x3
	.4byte	0x110
	.uleb128 0xc
	.4byte	.LASF24
	.byte	0x4
	.byte	0x46
	.byte	0xc
	.4byte	0x138
	.byte	0x1
	.byte	0x1
	.uleb128 0x3
	.4byte	.LASF22
	.byte	0x5
	.byte	0x23
	.byte	0x10
	.4byte	0x15e
	.uleb128 0xd
	.byte	0x4
	.4byte	0x164
	.uleb128 0xe
	.byte	0x1
	.4byte	0x175
	.uleb128 0xf
	.4byte	0xa3
	.uleb128 0xf
	.4byte	0x3e
	.byte	0
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF23
	.uleb128 0x10
	.4byte	0x144
	.byte	0x1
	.byte	0x19
	.byte	0x6
	.byte	0x5
	.byte	0x3
	.4byte	global_clk
	.uleb128 0x11
	.4byte	0x104
	.4byte	0x19a
	.uleb128 0x12
	.4byte	0x30
	.byte	0x63
	.byte	0
	.uleb128 0x13
	.ascii	"msg\000"
	.byte	0x1
	.byte	0x2e
	.byte	0x7
	.4byte	0x18a
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.uleb128 0x14
	.byte	0x1
	.4byte	.LASF28
	.byte	0x6
	.byte	0x48
	.byte	0x5
	.byte	0x1
	.4byte	0x1c6
	.byte	0x1
	.4byte	0x1c6
	.uleb128 0xf
	.4byte	0x72
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x2
	.4byte	.LASF25
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF26
	.byte	0x6
	.byte	0x59
	.byte	0x9
	.byte	0x1
	.4byte	0x58
	.byte	0x1
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF27
	.byte	0x6
	.byte	0x64
	.byte	0x9
	.byte	0x1
	.4byte	0x72
	.byte	0x1
	.uleb128 0x14
	.byte	0x1
	.4byte	.LASF29
	.byte	0x7
	.byte	0x65
	.byte	0x5
	.byte	0x1
	.4byte	0x4a
	.byte	0x1
	.4byte	0x20a
	.uleb128 0xf
	.4byte	0x20a
	.uleb128 0xf
	.4byte	0x210
	.uleb128 0x16
	.byte	0
	.uleb128 0xd
	.byte	0x4
	.4byte	0x104
	.uleb128 0xd
	.byte	0x4
	.4byte	0x10b
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF30
	.byte	0x8
	.2byte	0x14d
	.byte	0xa
	.byte	0x1
	.4byte	0xa3
	.byte	0x1
	.4byte	0x235
	.uleb128 0xf
	.4byte	0xa3
	.uleb128 0xf
	.4byte	0xa3
	.byte	0
	.uleb128 0x18
	.byte	0x1
	.4byte	.LASF32
	.byte	0x6
	.byte	0x46
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.4byte	0x24f
	.uleb128 0xf
	.4byte	0x24f
	.uleb128 0xf
	.4byte	0x8f
	.byte	0
	.uleb128 0xd
	.byte	0x4
	.4byte	0x83
	.uleb128 0x14
	.byte	0x1
	.4byte	.LASF31
	.byte	0x9
	.byte	0x31
	.byte	0x8
	.byte	0x1
	.4byte	0xf1
	.byte	0x1
	.4byte	0x26e
	.uleb128 0xf
	.4byte	0x210
	.byte	0
	.uleb128 0x19
	.byte	0x1
	.4byte	.LASF34
	.byte	0xa
	.byte	0x33
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x18
	.byte	0x1
	.4byte	.LASF33
	.byte	0x5
	.byte	0x32
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.4byte	0x28e
	.uleb128 0xf
	.4byte	0xa3
	.byte	0
	.uleb128 0x19
	.byte	0x1
	.4byte	.LASF35
	.byte	0x5
	.byte	0x2e
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x18
	.byte	0x1
	.4byte	.LASF36
	.byte	0x5
	.byte	0x2c
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.4byte	0x2b3
	.uleb128 0xf
	.4byte	0x152
	.uleb128 0xf
	.4byte	0x3e
	.byte	0
	.uleb128 0x19
	.byte	0x1
	.4byte	.LASF37
	.byte	0xb
	.byte	0x15
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x1a
	.byte	0x1
	.4byte	.LASF49
	.byte	0x1
	.byte	0x30
	.byte	0x5
	.byte	0x1
	.4byte	0x4a
	.4byte	.LFB13
	.4byte	.LFE13
	.4byte	.LLST3
	.byte	0x1
	.4byte	0x485
	.uleb128 0x1b
	.4byte	.LASF38
	.byte	0x1
	.byte	0x32
	.byte	0x9
	.4byte	0x1c6
	.4byte	.LLST4
	.4byte	.LVUS4
	.uleb128 0x1b
	.4byte	.LASF39
	.byte	0x1
	.byte	0x33
	.byte	0xd
	.4byte	0x72
	.4byte	.LLST5
	.4byte	.LVUS5
	.uleb128 0x1b
	.4byte	.LASF40
	.byte	0x1
	.byte	0x44
	.byte	0xd
	.4byte	0xa3
	.4byte	.LLST6
	.4byte	.LVUS6
	.uleb128 0x1c
	.ascii	"end\000"
	.byte	0x1
	.byte	0x46
	.byte	0xa
	.4byte	0xa3
	.4byte	.LLST7
	.4byte	.LVUS7
	.uleb128 0x1d
	.4byte	.LBB3
	.4byte	.LBE3
	.4byte	0x358
	.uleb128 0x1b
	.4byte	.LASF41
	.byte	0x1
	.byte	0x5c
	.byte	0x11
	.4byte	0x58
	.4byte	.LLST8
	.4byte	.LVUS8
	.uleb128 0x1e
	.4byte	.LVL29
	.4byte	0x1cd
	.byte	0
	.uleb128 0x1e
	.4byte	.LVL6
	.4byte	0x2b3
	.uleb128 0x1f
	.4byte	.LVL7
	.4byte	0x299
	.4byte	0x37d
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	coretimer_clk
	.uleb128 0x20
	.byte	0x1
	.byte	0x55
	.byte	0x1
	.byte	0x30
	.byte	0
	.uleb128 0x1e
	.4byte	.LVL8
	.4byte	0x28e
	.uleb128 0x1f
	.4byte	.LVL9
	.4byte	0x279
	.4byte	0x39a
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x2
	.byte	0x8
	.byte	0x64
	.byte	0
	.uleb128 0x1e
	.4byte	.LVL10
	.4byte	0x26e
	.uleb128 0x1f
	.4byte	.LVL11
	.4byte	0x279
	.4byte	0x3b8
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.2byte	0x3e8
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL12
	.4byte	0x255
	.4byte	0x3cf
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL13
	.4byte	0x235
	.4byte	0x3e6
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL14
	.4byte	0x279
	.4byte	0x3fb
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.2byte	0x3e8
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL16
	.4byte	0x279
	.4byte	0x410
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x3
	.byte	0xa
	.2byte	0x3e8
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL19
	.4byte	0x1eb
	.4byte	0x430
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.uleb128 0x20
	.byte	0x1
	.byte	0x55
	.byte	0x5
	.byte	0x3
	.4byte	.LC0
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL20
	.4byte	0x255
	.4byte	0x447
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.byte	0
	.uleb128 0x1f
	.4byte	.LVL21
	.4byte	0x235
	.4byte	0x45e
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x5
	.byte	0x3
	.4byte	msg
	.byte	0
	.uleb128 0x1e
	.4byte	.LVL24
	.4byte	0x1dc
	.uleb128 0x1f
	.4byte	.LVL26
	.4byte	0x1ad
	.4byte	0x47b
	.uleb128 0x20
	.byte	0x1
	.byte	0x54
	.byte	0x2
	.byte	0x82
	.sleb128 0
	.byte	0
	.uleb128 0x1e
	.4byte	.LVL28
	.4byte	0x1dc
	.byte	0
	.uleb128 0x21
	.byte	0x1
	.4byte	.LASF50
	.byte	0x1
	.byte	0x1a
	.byte	0x6
	.byte	0x1
	.4byte	.LFB12
	.4byte	.LFE12
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x508
	.uleb128 0x22
	.4byte	.LASF42
	.byte	0x1
	.byte	0x1a
	.byte	0x1d
	.4byte	0xa3
	.4byte	.LLST0
	.4byte	.LVUS0
	.uleb128 0x22
	.4byte	.LASF43
	.byte	0x1
	.byte	0x1a
	.byte	0x2f
	.4byte	0x3e
	.4byte	.LLST1
	.4byte	.LVUS1
	.uleb128 0x23
	.4byte	.LASF44
	.byte	0x1
	.byte	0x1c
	.byte	0x1b
	.4byte	0x518
	.byte	0x5
	.byte	0x3
	.4byte	m10_count.0
	.uleb128 0x23
	.4byte	.LASF45
	.byte	0x1
	.byte	0x1d
	.byte	0x15
	.4byte	0x51d
	.byte	0x5
	.byte	0x3
	.4byte	count.1
	.uleb128 0x24
	.4byte	.LBB2
	.4byte	.LBE2
	.uleb128 0x1c
	.ascii	"i\000"
	.byte	0x1
	.byte	0x21
	.byte	0xe
	.4byte	0x4a
	.4byte	.LLST2
	.4byte	.LVUS2
	.byte	0
	.byte	0
	.uleb128 0x11
	.4byte	0xb5
	.4byte	0x518
	.uleb128 0x12
	.4byte	0x30
	.byte	0x7
	.byte	0
	.uleb128 0x6
	.4byte	0x508
	.uleb128 0x25
	.4byte	0xa3
	.uleb128 0x12
	.4byte	0x30
	.byte	0x7
	.byte	0
	.byte	0
	.section	.debug_abbrev,"",@progbits
.Ldebug_abbrev0:
	.uleb128 0x1
	.uleb128 0x11
	.byte	0x1
	.uleb128 0x25
	.uleb128 0xe
	.uleb128 0x13
	.uleb128 0xb
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x1b
	.uleb128 0xe
	.uleb128 0x55
	.uleb128 0x6
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x52
	.uleb128 0x1
	.uleb128 0x10
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x2
	.uleb128 0x24
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3e
	.uleb128 0xb
	.uleb128 0x3
	.uleb128 0xe
	.byte	0
	.byte	0
	.uleb128 0x3
	.uleb128 0x16
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x4
	.uleb128 0x24
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3e
	.uleb128 0xb
	.uleb128 0x3
	.uleb128 0x8
	.byte	0
	.byte	0
	.uleb128 0x5
	.uleb128 0x35
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x6
	.uleb128 0x26
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x7
	.uleb128 0x16
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x8
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x88
	.uleb128 0xb
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x9
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xa
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x38
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0xb
	.uleb128 0x16
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xc
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0xd
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xe
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x10
	.uleb128 0x34
	.byte	0
	.uleb128 0x47
	.uleb128 0x13
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x13
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x14
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3c
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x15
	.uleb128 0x2e
	.byte	0
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x16
	.uleb128 0x18
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0x17
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x3c
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x18
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x19
	.uleb128 0x2e
	.byte	0
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0x6
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1b
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1c
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1d
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1e
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1f
	.uleb128 0x4109
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x20
	.uleb128 0x410a
	.byte	0
	.uleb128 0x2
	.uleb128 0xa
	.uleb128 0x2111
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x21
	.uleb128 0x2e
	.byte	0x1
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x22
	.uleb128 0x5
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x23
	.uleb128 0x34
	.byte	0
	.uleb128 0x3
	.uleb128 0xe
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0xb
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x24
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.byte	0
	.byte	0
	.uleb128 0x25
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.byte	0
	.section	.debug_loc,"",@progbits
.Ldebug_loc0:
.LLST3:
	.4byte	.LFB13
	.4byte	.LCFI0
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI0
	.4byte	.LFE13
	.2byte	0x2
	.byte	0x8d
	.sleb128 32
	.4byte	0
	.4byte	0
.LVUS4:
	.uleb128 .LVU32
	.uleb128 .LVU58
	.uleb128 .LVU58
	.uleb128 .LVU69
	.uleb128 .LVU71
	.uleb128 .LVU94
	.uleb128 .LVU94
	.uleb128 0
.LLST4:
	.4byte	.LVL5
	.4byte	.LVL23
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL23
	.4byte	.LVL25
	.2byte	0x1
	.byte	0x60
	.4byte	.LVL27
	.4byte	.LVL30
	.2byte	0x1
	.byte	0x60
	.4byte	.LVL30
	.4byte	.LFE13
	.2byte	0x2
	.byte	0x31
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS5:
	.uleb128 .LVU33
	.uleb128 .LVU58
	.uleb128 .LVU58
	.uleb128 .LVU69
	.uleb128 .LVU71
	.uleb128 0
.LLST5:
	.4byte	.LVL5
	.4byte	.LVL23
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL23
	.4byte	.LVL25
	.2byte	0x1
	.byte	0x62
	.4byte	.LVL27
	.4byte	.LFE13
	.2byte	0x1
	.byte	0x62
	.4byte	0
	.4byte	0
.LVUS6:
	.uleb128 .LVU47
	.uleb128 .LVU57
.LLST6:
	.4byte	.LVL15
	.4byte	.LVL22
	.2byte	0x1
	.byte	0x61
	.4byte	0
	.4byte	0
.LVUS7:
	.uleb128 .LVU50
	.uleb128 .LVU51
.LLST7:
	.4byte	.LVL17
	.4byte	.LVL18
	.2byte	0x1
	.byte	0x56
	.4byte	0
	.4byte	0
.LVUS8:
	.uleb128 .LVU90
	.uleb128 0
.LLST8:
	.4byte	.LVL29
	.4byte	.LFE13
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS0:
	.uleb128 0
	.uleb128 .LVU10
	.uleb128 .LVU10
	.uleb128 0
.LLST0:
	.4byte	.LVL0
	.4byte	.LVL2
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL2
	.4byte	.LFE12
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS1:
	.uleb128 0
	.uleb128 .LVU12
	.uleb128 .LVU12
	.uleb128 0
.LLST1:
	.4byte	.LVL0
	.4byte	.LVL3
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL3
	.4byte	.LFE12
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x5
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS2:
	.uleb128 .LVU8
	.uleb128 .LVU12
	.uleb128 .LVU12
	.uleb128 0
.LLST2:
	.4byte	.LVL1
	.4byte	.LVL3
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL3
	.4byte	.LFE12
	.2byte	0x1
	.byte	0x54
	.4byte	0
	.4byte	0
	.section	.debug_aranges,"",@progbits
	.4byte	0x24
	.2byte	0x2
	.4byte	.Ldebug_info0
	.byte	0x4
	.byte	0
	.2byte	0
	.2byte	0
	.4byte	.LFB12
	.4byte	.LFE12-.LFB12
	.4byte	.LFB13
	.4byte	.LFE13-.LFB13
	.4byte	0
	.4byte	0
	.section	.debug_ranges,"",@progbits
.Ldebug_ranges0:
	.4byte	.LFB12
	.4byte	.LFE12
	.4byte	.LFB13
	.4byte	.LFE13
	.4byte	0
	.4byte	0
	.section	.debug_line,"",@progbits
.Ldebug_line0:
	.section	.debug_str,"MS",@progbits,1
.LASF24:
	.ascii	"global_clk\000"
.LASF17:
	.ascii	"size_t\000"
.LASF34:
	.ascii	"TMR1_Start\000"
.LASF45:
	.ascii	"count\000"
.LASF40:
	.ascii	"start\000"
.LASF38:
	.ascii	"echo_pending\000"
.LASF2:
	.ascii	"double\000"
.LASF41:
	.ascii	"byte\000"
.LASF42:
	.ascii	"status\000"
.LASF43:
	.ascii	"context\000"
.LASF30:
	.ascii	"__builtin_mfc0\000"
.LASF44:
	.ascii	"m10_count\000"
.LASF39:
	.ascii	"echo_byte\000"
.LASF9:
	.ascii	"unsigned char\000"
.LASF33:
	.ascii	"CORETIMER_DelayMs\000"
.LASF48:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF37:
	.ascii	"Config\000"
.LASF27:
	.ascii	"UART4_RX_ErrorsGet\000"
.LASF11:
	.ascii	"short unsigned int\000"
.LASF4:
	.ascii	"uintptr_t\000"
.LASF22:
	.ascii	"CORETIMER_CALLBACK\000"
.LASF13:
	.ascii	"PORTA\000"
.LASF32:
	.ascii	"UART4_Write\000"
.LASF16:
	.ascii	"long unsigned int\000"
.LASF50:
	.ascii	"coretimer_clk\000"
.LASF49:
	.ascii	"main\000"
.LASF46:
	.ascii	"GNU C17 13.2.1 20231009 -mtune=4kec -membedded-data -fno"
	.ascii	"-asynchronous-unwind-tables -fno-dwarf2-cfi-asm -mconfig"
	.ascii	"-data-dir=C:/Program Files/Microchip/MPLABX/v6.20/packs/"
	.ascii	"Microchip/PIC32MZ-EF_DFP/1.4.168/xc32/32MZ2048EFH100 -mc"
	.ascii	"hp-device-properties=p32mz,mips32r2,micromips,dspr2,fltp"
	.ascii	"t,l1cache,vectoroffsets -mchp-device-numregsets=8 -mchp-"
	.ascii	"device-procid=0x0000036b -msmart-io=0 -mprocessor=32MZ20"
	.ascii	"48EFH100 -mdfp=C:/Program Files/Microchip/MPLABX/v6.20/p"
	.ascii	"acks/Microchip/PIC32MZ-EF_DFP/1.4.168 -mips32r2 -mhard-f"
	.ascii	"loat -mfp64 -mdspr2 -mdsp -mtune=4kec -mabi=32 -msynci -"
	.ascii	"g -gdwarf-2 -O2 -fno-common -ffunction-sections -fdata-s"
	.ascii	"ections -fno-lto\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF19:
	.ascii	"char\000"
.LASF8:
	.ascii	"uint8_t\000"
.LASF29:
	.ascii	"sprintf\000"
.LASF5:
	.ascii	"int16_t\000"
.LASF21:
	.ascii	"m_flags\000"
.LASF31:
	.ascii	"strlen\000"
.LASF23:
	.ascii	"long double\000"
.LASF47:
	.ascii	"main.c\000"
.LASF14:
	.ascii	"LATACLR\000"
.LASF6:
	.ascii	"short int\000"
.LASF10:
	.ascii	"uint16_t\000"
.LASF7:
	.ascii	"long long int\000"
.LASF15:
	.ascii	"LATASET\000"
.LASF12:
	.ascii	"uint32_t\000"
.LASF18:
	.ascii	"long int\000"
.LASF20:
	.ascii	"millis\000"
.LASF35:
	.ascii	"CORETIMER_Start\000"
.LASF3:
	.ascii	"signed char\000"
.LASF36:
	.ascii	"CORETIMER_CallbackSet\000"
.LASF25:
	.ascii	"_Bool\000"
.LASF26:
	.ascii	"UART4_ReadByte\000"
.LASF0:
	.ascii	"long long unsigned int\000"
.LASF28:
	.ascii	"UART4_TryWriteByte\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

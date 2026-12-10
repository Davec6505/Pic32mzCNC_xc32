	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "initialize.c"
	.section	.text.configure_peripheral_clocks,"ax",@progbits
	.align	2
	.globl	configure_peripheral_clocks
.LFB12 = .
	.loc 1 70 40 view -0
	.set	nomips16
	.set	nomicromips
	.ent	configure_peripheral_clocks
	.type	configure_peripheral_clocks, @function
configure_peripheral_clocks:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 72 4 view .LVU1
	.loc 1 73 11 is_stmt 0 view .LVU2
	li	$3,-1432813568			# 0xffffffffaa990000
	.loc 1 72 11 view .LVU3
	lui	$2,%hi(SYSKEY)
	.loc 1 73 11 view .LVU4
	addiu	$3,$3,26197
	.loc 1 72 11 view .LVU5
	sw	$0,%lo(SYSKEY)($2)
	.loc 1 73 4 is_stmt 1 view .LVU6
	.loc 1 73 11 is_stmt 0 view .LVU7
	sw	$3,%lo(SYSKEY)($2)
	.loc 1 74 4 is_stmt 1 view .LVU8
	.loc 1 74 11 is_stmt 0 view .LVU9
	li	$3,1432748032			# 0x55660000
	ori	$3,$3,0x99aa
	sw	$3,%lo(SYSKEY)($2)
	.loc 1 77 5 is_stmt 1 view .LVU10
	.loc 1 77 22 is_stmt 0 view .LVU11
	lhu	$3,%lo(PB1DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,0,7
	sh	$3,%lo(PB1DIV)($2)
	.loc 1 78 5 is_stmt 1 view .LVU12
.L2:
	.loc 1 78 32 view .LVU13
	.loc 1 78 22 is_stmt 0 view .LVU14
	lw	$3,%lo(PB1DIV)($2)
	ext	$3,$3,11,1
	.loc 1 78 32 view .LVU15
	beq	$3,$0,.L2
	nop

	.loc 1 81 5 is_stmt 1 view .LVU16
	.loc 1 81 19 is_stmt 0 view .LVU17
	lhu	$3,%lo(PB2DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB2DIV)($2)
	.loc 1 82 5 is_stmt 1 view .LVU18
	.loc 1 82 22 is_stmt 0 view .LVU19
	lhu	$3,%lo(PB2DIV)($2)
	li	$4,3			# 0x3
	ins	$3,$4,0,7
	sh	$3,%lo(PB2DIV)($2)
	.loc 1 83 5 is_stmt 1 view .LVU20
.L3:
	.loc 1 83 32 view .LVU21
	.loc 1 83 22 is_stmt 0 view .LVU22
	lw	$3,%lo(PB2DIV)($2)
	ext	$3,$3,11,1
	.loc 1 83 32 view .LVU23
	beq	$3,$0,.L3
	nop

	.loc 1 86 5 is_stmt 1 view .LVU24
	.loc 1 86 19 is_stmt 0 view .LVU25
	lhu	$3,%lo(PB3DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB3DIV)($2)
	.loc 1 87 5 is_stmt 1 view .LVU26
	.loc 1 87 22 is_stmt 0 view .LVU27
	lhu	$3,%lo(PB3DIV)($2)
	li	$4,3			# 0x3
	ins	$3,$4,0,7
	sh	$3,%lo(PB3DIV)($2)
	.loc 1 88 5 is_stmt 1 view .LVU28
.L4:
	.loc 1 88 32 view .LVU29
	.loc 1 88 22 is_stmt 0 view .LVU30
	lw	$3,%lo(PB3DIV)($2)
	ext	$3,$3,11,1
	.loc 1 88 32 view .LVU31
	beq	$3,$0,.L4
	nop

	.loc 1 91 5 is_stmt 1 view .LVU32
	.loc 1 91 19 is_stmt 0 view .LVU33
	lhu	$3,%lo(PB4DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB4DIV)($2)
	.loc 1 92 5 is_stmt 1 view .LVU34
	.loc 1 92 22 is_stmt 0 view .LVU35
	lhu	$3,%lo(PB4DIV)($2)
	ins	$3,$4,0,7
	sh	$3,%lo(PB4DIV)($2)
	.loc 1 93 5 is_stmt 1 view .LVU36
.L5:
	.loc 1 93 32 view .LVU37
	.loc 1 93 22 is_stmt 0 view .LVU38
	lw	$3,%lo(PB4DIV)($2)
	ext	$3,$3,11,1
	.loc 1 93 32 view .LVU39
	beq	$3,$0,.L5
	nop

	.loc 1 96 5 is_stmt 1 view .LVU40
	.loc 1 96 19 is_stmt 0 view .LVU41
	lhu	$3,%lo(PB5DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB5DIV)($2)
	.loc 1 97 5 is_stmt 1 view .LVU42
	.loc 1 97 22 is_stmt 0 view .LVU43
	lhu	$3,%lo(PB5DIV)($2)
	ins	$3,$4,0,7
	sh	$3,%lo(PB5DIV)($2)
	.loc 1 98 5 is_stmt 1 view .LVU44
.L6:
	.loc 1 98 32 view .LVU45
	.loc 1 98 22 is_stmt 0 view .LVU46
	lw	$3,%lo(PB5DIV)($2)
	ext	$3,$3,11,1
	.loc 1 98 32 view .LVU47
	beq	$3,$0,.L6
	nop

	.loc 1 101 5 is_stmt 1 view .LVU48
	.loc 1 101 19 is_stmt 0 view .LVU49
	lhu	$3,%lo(PB7DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB7DIV)($2)
	.loc 1 102 5 is_stmt 1 view .LVU50
	.loc 1 102 22 is_stmt 0 view .LVU51
	lhu	$3,%lo(PB7DIV)($2)
	ins	$3,$4,0,7
	sh	$3,%lo(PB7DIV)($2)
	.loc 1 103 5 is_stmt 1 view .LVU52
.L7:
	.loc 1 103 32 view .LVU53
	.loc 1 103 22 is_stmt 0 view .LVU54
	lw	$3,%lo(PB7DIV)($2)
	ext	$3,$3,11,1
	.loc 1 103 32 view .LVU55
	beq	$3,$0,.L7
	nop

	.loc 1 106 5 is_stmt 1 view .LVU56
	.loc 1 106 19 is_stmt 0 view .LVU57
	lhu	$3,%lo(PB8DIV)($2)
	li	$4,1			# 0x1
	ins	$3,$4,15,1
	sh	$3,%lo(PB8DIV)($2)
	.loc 1 107 5 is_stmt 1 view .LVU58
	.loc 1 107 22 is_stmt 0 view .LVU59
	lhu	$3,%lo(PB8DIV)($2)
	ins	$3,$0,0,7
	sh	$3,%lo(PB8DIV)($2)
	.loc 1 108 5 is_stmt 1 view .LVU60
.L8:
	.loc 1 108 32 view .LVU61
	.loc 1 108 22 is_stmt 0 view .LVU62
	lw	$3,%lo(PB8DIV)($2)
	ext	$3,$3,11,1
	.loc 1 108 32 view .LVU63
	beq	$3,$0,.L8
	nop

	.loc 1 112 5 is_stmt 1 view .LVU64
	.loc 1 112 24 is_stmt 0 view .LVU65
	lw	$4,%lo(CFGCON)($2)
	.loc 1 114 9 view .LVU66
	li	$3,3			# 0x3
	.loc 1 112 24 view .LVU67
	ins	$4,$0,12,1
	sw	$4,%lo(CFGCON)($2)
	.loc 1 113 4 is_stmt 1 view .LVU68
	.loc 1 113 9 is_stmt 0 view .LVU69
	li	$4,4097			# 0x1001
	sw	$4,%lo(PMD1)($2)
	.loc 1 114 4 is_stmt 1 view .LVU70
	.loc 1 115 9 is_stmt 0 view .LVU71
	li	$4,31588352			# 0x1e20000
	addiu	$4,$4,511
	.loc 1 114 9 view .LVU72
	sw	$3,%lo(PMD2)($2)
	.loc 1 115 4 is_stmt 1 view .LVU73
	.loc 1 115 9 is_stmt 0 view .LVU74
	sw	$4,%lo(PMD3)($2)
	.loc 1 116 4 is_stmt 1 view .LVU75
	.loc 1 117 9 is_stmt 0 view .LVU76
	li	$4,807337984			# 0x301f0000
	addiu	$4,$4,16181
	.loc 1 116 9 view .LVU77
	sw	$0,%lo(PMD4)($2)
	.loc 1 117 4 is_stmt 1 view .LVU78
	.loc 1 117 9 is_stmt 0 view .LVU79
	sw	$4,%lo(PMD5)($2)
	.loc 1 118 4 is_stmt 1 view .LVU80
	.loc 1 118 9 is_stmt 0 view .LVU81
	li	$4,277020672			# 0x10830000
	addiu	$4,$4,1
	sw	$4,%lo(PMD6)($2)
	.loc 1 119 4 is_stmt 1 view .LVU82
	.loc 1 119 9 is_stmt 0 view .LVU83
	li	$4,5242880			# 0x500000
	sw	$4,%lo(PMD7)($2)
	.loc 1 120 5 is_stmt 1 view .LVU84
	.loc 1 120 24 is_stmt 0 view .LVU85
	lw	$4,%lo(CFGCON)($2)
	li	$5,1			# 0x1
	ins	$4,$5,12,1
	.loc 1 123 11 view .LVU86
	li	$5,858980352			# 0x33330000
	addiu	$5,$5,13107
	.loc 1 120 24 view .LVU87
	sw	$4,%lo(CFGCON)($2)
	.loc 1 123 4 is_stmt 1 view .LVU88
	.loc 1 123 11 is_stmt 0 view .LVU89
	sw	$5,%lo(SYSKEY)($2)
	.loc 1 126 4 is_stmt 1 view .LVU90
	.loc 1 126 10 is_stmt 0 view .LVU91
	li	$5,1985216512			# 0x76540000
	addiu	$5,$5,12816
	lui	$6,%hi(PRISS)
	sw	$5,%lo(PRISS)($6)
	.loc 1 129 5 is_stmt 1 view .LVU92
	.loc 1 129 23 is_stmt 0 view .LVU93
	lui	$4,%hi(PRECON)
	lw	$5,%lo(PRECON)($4)
	ins	$5,$3,4,2
	sw	$5,%lo(PRECON)($4)
	.loc 1 130 5 is_stmt 1 view .LVU94
	.loc 1 130 22 is_stmt 0 view .LVU95
	lw	$5,%lo(PRECON)($4)
	ins	$5,$3,0,3
	sw	$5,%lo(PRECON)($4)
	.loc 1 131 5 is_stmt 1 view .LVU96
	.loc 1 131 23 is_stmt 0 view .LVU97
	lw	$4,%lo(CFGCON)($2)
	ins	$4,$3,4,2
	sw	$4,%lo(CFGCON)($2)
	.loc 1 133 1 view .LVU98
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	configure_peripheral_clocks
.LFE12:
	.size	configure_peripheral_clocks, .-configure_peripheral_clocks
	.section	.text.Config,"ax",@progbits
	.align	2
	.globl	Config
.LFB13 = .
	.loc 1 136 19 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	Config
	.type	Config, @function
Config:
	.frame	$sp,24,$31		# vars= 0, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 138 5 view .LVU100
	.loc 1 136 19 is_stmt 0 view .LVU101
	addiu	$sp,$sp,-24
.LCFI0 = .
	sw	$31,20($sp)
.LCFI1 = .
	.loc 1 138 5 view .LVU102
	di	$2
	ehb
	.loc 1 140 5 is_stmt 1 view .LVU103
	jal	configure_peripheral_clocks
	nop

.LVL0 = .
	.loc 1 141 5 view .LVU104
	jal	PINS_Initialize
	nop

.LVL1 = .
	.loc 1 142 5 view .LVU105
	jal	CORETIMER_Initialize
	nop

.LVL2 = .
	.loc 1 143 5 view .LVU106
	jal	TMR1_Initialize
	nop

.LVL3 = .
	.loc 1 144 5 view .LVU107
	jal	UART4_Initialize
	nop

.LVL4 = .
	.loc 1 147 5 view .LVU108
	ei	$2
	.loc 1 148 1 is_stmt 0 view .LVU109
	lw	$31,20($sp)
	jr	$31
	addiu	$sp,$sp,24

.LCFI2 = .
	.set	macro
	.set	reorder
	.end	Config
.LFE13:
	.size	Config, .-Config
	.globl	__config_BFC0FFC0
	.section	.config_BFC0FFC0,"aR"
	.type	__config_BFC0FFC0, @object
	.size	__config_BFC0FFC0, 4
__config_BFC0FFC0:
	.4byte	-1
	.globl	__config_BFC0FFC4
	.section	.config_BFC0FFC4,"aR"
	.type	__config_BFC0FFC4, @object
	.size	__config_BFC0FFC4, 4
__config_BFC0FFC4:
	.4byte	-413414
	.globl	__config_BFC0FFC8
	.section	.config_BFC0FFC8,"aR"
	.type	__config_BFC0FFC8, @object
	.size	__config_BFC0FFC8, 4
__config_BFC0FFC8:
	.4byte	1601502265
	.globl	__config_BFC0FFCC
	.section	.config_BFC0FFCC,"aR"
	.type	__config_BFC0FFCC, @object
	.size	__config_BFC0FFCC, 4
__config_BFC0FFCC:
	.4byte	-2085
	.globl	__config_BFC0FFDC
	.section	.config_BFC0FFDC,"aR"
	.type	__config_BFC0FFDC, @object
	.size	__config_BFC0FFDC, 4
__config_BFC0FFDC:
	.4byte	-1
	.globl	__config_BFC0FFF0
	.section	.config_BFC0FFF0,"aR"
	.type	__config_BFC0FFF0, @object
	.size	__config_BFC0FFF0, 4
__config_BFC0FFF0:
	.4byte	65535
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
	.uleb128 0x18
	.byte	0x4
	.4byte	.LCFI1-.LCFI0
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI2-.LCFI1
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE2:
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 3 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 4 "../incs/peripheral/uart4.h"
	.file 5 "../incs/peripheral/tmr1.h"
	.file 6 "../incs/peripheral/plib_coretimer.h"
	.file 7 "../incs/peripheral/pins.h"
	.file 8 "C:/Program Files/Microchip/xc32/v5.10/lib/gcc/pic32m/13.2.1/include/pic32m_builtins.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x646
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF73
	.byte	0xc
	.4byte	.LASF74
	.4byte	.LASF75
	.4byte	.Ldebug_ranges0+0
	.4byte	0
	.4byte	0
	.4byte	.Ldebug_line0
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF0
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF1
	.uleb128 0x3
	.byte	0x4
	.byte	0x5
	.ascii	"int\000"
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF2
	.uleb128 0x2
	.byte	0x2
	.byte	0x5
	.4byte	.LASF3
	.uleb128 0x2
	.byte	0x8
	.byte	0x5
	.4byte	.LASF4
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.4byte	.LASF5
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.4byte	.LASF6
	.uleb128 0x4
	.4byte	.LASF22
	.byte	0x3
	.2byte	0x11b
	.byte	0x16
	.4byte	0x30
	.uleb128 0x5
	.4byte	0x61
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.4byte	.LASF7
	.uleb128 0x6
	.byte	0x4
	.byte	0x2
	.byte	0x36
	.byte	0x3
	.4byte	0x16e
	.uleb128 0x7
	.4byte	.LASF8
	.byte	0x2
	.byte	0x37
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF9
	.byte	0x2
	.byte	0x39
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF10
	.byte	0x2
	.byte	0x3a
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF11
	.byte	0x2
	.byte	0x3b
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x2
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF12
	.byte	0x2
	.byte	0x3d
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF13
	.byte	0x2
	.byte	0x3e
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF14
	.byte	0x2
	.byte	0x40
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF15
	.byte	0x2
	.byte	0x41
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF16
	.byte	0x2
	.byte	0x42
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF17
	.byte	0x2
	.byte	0x44
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0xf
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF18
	.byte	0x2
	.byte	0x45
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF19
	.byte	0x2
	.byte	0x47
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x7
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x7
	.4byte	.LASF20
	.byte	0x2
	.byte	0x48
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x6
	.byte	0x4
	.byte	0x2
	.byte	0x4a
	.byte	0x3
	.4byte	0x18a
	.uleb128 0x7
	.4byte	.LASF21
	.byte	0x2
	.byte	0x4c
	.byte	0xe
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.byte	0x35
	.byte	0x9
	.4byte	0x19e
	.uleb128 0x9
	.4byte	0x7a
	.uleb128 0x9
	.4byte	0x16e
	.byte	0
	.uleb128 0xa
	.4byte	.LASF23
	.byte	0x2
	.byte	0x4e
	.byte	0x3
	.4byte	0x18a
	.uleb128 0x5
	.4byte	0x19e
	.uleb128 0xb
	.4byte	.LASF35
	.byte	0x2
	.byte	0x4f
	.byte	0x20
	.4byte	.LASF76
	.4byte	0x1aa
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF24
	.byte	0x2
	.byte	0x58
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF25
	.byte	0x2
	.byte	0x5e
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF26
	.byte	0x2
	.byte	0x69
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF27
	.byte	0x2
	.byte	0x73
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF28
	.byte	0x2
	.byte	0x8e
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF29
	.byte	0x2
	.byte	0x9f
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF30
	.byte	0x2
	.byte	0xbf
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xc
	.4byte	.LASF31
	.byte	0x2
	.byte	0xd4
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x373
	.byte	0x9
	.4byte	0x26b
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x374
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x376
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF34
	.byte	0x2
	.2byte	0x377
	.byte	0x3
	.4byte	0x23a
	.uleb128 0x5
	.4byte	0x26b
	.uleb128 0xf
	.4byte	.LASF36
	.byte	0x2
	.2byte	0x378
	.byte	0x20
	.4byte	.LASF39
	.4byte	0x278
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x37e
	.byte	0x9
	.4byte	0x2d4
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x37f
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x381
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x383
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF37
	.byte	0x2
	.2byte	0x384
	.byte	0x3
	.4byte	0x291
	.uleb128 0x5
	.4byte	0x2d4
	.uleb128 0xf
	.4byte	.LASF38
	.byte	0x2
	.2byte	0x385
	.byte	0x20
	.4byte	.LASF40
	.4byte	0x2e1
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x38b
	.byte	0x9
	.4byte	0x33d
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x38c
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x38e
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x390
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF41
	.byte	0x2
	.2byte	0x391
	.byte	0x3
	.4byte	0x2fa
	.uleb128 0x5
	.4byte	0x33d
	.uleb128 0xf
	.4byte	.LASF42
	.byte	0x2
	.2byte	0x392
	.byte	0x20
	.4byte	.LASF43
	.4byte	0x34a
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x398
	.byte	0x9
	.4byte	0x3a6
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x399
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x39b
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x39d
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF44
	.byte	0x2
	.2byte	0x39e
	.byte	0x3
	.4byte	0x363
	.uleb128 0x5
	.4byte	0x3a6
	.uleb128 0xf
	.4byte	.LASF45
	.byte	0x2
	.2byte	0x39f
	.byte	0x20
	.4byte	.LASF46
	.4byte	0x3b3
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x3a5
	.byte	0x9
	.4byte	0x40f
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x3a6
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x3a8
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x3aa
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF47
	.byte	0x2
	.2byte	0x3ab
	.byte	0x3
	.4byte	0x3cc
	.uleb128 0x5
	.4byte	0x40f
	.uleb128 0xf
	.4byte	.LASF48
	.byte	0x2
	.2byte	0x3ac
	.byte	0x20
	.4byte	.LASF49
	.4byte	0x41c
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x3b2
	.byte	0x9
	.4byte	0x478
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x3b3
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x3b5
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x3b7
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF50
	.byte	0x2
	.2byte	0x3b8
	.byte	0x3
	.4byte	0x435
	.uleb128 0x5
	.4byte	0x478
	.uleb128 0xf
	.4byte	.LASF51
	.byte	0x2
	.2byte	0x3b9
	.byte	0x20
	.4byte	.LASF52
	.4byte	0x485
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x3bf
	.byte	0x9
	.4byte	0x4e1
	.uleb128 0xe
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x3c0
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x7
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x3c2
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.ascii	"ON\000"
	.byte	0x2
	.2byte	0x3c4
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF53
	.byte	0x2
	.2byte	0x3c5
	.byte	0x3
	.4byte	0x49e
	.uleb128 0x5
	.4byte	0x4e1
	.uleb128 0xf
	.4byte	.LASF54
	.byte	0x2
	.2byte	0x3c6
	.byte	0x20
	.4byte	.LASF55
	.4byte	0x4ee
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x11
	.4byte	.LASF56
	.byte	0x2
	.2byte	0x665
	.byte	0x1a
	.4byte	0x6e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.byte	0x4
	.byte	0x2
	.2byte	0x533c
	.byte	0x9
	.4byte	0x55b
	.uleb128 0xe
	.4byte	.LASF57
	.byte	0x2
	.2byte	0x533d
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x3
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF58
	.byte	0x2
	.2byte	0x533f
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x2
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xe
	.4byte	.LASF59
	.byte	0x2
	.2byte	0x5341
	.byte	0xc
	.4byte	0x61
	.byte	0x4
	.byte	0x1
	.byte	0x5
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x4
	.4byte	.LASF60
	.byte	0x2
	.2byte	0x5342
	.byte	0x3
	.4byte	0x517
	.uleb128 0x5
	.4byte	0x55b
	.uleb128 0xf
	.4byte	.LASF61
	.byte	0x2
	.2byte	0x5343
	.byte	0x20
	.4byte	.LASF62
	.4byte	0x568
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF63
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF64
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF65
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF66
	.uleb128 0x12
	.byte	0x1
	.4byte	.LASF71
	.byte	0x8
	.2byte	0x161
	.byte	0x1
	.byte	0x1
	.4byte	0x61
	.byte	0x1
	.uleb128 0x13
	.byte	0x1
	.4byte	.LASF67
	.byte	0x4
	.byte	0x44
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x13
	.byte	0x1
	.4byte	.LASF68
	.byte	0x5
	.byte	0x31
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x13
	.byte	0x1
	.4byte	.LASF69
	.byte	0x6
	.byte	0x2b
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x14
	.byte	0x1
	.4byte	.LASF70
	.byte	0x7
	.2byte	0x1f8
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x12
	.byte	0x1
	.4byte	.LASF72
	.byte	0x8
	.2byte	0x15f
	.byte	0x1
	.byte	0x1
	.4byte	0x61
	.byte	0x1
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF77
	.byte	0x1
	.byte	0x88
	.byte	0x6
	.byte	0x1
	.4byte	.LFB13
	.4byte	.LFE13
	.4byte	.LLST0
	.byte	0x1
	.4byte	0x633
	.uleb128 0x16
	.4byte	.LVL0
	.4byte	0x633
	.uleb128 0x16
	.4byte	.LVL1
	.4byte	0x5ce
	.uleb128 0x16
	.4byte	.LVL2
	.4byte	0x5c3
	.uleb128 0x16
	.4byte	.LVL3
	.4byte	0x5b8
	.uleb128 0x16
	.4byte	.LVL4
	.4byte	0x5ad
	.byte	0
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF78
	.byte	0x1
	.byte	0x46
	.byte	0x6
	.byte	0x1
	.4byte	.LFB12
	.4byte	.LFE12
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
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
	.uleb128 0x4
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
	.uleb128 0x5
	.uleb128 0x35
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x6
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
	.uleb128 0x7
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
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0xd
	.uleb128 0xb
	.uleb128 0xc
	.uleb128 0xb
	.uleb128 0x38
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x8
	.uleb128 0x17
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
	.uleb128 0x9
	.uleb128 0xd
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xa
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
	.uleb128 0xb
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
	.uleb128 0x2007
	.uleb128 0xe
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
	.uleb128 0x88
	.uleb128 0xb
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0xd
	.uleb128 0x13
	.byte	0x1
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xe
	.uleb128 0xd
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
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0xd
	.uleb128 0xb
	.uleb128 0xc
	.uleb128 0xb
	.uleb128 0x38
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0xf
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
	.uleb128 0x2007
	.uleb128 0xe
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
	.uleb128 0x10
	.uleb128 0xd
	.byte	0
	.uleb128 0x3
	.uleb128 0x8
	.uleb128 0x3a
	.uleb128 0xb
	.uleb128 0x3b
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0xd
	.uleb128 0xb
	.uleb128 0xc
	.uleb128 0xb
	.uleb128 0x38
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x11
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
	.uleb128 0x12
	.uleb128 0x2e
	.byte	0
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
	.byte	0
	.byte	0
	.uleb128 0x13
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
	.uleb128 0x14
	.uleb128 0x2e
	.byte	0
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
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x15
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
	.uleb128 0x6
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x16
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x17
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
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.byte	0
	.byte	0
	.byte	0
	.section	.debug_loc,"",@progbits
.Ldebug_loc0:
.LLST0:
	.4byte	.LFB13
	.4byte	.LCFI0
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI0
	.4byte	.LCFI2
	.2byte	0x2
	.byte	0x8d
	.sleb128 24
	.4byte	.LCFI2
	.4byte	.LFE13
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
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
.LASF12:
	.ascii	"IOANCPN\000"
.LASF20:
	.ascii	"DMAPRI\000"
.LASF58:
	.ascii	"PREFEN\000"
.LASF62:
	.ascii	"PRECON\000"
.LASF11:
	.ascii	"ECCCON\000"
.LASF3:
	.ascii	"short int\000"
.LASF43:
	.ascii	"PB3DIV\000"
.LASF52:
	.ascii	"PB7DIV\000"
.LASF38:
	.ascii	"PB2DIVbits\000"
.LASF32:
	.ascii	"PBDIV\000"
.LASF47:
	.ascii	"__PB5DIVbits_t\000"
.LASF74:
	.ascii	"initialize.c\000"
.LASF23:
	.ascii	"__CFGCONbits_t\000"
.LASF19:
	.ascii	"CPUPRI\000"
.LASF4:
	.ascii	"long long int\000"
.LASF45:
	.ascii	"PB4DIVbits\000"
.LASF9:
	.ascii	"TROEN\000"
.LASF13:
	.ascii	"USBSSEN\000"
.LASF46:
	.ascii	"PB4DIV\000"
.LASF51:
	.ascii	"PB7DIVbits\000"
.LASF21:
	.ascii	"IOANCPEN\000"
.LASF78:
	.ascii	"configure_peripheral_clocks\000"
.LASF56:
	.ascii	"PRISS\000"
.LASF53:
	.ascii	"__PB8DIVbits_t\000"
.LASF55:
	.ascii	"PB8DIV\000"
.LASF14:
	.ascii	"PGLOCK\000"
.LASF33:
	.ascii	"PBDIVRDY\000"
.LASF77:
	.ascii	"Config\000"
.LASF73:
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
.LASF17:
	.ascii	"OCACLK\000"
.LASF66:
	.ascii	"long double\000"
.LASF41:
	.ascii	"__PB3DIVbits_t\000"
.LASF15:
	.ascii	"PMDLOCK\000"
.LASF42:
	.ascii	"PB3DIVbits\000"
.LASF5:
	.ascii	"unsigned char\000"
.LASF18:
	.ascii	"ICACLK\000"
.LASF2:
	.ascii	"signed char\000"
.LASF7:
	.ascii	"long long unsigned int\000"
.LASF22:
	.ascii	"uint32_t\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF24:
	.ascii	"SYSKEY\000"
.LASF63:
	.ascii	"long unsigned int\000"
.LASF34:
	.ascii	"__PB1DIVbits_t\000"
.LASF59:
	.ascii	"PFMSECEN\000"
.LASF6:
	.ascii	"short unsigned int\000"
.LASF49:
	.ascii	"PB5DIV\000"
.LASF71:
	.ascii	"__builtin_enable_interrupts\000"
.LASF39:
	.ascii	"PB1DIV\000"
.LASF10:
	.ascii	"JTAGEN\000"
.LASF65:
	.ascii	"char\000"
.LASF64:
	.ascii	"long int\000"
.LASF48:
	.ascii	"PB5DIVbits\000"
.LASF54:
	.ascii	"PB8DIVbits\000"
.LASF8:
	.ascii	"TDOEN\000"
.LASF60:
	.ascii	"__PRECONbits_t\000"
.LASF40:
	.ascii	"PB2DIV\000"
.LASF16:
	.ascii	"IOLOCK\000"
.LASF68:
	.ascii	"TMR1_Initialize\000"
.LASF44:
	.ascii	"__PB4DIVbits_t\000"
.LASF36:
	.ascii	"PB1DIVbits\000"
.LASF72:
	.ascii	"__builtin_disable_interrupts\000"
.LASF67:
	.ascii	"UART4_Initialize\000"
.LASF69:
	.ascii	"CORETIMER_Initialize\000"
.LASF25:
	.ascii	"PMD1\000"
.LASF26:
	.ascii	"PMD2\000"
.LASF27:
	.ascii	"PMD3\000"
.LASF28:
	.ascii	"PMD4\000"
.LASF29:
	.ascii	"PMD5\000"
.LASF30:
	.ascii	"PMD6\000"
.LASF31:
	.ascii	"PMD7\000"
.LASF57:
	.ascii	"PFMWS\000"
.LASF35:
	.ascii	"CFGCONbits\000"
.LASF0:
	.ascii	"double\000"
.LASF61:
	.ascii	"PRECONbits\000"
.LASF70:
	.ascii	"PINS_Initialize\000"
.LASF76:
	.ascii	"CFGCON\000"
.LASF75:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF37:
	.ascii	"__PB2DIVbits_t\000"
.LASF50:
	.ascii	"__PB7DIVbits_t\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFC0\000"
	.4byte	0x100
	.4byte	0xbfc0ffc0
	.align	2
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFC4\000"
	.4byte	0x100
	.4byte	0xbfc0ffc4
	.align	2
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFC8\000"
	.4byte	0x100
	.4byte	0xbfc0ffc8
	.align	2
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFCC\000"
	.4byte	0x100
	.4byte	0xbfc0ffcc
	.align	2
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFDC\000"
	.4byte	0x100
	.4byte	0xbfc0ffdc
	.align	2
	.section	.note, "", %note
	.align	2
	.4byte	0x5
	.4byte	0x19
	.4byte	0x1
	.ascii	"mchp\000\000\000\000"
	.ascii	".config_BFC0FFF0\000"
	.4byte	0x100
	.4byte	0xbfc0fff0
	.align	2

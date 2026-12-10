	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "peripheral/tmr1.c"
	.section	.text.TMR1_Initialize,"ax",@progbits
	.align	2
	.globl	TMR1_Initialize
.LFB12 = .
	.loc 1 7 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_Initialize
	.type	TMR1_Initialize, @function
TMR1_Initialize:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 10 4 view .LVU1
	.loc 1 10 10 is_stmt 0 view .LVU2
	lui	$3,%hi(T1CON)
	.loc 1 23 14 view .LVU3
	li	$4,16			# 0x10
	.loc 1 27 8 view .LVU4
	li	$5,62			# 0x3e
	.loc 1 10 10 view .LVU5
	sw	$0,%lo(T1CON)($3)
	.loc 1 13 4 is_stmt 1 view .LVU6
	.loc 1 30 19 is_stmt 0 view .LVU7
	lui	$2,%hi(IPC1)
	.loc 1 13 9 view .LVU8
	sw	$0,%lo(TMR1)($3)
	.loc 1 23 5 is_stmt 1 view .LVU9
	.loc 1 23 14 is_stmt 0 view .LVU10
	sw	$4,%lo(T1CONSET)($3)
	.loc 1 27 4 is_stmt 1 view .LVU11
	.loc 1 27 8 is_stmt 0 view .LVU12
	sw	$5,%lo(PR1)($3)
	.loc 1 30 5 is_stmt 1 view .LVU13
	.loc 1 30 19 is_stmt 0 view .LVU14
	lw	$3,%lo(IPC1)($2)
	li	$5,5			# 0x5
	ins	$3,$5,2,3
	sw	$3,%lo(IPC1)($2)
	.loc 1 31 5 is_stmt 1 view .LVU15
	.loc 1 31 19 is_stmt 0 view .LVU16
	lw	$3,%lo(IPC1)($2)
	ins	$3,$0,0,2
	sw	$3,%lo(IPC1)($2)
	.loc 1 33 5 is_stmt 1 view .LVU17
	.loc 1 33 13 is_stmt 0 view .LVU18
	sw	$4,%lo(IEC0SET)($2)
	.loc 1 34 5 is_stmt 1 view .LVU19
	.loc 1 34 13 is_stmt 0 view .LVU20
	sw	$4,%lo(IFS0CLR)($2)
	.loc 1 36 1 view .LVU21
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_Initialize
.LFE12:
	.size	TMR1_Initialize, .-TMR1_Initialize
	.section	.text.TMR1_Start,"ax",@progbits
	.align	2
	.globl	TMR1_Start
.LFB13 = .
	.loc 1 40 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_Start
	.type	TMR1_Start, @function
TMR1_Start:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 41 5 view .LVU23
	.loc 1 41 14 is_stmt 0 view .LVU24
	lui	$2,%hi(T1CONSET)
	li	$3,32768			# 0x8000
	sw	$3,%lo(T1CONSET)($2)
	.loc 1 42 1 view .LVU25
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_Start
.LFE13:
	.size	TMR1_Start, .-TMR1_Start
	.section	.text.TMR1_Stop,"ax",@progbits
	.align	2
	.globl	TMR1_Stop
.LFB14 = .
	.loc 1 46 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_Stop
	.type	TMR1_Stop, @function
TMR1_Stop:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 47 5 view .LVU27
	.loc 1 47 14 is_stmt 0 view .LVU28
	lui	$2,%hi(T1CONCLR)
	li	$3,32768			# 0x8000
	sw	$3,%lo(T1CONCLR)($2)
	.loc 1 48 1 view .LVU29
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_Stop
.LFE14:
	.size	TMR1_Stop, .-TMR1_Stop
	.section	.text.TMR1_PeriodSet,"ax",@progbits
	.align	2
	.globl	TMR1_PeriodSet
.LVL0 = .
.LFB15 = .
	.loc 1 52 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_PeriodSet
	.type	TMR1_PeriodSet, @function
TMR1_PeriodSet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 53 4 view .LVU31
	.loc 1 53 8 is_stmt 0 view .LVU32
	lui	$2,%hi(PR1)
	sw	$4,%lo(PR1)($2)
	.loc 1 54 1 view .LVU33
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_PeriodSet
.LFE15:
	.size	TMR1_PeriodSet, .-TMR1_PeriodSet
	.section	.text.TMR1_PeriodGet,"ax",@progbits
	.align	2
	.globl	TMR1_PeriodGet
.LFB16 = .
	.loc 1 58 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_PeriodGet
	.type	TMR1_PeriodGet, @function
TMR1_PeriodGet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 59 5 view .LVU35
	.loc 1 59 12 is_stmt 0 view .LVU36
	lui	$2,%hi(PR1)
	lw	$2,%lo(PR1)($2)
	.loc 1 60 1 view .LVU37
	jr	$31
	andi	$2,$2,0xffff

	.set	macro
	.set	reorder
	.end	TMR1_PeriodGet
.LFE16:
	.size	TMR1_PeriodGet, .-TMR1_PeriodGet
	.section	.text.TMR1_CounterGet,"ax",@progbits
	.align	2
	.globl	TMR1_CounterGet
.LFB17 = .
	.loc 1 64 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_CounterGet
	.type	TMR1_CounterGet, @function
TMR1_CounterGet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 65 5 view .LVU39
	.loc 1 65 12 is_stmt 0 view .LVU40
	lui	$2,%hi(TMR1)
	lw	$2,%lo(TMR1)($2)
	.loc 1 66 1 view .LVU41
	jr	$31
	andi	$2,$2,0xffff

	.set	macro
	.set	reorder
	.end	TMR1_CounterGet
.LFE17:
	.size	TMR1_CounterGet, .-TMR1_CounterGet
	.section	.text.TMR1_FrequencyGet,"ax",@progbits
	.align	2
	.globl	TMR1_FrequencyGet
.LFB18 = .
	.loc 1 69 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_FrequencyGet
	.type	TMR1_FrequencyGet, @function
TMR1_FrequencyGet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 70 5 view .LVU43
	.loc 1 70 12 is_stmt 0 view .LVU44
	li	$2,720896			# 0xb0000
	.loc 1 71 1 view .LVU45
	jr	$31
	ori	$2,$2,0xebc2

	.set	macro
	.set	reorder
	.end	TMR1_FrequencyGet
.LFE18:
	.size	TMR1_FrequencyGet, .-TMR1_FrequencyGet
	.section	.text.TMR1_InterruptHandler,"ax",@progbits
	.align	2
	.globl	TMR1_InterruptHandler
.LFB19 = .
	.loc 1 74 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_InterruptHandler
	.type	TMR1_InterruptHandler, @function
TMR1_InterruptHandler:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 75 5 view .LVU47
	.loc 1 75 31 is_stmt 0 view .LVU48
	lui	$2,%hi(IFS0)
	.loc 1 76 13 view .LVU49
	li	$3,16			# 0x10
	.loc 1 75 31 view .LVU50
	lw	$4,%lo(IFS0)($2)
	.loc 1 76 13 view .LVU51
	sw	$3,%lo(IFS0CLR)($2)
	.loc 1 78 13 view .LVU52
	lui	$2,%hi(LATEINV)
	li	$3,2			# 0x2
	sw	$3,%lo(LATEINV)($2)
	.loc 1 80 16 view .LVU53
	lw	$2,%gp_rel(tmr1Obj)($28)
.LVL1 = .
	.loc 1 76 5 is_stmt 1 view .LVU54
	.loc 1 78 5 view .LVU55
	.loc 1 80 5 view .LVU56
	.loc 1 80 7 is_stmt 0 view .LVU57
	beq	$2,$0,.L11
	ext	$4,$4,4,1

.LBB2 = .
	.loc 1 82 9 is_stmt 1 view .LVU58
	.loc 1 82 19 is_stmt 0 view .LVU59
	lw	$5,%gp_rel(tmr1Obj+4)($28)
.LVL2 = .
	.loc 1 83 9 is_stmt 1 view .LVU60
	.loc 1 83 16 is_stmt 0 view .LVU61
	lw	$25,%gp_rel(tmr1Obj)($28)
	.loc 1 83 9 view .LVU62
	jr	$25
	nop

.LVL3 = .
.L11:
	.loc 1 83 9 view .LVU63
.LBE2 = .
	.loc 1 85 1 view .LVU64
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_InterruptHandler
.LFE19:
	.size	TMR1_InterruptHandler, .-TMR1_InterruptHandler
	.section	.text.TMR1_InterruptEnable,"ax",@progbits
	.align	2
	.globl	TMR1_InterruptEnable
.LFB20 = .
	.loc 1 89 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_InterruptEnable
	.type	TMR1_InterruptEnable, @function
TMR1_InterruptEnable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 90 5 view .LVU66
	.loc 1 90 13 is_stmt 0 view .LVU67
	lui	$2,%hi(IEC0SET)
	li	$3,16			# 0x10
	sw	$3,%lo(IEC0SET)($2)
	.loc 1 91 1 view .LVU68
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_InterruptEnable
.LFE20:
	.size	TMR1_InterruptEnable, .-TMR1_InterruptEnable
	.section	.text.TMR1_InterruptDisable,"ax",@progbits
	.align	2
	.globl	TMR1_InterruptDisable
.LFB21 = .
	.loc 1 95 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_InterruptDisable
	.type	TMR1_InterruptDisable, @function
TMR1_InterruptDisable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 96 5 view .LVU70
	.loc 1 96 13 is_stmt 0 view .LVU71
	lui	$2,%hi(IEC0CLR)
	li	$3,16			# 0x10
	sw	$3,%lo(IEC0CLR)($2)
	.loc 1 97 1 view .LVU72
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_InterruptDisable
.LFE21:
	.size	TMR1_InterruptDisable, .-TMR1_InterruptDisable
	.section	.text.TMR1_CallbackRegister,"ax",@progbits
	.align	2
	.globl	TMR1_CallbackRegister
.LVL4 = .
.LFB22 = .
	.loc 1 101 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_CallbackRegister
	.type	TMR1_CallbackRegister, @function
TMR1_CallbackRegister:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 103 5 view .LVU74
	.loc 1 103 25 is_stmt 0 view .LVU75
	addiu	$2,$28,%gp_rel(tmr1Obj)
	sw	$4,0($2)
	.loc 1 104 5 is_stmt 1 view .LVU76
	.loc 1 104 21 is_stmt 0 view .LVU77
	sw	$5,4($2)
	.loc 1 105 1 view .LVU78
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	TMR1_CallbackRegister
.LFE22:
	.size	TMR1_CallbackRegister, .-TMR1_CallbackRegister
	.section	.sbss.tmr1Obj,"aw",@nobits
	.align	2
	.type	tmr1Obj, @object
	.size	tmr1Obj, 8
tmr1Obj:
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
	.align	2
.LEFDE2:
.LSFDE4:
	.4byte	.LEFDE4-.LASFDE4
.LASFDE4:
	.4byte	.Lframe0
	.4byte	.LFB14
	.4byte	.LFE14-.LFB14
	.align	2
.LEFDE4:
.LSFDE6:
	.4byte	.LEFDE6-.LASFDE6
.LASFDE6:
	.4byte	.Lframe0
	.4byte	.LFB15
	.4byte	.LFE15-.LFB15
	.align	2
.LEFDE6:
.LSFDE8:
	.4byte	.LEFDE8-.LASFDE8
.LASFDE8:
	.4byte	.Lframe0
	.4byte	.LFB16
	.4byte	.LFE16-.LFB16
	.align	2
.LEFDE8:
.LSFDE10:
	.4byte	.LEFDE10-.LASFDE10
.LASFDE10:
	.4byte	.Lframe0
	.4byte	.LFB17
	.4byte	.LFE17-.LFB17
	.align	2
.LEFDE10:
.LSFDE12:
	.4byte	.LEFDE12-.LASFDE12
.LASFDE12:
	.4byte	.Lframe0
	.4byte	.LFB18
	.4byte	.LFE18-.LFB18
	.align	2
.LEFDE12:
.LSFDE14:
	.4byte	.LEFDE14-.LASFDE14
.LASFDE14:
	.4byte	.Lframe0
	.4byte	.LFB19
	.4byte	.LFE19-.LFB19
	.align	2
.LEFDE14:
.LSFDE16:
	.4byte	.LEFDE16-.LASFDE16
.LASFDE16:
	.4byte	.Lframe0
	.4byte	.LFB20
	.4byte	.LFE20-.LFB20
	.align	2
.LEFDE16:
.LSFDE18:
	.4byte	.LEFDE18-.LASFDE18
.LASFDE18:
	.4byte	.Lframe0
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.align	2
.LEFDE18:
.LSFDE20:
	.4byte	.LEFDE20-.LASFDE20
.LASFDE20:
	.4byte	.Lframe0
	.4byte	.LFB22
	.4byte	.LFE22-.LFB22
	.align	2
.LEFDE20:
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 3 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 4 "../incs/peripheral/tmr1.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x6c6
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF84
	.byte	0xc
	.4byte	.LASF85
	.4byte	.LASF86
	.4byte	.Ldebug_ranges0+0
	.4byte	0
	.4byte	0
	.4byte	.Ldebug_line0
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF0
	.uleb128 0x3
	.4byte	.LASF6
	.byte	0x2
	.byte	0x7e
	.byte	0x16
	.4byte	0x3c
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF1
	.uleb128 0x4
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
	.uleb128 0x5
	.4byte	.LASF7
	.byte	0x2
	.2byte	0x10d
	.byte	0x1c
	.4byte	0x73
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.4byte	.LASF8
	.uleb128 0x5
	.4byte	.LASF9
	.byte	0x2
	.2byte	0x11b
	.byte	0x16
	.4byte	0x3c
	.uleb128 0x6
	.4byte	0x7a
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.4byte	.LASF10
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF11
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x68b
	.byte	0x3
	.4byte	0x305
	.uleb128 0x8
	.4byte	.LASF12
	.byte	0x3
	.2byte	0x68c
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF13
	.byte	0x3
	.2byte	0x68d
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF14
	.byte	0x3
	.2byte	0x68e
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF15
	.byte	0x3
	.2byte	0x68f
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF16
	.byte	0x3
	.2byte	0x690
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF17
	.byte	0x3
	.2byte	0x691
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF18
	.byte	0x3
	.2byte	0x692
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF19
	.byte	0x3
	.2byte	0x693
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF20
	.byte	0x3
	.2byte	0x694
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF21
	.byte	0x3
	.2byte	0x695
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF22
	.byte	0x3
	.2byte	0x696
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF23
	.byte	0x3
	.2byte	0x697
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF24
	.byte	0x3
	.2byte	0x698
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF25
	.byte	0x3
	.2byte	0x699
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF26
	.byte	0x3
	.2byte	0x69a
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF27
	.byte	0x3
	.2byte	0x69b
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF28
	.byte	0x3
	.2byte	0x69c
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xf
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF29
	.byte	0x3
	.2byte	0x69d
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF30
	.byte	0x3
	.2byte	0x69e
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xd
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF31
	.byte	0x3
	.2byte	0x69f
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xc
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF32
	.byte	0x3
	.2byte	0x6a0
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF33
	.byte	0x3
	.2byte	0x6a1
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0xa
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF34
	.byte	0x3
	.2byte	0x6a2
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x9
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF35
	.byte	0x3
	.2byte	0x6a3
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x8
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF36
	.byte	0x3
	.2byte	0x6a4
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x7
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF37
	.byte	0x3
	.2byte	0x6a5
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF38
	.byte	0x3
	.2byte	0x6a6
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x5
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF39
	.byte	0x3
	.2byte	0x6a7
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x4
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF40
	.byte	0x3
	.2byte	0x6a8
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x3
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF41
	.byte	0x3
	.2byte	0x6a9
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x2
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF42
	.byte	0x3
	.2byte	0x6aa
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0x1
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF43
	.byte	0x3
	.2byte	0x6ab
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x1
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x6ad
	.byte	0x3
	.4byte	0x321
	.uleb128 0x9
	.ascii	"w\000"
	.byte	0x3
	.2byte	0x6ae
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xa
	.byte	0x4
	.byte	0x3
	.2byte	0x68a
	.byte	0x9
	.4byte	0x336
	.uleb128 0xb
	.4byte	0x9a
	.uleb128 0xb
	.4byte	0x305
	.byte	0
	.uleb128 0x5
	.4byte	.LASF44
	.byte	0x3
	.2byte	0x6b0
	.byte	0x3
	.4byte	0x321
	.uleb128 0x6
	.4byte	0x336
	.uleb128 0xc
	.4byte	.LASF57
	.byte	0x3
	.2byte	0x6b1
	.byte	0x1e
	.4byte	.LASF59
	.4byte	0x343
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF45
	.byte	0x3
	.2byte	0x6b2
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF46
	.byte	0x3
	.2byte	0x7d5
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF47
	.byte	0x3
	.2byte	0x7d6
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x8e9
	.byte	0x3
	.4byte	0x42f
	.uleb128 0x8
	.4byte	.LASF48
	.byte	0x3
	.2byte	0x8ea
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x2
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF49
	.byte	0x3
	.2byte	0x8eb
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x3
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF50
	.byte	0x3
	.2byte	0x8ed
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x2
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF51
	.byte	0x3
	.2byte	0x8ee
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x3
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF52
	.byte	0x3
	.2byte	0x8f0
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x2
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF53
	.byte	0x3
	.2byte	0x8f1
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x3
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF54
	.byte	0x3
	.2byte	0x8f3
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x2
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF55
	.byte	0x3
	.2byte	0x8f4
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x3
	.byte	0x3
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x8f6
	.byte	0x3
	.4byte	0x44b
	.uleb128 0x9
	.ascii	"w\000"
	.byte	0x3
	.2byte	0x8f7
	.byte	0xe
	.4byte	0x7a
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xa
	.byte	0x4
	.byte	0x3
	.2byte	0x8e8
	.byte	0x9
	.4byte	0x460
	.uleb128 0xb
	.4byte	0x38c
	.uleb128 0xb
	.4byte	0x42f
	.byte	0
	.uleb128 0x5
	.4byte	.LASF56
	.byte	0x3
	.2byte	0x8f9
	.byte	0x3
	.4byte	0x44b
	.uleb128 0x6
	.4byte	0x460
	.uleb128 0xc
	.4byte	.LASF58
	.byte	0x3
	.2byte	0x8fa
	.byte	0x1e
	.4byte	.LASF60
	.4byte	0x46d
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF61
	.byte	0x3
	.2byte	0x21fd
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF62
	.byte	0x3
	.2byte	0x221e
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF63
	.byte	0x3
	.2byte	0x221f
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF64
	.byte	0x3
	.2byte	0x2222
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xe
	.ascii	"PR1\000"
	.byte	0x3
	.2byte	0x2227
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF65
	.byte	0x3
	.2byte	0x3136
	.byte	0x1a
	.4byte	0x87
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF66
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF67
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF68
	.uleb128 0x3
	.4byte	.LASF69
	.byte	0x4
	.byte	0x24
	.byte	0x10
	.4byte	0x507
	.uleb128 0xf
	.byte	0x4
	.4byte	0x50d
	.uleb128 0x10
	.byte	0x1
	.4byte	0x51e
	.uleb128 0x11
	.4byte	0x7a
	.uleb128 0x11
	.4byte	0x30
	.byte	0
	.uleb128 0x12
	.byte	0x8
	.byte	0x4
	.byte	0x28
	.byte	0x9
	.4byte	0x546
	.uleb128 0x13
	.4byte	.LASF70
	.byte	0x4
	.byte	0x2b
	.byte	0x13
	.4byte	0x4fb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x13
	.4byte	.LASF71
	.byte	0x4
	.byte	0x2d
	.byte	0xf
	.4byte	0x30
	.byte	0x2
	.byte	0x23
	.uleb128 0x4
	.byte	0
	.uleb128 0x3
	.4byte	.LASF72
	.byte	0x4
	.byte	0x2f
	.byte	0x2
	.4byte	0x51e
	.uleb128 0x6
	.4byte	0x546
	.uleb128 0x14
	.4byte	.LASF87
	.byte	0x1
	.byte	0x4
	.byte	0x23
	.4byte	0x552
	.byte	0x5
	.byte	0x3
	.4byte	tmr1Obj
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF78
	.byte	0x1
	.byte	0x64
	.byte	0x6
	.byte	0x1
	.4byte	.LFB22
	.4byte	.LFE22
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x5a0
	.uleb128 0x16
	.4byte	.LASF70
	.byte	0x1
	.byte	0x64
	.byte	0x2b
	.4byte	0x4fb
	.byte	0x1
	.byte	0x54
	.uleb128 0x16
	.4byte	.LASF71
	.byte	0x1
	.byte	0x64
	.byte	0x42
	.4byte	0x30
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF73
	.byte	0x1
	.byte	0x5e
	.byte	0x6
	.byte	0x1
	.4byte	.LFB21
	.4byte	.LFE21
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF74
	.byte	0x1
	.byte	0x58
	.byte	0x6
	.byte	0x1
	.4byte	.LFB20
	.4byte	.LFE20
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x18
	.byte	0x1
	.4byte	.LASF88
	.byte	0x1
	.byte	0x49
	.byte	0x1c
	.byte	0x1
	.4byte	.LFB19
	.4byte	.LFE19
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0x610
	.uleb128 0x19
	.4byte	.LASF89
	.byte	0x1
	.byte	0x4b
	.byte	0xe
	.4byte	0x7a
	.uleb128 0x1a
	.4byte	.LBB2
	.4byte	.LBE2
	.uleb128 0x1b
	.4byte	.LASF71
	.byte	0x1
	.byte	0x52
	.byte	0x13
	.4byte	0x30
	.4byte	.LLST0
	.4byte	.LVUS0
	.byte	0
	.byte	0
	.uleb128 0x1c
	.byte	0x1
	.4byte	.LASF75
	.byte	0x1
	.byte	0x44
	.byte	0xa
	.byte	0x1
	.4byte	0x7a
	.4byte	.LFB18
	.4byte	.LFE18
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x1c
	.byte	0x1
	.4byte	.LASF76
	.byte	0x1
	.byte	0x3f
	.byte	0xa
	.byte	0x1
	.4byte	0x66
	.4byte	.LFB17
	.4byte	.LFE17
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x1c
	.byte	0x1
	.4byte	.LASF77
	.byte	0x1
	.byte	0x39
	.byte	0xa
	.byte	0x1
	.4byte	0x66
	.4byte	.LFB16
	.4byte	.LFE16
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF79
	.byte	0x1
	.byte	0x33
	.byte	0x6
	.byte	0x1
	.4byte	.LFB15
	.4byte	.LFE15
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x687
	.uleb128 0x16
	.4byte	.LASF80
	.byte	0x1
	.byte	0x33
	.byte	0x1e
	.4byte	0x66
	.byte	0x1
	.byte	0x54
	.byte	0
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF81
	.byte	0x1
	.byte	0x2d
	.byte	0x6
	.byte	0x1
	.4byte	.LFB14
	.4byte	.LFE14
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF82
	.byte	0x1
	.byte	0x27
	.byte	0x6
	.byte	0x1
	.4byte	.LFB13
	.4byte	.LFE13
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF83
	.byte	0x1
	.byte	0x6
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
	.uleb128 0x6
	.uleb128 0x35
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x7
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
	.uleb128 0x8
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
	.uleb128 0x9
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
	.uleb128 0xa
	.uleb128 0x17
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
	.uleb128 0xb
	.uleb128 0xd
	.byte	0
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
	.uleb128 0xd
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
	.uleb128 0xe
	.uleb128 0x34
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
	.uleb128 0x3f
	.uleb128 0xc
	.uleb128 0x88
	.uleb128 0xb
	.uleb128 0x3c
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x10
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x11
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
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
	.uleb128 0x13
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
	.uleb128 0x14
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
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x16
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
	.uleb128 0xa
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
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x40
	.uleb128 0xa
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x19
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
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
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
.LVUS0:
	.uleb128 .LVU60
	.uleb128 .LVU63
.LLST0:
	.4byte	.LVL2
	.4byte	.LVL3-1
	.2byte	0x1
	.byte	0x55
	.4byte	0
	.4byte	0
	.section	.debug_aranges,"",@progbits
	.4byte	0x6c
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
	.4byte	.LFB14
	.4byte	.LFE14-.LFB14
	.4byte	.LFB15
	.4byte	.LFE15-.LFB15
	.4byte	.LFB16
	.4byte	.LFE16-.LFB16
	.4byte	.LFB17
	.4byte	.LFE17-.LFB17
	.4byte	.LFB18
	.4byte	.LFE18-.LFB18
	.4byte	.LFB19
	.4byte	.LFE19-.LFB19
	.4byte	.LFB20
	.4byte	.LFE20-.LFB20
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.4byte	.LFB22
	.4byte	.LFE22-.LFB22
	.4byte	0
	.4byte	0
	.section	.debug_ranges,"",@progbits
.Ldebug_ranges0:
	.4byte	.LFB12
	.4byte	.LFE12
	.4byte	.LFB13
	.4byte	.LFE13
	.4byte	.LFB14
	.4byte	.LFE14
	.4byte	.LFB15
	.4byte	.LFE15
	.4byte	.LFB16
	.4byte	.LFE16
	.4byte	.LFB17
	.4byte	.LFE17
	.4byte	.LFB18
	.4byte	.LFE18
	.4byte	.LFB19
	.4byte	.LFE19
	.4byte	.LFB20
	.4byte	.LFE20
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	.LFB22
	.4byte	.LFE22
	.4byte	0
	.4byte	0
	.section	.debug_line,"",@progbits
.Ldebug_line0:
	.section	.debug_str,"MS",@progbits,1
.LASF44:
	.ascii	"__IFS0bits_t\000"
.LASF43:
	.ascii	"OC6IF\000"
.LASF58:
	.ascii	"IPC1bits\000"
.LASF2:
	.ascii	"signed char\000"
.LASF30:
	.ascii	"INT3IF\000"
.LASF12:
	.ascii	"CTIF\000"
.LASF24:
	.ascii	"OC2IF\000"
.LASF73:
	.ascii	"TMR1_InterruptDisable\000"
.LASF3:
	.ascii	"short int\000"
.LASF18:
	.ascii	"IC1IF\000"
.LASF14:
	.ascii	"CS1IF\000"
.LASF38:
	.ascii	"IC5IF\000"
.LASF60:
	.ascii	"IPC1\000"
.LASF52:
	.ascii	"IC1IS\000"
.LASF57:
	.ascii	"IFS0bits\000"
.LASF31:
	.ascii	"T4IF\000"
.LASF35:
	.ascii	"INT4IF\000"
.LASF19:
	.ascii	"OC1IF\000"
.LASF78:
	.ascii	"TMR1_CallbackRegister\000"
.LASF33:
	.ascii	"IC4IF\000"
.LASF55:
	.ascii	"OC1IP\000"
.LASF13:
	.ascii	"CS0IF\000"
.LASF9:
	.ascii	"uint32_t\000"
.LASF26:
	.ascii	"T3IF\000"
.LASF17:
	.ascii	"IC1EIF\000"
.LASF87:
	.ascii	"tmr1Obj\000"
.LASF4:
	.ascii	"long long int\000"
.LASF37:
	.ascii	"IC5EIF\000"
.LASF51:
	.ascii	"IC1EIP\000"
.LASF50:
	.ascii	"IC1EIS\000"
.LASF67:
	.ascii	"long int\000"
.LASF80:
	.ascii	"period\000"
.LASF56:
	.ascii	"__IPC1bits_t\000"
.LASF71:
	.ascii	"context\000"
.LASF21:
	.ascii	"T2IF\000"
.LASF25:
	.ascii	"INT2IF\000"
.LASF39:
	.ascii	"OC5IF\000"
.LASF84:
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
.LASF62:
	.ascii	"T1CONCLR\000"
.LASF46:
	.ascii	"IEC0CLR\000"
.LASF36:
	.ascii	"T5IF\000"
.LASF11:
	.ascii	"long double\000"
.LASF45:
	.ascii	"IFS0CLR\000"
.LASF5:
	.ascii	"unsigned char\000"
.LASF79:
	.ascii	"TMR1_PeriodSet\000"
.LASF42:
	.ascii	"IC6IF\000"
.LASF16:
	.ascii	"T1IF\000"
.LASF10:
	.ascii	"long long unsigned int\000"
.LASF20:
	.ascii	"INT1IF\000"
.LASF76:
	.ascii	"TMR1_CounterGet\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF7:
	.ascii	"uint16_t\000"
.LASF22:
	.ascii	"IC2EIF\000"
.LASF69:
	.ascii	"TMR1_CALLBACK\000"
.LASF53:
	.ascii	"IC1IP\000"
.LASF48:
	.ascii	"T1IS\000"
.LASF41:
	.ascii	"IC6EIF\000"
.LASF64:
	.ascii	"TMR1\000"
.LASF89:
	.ascii	"status\000"
.LASF74:
	.ascii	"TMR1_InterruptEnable\000"
.LASF68:
	.ascii	"char\000"
.LASF15:
	.ascii	"INT0IF\000"
.LASF70:
	.ascii	"callback_fn\000"
.LASF8:
	.ascii	"short unsigned int\000"
.LASF86:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF82:
	.ascii	"TMR1_Start\000"
.LASF72:
	.ascii	"TMR1_TIMER_OBJECT\000"
.LASF81:
	.ascii	"TMR1_Stop\000"
.LASF63:
	.ascii	"T1CONSET\000"
.LASF47:
	.ascii	"IEC0SET\000"
.LASF66:
	.ascii	"long unsigned int\000"
.LASF0:
	.ascii	"double\000"
.LASF83:
	.ascii	"TMR1_Initialize\000"
.LASF6:
	.ascii	"uintptr_t\000"
.LASF27:
	.ascii	"IC3EIF\000"
.LASF88:
	.ascii	"TMR1_InterruptHandler\000"
.LASF59:
	.ascii	"IFS0\000"
.LASF61:
	.ascii	"T1CON\000"
.LASF34:
	.ascii	"OC4IF\000"
.LASF65:
	.ascii	"LATEINV\000"
.LASF28:
	.ascii	"IC3IF\000"
.LASF54:
	.ascii	"OC1IS\000"
.LASF49:
	.ascii	"T1IP\000"
.LASF75:
	.ascii	"TMR1_FrequencyGet\000"
.LASF77:
	.ascii	"TMR1_PeriodGet\000"
.LASF32:
	.ascii	"IC4EIF\000"
.LASF40:
	.ascii	"T6IF\000"
.LASF85:
	.ascii	"peripheral/tmr1.c\000"
.LASF29:
	.ascii	"OC3IF\000"
.LASF23:
	.ascii	"IC2IF\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

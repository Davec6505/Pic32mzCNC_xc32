	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "peripheral/plib_coretimer.c"
	.section	.text.CORETIMER_Initialize,"ax",@progbits
	.align	2
	.globl	CORETIMER_Initialize
.LFB4 = .
	.loc 1 17 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_Initialize
	.type	CORETIMER_Initialize, @function
CORETIMER_Initialize:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 19 4 view .LVU1
	.loc 1 17 1 is_stmt 0 view .LVU2
	addiu	$sp,$sp,-8
.LCFI0 = .
	sw	$31,4($sp)
.LCFI1 = .
	.loc 1 19 24 view .LVU3
	mfc0	$2,$13,0
	.loc 1 19 4 view .LVU4
	li	$3,134217728			# 0x8000000
	or	$2,$2,$3
	mtc0	$2,$13,0
	ehb
	.loc 1 20 5 is_stmt 1 view .LVU5
	.loc 1 22 19 is_stmt 0 view .LVU6
	lui	$2,%hi(IPC0)
	.loc 1 20 22 view .LVU7
	sw	$0,%gp_rel(coreTmr)($28)
	.loc 1 22 5 is_stmt 1 view .LVU8
	.loc 1 22 19 is_stmt 0 view .LVU9
	lw	$3,%lo(IPC0)($2)
	li	$4,7			# 0x7
	ins	$3,$4,2,3
	sw	$3,%lo(IPC0)($2)
	.loc 1 23 5 is_stmt 1 view .LVU10
	.loc 1 23 19 is_stmt 0 view .LVU11
	lw	$4,%lo(IPC0)($2)
	.loc 1 26 1 view .LVU12
	lw	$31,4($sp)
	.loc 1 24 13 view .LVU13
	li	$3,1			# 0x1
	.loc 1 23 19 view .LVU14
	ins	$4,$0,0,2
	sw	$4,%lo(IPC0)($2)
	.loc 1 24 5 is_stmt 1 view .LVU15
	.loc 1 26 1 is_stmt 0 view .LVU16
	addiu	$sp,$sp,8
.LCFI2 = .
	.loc 1 24 13 view .LVU17
	sw	$3,%lo(IEC0CLR)($2)
	.loc 1 25 5 is_stmt 1 view .LVU18
	.loc 1 25 13 is_stmt 0 view .LVU19
	sw	$3,%lo(IFS0CLR)($2)
	.loc 1 26 1 view .LVU20
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	CORETIMER_Initialize
.LFE4:
	.size	CORETIMER_Initialize, .-CORETIMER_Initialize
	.section	.text.CORETIMER_CallbackSet,"ax",@progbits
	.align	2
	.globl	CORETIMER_CallbackSet
.LVL0 = .
.LFB5 = .
	.loc 1 29 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_CallbackSet
	.type	CORETIMER_CallbackSet, @function
CORETIMER_CallbackSet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 30 5 view .LVU22
	.loc 1 30 22 is_stmt 0 view .LVU23
	addiu	$2,$28,%gp_rel(coreTmr)
	sw	$4,0($2)
	.loc 1 31 5 is_stmt 1 view .LVU24
	.loc 1 31 21 is_stmt 0 view .LVU25
	sw	$5,4($2)
	.loc 1 32 1 view .LVU26
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	CORETIMER_CallbackSet
.LFE5:
	.size	CORETIMER_CallbackSet, .-CORETIMER_CallbackSet
	.section	.text.CORETIMER_Start,"ax",@progbits
	.align	2
	.globl	CORETIMER_Start
.LFB6 = .
	.loc 1 35 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_Start
	.type	CORETIMER_Start, @function
CORETIMER_Start:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 37 4 view .LVU28
	.loc 1 35 1 is_stmt 0 view .LVU29
	addiu	$sp,$sp,-8
.LCFI3 = .
	sw	$31,4($sp)
.LCFI4 = .
	.loc 1 37 24 view .LVU30
	mfc0	$2,$13,0
	.loc 1 37 4 view .LVU31
	li	$3,134217728			# 0x8000000
	or	$2,$2,$3
	mtc0	$2,$13,0
	ehb
	.loc 1 39 5 is_stmt 1 view .LVU32
	.loc 1 39 13 is_stmt 0 view .LVU33
	lui	$3,%hi(IEC0CLR)
	li	$4,1			# 0x1
	sw	$4,%lo(IEC0CLR)($3)
	.loc 1 41 4 is_stmt 1 view .LVU34
	move	$2,$0
	mtc0	$2,$9,0
	ehb
	.loc 1 42 4 view .LVU35
	li	$2,983040			# 0xf0000
	addiu	$2,$2,16960
	mtc0	$2,$11,0
	ehb
	.loc 1 44 4 view .LVU36
	.loc 1 44 24 is_stmt 0 view .LVU37
	mfc0	$2,$13,0
	.loc 1 44 4 view .LVU38
	ins	$2,$0,27,1
	mtc0	$2,$13,0
	ehb
	.loc 1 46 5 is_stmt 1 view .LVU39
	.loc 1 47 1 is_stmt 0 view .LVU40
	lw	$31,4($sp)
	.loc 1 46 13 view .LVU41
	sw	$4,%lo(IEC0SET)($3)
	.loc 1 47 1 view .LVU42
	jr	$31
	addiu	$sp,$sp,8

.LCFI5 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_Start
.LFE6:
	.size	CORETIMER_Start, .-CORETIMER_Start
	.section	.text.CORETIMER_Stop,"ax",@progbits
	.align	2
	.globl	CORETIMER_Stop
.LFB7 = .
	.loc 1 50 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_Stop
	.type	CORETIMER_Stop, @function
CORETIMER_Stop:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 52 4 view .LVU44
	.loc 1 50 1 is_stmt 0 view .LVU45
	addiu	$sp,$sp,-8
.LCFI6 = .
	sw	$31,4($sp)
.LCFI7 = .
	.loc 1 52 24 view .LVU46
	mfc0	$2,$13,0
	.loc 1 52 4 view .LVU47
	li	$3,134217728			# 0x8000000
	or	$2,$2,$3
	mtc0	$2,$13,0
	ehb
	.loc 1 54 5 is_stmt 1 view .LVU48
	.loc 1 55 1 is_stmt 0 view .LVU49
	lw	$31,4($sp)
	.loc 1 54 13 view .LVU50
	lui	$2,%hi(IEC0CLR)
	li	$3,1			# 0x1
	sw	$3,%lo(IEC0CLR)($2)
	.loc 1 55 1 view .LVU51
	jr	$31
	addiu	$sp,$sp,8

.LCFI8 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_Stop
.LFE7:
	.size	CORETIMER_Stop, .-CORETIMER_Stop
	.section	.text.CORETIMER_FrequencyGet,"ax",@progbits
	.align	2
	.globl	CORETIMER_FrequencyGet
.LFB8 = .
	.loc 1 58 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_FrequencyGet
	.type	CORETIMER_FrequencyGet, @function
CORETIMER_FrequencyGet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 59 5 view .LVU53
	.loc 1 59 12 is_stmt 0 view .LVU54
	li	$2,99942400			# 0x5f50000
	.loc 1 60 1 view .LVU55
	jr	$31
	ori	$2,$2,0xe100

	.set	macro
	.set	reorder
	.end	CORETIMER_FrequencyGet
.LFE8:
	.size	CORETIMER_FrequencyGet, .-CORETIMER_FrequencyGet
	.section	.text.CORETIMER_CompareSet,"ax",@progbits
	.align	2
	.globl	CORETIMER_CompareSet
.LVL1 = .
.LFB9 = .
	.loc 1 63 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_CompareSet
	.type	CORETIMER_CompareSet, @function
CORETIMER_CompareSet:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 64 4 view .LVU57
	.loc 1 63 1 is_stmt 0 view .LVU58
	addiu	$sp,$sp,-8
.LCFI9 = .
	sw	$31,4($sp)
.LCFI10 = .
	.loc 1 64 4 view .LVU59
	mtc0	$4,$11,0
	ehb
	.loc 1 65 1 view .LVU60
	lw	$31,4($sp)
	jr	$31
	addiu	$sp,$sp,8

.LCFI11 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_CompareSet
.LFE9:
	.size	CORETIMER_CompareSet, .-CORETIMER_CompareSet
	.section	.text.CORETIMER_CounterGet,"ax",@progbits
	.align	2
	.globl	CORETIMER_CounterGet
.LFB10 = .
	.loc 1 68 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_CounterGet
	.type	CORETIMER_CounterGet, @function
CORETIMER_CounterGet:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 69 5 view .LVU62
	.loc 1 68 1 is_stmt 0 view .LVU63
	addiu	$sp,$sp,-8
.LCFI12 = .
	sw	$31,4($sp)
.LCFI13 = .
	.loc 1 69 11 view .LVU64
	mfc0	$2,$9,0
	.loc 1 70 1 view .LVU65
	lw	$31,4($sp)
	jr	$31
	addiu	$sp,$sp,8

.LCFI14 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_CounterGet
.LFE10:
	.size	CORETIMER_CounterGet, .-CORETIMER_CounterGet
	.section	.text.CORE_TIMER_InterruptHandler,"ax",@progbits
	.align	2
	.globl	CORE_TIMER_InterruptHandler
.LFB19 = .
	.loc 1 74 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORE_TIMER_InterruptHandler
	.type	CORE_TIMER_InterruptHandler, @function
CORE_TIMER_InterruptHandler:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 77 4 view .LVU67
	.loc 1 74 1 is_stmt 0 view .LVU68
	addiu	$sp,$sp,-8
.LCFI15 = .
	sw	$31,4($sp)
.LCFI16 = .
	.loc 1 77 24 view .LVU69
	mfc0	$2,$11,0
	.loc 1 77 4 view .LVU70
	li	$3,983040			# 0xf0000
	addiu	$3,$3,16960
	addu	$2,$2,$3
	.loc 1 77 4 view .LVU71
	mtc0	$2,$11,0
	ehb
	.loc 1 79 5 is_stmt 1 view .LVU72
	.loc 1 79 31 is_stmt 0 view .LVU73
	lui	$2,%hi(IFS0)
	.loc 1 80 13 view .LVU74
	li	$3,1			# 0x1
	.loc 1 79 31 view .LVU75
	lw	$4,%lo(IFS0)($2)
	.loc 1 80 13 view .LVU76
	sw	$3,%lo(IFS0CLR)($2)
	.loc 1 83 16 view .LVU77
	lw	$2,%gp_rel(coreTmr)($28)
.LVL2 = .
	.loc 1 80 5 is_stmt 1 view .LVU78
	.loc 1 83 5 view .LVU79
	.loc 1 83 8 is_stmt 0 view .LVU80
	beq	$2,$0,.L14
	lw	$31,4($sp)

.LBB2 = .
	.loc 1 85 19 view .LVU81
	lw	$5,%gp_rel(coreTmr+4)($28)
.LBE2 = .
	.loc 1 88 1 view .LVU82
	lw	$31,4($sp)
.LBB3 = .
	.loc 1 86 16 view .LVU83
	lw	$25,%gp_rel(coreTmr)($28)
	andi	$4,$4,0x1
.LVL3 = .
	.loc 1 85 9 is_stmt 1 view .LVU84
	.loc 1 86 9 view .LVU85
	jr	$25
.LVL4 = .
	addiu	$sp,$sp,8

.LCFI17 = .
.LVL5 = .
.L14:
	.loc 1 86 9 is_stmt 0 view .LVU86
.LBE3 = .
	.loc 1 88 1 view .LVU87
	jr	$31
	addiu	$sp,$sp,8

.LCFI18 = .
	.set	macro
	.set	reorder
	.end	CORE_TIMER_InterruptHandler
.LFE19:
	.size	CORE_TIMER_InterruptHandler, .-CORE_TIMER_InterruptHandler
	.section	.text.CORETIMER_DelayMs,"ax",@progbits
	.align	2
	.globl	CORETIMER_DelayMs
.LVL6 = .
.LFB20 = .
	.loc 1 91 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_DelayMs
	.type	CORETIMER_DelayMs, @function
CORETIMER_DelayMs:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 92 5 view .LVU89
	.loc 1 95 5 view .LVU90
	.loc 1 95 14 is_stmt 0 view .LVU91
	li	$2,65536			# 0x10000
	ori	$2,$2,0x86a0
	mul	$4,$4,$2
.LVL7 = .
	.loc 1 97 5 is_stmt 1 view .LVU92
	.loc 1 91 1 is_stmt 0 view .LVU93
	addiu	$sp,$sp,-8
.LCFI19 = .
	sw	$31,4($sp)
.LCFI20 = .
	.loc 1 97 17 view .LVU94
	mfc0	$3,$9,0
.LVL8 = .
	.loc 1 98 5 is_stmt 1 view .LVU95
.L18:
	.loc 1 101 5 view .LVU96
	.loc 1 98 43 view .LVU97
	.loc 1 98 12 is_stmt 0 view .LVU98
	mfc0	$2,$9,0
	.loc 1 98 29 view .LVU99
	subu	$2,$2,$3
	.loc 1 98 43 view .LVU100
	sltu	$2,$2,$4
	bne	$2,$0,.L18
	lw	$31,4($sp)

	.loc 1 102 1 view .LVU101
	jr	$31
	addiu	$sp,$sp,8

.LCFI21 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_DelayMs
.LFE20:
	.size	CORETIMER_DelayMs, .-CORETIMER_DelayMs
	.section	.text.CORETIMER_DelayUs,"ax",@progbits
	.align	2
	.globl	CORETIMER_DelayUs
.LVL9 = .
.LFB21 = .
	.loc 1 105 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORETIMER_DelayUs
	.type	CORETIMER_DelayUs, @function
CORETIMER_DelayUs:
	.frame	$sp,8,$31		# vars= 0, regs= 1/0, args= 0, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 106 5 view .LVU103
	.loc 1 109 5 view .LVU104
	.loc 1 109 14 is_stmt 0 view .LVU105
	sll	$3,$4,1
	addu	$3,$3,$4
	sll	$3,$3,3
	addu	$3,$3,$4
	.loc 1 105 1 view .LVU106
	addiu	$sp,$sp,-8
.LCFI22 = .
	.loc 1 109 14 view .LVU107
	sll	$3,$3,2
.LVL10 = .
	.loc 1 111 5 is_stmt 1 view .LVU108
	.loc 1 105 1 is_stmt 0 view .LVU109
	sw	$31,4($sp)
.LCFI23 = .
	.loc 1 111 17 view .LVU110
	mfc0	$4,$9,0
.LVL11 = .
	.loc 1 111 17 view .LVU111
.LVL12 = .
	.loc 1 112 5 is_stmt 1 view .LVU112
.L22:
	.loc 1 115 5 view .LVU113
	.loc 1 112 43 view .LVU114
	.loc 1 112 12 is_stmt 0 view .LVU115
	mfc0	$2,$9,0
	.loc 1 112 29 view .LVU116
	subu	$2,$2,$4
	.loc 1 112 43 view .LVU117
	sltu	$2,$2,$3
	bne	$2,$0,.L22
	lw	$31,4($sp)

	.loc 1 116 1 view .LVU118
	jr	$31
	addiu	$sp,$sp,8

.LCFI24 = .
	.set	macro
	.set	reorder
	.end	CORETIMER_DelayUs
.LFE21:
	.size	CORETIMER_DelayUs, .-CORETIMER_DelayUs
	.section	.sbss.coreTmr,"aw",@nobits
	.align	2
	.type	coreTmr, @object
	.size	coreTmr, 8
coreTmr:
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
	.4byte	.LFB4
	.4byte	.LFE4-.LFB4
	.byte	0x4
	.4byte	.LCFI0-.LFB4
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI1-.LCFI0
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI2-.LCFI1
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE0:
.LSFDE2:
	.4byte	.LEFDE2-.LASFDE2
.LASFDE2:
	.4byte	.Lframe0
	.4byte	.LFB5
	.4byte	.LFE5-.LFB5
	.align	2
.LEFDE2:
.LSFDE4:
	.4byte	.LEFDE4-.LASFDE4
.LASFDE4:
	.4byte	.Lframe0
	.4byte	.LFB6
	.4byte	.LFE6-.LFB6
	.byte	0x4
	.4byte	.LCFI3-.LFB6
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI4-.LCFI3
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI5-.LCFI4
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE4:
.LSFDE6:
	.4byte	.LEFDE6-.LASFDE6
.LASFDE6:
	.4byte	.Lframe0
	.4byte	.LFB7
	.4byte	.LFE7-.LFB7
	.byte	0x4
	.4byte	.LCFI6-.LFB7
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI7-.LCFI6
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI8-.LCFI7
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE6:
.LSFDE8:
	.4byte	.LEFDE8-.LASFDE8
.LASFDE8:
	.4byte	.Lframe0
	.4byte	.LFB8
	.4byte	.LFE8-.LFB8
	.align	2
.LEFDE8:
.LSFDE10:
	.4byte	.LEFDE10-.LASFDE10
.LASFDE10:
	.4byte	.Lframe0
	.4byte	.LFB9
	.4byte	.LFE9-.LFB9
	.byte	0x4
	.4byte	.LCFI9-.LFB9
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI10-.LCFI9
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI11-.LCFI10
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE10:
.LSFDE12:
	.4byte	.LEFDE12-.LASFDE12
.LASFDE12:
	.4byte	.Lframe0
	.4byte	.LFB10
	.4byte	.LFE10-.LFB10
	.byte	0x4
	.4byte	.LCFI12-.LFB10
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI13-.LCFI12
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI14-.LCFI13
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE12:
.LSFDE14:
	.4byte	.LEFDE14-.LASFDE14
.LASFDE14:
	.4byte	.Lframe0
	.4byte	.LFB19
	.4byte	.LFE19-.LFB19
	.byte	0x4
	.4byte	.LCFI15-.LFB19
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI16-.LCFI15
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI17-.LCFI16
	.byte	0xa
	.byte	0xe
	.uleb128 0
	.byte	0xb
	.byte	0x4
	.4byte	.LCFI18-.LCFI17
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE14:
.LSFDE16:
	.4byte	.LEFDE16-.LASFDE16
.LASFDE16:
	.4byte	.Lframe0
	.4byte	.LFB20
	.4byte	.LFE20-.LFB20
	.byte	0x4
	.4byte	.LCFI19-.LFB20
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI20-.LCFI19
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI21-.LCFI20
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE16:
.LSFDE18:
	.4byte	.LEFDE18-.LASFDE18
.LASFDE18:
	.4byte	.Lframe0
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.byte	0x4
	.4byte	.LCFI22-.LFB21
	.byte	0xe
	.uleb128 0x8
	.byte	0x4
	.4byte	.LCFI23-.LCFI22
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI24-.LCFI23
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE18:
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 3 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 4 "../incs/peripheral/plib_coretimer.h"
	.file 5 "C:/Program Files/Microchip/xc32/v5.10/lib/gcc/pic32m/13.2.1/include/pic32m_builtins.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x705
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF81
	.byte	0xc
	.4byte	.LASF82
	.4byte	.LASF83
	.4byte	.Ldebug_ranges0+0x18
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
	.4byte	.LASF8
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
	.uleb128 0x2
	.byte	0x2
	.byte	0x5
	.4byte	.LASF4
	.uleb128 0x2
	.byte	0x8
	.byte	0x5
	.4byte	.LASF5
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.4byte	.LASF6
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.4byte	.LASF7
	.uleb128 0x5
	.4byte	.LASF9
	.byte	0x2
	.2byte	0x11b
	.byte	0x16
	.4byte	0x30
	.uleb128 0x6
	.4byte	0x74
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x68b
	.byte	0x3
	.4byte	0x2f1
	.uleb128 0x8
	.4byte	.LASF10
	.byte	0x3
	.2byte	0x68c
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF11
	.byte	0x3
	.2byte	0x68d
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF12
	.byte	0x3
	.2byte	0x68e
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF13
	.byte	0x3
	.2byte	0x68f
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF14
	.byte	0x3
	.2byte	0x690
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF15
	.byte	0x3
	.2byte	0x691
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF16
	.byte	0x3
	.2byte	0x692
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF17
	.byte	0x3
	.2byte	0x693
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF18
	.byte	0x3
	.2byte	0x694
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF19
	.byte	0x3
	.2byte	0x695
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF20
	.byte	0x3
	.2byte	0x696
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF21
	.byte	0x3
	.2byte	0x697
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF22
	.byte	0x3
	.2byte	0x698
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF23
	.byte	0x3
	.2byte	0x699
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF24
	.byte	0x3
	.2byte	0x69a
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF25
	.byte	0x3
	.2byte	0x69b
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF26
	.byte	0x3
	.2byte	0x69c
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xf
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF27
	.byte	0x3
	.2byte	0x69d
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF28
	.byte	0x3
	.2byte	0x69e
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xd
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF29
	.byte	0x3
	.2byte	0x69f
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xc
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF30
	.byte	0x3
	.2byte	0x6a0
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF31
	.byte	0x3
	.2byte	0x6a1
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0xa
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF32
	.byte	0x3
	.2byte	0x6a2
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x9
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF33
	.byte	0x3
	.2byte	0x6a3
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x8
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF34
	.byte	0x3
	.2byte	0x6a4
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x7
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF35
	.byte	0x3
	.2byte	0x6a5
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF36
	.byte	0x3
	.2byte	0x6a6
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x5
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF37
	.byte	0x3
	.2byte	0x6a7
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x4
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF38
	.byte	0x3
	.2byte	0x6a8
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x3
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF39
	.byte	0x3
	.2byte	0x6a9
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x2
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF40
	.byte	0x3
	.2byte	0x6aa
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x1
	.byte	0x1
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF41
	.byte	0x3
	.2byte	0x6ab
	.byte	0xe
	.4byte	0x74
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
	.4byte	0x30d
	.uleb128 0x9
	.ascii	"w\000"
	.byte	0x3
	.2byte	0x6ae
	.byte	0xe
	.4byte	0x74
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
	.4byte	0x322
	.uleb128 0xb
	.4byte	0x86
	.uleb128 0xb
	.4byte	0x2f1
	.byte	0
	.uleb128 0x5
	.4byte	.LASF42
	.byte	0x3
	.2byte	0x6b0
	.byte	0x3
	.4byte	0x30d
	.uleb128 0x6
	.4byte	0x322
	.uleb128 0xc
	.4byte	.LASF55
	.byte	0x3
	.2byte	0x6b1
	.byte	0x1e
	.4byte	.LASF57
	.4byte	0x32f
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF43
	.byte	0x3
	.2byte	0x6b2
	.byte	0x1a
	.4byte	0x81
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF44
	.byte	0x3
	.2byte	0x7d5
	.byte	0x1a
	.4byte	0x81
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0xd
	.4byte	.LASF45
	.byte	0x3
	.2byte	0x7d6
	.byte	0x1a
	.4byte	0x81
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.byte	0x4
	.byte	0x3
	.2byte	0x8d1
	.byte	0x3
	.4byte	0x41b
	.uleb128 0x8
	.4byte	.LASF46
	.byte	0x3
	.2byte	0x8d2
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x2
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF47
	.byte	0x3
	.2byte	0x8d3
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x3
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF48
	.byte	0x3
	.2byte	0x8d5
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x2
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF49
	.byte	0x3
	.2byte	0x8d6
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x3
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF50
	.byte	0x3
	.2byte	0x8d8
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x2
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF51
	.byte	0x3
	.2byte	0x8d9
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x3
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF52
	.byte	0x3
	.2byte	0x8db
	.byte	0xe
	.4byte	0x74
	.byte	0x4
	.byte	0x2
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x8
	.4byte	.LASF53
	.byte	0x3
	.2byte	0x8dc
	.byte	0xe
	.4byte	0x74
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
	.2byte	0x8de
	.byte	0x3
	.4byte	0x437
	.uleb128 0x9
	.ascii	"w\000"
	.byte	0x3
	.2byte	0x8df
	.byte	0xe
	.4byte	0x74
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
	.2byte	0x8d0
	.byte	0x9
	.4byte	0x44c
	.uleb128 0xb
	.4byte	0x378
	.uleb128 0xb
	.4byte	0x41b
	.byte	0
	.uleb128 0x5
	.4byte	.LASF54
	.byte	0x3
	.2byte	0x8e1
	.byte	0x3
	.4byte	0x437
	.uleb128 0x6
	.4byte	0x44c
	.uleb128 0xc
	.4byte	.LASF56
	.byte	0x3
	.2byte	0x8e2
	.byte	0x1e
	.4byte	.LASF58
	.4byte	0x459
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF59
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF60
	.uleb128 0x3
	.4byte	.LASF61
	.byte	0x4
	.byte	0x23
	.byte	0x10
	.4byte	0x48c
	.uleb128 0xe
	.byte	0x4
	.4byte	0x492
	.uleb128 0xf
	.byte	0x1
	.4byte	0x4a3
	.uleb128 0x10
	.4byte	0x74
	.uleb128 0x10
	.4byte	0x3e
	.byte	0
	.uleb128 0x11
	.byte	0x8
	.byte	0x4
	.byte	0x25
	.byte	0x9
	.4byte	0x4cb
	.uleb128 0x12
	.4byte	.LASF62
	.byte	0x4
	.byte	0x27
	.byte	0x18
	.4byte	0x480
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x12
	.4byte	.LASF63
	.byte	0x4
	.byte	0x28
	.byte	0xf
	.4byte	0x3e
	.byte	0x2
	.byte	0x23
	.uleb128 0x4
	.byte	0
	.uleb128 0x3
	.4byte	.LASF64
	.byte	0x4
	.byte	0x29
	.byte	0x3
	.4byte	0x4a3
	.uleb128 0x6
	.4byte	0x4cb
	.uleb128 0x13
	.4byte	.LASF84
	.byte	0x1
	.byte	0xe
	.byte	0x22
	.4byte	0x4d7
	.byte	0x5
	.byte	0x3
	.4byte	coreTmr
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF65
	.uleb128 0x14
	.byte	0x1
	.4byte	.LASF85
	.byte	0x5
	.2byte	0x14e
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.4byte	0x515
	.uleb128 0x10
	.4byte	0x74
	.uleb128 0x10
	.4byte	0x74
	.uleb128 0x10
	.4byte	0x74
	.byte	0
	.uleb128 0x15
	.byte	0x1
	.4byte	.LASF86
	.byte	0x5
	.2byte	0x14d
	.byte	0xa
	.byte	0x1
	.4byte	0x74
	.byte	0x1
	.4byte	0x534
	.uleb128 0x10
	.4byte	0x74
	.uleb128 0x10
	.4byte	0x74
	.byte	0
	.uleb128 0x16
	.byte	0x1
	.4byte	.LASF68
	.byte	0x1
	.byte	0x68
	.byte	0x6
	.byte	0x1
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	.LLST12
	.byte	0x1
	.4byte	0x58c
	.uleb128 0x17
	.4byte	.LASF70
	.byte	0x1
	.byte	0x68
	.byte	0x21
	.4byte	0x74
	.4byte	.LLST13
	.4byte	.LVUS13
	.uleb128 0x18
	.4byte	.LASF66
	.byte	0x1
	.byte	0x6a
	.byte	0xe
	.4byte	0x74
	.4byte	.LLST14
	.4byte	.LVUS14
	.uleb128 0x18
	.4byte	.LASF67
	.byte	0x1
	.byte	0x6a
	.byte	0x1a
	.4byte	0x74
	.4byte	.LLST15
	.4byte	.LVUS15
	.byte	0
	.uleb128 0x16
	.byte	0x1
	.4byte	.LASF69
	.byte	0x1
	.byte	0x5a
	.byte	0x6
	.byte	0x1
	.4byte	.LFB20
	.4byte	.LFE20
	.4byte	.LLST8
	.byte	0x1
	.4byte	0x5e4
	.uleb128 0x17
	.4byte	.LASF71
	.byte	0x1
	.byte	0x5a
	.byte	0x21
	.4byte	0x74
	.4byte	.LLST9
	.4byte	.LVUS9
	.uleb128 0x18
	.4byte	.LASF66
	.byte	0x1
	.byte	0x5c
	.byte	0xe
	.4byte	0x74
	.4byte	.LLST10
	.4byte	.LVUS10
	.uleb128 0x18
	.4byte	.LASF67
	.byte	0x1
	.byte	0x5c
	.byte	0x1a
	.4byte	0x74
	.4byte	.LLST11
	.4byte	.LVUS11
	.byte	0
	.uleb128 0x19
	.byte	0x1
	.4byte	.LASF87
	.byte	0x1
	.byte	0x49
	.byte	0x1c
	.byte	0x1
	.4byte	.LFB19
	.4byte	.LFE19
	.4byte	.LLST5
	.4byte	0x62d
	.uleb128 0x18
	.4byte	.LASF72
	.byte	0x1
	.byte	0x4f
	.byte	0xe
	.4byte	0x74
	.4byte	.LLST6
	.4byte	.LVUS6
	.uleb128 0x1a
	.4byte	.Ldebug_ranges0+0
	.uleb128 0x18
	.4byte	.LASF63
	.byte	0x1
	.byte	0x55
	.byte	0x13
	.4byte	0x3e
	.4byte	.LLST7
	.4byte	.LVUS7
	.byte	0
	.byte	0
	.uleb128 0x1b
	.byte	0x1
	.4byte	.LASF74
	.byte	0x1
	.byte	0x43
	.byte	0xa
	.byte	0x1
	.4byte	0x74
	.4byte	.LFB10
	.4byte	.LFE10
	.4byte	.LLST4
	.byte	0x1
	.uleb128 0x16
	.byte	0x1
	.4byte	.LASF73
	.byte	0x1
	.byte	0x3e
	.byte	0x6
	.byte	0x1
	.4byte	.LFB9
	.4byte	.LFE9
	.4byte	.LLST3
	.byte	0x1
	.4byte	0x672
	.uleb128 0x1c
	.4byte	.LASF79
	.byte	0x1
	.byte	0x3e
	.byte	0x24
	.4byte	0x74
	.byte	0x1
	.byte	0x54
	.byte	0
	.uleb128 0x1d
	.byte	0x1
	.4byte	.LASF75
	.byte	0x1
	.byte	0x39
	.byte	0xa
	.byte	0x1
	.4byte	0x74
	.4byte	.LFB8
	.4byte	.LFE8
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x1e
	.byte	0x1
	.4byte	.LASF76
	.byte	0x1
	.byte	0x31
	.byte	0x6
	.byte	0x1
	.4byte	.LFB7
	.4byte	.LFE7
	.4byte	.LLST2
	.byte	0x1
	.uleb128 0x1e
	.byte	0x1
	.4byte	.LASF77
	.byte	0x1
	.byte	0x22
	.byte	0x6
	.byte	0x1
	.4byte	.LFB6
	.4byte	.LFE6
	.4byte	.LLST1
	.byte	0x1
	.uleb128 0x1f
	.byte	0x1
	.4byte	.LASF78
	.byte	0x1
	.byte	0x1c
	.byte	0x6
	.byte	0x1
	.4byte	.LFB5
	.4byte	.LFE5
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x6f1
	.uleb128 0x1c
	.4byte	.LASF62
	.byte	0x1
	.byte	0x1c
	.byte	0x2f
	.4byte	0x480
	.byte	0x1
	.byte	0x54
	.uleb128 0x1c
	.4byte	.LASF63
	.byte	0x1
	.byte	0x1c
	.byte	0x43
	.4byte	0x3e
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0x1e
	.byte	0x1
	.4byte	.LASF80
	.byte	0x1
	.byte	0x10
	.byte	0x6
	.byte	0x1
	.4byte	.LFB4
	.4byte	.LFE4
	.4byte	.LLST0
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
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xf
	.uleb128 0x15
	.byte	0x1
	.uleb128 0x27
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x10
	.uleb128 0x5
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x11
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
	.uleb128 0x12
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
	.uleb128 0x13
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
	.uleb128 0x5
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
	.uleb128 0x16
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
	.uleb128 0x17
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
	.uleb128 0x18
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
	.uleb128 0x19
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
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x55
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1b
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
	.uleb128 0x6
	.uleb128 0x2117
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x1c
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
	.uleb128 0x1d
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
	.uleb128 0x1e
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
	.uleb128 0x6
	.uleb128 0x2117
	.uleb128 0xc
	.byte	0
	.byte	0
	.uleb128 0x1f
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
	.byte	0
	.section	.debug_loc,"",@progbits
.Ldebug_loc0:
.LLST12:
	.4byte	.LFB21
	.4byte	.LCFI22
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI22
	.4byte	.LCFI24
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI24
	.4byte	.LFE21
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LVUS13:
	.uleb128 0
	.uleb128 .LVU111
	.uleb128 .LVU111
	.uleb128 0
.LLST13:
	.4byte	.LVL9
	.4byte	.LVL11
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL11
	.4byte	.LFE21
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
.LVUS14:
	.uleb128 .LVU112
	.uleb128 0
.LLST14:
	.4byte	.LVL12
	.4byte	.LFE21
	.2byte	0x1
	.byte	0x54
	.4byte	0
	.4byte	0
.LVUS15:
	.uleb128 .LVU108
	.uleb128 0
.LLST15:
	.4byte	.LVL10
	.4byte	.LFE21
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LLST8:
	.4byte	.LFB20
	.4byte	.LCFI19
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI19
	.4byte	.LCFI21
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI21
	.4byte	.LFE20
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LVUS9:
	.uleb128 0
	.uleb128 .LVU92
	.uleb128 .LVU92
	.uleb128 0
.LLST9:
	.4byte	.LVL6
	.4byte	.LVL7
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL7
	.4byte	.LFE20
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
.LVUS10:
	.uleb128 .LVU95
	.uleb128 0
.LLST10:
	.4byte	.LVL8
	.4byte	.LFE20
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS11:
	.uleb128 .LVU92
	.uleb128 0
.LLST11:
	.4byte	.LVL7
	.4byte	.LFE20
	.2byte	0x1
	.byte	0x54
	.4byte	0
	.4byte	0
.LLST5:
	.4byte	.LFB19
	.4byte	.LCFI15
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI15
	.4byte	.LCFI18
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI18
	.4byte	.LFE19
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LVUS6:
	.uleb128 .LVU78
	.uleb128 .LVU84
	.uleb128 .LVU86
	.uleb128 0
.LLST6:
	.4byte	.LVL2
	.4byte	.LVL3
	.2byte	0x8
	.byte	0x74
	.sleb128 0
	.byte	0x31
	.byte	0x1a
	.byte	0x8
	.byte	0xff
	.byte	0x1a
	.byte	0x9f
	.4byte	.LVL5
	.4byte	.LFE19
	.2byte	0x8
	.byte	0x74
	.sleb128 0
	.byte	0x31
	.byte	0x1a
	.byte	0x8
	.byte	0xff
	.byte	0x1a
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS7:
	.uleb128 .LVU85
	.uleb128 .LVU86
.LLST7:
	.4byte	.LVL3
	.4byte	.LVL5-1
	.2byte	0x1
	.byte	0x55
	.4byte	0
	.4byte	0
.LLST4:
	.4byte	.LFB10
	.4byte	.LCFI12
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI12
	.4byte	.LCFI14
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI14
	.4byte	.LFE10
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST3:
	.4byte	.LFB9
	.4byte	.LCFI9
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI9
	.4byte	.LCFI11
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI11
	.4byte	.LFE9
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST2:
	.4byte	.LFB7
	.4byte	.LCFI6
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI6
	.4byte	.LCFI8
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI8
	.4byte	.LFE7
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST1:
	.4byte	.LFB6
	.4byte	.LCFI3
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI3
	.4byte	.LCFI5
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI5
	.4byte	.LFE6
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST0:
	.4byte	.LFB4
	.4byte	.LCFI0
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI0
	.4byte	.LCFI2
	.2byte	0x2
	.byte	0x8d
	.sleb128 8
	.4byte	.LCFI2
	.4byte	.LFE4
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
	.section	.debug_aranges,"",@progbits
	.4byte	0x64
	.2byte	0x2
	.4byte	.Ldebug_info0
	.byte	0x4
	.byte	0
	.2byte	0
	.2byte	0
	.4byte	.LFB4
	.4byte	.LFE4-.LFB4
	.4byte	.LFB5
	.4byte	.LFE5-.LFB5
	.4byte	.LFB6
	.4byte	.LFE6-.LFB6
	.4byte	.LFB7
	.4byte	.LFE7-.LFB7
	.4byte	.LFB8
	.4byte	.LFE8-.LFB8
	.4byte	.LFB9
	.4byte	.LFE9-.LFB9
	.4byte	.LFB10
	.4byte	.LFE10-.LFB10
	.4byte	.LFB19
	.4byte	.LFE19-.LFB19
	.4byte	.LFB20
	.4byte	.LFE20-.LFB20
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.4byte	0
	.4byte	0
	.section	.debug_ranges,"",@progbits
.Ldebug_ranges0:
	.4byte	.LBB2
	.4byte	.LBE2
	.4byte	.LBB3
	.4byte	.LBE3
	.4byte	0
	.4byte	0
	.4byte	.LFB4
	.4byte	.LFE4
	.4byte	.LFB5
	.4byte	.LFE5
	.4byte	.LFB6
	.4byte	.LFE6
	.4byte	.LFB7
	.4byte	.LFE7
	.4byte	.LFB8
	.4byte	.LFE8
	.4byte	.LFB9
	.4byte	.LFE9
	.4byte	.LFB10
	.4byte	.LFE10
	.4byte	.LFB19
	.4byte	.LFE19
	.4byte	.LFB20
	.4byte	.LFE20
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	0
	.4byte	0
	.section	.debug_line,"",@progbits
.Ldebug_line0:
	.section	.debug_str,"MS",@progbits,1
.LASF42:
	.ascii	"__IFS0bits_t\000"
.LASF13:
	.ascii	"INT0IF\000"
.LASF71:
	.ascii	"delay_ms\000"
.LASF41:
	.ascii	"OC6IF\000"
.LASF34:
	.ascii	"T5IF\000"
.LASF3:
	.ascii	"signed char\000"
.LASF28:
	.ascii	"INT3IF\000"
.LASF10:
	.ascii	"CTIF\000"
.LASF22:
	.ascii	"OC2IF\000"
.LASF4:
	.ascii	"short int\000"
.LASF16:
	.ascii	"IC1IF\000"
.LASF47:
	.ascii	"CTIP\000"
.LASF46:
	.ascii	"CTIS\000"
.LASF12:
	.ascii	"CS1IF\000"
.LASF86:
	.ascii	"__builtin_mfc0\000"
.LASF70:
	.ascii	"delay_us\000"
.LASF55:
	.ascii	"IFS0bits\000"
.LASF51:
	.ascii	"CS1IP\000"
.LASF33:
	.ascii	"INT4IF\000"
.LASF50:
	.ascii	"CS1IS\000"
.LASF17:
	.ascii	"OC1IF\000"
.LASF31:
	.ascii	"IC4IF\000"
.LASF11:
	.ascii	"CS0IF\000"
.LASF29:
	.ascii	"T4IF\000"
.LASF49:
	.ascii	"CS0IP\000"
.LASF15:
	.ascii	"IC1EIF\000"
.LASF48:
	.ascii	"CS0IS\000"
.LASF87:
	.ascii	"CORE_TIMER_InterruptHandler\000"
.LASF75:
	.ascii	"CORETIMER_FrequencyGet\000"
.LASF5:
	.ascii	"long long int\000"
.LASF35:
	.ascii	"IC5EIF\000"
.LASF65:
	.ascii	"char\000"
.LASF60:
	.ascii	"long int\000"
.LASF73:
	.ascii	"CORETIMER_CompareSet\000"
.LASF58:
	.ascii	"IPC0\000"
.LASF19:
	.ascii	"T2IF\000"
.LASF23:
	.ascii	"INT2IF\000"
.LASF37:
	.ascii	"OC5IF\000"
.LASF81:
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
.LASF52:
	.ascii	"INT0IS\000"
.LASF44:
	.ascii	"IEC0CLR\000"
.LASF79:
	.ascii	"compare\000"
.LASF43:
	.ascii	"IFS0CLR\000"
.LASF6:
	.ascii	"unsigned char\000"
.LASF40:
	.ascii	"IC6IF\000"
.LASF66:
	.ascii	"startCount\000"
.LASF0:
	.ascii	"long long unsigned int\000"
.LASF18:
	.ascii	"INT1IF\000"
.LASF9:
	.ascii	"uint32_t\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF85:
	.ascii	"__builtin_mtc0\000"
.LASF20:
	.ascii	"IC2EIF\000"
.LASF69:
	.ascii	"CORETIMER_DelayMs\000"
.LASF63:
	.ascii	"context\000"
.LASF57:
	.ascii	"IFS0\000"
.LASF74:
	.ascii	"CORETIMER_CounterGet\000"
.LASF39:
	.ascii	"IC6EIF\000"
.LASF7:
	.ascii	"short unsigned int\000"
.LASF72:
	.ascii	"status\000"
.LASF24:
	.ascii	"T3IF\000"
.LASF36:
	.ascii	"IC5IF\000"
.LASF61:
	.ascii	"CORETIMER_CALLBACK\000"
.LASF83:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF53:
	.ascii	"INT0IP\000"
.LASF82:
	.ascii	"peripheral/plib_coretimer.c\000"
.LASF78:
	.ascii	"CORETIMER_CallbackSet\000"
.LASF68:
	.ascii	"CORETIMER_DelayUs\000"
.LASF56:
	.ascii	"IPC0bits\000"
.LASF64:
	.ascii	"CORETIMER_OBJECT\000"
.LASF45:
	.ascii	"IEC0SET\000"
.LASF76:
	.ascii	"CORETIMER_Stop\000"
.LASF59:
	.ascii	"long unsigned int\000"
.LASF2:
	.ascii	"double\000"
.LASF8:
	.ascii	"uintptr_t\000"
.LASF14:
	.ascii	"T1IF\000"
.LASF25:
	.ascii	"IC3EIF\000"
.LASF21:
	.ascii	"IC2IF\000"
.LASF80:
	.ascii	"CORETIMER_Initialize\000"
.LASF32:
	.ascii	"OC4IF\000"
.LASF54:
	.ascii	"__IPC0bits_t\000"
.LASF26:
	.ascii	"IC3IF\000"
.LASF30:
	.ascii	"IC4EIF\000"
.LASF67:
	.ascii	"endCount\000"
.LASF84:
	.ascii	"coreTmr\000"
.LASF38:
	.ascii	"T6IF\000"
.LASF77:
	.ascii	"CORETIMER_Start\000"
.LASF27:
	.ascii	"OC3IF\000"
.LASF62:
	.ascii	"callback\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

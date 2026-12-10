	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "peripheral/pins.c"
	.section	.text.PPS_Setup,"ax",@progbits
	.align	2
	.globl	PPS_Setup
.LFB12 = .
	.loc 1 6 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	PPS_Setup
	.type	PPS_Setup, @function
PPS_Setup:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 8 4 view .LVU1
	.loc 1 9 11 is_stmt 0 view .LVU2
	li	$3,-1432813568			# 0xffffffffaa990000
	.loc 1 8 11 view .LVU3
	lui	$2,%hi(SYSKEY)
	.loc 1 9 11 view .LVU4
	addiu	$3,$3,26197
	.loc 1 8 11 view .LVU5
	sw	$0,%lo(SYSKEY)($2)
	.loc 1 9 4 is_stmt 1 view .LVU6
	.loc 1 9 11 is_stmt 0 view .LVU7
	sw	$3,%lo(SYSKEY)($2)
	.loc 1 10 4 is_stmt 1 view .LVU8
	.loc 1 10 11 is_stmt 0 view .LVU9
	li	$3,1432748032			# 0x55660000
	ori	$3,$3,0x99aa
	sw	$3,%lo(SYSKEY)($2)
	.loc 1 13 4 is_stmt 1 view .LVU10
	.loc 1 13 10 is_stmt 0 view .LVU11
	li	$3,1			# 0x1
	sw	$3,%lo(U4RXR)($2)
	.loc 1 15 4 is_stmt 1 view .LVU12
	.loc 1 15 10 is_stmt 0 view .LVU13
	li	$3,2			# 0x2
	sw	$3,%lo(RPE3R)($2)
	.loc 1 19 4 is_stmt 1 view .LVU14
	.loc 1 19 11 is_stmt 0 view .LVU15
	li	$3,858980352			# 0x33330000
	addiu	$3,$3,13107
	sw	$3,%lo(SYSKEY)($2)
	.loc 1 20 1 view .LVU16
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	PPS_Setup
.LFE12:
	.size	PPS_Setup, .-PPS_Setup
	.section	.text.PINS_Initialize,"ax",@progbits
	.align	2
	.globl	PINS_Initialize
.LFB13 = .
	.loc 1 23 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	PINS_Initialize
	.type	PINS_Initialize, @function
PINS_Initialize:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 24 4 view .LVU18
	.loc 1 24 11 is_stmt 0 view .LVU19
	lui	$2,%hi(ANSELA)
	sw	$0,%lo(ANSELA)($2)
	.loc 1 25 4 is_stmt 1 view .LVU20
	.loc 1 25 11 is_stmt 0 view .LVU21
	sw	$0,%lo(ANSELB)($2)
	.loc 1 26 4 is_stmt 1 view .LVU22
	.loc 1 26 11 is_stmt 0 view .LVU23
	sw	$0,%lo(ANSELC)($2)
	.loc 1 27 4 is_stmt 1 view .LVU24
	.loc 1 27 11 is_stmt 0 view .LVU25
	sw	$0,%lo(ANSELD)($2)
	.loc 1 28 4 is_stmt 1 view .LVU26
	.loc 1 28 11 is_stmt 0 view .LVU27
	sw	$0,%lo(ANSELE)($2)
	.loc 1 29 4 is_stmt 1 view .LVU28
	.loc 1 29 11 is_stmt 0 view .LVU29
	sw	$0,%lo(ANSELG)($2)
	.loc 1 31 5 is_stmt 1 view .LVU30
	.loc 1 31 22 is_stmt 0 view .LVU31
	lhu	$4,%lo(TRISG)($2)
	li	$3,1			# 0x1
	ins	$4,$3,9,1
	sh	$4,%lo(TRISG)($2)
	.loc 1 32 5 is_stmt 1 view .LVU32
	.loc 1 32 22 is_stmt 0 view .LVU33
	lhu	$4,%lo(TRISE)($2)
	ins	$4,$0,3,1
	sh	$4,%lo(TRISE)($2)
	.loc 1 35 5 is_stmt 1 view .LVU34
	.loc 1 35 22 is_stmt 0 view .LVU35
	lhu	$4,%lo(TRISA)($2)
	ins	$4,$0,6,1
	sh	$4,%lo(TRISA)($2)
	.loc 1 36 5 is_stmt 1 view .LVU36
	.loc 1 36 20 is_stmt 0 view .LVU37
	lhu	$4,%lo(LATA)($2)
	ins	$4,$0,6,1
	sh	$4,%lo(LATA)($2)
	.loc 1 38 5 is_stmt 1 view .LVU38
	.loc 1 38 22 is_stmt 0 view .LVU39
	lhu	$5,%lo(TRISA)($2)
.LBB4 = .
.LBB5 = .
	.loc 1 8 11 view .LVU40
	lui	$4,%hi(SYSKEY)
.LBE5 = .
.LBE4 = .
	.loc 1 38 22 view .LVU41
	ins	$5,$0,7,1
	sh	$5,%lo(TRISA)($2)
	.loc 1 39 5 is_stmt 1 view .LVU42
	.loc 1 39 20 is_stmt 0 view .LVU43
	lhu	$5,%lo(LATA)($2)
	ins	$5,$0,7,1
	sh	$5,%lo(LATA)($2)
	.loc 1 41 5 is_stmt 1 view .LVU44
	.loc 1 41 22 is_stmt 0 view .LVU45
	lhu	$5,%lo(TRISE)($2)
	ins	$5,$0,0,1
	sh	$5,%lo(TRISE)($2)
	.loc 1 42 5 is_stmt 1 view .LVU46
	.loc 1 42 20 is_stmt 0 view .LVU47
	lhu	$5,%lo(LATE)($2)
	ins	$5,$0,0,1
	sh	$5,%lo(LATE)($2)
	.loc 1 44 5 is_stmt 1 view .LVU48
	.loc 1 44 22 is_stmt 0 view .LVU49
	lhu	$5,%lo(TRISE)($2)
	ins	$5,$0,1,1
	sh	$5,%lo(TRISE)($2)
	.loc 1 45 5 is_stmt 1 view .LVU50
	.loc 1 45 20 is_stmt 0 view .LVU51
	lhu	$5,%lo(LATE)($2)
	ins	$5,$0,1,1
	sh	$5,%lo(LATE)($2)
	.loc 1 48 5 is_stmt 1 view .LVU52
	.loc 1 48 23 is_stmt 0 view .LVU53
	lhu	$5,%lo(TRISD)($2)
	ins	$5,$3,10,1
	sh	$5,%lo(TRISD)($2)
	.loc 1 50 5 is_stmt 1 view .LVU54
	.loc 1 50 23 is_stmt 0 view .LVU55
	lhu	$5,%lo(TRISD)($2)
	ins	$5,$3,11,1
	sh	$5,%lo(TRISD)($2)
	.loc 1 53 5 is_stmt 1 view .LVU56
	.loc 1 53 22 is_stmt 0 view .LVU57
	lhu	$5,%lo(TRISF)($2)
	ins	$5,$0,3,1
	sh	$5,%lo(TRISF)($2)
	.loc 1 54 5 is_stmt 1 view .LVU58
	.loc 1 54 20 is_stmt 0 view .LVU59
	lhu	$5,%lo(LATF)($2)
	ins	$5,$0,3,1
	sh	$5,%lo(LATF)($2)
	.loc 1 57 5 is_stmt 1 view .LVU60
	.loc 1 57 22 is_stmt 0 view .LVU61
	lhu	$5,%lo(TRISD)($2)
	ins	$5,$0,0,1
	sh	$5,%lo(TRISD)($2)
	.loc 1 58 5 is_stmt 1 view .LVU62
	.loc 1 58 20 is_stmt 0 view .LVU63
	lhu	$5,%lo(LATD)($2)
	ins	$5,$0,0,1
	sh	$5,%lo(LATD)($2)
	.loc 1 60 5 is_stmt 1 view .LVU64
	.loc 1 60 23 is_stmt 0 view .LVU65
	lhu	$5,%lo(TRISF)($2)
	ins	$5,$0,13,1
	sh	$5,%lo(TRISF)($2)
	.loc 1 61 5 is_stmt 1 view .LVU66
	.loc 1 61 21 is_stmt 0 view .LVU67
	lhu	$5,%lo(LATF)($2)
	ins	$5,$0,13,1
	sh	$5,%lo(LATF)($2)
	.loc 1 63 5 is_stmt 1 view .LVU68
	.loc 1 63 22 is_stmt 0 view .LVU69
	lhu	$5,%lo(TRISF)($2)
	ins	$5,$0,8,1
	sh	$5,%lo(TRISF)($2)
	.loc 1 64 5 is_stmt 1 view .LVU70
	.loc 1 64 20 is_stmt 0 view .LVU71
	lhu	$5,%lo(LATF)($2)
	ins	$5,$0,8,1
	sh	$5,%lo(LATF)($2)
	.loc 1 68 5 is_stmt 1 view .LVU72
	.loc 1 68 23 is_stmt 0 view .LVU73
	lhu	$5,%lo(TRISF)($2)
	ins	$5,$0,12,1
	sh	$5,%lo(TRISF)($2)
	.loc 1 69 5 is_stmt 1 view .LVU74
	.loc 1 69 21 is_stmt 0 view .LVU75
	lhu	$5,%lo(LATF)($2)
	ins	$5,$0,12,1
	sh	$5,%lo(LATF)($2)
	.loc 1 71 5 is_stmt 1 view .LVU76
	.loc 1 71 23 is_stmt 0 view .LVU77
	lhu	$5,%lo(TRISB)($2)
	ins	$5,$0,15,1
	sh	$5,%lo(TRISB)($2)
	.loc 1 72 5 is_stmt 1 view .LVU78
	.loc 1 72 21 is_stmt 0 view .LVU79
	lhu	$5,%lo(LATB)($2)
	ins	$5,$0,15,1
	sh	$5,%lo(LATB)($2)
	.loc 1 74 5 is_stmt 1 view .LVU80
	.loc 1 74 23 is_stmt 0 view .LVU81
	lhu	$5,%lo(TRISC)($2)
	ins	$5,$0,13,1
	sh	$5,%lo(TRISC)($2)
	.loc 1 75 5 is_stmt 1 view .LVU82
	.loc 1 75 21 is_stmt 0 view .LVU83
	lhu	$5,%lo(LATC)($2)
	ins	$5,$0,13,1
	sh	$5,%lo(LATC)($2)
	.loc 1 78 5 is_stmt 1 view .LVU84
	.loc 1 78 22 is_stmt 0 view .LVU85
	lhu	$5,%lo(TRISF)($2)
	ins	$5,$3,2,1
	sh	$5,%lo(TRISF)($2)
	.loc 1 80 5 is_stmt 1 view .LVU86
	.loc 1 80 22 is_stmt 0 view .LVU87
	lhu	$5,%lo(TRISB)($2)
	ins	$5,$3,8,1
	sh	$5,%lo(TRISB)($2)
	.loc 1 82 5 is_stmt 1 view .LVU88
	.loc 1 82 23 is_stmt 0 view .LVU89
	lhu	$5,%lo(TRISB)($2)
	ins	$5,$3,10,1
	sh	$5,%lo(TRISB)($2)
	.loc 1 87 5 is_stmt 1 view .LVU90
.LBB7 = .
.LBI4 = .
	.loc 1 5 6 view .LVU91
.LBB6 = .
	.loc 1 8 4 view .LVU92
	.loc 1 9 11 is_stmt 0 view .LVU93
	li	$2,-1432813568			# 0xffffffffaa990000
	addiu	$2,$2,26197
	.loc 1 8 11 view .LVU94
	sw	$0,%lo(SYSKEY)($4)
	.loc 1 9 4 is_stmt 1 view .LVU95
	.loc 1 9 11 is_stmt 0 view .LVU96
	sw	$2,%lo(SYSKEY)($4)
	.loc 1 10 4 is_stmt 1 view .LVU97
	.loc 1 10 11 is_stmt 0 view .LVU98
	li	$2,1432748032			# 0x55660000
	ori	$2,$2,0x99aa
	sw	$2,%lo(SYSKEY)($4)
	.loc 1 13 4 is_stmt 1 view .LVU99
	.loc 1 15 10 is_stmt 0 view .LVU100
	li	$2,2			# 0x2
	.loc 1 13 10 view .LVU101
	sw	$3,%lo(U4RXR)($4)
	.loc 1 15 4 is_stmt 1 view .LVU102
	.loc 1 15 10 is_stmt 0 view .LVU103
	sw	$2,%lo(RPE3R)($4)
	.loc 1 19 4 is_stmt 1 view .LVU104
	.loc 1 19 11 is_stmt 0 view .LVU105
	li	$2,858980352			# 0x33330000
	addiu	$2,$2,13107
	sw	$2,%lo(SYSKEY)($4)
.LBE6 = .
.LBE7 = .
	.loc 1 88 1 view .LVU106
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	PINS_Initialize
.LFE13:
	.size	PINS_Initialize, .-PINS_Initialize
	.section	.text.GPIO_PortRead,"ax",@progbits
	.align	2
	.globl	GPIO_PortRead
.LVL0 = .
.LFB14 = .
	.loc 1 114 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortRead
	.type	GPIO_PortRead, @function
GPIO_PortRead:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 115 5 view .LVU108
	.loc 1 115 14 is_stmt 0 view .LVU109
	lui	$2,%hi(PORTA)
	.loc 1 115 42 view .LVU110
	sll	$4,$4,8
.LVL1 = .
	.loc 1 115 14 view .LVU111
	addiu	$2,$2,%lo(PORTA)
	.loc 1 116 1 view .LVU112
	lwx	$2,$4($2)
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortRead
.LFE14:
	.size	GPIO_PortRead, .-GPIO_PortRead
	.section	.text.GPIO_PortWrite,"ax",@progbits
	.align	2
	.globl	GPIO_PortWrite
.LVL2 = .
.LFB15 = .
	.loc 1 129 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortWrite
	.type	GPIO_PortWrite, @function
GPIO_PortWrite:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 130 5 view .LVU114
	.loc 1 130 55 is_stmt 0 view .LVU115
	lui	$2,%hi(LATA)
	.loc 1 130 83 view .LVU116
	sll	$4,$4,8
.LVL3 = .
	.loc 1 130 55 view .LVU117
	addiu	$2,$2,%lo(LATA)
	.loc 1 130 54 view .LVU118
	lwx	$3,$4($2)
	.loc 1 130 55 view .LVU119
	addu	$2,$2,$4
	.loc 1 130 112 view .LVU120
	xor	$6,$3,$6
.LVL4 = .
	.loc 1 130 112 view .LVU121
	and	$6,$6,$5
	xor	$6,$6,$3
	.loc 1 130 51 view .LVU122
	sw	$6,0($2)
	.loc 1 131 1 view .LVU123
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortWrite
.LFE15:
	.size	GPIO_PortWrite, .-GPIO_PortWrite
	.section	.text.GPIO_PortLatchRead,"ax",@progbits
	.align	2
	.globl	GPIO_PortLatchRead
.LVL5 = .
.LFB16 = .
	.loc 1 144 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortLatchRead
	.type	GPIO_PortLatchRead, @function
GPIO_PortLatchRead:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 145 5 view .LVU125
	.loc 1 145 14 is_stmt 0 view .LVU126
	lui	$2,%hi(LATA)
	.loc 1 145 41 view .LVU127
	sll	$4,$4,8
.LVL6 = .
	.loc 1 145 14 view .LVU128
	addiu	$2,$2,%lo(LATA)
	.loc 1 146 1 view .LVU129
	lwx	$2,$4($2)
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortLatchRead
.LFE16:
	.size	GPIO_PortLatchRead, .-GPIO_PortLatchRead
	.section	.text.GPIO_PortSet,"ax",@progbits
	.align	2
	.globl	GPIO_PortSet
.LVL7 = .
.LFB17 = .
	.loc 1 159 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortSet
	.type	GPIO_PortSet, @function
GPIO_PortSet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 160 5 view .LVU131
	.loc 1 160 6 is_stmt 0 view .LVU132
	lui	$2,%hi(LATASET)
	.loc 1 160 37 view .LVU133
	sll	$4,$4,8
.LVL8 = .
	.loc 1 160 6 view .LVU134
	addiu	$2,$2,%lo(LATASET)
	addu	$2,$2,$4
	.loc 1 160 55 view .LVU135
	sw	$5,0($2)
	.loc 1 161 1 view .LVU136
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortSet
.LFE17:
	.size	GPIO_PortSet, .-GPIO_PortSet
	.section	.text.GPIO_PortClear,"ax",@progbits
	.align	2
	.globl	GPIO_PortClear
.LVL9 = .
.LFB18 = .
	.loc 1 174 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortClear
	.type	GPIO_PortClear, @function
GPIO_PortClear:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 175 5 view .LVU138
	.loc 1 175 6 is_stmt 0 view .LVU139
	lui	$2,%hi(LATACLR)
	.loc 1 175 37 view .LVU140
	sll	$4,$4,8
.LVL10 = .
	.loc 1 175 6 view .LVU141
	addiu	$2,$2,%lo(LATACLR)
	addu	$2,$2,$4
	.loc 1 175 55 view .LVU142
	sw	$5,0($2)
	.loc 1 176 1 view .LVU143
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortClear
.LFE18:
	.size	GPIO_PortClear, .-GPIO_PortClear
	.section	.text.GPIO_PortToggle,"ax",@progbits
	.align	2
	.globl	GPIO_PortToggle
.LVL11 = .
.LFB19 = .
	.loc 1 189 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortToggle
	.type	GPIO_PortToggle, @function
GPIO_PortToggle:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 190 5 view .LVU145
	.loc 1 190 6 is_stmt 0 view .LVU146
	lui	$2,%hi(LATAINV)
	.loc 1 190 37 view .LVU147
	sll	$4,$4,8
.LVL12 = .
	.loc 1 190 6 view .LVU148
	addiu	$2,$2,%lo(LATAINV)
	addu	$2,$2,$4
	.loc 1 190 54 view .LVU149
	sw	$5,0($2)
	.loc 1 191 1 view .LVU150
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortToggle
.LFE19:
	.size	GPIO_PortToggle, .-GPIO_PortToggle
	.section	.text.GPIO_PortInputEnable,"ax",@progbits
	.align	2
	.globl	GPIO_PortInputEnable
.LVL13 = .
.LFB20 = .
	.loc 1 204 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortInputEnable
	.type	GPIO_PortInputEnable, @function
GPIO_PortInputEnable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 205 5 view .LVU152
	.loc 1 205 6 is_stmt 0 view .LVU153
	lui	$2,%hi(TRISASET)
	.loc 1 205 38 view .LVU154
	sll	$4,$4,8
.LVL14 = .
	.loc 1 205 6 view .LVU155
	addiu	$2,$2,%lo(TRISASET)
	addu	$2,$2,$4
	.loc 1 205 56 view .LVU156
	sw	$5,0($2)
	.loc 1 206 1 view .LVU157
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortInputEnable
.LFE20:
	.size	GPIO_PortInputEnable, .-GPIO_PortInputEnable
	.section	.text.GPIO_PortOutputEnable,"ax",@progbits
	.align	2
	.globl	GPIO_PortOutputEnable
.LVL15 = .
.LFB21 = .
	.loc 1 219 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	GPIO_PortOutputEnable
	.type	GPIO_PortOutputEnable, @function
GPIO_PortOutputEnable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 220 5 view .LVU159
	.loc 1 220 6 is_stmt 0 view .LVU160
	lui	$2,%hi(TRISACLR)
	.loc 1 220 38 view .LVU161
	sll	$4,$4,8
.LVL16 = .
	.loc 1 220 6 view .LVU162
	addiu	$2,$2,%lo(TRISACLR)
	addu	$2,$2,$4
	.loc 1 220 56 view .LVU163
	sw	$5,0($2)
	.loc 1 221 1 view .LVU164
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	GPIO_PortOutputEnable
.LFE21:
	.size	GPIO_PortOutputEnable, .-GPIO_PortOutputEnable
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
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 3 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 4 "../incs/peripheral/pins.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x1398
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF225
	.byte	0xc
	.4byte	.LASF226
	.4byte	.LASF227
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
	.uleb128 0x4
	.4byte	.LASF24
	.byte	0x3
	.2byte	0x11b
	.byte	0x16
	.4byte	0x30
	.uleb128 0x5
	.4byte	0x68
	.uleb128 0x6
	.4byte	.LASF8
	.byte	0x2
	.byte	0x58
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF9
	.byte	0x2
	.2byte	0x496
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF10
	.byte	0x2
	.2byte	0x5e0
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF11
	.byte	0x2
	.2byte	0x2c12
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2c28
	.byte	0x3
	.4byte	0x1a8
	.uleb128 0x9
	.4byte	.LASF12
	.byte	0x2
	.2byte	0x2c29
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF13
	.byte	0x2
	.2byte	0x2c2a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF14
	.byte	0x2
	.2byte	0x2c2b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF15
	.byte	0x2
	.2byte	0x2c2c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF16
	.byte	0x2
	.2byte	0x2c2d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF17
	.byte	0x2
	.2byte	0x2c2e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF18
	.byte	0x2
	.2byte	0x2c2f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF19
	.byte	0x2
	.2byte	0x2c30
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF20
	.byte	0x2
	.2byte	0x2c32
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF21
	.byte	0x2
	.2byte	0x2c33
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF22
	.byte	0x2
	.2byte	0x2c35
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF23
	.byte	0x2
	.2byte	0x2c36
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2c38
	.byte	0x3
	.4byte	0x1c4
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2c39
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2c27
	.byte	0x9
	.4byte	0x1d9
	.uleb128 0xc
	.4byte	0xb9
	.uleb128 0xc
	.4byte	0x1a8
	.byte	0
	.uleb128 0x4
	.4byte	.LASF25
	.byte	0x2
	.2byte	0x2c3b
	.byte	0x3
	.4byte	0x1c4
	.uleb128 0x5
	.4byte	0x1d9
	.uleb128 0xd
	.4byte	.LASF43
	.byte	0x2
	.2byte	0x2c3c
	.byte	0x1f
	.4byte	.LASF45
	.4byte	0x1e6
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF26
	.byte	0x2
	.2byte	0x2c3d
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF27
	.byte	0x2
	.2byte	0x2c3e
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF28
	.byte	0x2
	.2byte	0x2c41
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF29
	.byte	0x2
	.2byte	0x2c5c
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2c5e
	.byte	0x3
	.4byte	0x32e
	.uleb128 0x9
	.4byte	.LASF30
	.byte	0x2
	.2byte	0x2c5f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF31
	.byte	0x2
	.2byte	0x2c60
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF32
	.byte	0x2
	.2byte	0x2c61
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF33
	.byte	0x2
	.2byte	0x2c62
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF34
	.byte	0x2
	.2byte	0x2c63
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF35
	.byte	0x2
	.2byte	0x2c64
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF36
	.byte	0x2
	.2byte	0x2c65
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF37
	.byte	0x2
	.2byte	0x2c66
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF38
	.byte	0x2
	.2byte	0x2c68
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF39
	.byte	0x2
	.2byte	0x2c69
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF40
	.byte	0x2
	.2byte	0x2c6b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF41
	.byte	0x2
	.2byte	0x2c6c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2c6e
	.byte	0x3
	.4byte	0x34a
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2c6f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2c5d
	.byte	0x9
	.4byte	0x35f
	.uleb128 0xc
	.4byte	0x23f
	.uleb128 0xc
	.4byte	0x32e
	.byte	0
	.uleb128 0x4
	.4byte	.LASF42
	.byte	0x2
	.2byte	0x2c71
	.byte	0x3
	.4byte	0x34a
	.uleb128 0x5
	.4byte	0x35f
	.uleb128 0xd
	.4byte	.LASF44
	.byte	0x2
	.2byte	0x2c72
	.byte	0x1e
	.4byte	.LASF29
	.4byte	0x36c
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF46
	.byte	0x2
	.2byte	0x2c73
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF47
	.byte	0x2
	.2byte	0x2c74
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF48
	.byte	0x2
	.2byte	0x2c75
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF49
	.byte	0x2
	.2byte	0x2d51
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2d70
	.byte	0x3
	.4byte	0x500
	.uleb128 0x9
	.4byte	.LASF50
	.byte	0x2
	.2byte	0x2d71
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF51
	.byte	0x2
	.2byte	0x2d72
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF52
	.byte	0x2
	.2byte	0x2d73
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF53
	.byte	0x2
	.2byte	0x2d74
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF54
	.byte	0x2
	.2byte	0x2d75
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF55
	.byte	0x2
	.2byte	0x2d76
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF56
	.byte	0x2
	.2byte	0x2d77
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF57
	.byte	0x2
	.2byte	0x2d78
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF58
	.byte	0x2
	.2byte	0x2d79
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF59
	.byte	0x2
	.2byte	0x2d7a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF60
	.byte	0x2
	.2byte	0x2d7b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF61
	.byte	0x2
	.2byte	0x2d7c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF62
	.byte	0x2
	.2byte	0x2d7d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF63
	.byte	0x2
	.2byte	0x2d7e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF64
	.byte	0x2
	.2byte	0x2d7f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF65
	.byte	0x2
	.2byte	0x2d80
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2d82
	.byte	0x3
	.4byte	0x51c
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2d83
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2d6f
	.byte	0x9
	.4byte	0x531
	.uleb128 0xc
	.4byte	0x3c5
	.uleb128 0xc
	.4byte	0x500
	.byte	0
	.uleb128 0x4
	.4byte	.LASF66
	.byte	0x2
	.2byte	0x2d85
	.byte	0x3
	.4byte	0x51c
	.uleb128 0x5
	.4byte	0x531
	.uleb128 0xd
	.4byte	.LASF67
	.byte	0x2
	.2byte	0x2d86
	.byte	0x1f
	.4byte	.LASF68
	.4byte	0x53e
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2daa
	.byte	0x3
	.4byte	0x692
	.uleb128 0x9
	.4byte	.LASF69
	.byte	0x2
	.2byte	0x2dab
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF70
	.byte	0x2
	.2byte	0x2dac
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF71
	.byte	0x2
	.2byte	0x2dad
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF72
	.byte	0x2
	.2byte	0x2dae
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF73
	.byte	0x2
	.2byte	0x2daf
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF74
	.byte	0x2
	.2byte	0x2db0
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF75
	.byte	0x2
	.2byte	0x2db1
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF76
	.byte	0x2
	.2byte	0x2db2
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF77
	.byte	0x2
	.2byte	0x2db3
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF78
	.byte	0x2
	.2byte	0x2db4
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF79
	.byte	0x2
	.2byte	0x2db5
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF80
	.byte	0x2
	.2byte	0x2db6
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF81
	.byte	0x2
	.2byte	0x2db7
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF82
	.byte	0x2
	.2byte	0x2db8
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF83
	.byte	0x2
	.2byte	0x2db9
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF84
	.byte	0x2
	.2byte	0x2dba
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2dbc
	.byte	0x3
	.4byte	0x6ae
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2dbd
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2da9
	.byte	0x9
	.4byte	0x6c3
	.uleb128 0xc
	.4byte	0x557
	.uleb128 0xc
	.4byte	0x692
	.byte	0
	.uleb128 0x4
	.4byte	.LASF85
	.byte	0x2
	.2byte	0x2dbf
	.byte	0x3
	.4byte	0x6ae
	.uleb128 0x5
	.4byte	0x6c3
	.uleb128 0xd
	.4byte	.LASF86
	.byte	0x2
	.2byte	0x2dc0
	.byte	0x1e
	.4byte	.LASF87
	.4byte	0x6d0
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF88
	.byte	0x2
	.2byte	0x2ebb
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2ecf
	.byte	0x3
	.4byte	0x79c
	.uleb128 0x9
	.4byte	.LASF89
	.byte	0x2
	.2byte	0x2ed1
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF90
	.byte	0x2
	.2byte	0x2ed2
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF91
	.byte	0x2
	.2byte	0x2ed3
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF92
	.byte	0x2
	.2byte	0x2ed4
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF93
	.byte	0x2
	.2byte	0x2ed6
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF94
	.byte	0x2
	.2byte	0x2ed7
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF95
	.byte	0x2
	.2byte	0x2ed8
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF96
	.byte	0x2
	.2byte	0x2ed9
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2edb
	.byte	0x3
	.4byte	0x7b8
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2edc
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2ece
	.byte	0x9
	.4byte	0x7cd
	.uleb128 0xc
	.4byte	0x6f9
	.uleb128 0xc
	.4byte	0x79c
	.byte	0
	.uleb128 0x4
	.4byte	.LASF97
	.byte	0x2
	.2byte	0x2ede
	.byte	0x3
	.4byte	0x7b8
	.uleb128 0x5
	.4byte	0x7cd
	.uleb128 0xd
	.4byte	.LASF98
	.byte	0x2
	.2byte	0x2edf
	.byte	0x1f
	.4byte	.LASF99
	.4byte	0x7da
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2efd
	.byte	0x3
	.4byte	0x896
	.uleb128 0x9
	.4byte	.LASF100
	.byte	0x2
	.2byte	0x2eff
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF101
	.byte	0x2
	.2byte	0x2f00
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF102
	.byte	0x2
	.2byte	0x2f01
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF103
	.byte	0x2
	.2byte	0x2f02
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF104
	.byte	0x2
	.2byte	0x2f04
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF105
	.byte	0x2
	.2byte	0x2f05
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF106
	.byte	0x2
	.2byte	0x2f06
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF107
	.byte	0x2
	.2byte	0x2f07
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2f09
	.byte	0x3
	.4byte	0x8b2
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2f0a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2efc
	.byte	0x9
	.4byte	0x8c7
	.uleb128 0xc
	.4byte	0x7f3
	.uleb128 0xc
	.4byte	0x896
	.byte	0
	.uleb128 0x4
	.4byte	.LASF108
	.byte	0x2
	.2byte	0x2f0c
	.byte	0x3
	.4byte	0x8b2
	.uleb128 0x5
	.4byte	0x8c7
	.uleb128 0xd
	.4byte	.LASF109
	.byte	0x2
	.2byte	0x2f0d
	.byte	0x1e
	.4byte	.LASF110
	.4byte	0x8d4
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF111
	.byte	0x2
	.2byte	0x2fba
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2fcc
	.byte	0x3
	.4byte	0x9ff
	.uleb128 0x9
	.4byte	.LASF112
	.byte	0x2
	.2byte	0x2fcd
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF113
	.byte	0x2
	.2byte	0x2fce
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF114
	.byte	0x2
	.2byte	0x2fcf
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF115
	.byte	0x2
	.2byte	0x2fd0
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF116
	.byte	0x2
	.2byte	0x2fd1
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF117
	.byte	0x2
	.2byte	0x2fd2
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF118
	.byte	0x2
	.2byte	0x2fd4
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF119
	.byte	0x2
	.2byte	0x2fd5
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF120
	.byte	0x2
	.2byte	0x2fd6
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF121
	.byte	0x2
	.2byte	0x2fd7
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF122
	.byte	0x2
	.2byte	0x2fd8
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF123
	.byte	0x2
	.2byte	0x2fd9
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF124
	.byte	0x2
	.2byte	0x2fda
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x2fdc
	.byte	0x3
	.4byte	0xa1b
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x2fdd
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x2fcb
	.byte	0x9
	.4byte	0xa30
	.uleb128 0xc
	.4byte	0x8fd
	.uleb128 0xc
	.4byte	0x9ff
	.byte	0
	.uleb128 0x4
	.4byte	.LASF125
	.byte	0x2
	.2byte	0x2fdf
	.byte	0x3
	.4byte	0xa1b
	.uleb128 0x5
	.4byte	0xa30
	.uleb128 0xd
	.4byte	.LASF126
	.byte	0x2
	.2byte	0x2fe0
	.byte	0x1f
	.4byte	.LASF127
	.4byte	0xa3d
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3002
	.byte	0x3
	.4byte	0xb58
	.uleb128 0x9
	.4byte	.LASF128
	.byte	0x2
	.2byte	0x3003
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF129
	.byte	0x2
	.2byte	0x3004
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF130
	.byte	0x2
	.2byte	0x3005
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF131
	.byte	0x2
	.2byte	0x3006
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF132
	.byte	0x2
	.2byte	0x3007
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF133
	.byte	0x2
	.2byte	0x3008
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF134
	.byte	0x2
	.2byte	0x300a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF135
	.byte	0x2
	.2byte	0x300b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF136
	.byte	0x2
	.2byte	0x300c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF137
	.byte	0x2
	.2byte	0x300d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF138
	.byte	0x2
	.2byte	0x300e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF139
	.byte	0x2
	.2byte	0x300f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF140
	.byte	0x2
	.2byte	0x3010
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3012
	.byte	0x3
	.4byte	0xb74
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3013
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x3001
	.byte	0x9
	.4byte	0xb89
	.uleb128 0xc
	.4byte	0xa56
	.uleb128 0xc
	.4byte	0xb58
	.byte	0
	.uleb128 0x4
	.4byte	.LASF141
	.byte	0x2
	.2byte	0x3015
	.byte	0x3
	.4byte	0xb74
	.uleb128 0x5
	.4byte	0xb89
	.uleb128 0xd
	.4byte	.LASF142
	.byte	0x2
	.2byte	0x3016
	.byte	0x1e
	.4byte	.LASF143
	.4byte	0xb96
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF144
	.byte	0x2
	.2byte	0x30df
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x30f5
	.byte	0x3
	.4byte	0xc88
	.uleb128 0x9
	.4byte	.LASF145
	.byte	0x2
	.2byte	0x30f6
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF146
	.byte	0x2
	.2byte	0x30f7
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF147
	.byte	0x2
	.2byte	0x30f8
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF148
	.byte	0x2
	.2byte	0x30f9
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF149
	.byte	0x2
	.2byte	0x30fa
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF150
	.byte	0x2
	.2byte	0x30fb
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF151
	.byte	0x2
	.2byte	0x30fc
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF152
	.byte	0x2
	.2byte	0x30fd
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF153
	.byte	0x2
	.2byte	0x30fe
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF154
	.byte	0x2
	.2byte	0x30ff
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3101
	.byte	0x3
	.4byte	0xca4
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3102
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x30f4
	.byte	0x9
	.4byte	0xcb9
	.uleb128 0xc
	.4byte	0xbbf
	.uleb128 0xc
	.4byte	0xc88
	.byte	0
	.uleb128 0x4
	.4byte	.LASF155
	.byte	0x2
	.2byte	0x3104
	.byte	0x3
	.4byte	0xca4
	.uleb128 0x5
	.4byte	0xcb9
	.uleb128 0xd
	.4byte	.LASF156
	.byte	0x2
	.2byte	0x3105
	.byte	0x1f
	.4byte	.LASF157
	.4byte	0xcc6
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3123
	.byte	0x3
	.4byte	0xda8
	.uleb128 0x9
	.4byte	.LASF158
	.byte	0x2
	.2byte	0x3124
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF159
	.byte	0x2
	.2byte	0x3125
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF160
	.byte	0x2
	.2byte	0x3126
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF161
	.byte	0x2
	.2byte	0x3127
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF162
	.byte	0x2
	.2byte	0x3128
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF163
	.byte	0x2
	.2byte	0x3129
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF164
	.byte	0x2
	.2byte	0x312a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF165
	.byte	0x2
	.2byte	0x312b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF166
	.byte	0x2
	.2byte	0x312c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF167
	.byte	0x2
	.2byte	0x312d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x312f
	.byte	0x3
	.4byte	0xdc4
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3130
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x3122
	.byte	0x9
	.4byte	0xdd9
	.uleb128 0xc
	.4byte	0xcdf
	.uleb128 0xc
	.4byte	0xda8
	.byte	0
	.uleb128 0x4
	.4byte	.LASF168
	.byte	0x2
	.2byte	0x3132
	.byte	0x3
	.4byte	0xdc4
	.uleb128 0x5
	.4byte	0xdd9
	.uleb128 0xd
	.4byte	.LASF169
	.byte	0x2
	.2byte	0x3133
	.byte	0x1e
	.4byte	.LASF170
	.4byte	0xde6
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x320a
	.byte	0x3
	.4byte	0xeb5
	.uleb128 0x9
	.4byte	.LASF171
	.byte	0x2
	.2byte	0x320b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF172
	.byte	0x2
	.2byte	0x320c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF173
	.byte	0x2
	.2byte	0x320d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF174
	.byte	0x2
	.2byte	0x320e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF175
	.byte	0x2
	.2byte	0x320f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF176
	.byte	0x2
	.2byte	0x3210
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF177
	.byte	0x2
	.2byte	0x3212
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF178
	.byte	0x2
	.2byte	0x3214
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF179
	.byte	0x2
	.2byte	0x3215
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3217
	.byte	0x3
	.4byte	0xed1
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3218
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x3209
	.byte	0x9
	.4byte	0xee6
	.uleb128 0xc
	.4byte	0xdff
	.uleb128 0xc
	.4byte	0xeb5
	.byte	0
	.uleb128 0x4
	.4byte	.LASF180
	.byte	0x2
	.2byte	0x321a
	.byte	0x3
	.4byte	0xed1
	.uleb128 0x5
	.4byte	0xee6
	.uleb128 0xd
	.4byte	.LASF181
	.byte	0x2
	.2byte	0x321b
	.byte	0x1f
	.4byte	.LASF182
	.4byte	0xef3
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x323a
	.byte	0x3
	.4byte	0xfc2
	.uleb128 0x9
	.4byte	.LASF183
	.byte	0x2
	.2byte	0x323b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF184
	.byte	0x2
	.2byte	0x323c
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF185
	.byte	0x2
	.2byte	0x323d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF186
	.byte	0x2
	.2byte	0x323e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF187
	.byte	0x2
	.2byte	0x323f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF188
	.byte	0x2
	.2byte	0x3240
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF189
	.byte	0x2
	.2byte	0x3242
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF190
	.byte	0x2
	.2byte	0x3244
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF191
	.byte	0x2
	.2byte	0x3245
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3247
	.byte	0x3
	.4byte	0xfde
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3248
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x3239
	.byte	0x9
	.4byte	0xff3
	.uleb128 0xc
	.4byte	0xf0c
	.uleb128 0xc
	.4byte	0xfc2
	.byte	0
	.uleb128 0x4
	.4byte	.LASF192
	.byte	0x2
	.2byte	0x324a
	.byte	0x3
	.4byte	0xfde
	.uleb128 0x5
	.4byte	0xff3
	.uleb128 0xd
	.4byte	.LASF193
	.byte	0x2
	.2byte	0x324b
	.byte	0x1e
	.4byte	.LASF194
	.4byte	0x1000
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x7
	.4byte	.LASF195
	.byte	0x2
	.2byte	0x3313
	.byte	0x1a
	.4byte	0x75
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3329
	.byte	0x3
	.4byte	0x10f2
	.uleb128 0x9
	.4byte	.LASF196
	.byte	0x2
	.2byte	0x332a
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF197
	.byte	0x2
	.2byte	0x332b
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF198
	.byte	0x2
	.2byte	0x332d
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF199
	.byte	0x2
	.2byte	0x332e
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF200
	.byte	0x2
	.2byte	0x332f
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF201
	.byte	0x2
	.2byte	0x3330
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF202
	.byte	0x2
	.2byte	0x3332
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF203
	.byte	0x2
	.2byte	0x3333
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF204
	.byte	0x2
	.2byte	0x3334
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x9
	.4byte	.LASF205
	.byte	0x2
	.2byte	0x3335
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x8
	.byte	0x4
	.byte	0x2
	.2byte	0x3337
	.byte	0x3
	.4byte	0x110e
	.uleb128 0xa
	.ascii	"w\000"
	.byte	0x2
	.2byte	0x3338
	.byte	0xe
	.4byte	0x68
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xb
	.byte	0x4
	.byte	0x2
	.2byte	0x3328
	.byte	0x9
	.4byte	0x1123
	.uleb128 0xc
	.4byte	0x1029
	.uleb128 0xc
	.4byte	0x10f2
	.byte	0
	.uleb128 0x4
	.4byte	.LASF206
	.byte	0x2
	.2byte	0x333a
	.byte	0x3
	.4byte	0x110e
	.uleb128 0x5
	.4byte	0x1123
	.uleb128 0xd
	.4byte	.LASF207
	.byte	0x2
	.2byte	0x333b
	.byte	0x1f
	.4byte	.LASF208
	.4byte	0x1130
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF209
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF210
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF211
	.uleb128 0x4
	.4byte	.LASF212
	.byte	0x4
	.2byte	0x186
	.byte	0x12
	.4byte	0x68
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF213
	.byte	0x1
	.byte	0xda
	.byte	0x6
	.byte	0x1
	.4byte	.LFB21
	.4byte	.LFE21
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x11a8
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0xda
	.byte	0x26
	.4byte	0x115e
	.4byte	.LLST8
	.4byte	.LVUS8
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0xda
	.byte	0x35
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF214
	.byte	0x1
	.byte	0xcb
	.byte	0x6
	.byte	0x1
	.4byte	.LFB20
	.4byte	.LFE20
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x11e5
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0xcb
	.byte	0x25
	.4byte	0x115e
	.4byte	.LLST7
	.4byte	.LVUS7
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0xcb
	.byte	0x34
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF217
	.byte	0x1
	.byte	0xbc
	.byte	0x6
	.byte	0x1
	.4byte	.LFB19
	.4byte	.LFE19
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x1222
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0xbc
	.byte	0x20
	.4byte	0x115e
	.4byte	.LLST6
	.4byte	.LVUS6
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0xbc
	.byte	0x2f
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF218
	.byte	0x1
	.byte	0xad
	.byte	0x6
	.byte	0x1
	.4byte	.LFB18
	.4byte	.LFE18
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x125f
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0xad
	.byte	0x1f
	.4byte	0x115e
	.4byte	.LLST5
	.4byte	.LVUS5
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0xad
	.byte	0x2e
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF219
	.byte	0x1
	.byte	0x9e
	.byte	0x6
	.byte	0x1
	.4byte	.LFB17
	.4byte	.LFE17
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x129c
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0x9e
	.byte	0x1d
	.4byte	0x115e
	.4byte	.LLST4
	.4byte	.LVUS4
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0x9e
	.byte	0x2c
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.byte	0
	.uleb128 0x11
	.byte	0x1
	.4byte	.LASF222
	.byte	0x1
	.byte	0x8f
	.byte	0xa
	.byte	0x1
	.4byte	0x68
	.4byte	.LFB16
	.4byte	.LFE16
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x12cf
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0x8f
	.byte	0x27
	.4byte	0x115e
	.4byte	.LLST3
	.4byte	.LVUS3
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF220
	.byte	0x1
	.byte	0x80
	.byte	0x6
	.byte	0x1
	.4byte	.LFB15
	.4byte	.LFE15
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x1320
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0x80
	.byte	0x1f
	.4byte	0x115e
	.4byte	.LLST1
	.4byte	.LVUS1
	.uleb128 0x10
	.4byte	.LASF216
	.byte	0x1
	.byte	0x80
	.byte	0x2e
	.4byte	0x68
	.byte	0x1
	.byte	0x55
	.uleb128 0xf
	.4byte	.LASF221
	.byte	0x1
	.byte	0x80
	.byte	0x3d
	.4byte	0x68
	.4byte	.LLST2
	.4byte	.LVUS2
	.byte	0
	.uleb128 0x11
	.byte	0x1
	.4byte	.LASF223
	.byte	0x1
	.byte	0x71
	.byte	0xa
	.byte	0x1
	.4byte	0x68
	.4byte	.LFB14
	.4byte	.LFE14
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x1353
	.uleb128 0xf
	.4byte	.LASF215
	.byte	0x1
	.byte	0x71
	.byte	0x22
	.4byte	0x115e
	.4byte	.LLST0
	.4byte	.LVUS0
	.byte	0
	.uleb128 0xe
	.byte	0x1
	.4byte	.LASF224
	.byte	0x1
	.byte	0x16
	.byte	0x6
	.byte	0x1
	.4byte	.LFB13
	.4byte	.LFE13
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x137f
	.uleb128 0x12
	.4byte	0x137f
	.4byte	.LBI4
	.byte	.LVU91
	.4byte	.Ldebug_ranges0+0
	.byte	0x1
	.byte	0x57
	.byte	0x5
	.byte	0
	.uleb128 0x13
	.byte	0x1
	.4byte	.LASF228
	.byte	0x1
	.byte	0x5
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x14
	.4byte	0x137f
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
	.uleb128 0x7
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
	.uleb128 0x8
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
	.uleb128 0x9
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
	.uleb128 0xa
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
	.uleb128 0xb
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
	.uleb128 0xc
	.uleb128 0xd
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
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
	.uleb128 0xe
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
	.uleb128 0xf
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
	.uleb128 0x10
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
	.uleb128 0x11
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
	.uleb128 0xa
	.uleb128 0x2117
	.uleb128 0xc
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x12
	.uleb128 0x1d
	.byte	0
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x52
	.uleb128 0x1
	.uleb128 0x2138
	.uleb128 0xb
	.uleb128 0x55
	.uleb128 0x6
	.uleb128 0x58
	.uleb128 0xb
	.uleb128 0x59
	.uleb128 0xb
	.uleb128 0x57
	.uleb128 0xb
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
	.uleb128 0x20
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x14
	.uleb128 0x2e
	.byte	0
	.uleb128 0x31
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
.LVUS8:
	.uleb128 0
	.uleb128 .LVU162
	.uleb128 .LVU162
	.uleb128 0
.LLST8:
	.4byte	.LVL15
	.4byte	.LVL16
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL16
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
.LVUS7:
	.uleb128 0
	.uleb128 .LVU155
	.uleb128 .LVU155
	.uleb128 0
.LLST7:
	.4byte	.LVL13
	.4byte	.LVL14
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL14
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
.LVUS6:
	.uleb128 0
	.uleb128 .LVU148
	.uleb128 .LVU148
	.uleb128 0
.LLST6:
	.4byte	.LVL11
	.4byte	.LVL12
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL12
	.4byte	.LFE19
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
.LVUS5:
	.uleb128 0
	.uleb128 .LVU141
	.uleb128 .LVU141
	.uleb128 0
.LLST5:
	.4byte	.LVL9
	.4byte	.LVL10
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL10
	.4byte	.LFE18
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
.LVUS4:
	.uleb128 0
	.uleb128 .LVU134
	.uleb128 .LVU134
	.uleb128 0
.LLST4:
	.4byte	.LVL7
	.4byte	.LVL8
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL8
	.4byte	.LFE17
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
.LVUS3:
	.uleb128 0
	.uleb128 .LVU128
	.uleb128 .LVU128
	.uleb128 0
.LLST3:
	.4byte	.LVL5
	.4byte	.LVL6
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL6
	.4byte	.LFE16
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
	.uleb128 .LVU117
	.uleb128 .LVU117
	.uleb128 0
.LLST1:
	.4byte	.LVL2
	.4byte	.LVL3
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL3
	.4byte	.LFE15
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
.LVUS2:
	.uleb128 0
	.uleb128 .LVU121
	.uleb128 .LVU121
	.uleb128 0
.LLST2:
	.4byte	.LVL2
	.4byte	.LVL4
	.2byte	0x1
	.byte	0x56
	.4byte	.LVL4
	.4byte	.LFE15
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x6
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS0:
	.uleb128 0
	.uleb128 .LVU111
	.uleb128 .LVU111
	.uleb128 0
.LLST0:
	.4byte	.LVL0
	.4byte	.LVL1
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL1
	.4byte	.LFE14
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
	.section	.debug_aranges,"",@progbits
	.4byte	0x64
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
	.4byte	0
	.4byte	0
	.section	.debug_ranges,"",@progbits
.Ldebug_ranges0:
	.4byte	.LBB4
	.4byte	.LBE4
	.4byte	.LBB7
	.4byte	.LBE7
	.4byte	0
	.4byte	0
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
	.4byte	0
	.4byte	0
	.section	.debug_line,"",@progbits
.Ldebug_line0:
	.section	.debug_str,"MS",@progbits,1
.LASF26:
	.ascii	"TRISACLR\000"
.LASF177:
	.ascii	"TRISF8\000"
.LASF40:
	.ascii	"LATA14\000"
.LASF41:
	.ascii	"LATA15\000"
.LASF142:
	.ascii	"LATDbits\000"
.LASF167:
	.ascii	"LATE9\000"
.LASF48:
	.ascii	"LATAINV\000"
.LASF158:
	.ascii	"LATE0\000"
.LASF159:
	.ascii	"LATE1\000"
.LASF178:
	.ascii	"TRISF12\000"
.LASF179:
	.ascii	"TRISF13\000"
.LASF162:
	.ascii	"LATE4\000"
.LASF163:
	.ascii	"LATE5\000"
.LASF164:
	.ascii	"LATE6\000"
.LASF63:
	.ascii	"TRISB13\000"
.LASF207:
	.ascii	"TRISGbits\000"
.LASF9:
	.ascii	"U4RXR\000"
.LASF220:
	.ascii	"GPIO_PortWrite\000"
.LASF45:
	.ascii	"TRISA\000"
.LASF68:
	.ascii	"TRISB\000"
.LASF99:
	.ascii	"TRISC\000"
.LASF127:
	.ascii	"TRISD\000"
.LASF157:
	.ascii	"TRISE\000"
.LASF182:
	.ascii	"TRISF\000"
.LASF208:
	.ascii	"TRISG\000"
.LASF0:
	.ascii	"long long unsigned int\000"
.LASF46:
	.ascii	"LATACLR\000"
.LASF39:
	.ascii	"LATA10\000"
.LASF190:
	.ascii	"LATF12\000"
.LASF191:
	.ascii	"LATF13\000"
.LASF196:
	.ascii	"TRISG0\000"
.LASF197:
	.ascii	"TRISG1\000"
.LASF138:
	.ascii	"LATD13\000"
.LASF44:
	.ascii	"LATAbits\000"
.LASF198:
	.ascii	"TRISG6\000"
.LASF199:
	.ascii	"TRISG7\000"
.LASF200:
	.ascii	"TRISG8\000"
.LASF201:
	.ascii	"TRISG9\000"
.LASF5:
	.ascii	"long long int\000"
.LASF3:
	.ascii	"signed char\000"
.LASF214:
	.ascii	"GPIO_PortInputEnable\000"
.LASF102:
	.ascii	"LATC3\000"
.LASF126:
	.ascii	"TRISDbits\000"
.LASF183:
	.ascii	"LATF0\000"
.LASF184:
	.ascii	"LATF1\000"
.LASF185:
	.ascii	"LATF2\000"
.LASF42:
	.ascii	"__LATAbits_t\000"
.LASF187:
	.ascii	"LATF4\000"
.LASF188:
	.ascii	"LATF5\000"
.LASF189:
	.ascii	"LATF8\000"
.LASF27:
	.ascii	"TRISASET\000"
.LASF210:
	.ascii	"long int\000"
.LASF70:
	.ascii	"LATB1\000"
.LASF71:
	.ascii	"LATB2\000"
.LASF108:
	.ascii	"__LATCbits_t\000"
.LASF212:
	.ascii	"GPIO_PORT\000"
.LASF228:
	.ascii	"PPS_Setup\000"
.LASF168:
	.ascii	"__LATEbits_t\000"
.LASF105:
	.ascii	"LATC13\000"
.LASF186:
	.ascii	"LATF3\000"
.LASF193:
	.ascii	"LATFbits\000"
.LASF11:
	.ascii	"ANSELA\000"
.LASF49:
	.ascii	"ANSELB\000"
.LASF216:
	.ascii	"mask\000"
.LASF43:
	.ascii	"TRISAbits\000"
.LASF47:
	.ascii	"LATASET\000"
.LASF215:
	.ascii	"port\000"
.LASF221:
	.ascii	"value\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF88:
	.ascii	"ANSELC\000"
.LASF12:
	.ascii	"TRISA0\000"
.LASF13:
	.ascii	"TRISA1\000"
.LASF14:
	.ascii	"TRISA2\000"
.LASF15:
	.ascii	"TRISA3\000"
.LASF16:
	.ascii	"TRISA4\000"
.LASF17:
	.ascii	"TRISA5\000"
.LASF18:
	.ascii	"TRISA6\000"
.LASF19:
	.ascii	"TRISA7\000"
.LASF20:
	.ascii	"TRISA9\000"
.LASF209:
	.ascii	"long unsigned int\000"
.LASF213:
	.ascii	"GPIO_PortOutputEnable\000"
.LASF206:
	.ascii	"__TRISGbits_t\000"
.LASF28:
	.ascii	"PORTA\000"
.LASF109:
	.ascii	"LATCbits\000"
.LASF7:
	.ascii	"short unsigned int\000"
.LASF218:
	.ascii	"GPIO_PortClear\000"
.LASF119:
	.ascii	"TRISD10\000"
.LASF120:
	.ascii	"TRISD11\000"
.LASF121:
	.ascii	"TRISD12\000"
.LASF122:
	.ascii	"TRISD13\000"
.LASF123:
	.ascii	"TRISD14\000"
.LASF124:
	.ascii	"TRISD15\000"
.LASF202:
	.ascii	"TRISG12\000"
.LASF203:
	.ascii	"TRISG13\000"
.LASF204:
	.ascii	"TRISG14\000"
.LASF205:
	.ascii	"TRISG15\000"
.LASF225:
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
.LASF135:
	.ascii	"LATD10\000"
.LASF136:
	.ascii	"LATD11\000"
.LASF50:
	.ascii	"TRISB0\000"
.LASF51:
	.ascii	"TRISB1\000"
.LASF52:
	.ascii	"TRISB2\000"
.LASF53:
	.ascii	"TRISB3\000"
.LASF54:
	.ascii	"TRISB4\000"
.LASF55:
	.ascii	"TRISB5\000"
.LASF56:
	.ascii	"TRISB6\000"
.LASF57:
	.ascii	"TRISB7\000"
.LASF58:
	.ascii	"TRISB8\000"
.LASF59:
	.ascii	"TRISB9\000"
.LASF25:
	.ascii	"__TRISAbits_t\000"
.LASF66:
	.ascii	"__TRISBbits_t\000"
.LASF30:
	.ascii	"LATA0\000"
.LASF31:
	.ascii	"LATA1\000"
.LASF32:
	.ascii	"LATA2\000"
.LASF33:
	.ascii	"LATA3\000"
.LASF34:
	.ascii	"LATA4\000"
.LASF35:
	.ascii	"LATA5\000"
.LASF36:
	.ascii	"LATA6\000"
.LASF37:
	.ascii	"LATA7\000"
.LASF125:
	.ascii	"__TRISDbits_t\000"
.LASF29:
	.ascii	"LATA\000"
.LASF87:
	.ascii	"LATB\000"
.LASF110:
	.ascii	"LATC\000"
.LASF143:
	.ascii	"LATD\000"
.LASF170:
	.ascii	"LATE\000"
.LASF194:
	.ascii	"LATF\000"
.LASF130:
	.ascii	"LATD2\000"
.LASF180:
	.ascii	"__TRISFbits_t\000"
.LASF8:
	.ascii	"SYSKEY\000"
.LASF10:
	.ascii	"RPE3R\000"
.LASF93:
	.ascii	"TRISC12\000"
.LASF94:
	.ascii	"TRISC13\000"
.LASF95:
	.ascii	"TRISC14\000"
.LASF96:
	.ascii	"TRISC15\000"
.LASF89:
	.ascii	"TRISC1\000"
.LASF90:
	.ascii	"TRISC2\000"
.LASF91:
	.ascii	"TRISC3\000"
.LASF92:
	.ascii	"TRISC4\000"
.LASF111:
	.ascii	"ANSELD\000"
.LASF144:
	.ascii	"ANSELE\000"
.LASF195:
	.ascii	"ANSELG\000"
.LASF98:
	.ascii	"TRISCbits\000"
.LASF223:
	.ascii	"GPIO_PortRead\000"
.LASF104:
	.ascii	"LATC12\000"
.LASF6:
	.ascii	"unsigned char\000"
.LASF106:
	.ascii	"LATC14\000"
.LASF107:
	.ascii	"LATC15\000"
.LASF72:
	.ascii	"LATB3\000"
.LASF73:
	.ascii	"LATB4\000"
.LASF74:
	.ascii	"LATB5\000"
.LASF75:
	.ascii	"LATB6\000"
.LASF76:
	.ascii	"LATB7\000"
.LASF77:
	.ascii	"LATB8\000"
.LASF78:
	.ascii	"LATB9\000"
.LASF4:
	.ascii	"short int\000"
.LASF85:
	.ascii	"__LATBbits_t\000"
.LASF169:
	.ascii	"LATEbits\000"
.LASF141:
	.ascii	"__LATDbits_t\000"
.LASF112:
	.ascii	"TRISD0\000"
.LASF113:
	.ascii	"TRISD1\000"
.LASF114:
	.ascii	"TRISD2\000"
.LASF115:
	.ascii	"TRISD3\000"
.LASF116:
	.ascii	"TRISD4\000"
.LASF117:
	.ascii	"TRISD5\000"
.LASF118:
	.ascii	"TRISD9\000"
.LASF69:
	.ascii	"LATB0\000"
.LASF192:
	.ascii	"__LATFbits_t\000"
.LASF86:
	.ascii	"LATBbits\000"
.LASF211:
	.ascii	"char\000"
.LASF60:
	.ascii	"TRISB10\000"
.LASF61:
	.ascii	"TRISB11\000"
.LASF62:
	.ascii	"TRISB12\000"
.LASF227:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF64:
	.ascii	"TRISB14\000"
.LASF65:
	.ascii	"TRISB15\000"
.LASF100:
	.ascii	"LATC1\000"
.LASF101:
	.ascii	"LATC2\000"
.LASF137:
	.ascii	"LATD12\000"
.LASF103:
	.ascii	"LATC4\000"
.LASF219:
	.ascii	"GPIO_PortSet\000"
.LASF139:
	.ascii	"LATD14\000"
.LASF155:
	.ascii	"__TRISEbits_t\000"
.LASF156:
	.ascii	"TRISEbits\000"
.LASF140:
	.ascii	"LATD15\000"
.LASF79:
	.ascii	"LATB10\000"
.LASF80:
	.ascii	"LATB11\000"
.LASF81:
	.ascii	"LATB12\000"
.LASF82:
	.ascii	"LATB13\000"
.LASF83:
	.ascii	"LATB14\000"
.LASF84:
	.ascii	"LATB15\000"
.LASF222:
	.ascii	"GPIO_PortLatchRead\000"
.LASF145:
	.ascii	"TRISE0\000"
.LASF146:
	.ascii	"TRISE1\000"
.LASF147:
	.ascii	"TRISE2\000"
.LASF148:
	.ascii	"TRISE3\000"
.LASF149:
	.ascii	"TRISE4\000"
.LASF150:
	.ascii	"TRISE5\000"
.LASF151:
	.ascii	"TRISE6\000"
.LASF152:
	.ascii	"TRISE7\000"
.LASF153:
	.ascii	"TRISE8\000"
.LASF154:
	.ascii	"TRISE9\000"
.LASF224:
	.ascii	"PINS_Initialize\000"
.LASF181:
	.ascii	"TRISFbits\000"
.LASF97:
	.ascii	"__TRISCbits_t\000"
.LASF128:
	.ascii	"LATD0\000"
.LASF129:
	.ascii	"LATD1\000"
.LASF67:
	.ascii	"TRISBbits\000"
.LASF131:
	.ascii	"LATD3\000"
.LASF132:
	.ascii	"LATD4\000"
.LASF133:
	.ascii	"LATD5\000"
.LASF134:
	.ascii	"LATD9\000"
.LASF160:
	.ascii	"LATE2\000"
.LASF21:
	.ascii	"TRISA10\000"
.LASF161:
	.ascii	"LATE3\000"
.LASF22:
	.ascii	"TRISA14\000"
.LASF23:
	.ascii	"TRISA15\000"
.LASF217:
	.ascii	"GPIO_PortToggle\000"
.LASF38:
	.ascii	"LATA9\000"
.LASF165:
	.ascii	"LATE7\000"
.LASF166:
	.ascii	"LATE8\000"
.LASF226:
	.ascii	"peripheral/pins.c\000"
.LASF2:
	.ascii	"double\000"
.LASF24:
	.ascii	"uint32_t\000"
.LASF171:
	.ascii	"TRISF0\000"
.LASF172:
	.ascii	"TRISF1\000"
.LASF173:
	.ascii	"TRISF2\000"
.LASF174:
	.ascii	"TRISF3\000"
.LASF175:
	.ascii	"TRISF4\000"
.LASF176:
	.ascii	"TRISF5\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

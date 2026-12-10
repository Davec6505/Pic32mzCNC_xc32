	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "peripheral/uart4.c"
	.section	.text.UART4_Initialize,"ax",@progbits
	.align	2
	.globl	UART4_Initialize
.LFB12 = .
	.loc 1 65 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_Initialize
	.type	UART4_Initialize, @function
UART4_Initialize:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 67 5 view .LVU1
	.loc 1 67 15 is_stmt 0 view .LVU2
	lui	$3,%hi(U4MODECLR)
	li	$5,32832			# 0x8040
	sw	$5,%lo(U4MODECLR)($3)
	.loc 1 72 5 is_stmt 1 view .LVU3
	.loc 1 72 14 is_stmt 0 view .LVU4
	li	$5,37888			# 0x9400
	sw	$5,%lo(U4STASET)($3)
	.loc 1 91 4 is_stmt 1 view .LVU5
	.loc 1 91 10 is_stmt 0 view .LVU6
	li	$5,26			# 0x1a
	sw	$5,%lo(U4BRG)($3)
	.loc 1 94 5 is_stmt 1 view .LVU7
	.loc 1 94 13 is_stmt 0 view .LVU8
	lui	$2,%hi(IEC5CLR)
	li	$5,1024			# 0x400
	sw	$5,%lo(IEC5CLR)($2)
	.loc 1 95 5 is_stmt 1 view .LVU9
	.loc 1 95 13 is_stmt 0 view .LVU10
	li	$4,2048			# 0x800
	.loc 1 96 13 view .LVU11
	li	$7,4096			# 0x1000
	.loc 1 97 14 view .LVU12
	li	$5,192			# 0xc0
	.loc 1 95 13 view .LVU13
	sw	$4,%lo(IEC5CLR)($2)
	.loc 1 96 5 is_stmt 1 view .LVU14
	.loc 1 96 13 is_stmt 0 view .LVU15
	sw	$7,%lo(IEC5CLR)($2)
	.loc 1 97 5 is_stmt 1 view .LVU16
	.loc 1 97 14 is_stmt 0 view .LVU17
	sw	$5,%lo(U4STACLR)($3)
	.loc 1 98 5 is_stmt 1 view .LVU18
	.loc 1 98 13 is_stmt 0 view .LVU19
	sw	$4,%lo(IFS5CLR)($2)
	.loc 1 102 4 is_stmt 1 view .LVU20
	.loc 1 102 46 is_stmt 0 view .LVU21
	lw	$6,%lo(U4MODE)($3)
	.loc 1 108 22 view .LVU22
	li	$5,2			# 0x2
	.loc 1 102 46 view .LVU23
	ins	$6,$0,1,2
	.loc 1 102 11 view .LVU24
	sw	$6,%lo(U4MODE)($3)
	.loc 1 103 4 is_stmt 1 view .LVU25
	.loc 1 103 46 is_stmt 0 view .LVU26
	lw	$6,%lo(U4MODE)($3)
	.loc 1 109 22 view .LVU27
	li	$8,1			# 0x1
	.loc 1 103 46 view .LVU28
	ins	$6,$0,0,1
	.loc 1 103 11 view .LVU29
	sw	$6,%lo(U4MODE)($3)
	.loc 1 108 5 is_stmt 1 view .LVU30
	.loc 1 108 22 is_stmt 0 view .LVU31
	lw	$6,%lo(IPC42)($2)
	ins	$6,$5,26,3
	sw	$6,%lo(IPC42)($2)
	.loc 1 109 5 is_stmt 1 view .LVU32
	.loc 1 109 22 is_stmt 0 view .LVU33
	lw	$6,%lo(IPC42)($2)
	ins	$6,$8,24,2
	sw	$6,%lo(IPC42)($2)
	.loc 1 110 5 is_stmt 1 view .LVU34
	.loc 1 110 22 is_stmt 0 view .LVU35
	lw	$6,%lo(IPC43)($2)
	ins	$6,$5,2,3
	sw	$6,%lo(IPC43)($2)
	.loc 1 111 5 is_stmt 1 view .LVU36
	.loc 1 111 22 is_stmt 0 view .LVU37
	lw	$6,%lo(IPC43)($2)
	ins	$6,$5,0,2
	.loc 1 117 15 view .LVU38
	li	$5,32768			# 0x8000
	.loc 1 111 22 view .LVU39
	sw	$6,%lo(IPC43)($2)
	.loc 1 117 5 is_stmt 1 view .LVU40
	.loc 1 117 15 is_stmt 0 view .LVU41
	sw	$5,%lo(U4MODESET)($3)
	.loc 1 122 5 is_stmt 1 view .LVU42
	.loc 1 122 13 is_stmt 0 view .LVU43
	sw	$4,%lo(IEC5SET)($2)
	.loc 1 123 5 is_stmt 1 view .LVU44
	.loc 1 123 13 is_stmt 0 view .LVU45
	sw	$7,%lo(IEC5CLR)($2)
	.loc 1 125 1 view .LVU46
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_Initialize
.LFE12:
	.size	UART4_Initialize, .-UART4_Initialize
	.section	.text.UART4_ReadAvailable,"ax",@progbits
	.align	2
	.globl	UART4_ReadAvailable
.LFB13 = .
	.loc 1 133 31 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_ReadAvailable
	.type	UART4_ReadAvailable, @function
UART4_ReadAvailable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 134 5 view .LVU48
	.loc 1 134 14 is_stmt 0 view .LVU49
	lui	$3,%hi(uart4_rx_s)
	addiu	$3,$3,%lo(uart4_rx_s)
	lhu	$2,4($3)
	.loc 1 135 14 view .LVU50
	lhu	$3,6($3)
	.loc 1 134 14 view .LVU51
	andi	$2,$2,0xffff
.LVL0 = .
	.loc 1 135 5 is_stmt 1 view .LVU52
	.loc 1 135 14 is_stmt 0 view .LVU53
	andi	$3,$3,0xffff
.LVL1 = .
	.loc 1 138 5 is_stmt 1 view .LVU54
	.loc 1 138 8 is_stmt 0 view .LVU55
	sltu	$4,$2,$3
.LVL2 = .
	.loc 1 138 8 view .LVU56
	bne	$4,$0,.L4
	subu	$2,$2,$3

	.loc 1 139 9 is_stmt 1 view .LVU57
	.loc 1 139 21 is_stmt 0 view .LVU58
	jr	$31
	nop

.L4:
	.loc 1 141 9 is_stmt 1 view .LVU59
	.loc 1 142 1 is_stmt 0 view .LVU60
	jr	$31
	addiu	$2,$2,128

	.set	macro
	.set	reorder
	.end	UART4_ReadAvailable
.LFE13:
	.size	UART4_ReadAvailable, .-UART4_ReadAvailable
	.section	.text.UART4_ReadByte,"ax",@progbits
	.align	2
	.globl	UART4_ReadByte
.LFB14 = .
	.loc 1 148 30 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_ReadByte
	.type	UART4_ReadByte, @function
UART4_ReadByte:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 149 5 view .LVU62
	.loc 1 149 19 is_stmt 0 view .LVU63
	lui	$5,%hi(uart4_rx_s)
	addiu	$3,$5,%lo(uart4_rx_s)
	lhu	$4,4($3)
	.loc 1 149 38 view .LVU64
	lhu	$2,6($3)
	.loc 1 149 19 view .LVU65
	andi	$4,$4,0xffff
	.loc 1 149 38 view .LVU66
	andi	$2,$2,0xffff
	.loc 1 149 8 view .LVU67
	beq	$4,$2,.L10
	nop

	.loc 1 152 5 is_stmt 1 view .LVU68
	.loc 1 152 48 is_stmt 0 view .LVU69
	lhu	$4,6($3)
	.loc 1 152 37 view .LVU70
	lw	$2,%lo(uart4_rx_s)($5)
	.loc 1 152 48 view .LVU71
	andi	$4,$4,0xffff
	.loc 1 152 13 view .LVU72
	lbux	$2,$4($2)
.LVL3 = .
	.loc 1 153 5 is_stmt 1 view .LVU73
	.loc 1 153 34 is_stmt 0 view .LVU74
	lhu	$4,6($3)
	.loc 1 154 12 view .LVU75
	seh	$2,$2
	.loc 1 153 40 view .LVU76
	addiu	$4,$4,1
	.loc 1 153 21 view .LVU77
	andi	$4,$4,0x7f
	sh	$4,6($3)
	.loc 1 154 5 is_stmt 1 view .LVU78
	.loc 1 154 12 is_stmt 0 view .LVU79
	jr	$31
	nop

.LVL4 = .
.L10:
	.loc 1 155 1 view .LVU80
	jr	$31
	li	$2,-1			# 0xffffffffffffffff

	.set	macro
	.set	reorder
	.end	UART4_ReadByte
.LFE14:
	.size	UART4_ReadByte, .-UART4_ReadByte
	.section	.text.UART4_ReadAvailableUntil,"ax",@progbits
	.align	2
	.globl	UART4_ReadAvailableUntil
.LVL5 = .
.LFB15 = .
	.loc 1 163 52 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_ReadAvailableUntil
	.type	UART4_ReadAvailableUntil, @function
UART4_ReadAvailableUntil:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 164 5 view .LVU82
	.loc 1 164 14 is_stmt 0 view .LVU83
	lui	$2,%hi(uart4_rx_s)
	addiu	$6,$2,%lo(uart4_rx_s)
	lhu	$5,4($6)
	.loc 1 165 14 view .LVU84
	lhu	$3,6($6)
	.loc 1 164 14 view .LVU85
	andi	$5,$5,0xffff
.LVL6 = .
	.loc 1 165 5 is_stmt 1 view .LVU86
	.loc 1 166 5 view .LVU87
	.loc 1 168 5 view .LVU88
	.loc 1 168 7 is_stmt 0 view .LVU89
	beq	$4,$0,.L12
	andi	$3,$3,0xffff

	.loc 1 173 17 is_stmt 1 view .LVU90
	beq	$5,$3,.L20
	lw	$7,%lo(uart4_rx_s)($2)

	.loc 1 174 37 is_stmt 0 view .LVU91
	lbu	$6,0($4)
	.loc 1 166 9 view .LVU92
	b	.L18
	move	$2,$0

.LVL7 = .
.L17:
	.loc 1 173 17 is_stmt 1 view .LVU93
	beq	$5,$3,.L20
	addiu	$2,$2,1

.LVL8 = .
.L18:
	.loc 1 174 9 view .LVU94
	.loc 1 176 9 view .LVU95
	.loc 1 174 30 is_stmt 0 view .LVU96
	lbux	$4,$3($7)
	.loc 1 176 22 view .LVU97
	addiu	$3,$3,1
.LVL9 = .
	.loc 1 177 9 is_stmt 1 view .LVU98
	.loc 1 174 12 is_stmt 0 view .LVU99
	bne	$4,$6,.L17
	andi	$3,$3,0x7f

.LVL10 = .
.L21:
	.loc 1 175 13 is_stmt 1 view .LVU100
	.loc 1 175 20 is_stmt 0 view .LVU101
	jr	$31
	seh	$2,$2

.LVL11 = .
.L20:
	.loc 1 180 1 view .LVU102
	jr	$31
	li	$2,-1			# 0xffffffffffffffff

.LVL12 = .
.L12:
	.loc 1 169 9 is_stmt 1 view .LVU103
.LBB12 = .
.LBI12 = .
	.loc 1 133 5 view .LVU104
.LBB13 = .
	.loc 1 134 5 view .LVU105
	.loc 1 134 14 is_stmt 0 view .LVU106
	lhu	$2,4($6)
	.loc 1 135 14 view .LVU107
	lhu	$3,6($6)
.LVL13 = .
	.loc 1 134 14 view .LVU108
	andi	$2,$2,0xffff
.LVL14 = .
	.loc 1 135 5 is_stmt 1 view .LVU109
	.loc 1 135 14 is_stmt 0 view .LVU110
	andi	$3,$3,0xffff
.LVL15 = .
	.loc 1 138 5 is_stmt 1 view .LVU111
	.loc 1 138 8 is_stmt 0 view .LVU112
	sltu	$4,$2,$3
.LVL16 = .
	.loc 1 138 8 view .LVU113
	beq	$4,$0,.L21
	subu	$2,$2,$3

	.loc 1 141 9 is_stmt 1 view .LVU114
.LVL17 = .
	.loc 1 141 20 is_stmt 0 view .LVU115
	b	.L21
	addiu	$2,$2,128

.LBE13 = .
.LBE12 = .
	.set	macro
	.set	reorder
	.end	UART4_ReadAvailableUntil
.LFE15:
	.size	UART4_ReadAvailableUntil, .-UART4_ReadAvailableUntil
	.section	.text.UART4_ReadBuffer,"ax",@progbits
	.align	2
	.globl	UART4_ReadBuffer
.LVL18 = .
.LFB16 = .
	.loc 1 190 55 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_ReadBuffer
	.type	UART4_ReadBuffer, @function
UART4_ReadBuffer:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 191 5 view .LVU117
.LBB14 = .
.LBI14 = .
	.loc 1 133 5 view .LVU118
.LBB15 = .
	.loc 1 134 5 view .LVU119
	.loc 1 134 14 is_stmt 0 view .LVU120
	lui	$7,%hi(uart4_rx_s)
	addiu	$6,$7,%lo(uart4_rx_s)
	lhu	$2,4($6)
	.loc 1 135 14 view .LVU121
	lhu	$3,6($6)
	.loc 1 134 14 view .LVU122
	andi	$2,$2,0xffff
.LVL19 = .
	.loc 1 135 5 is_stmt 1 view .LVU123
	.loc 1 135 14 is_stmt 0 view .LVU124
	andi	$3,$3,0xffff
.LVL20 = .
	.loc 1 138 5 is_stmt 1 view .LVU125
	.loc 1 138 8 is_stmt 0 view .LVU126
	sltu	$8,$2,$3
.LVL21 = .
	.loc 1 138 8 view .LVU127
	beq	$8,$0,.L24
	subu	$2,$2,$3

	.loc 1 141 9 is_stmt 1 view .LVU128
	.loc 1 141 20 is_stmt 0 view .LVU129
	addiu	$2,$2,128
.L24:
.LVL22 = .
	.loc 1 141 20 view .LVU130
.LBE15 = .
.LBE14 = .
	.loc 1 192 5 is_stmt 1 view .LVU131
	.loc 1 193 5 view .LVU132
	.loc 1 193 8 is_stmt 0 view .LVU133
	andi	$3,$2,0xffff
	sltu	$3,$5,$3
	bnel	$3,$0,.L25
	move	$2,$5

.LVL23 = .
.L25:
	.loc 1 193 8 view .LVU134
	andi	$2,$2,0xffff
.LVL24 = .
	.loc 1 196 14 is_stmt 1 view .LVU135
	beq	$2,$0,.L28
	addu	$8,$4,$2

.LVL25 = .
.L27:
	.loc 1 197 9 view .LVU136
	.loc 1 197 49 is_stmt 0 view .LVU137
	lhu	$5,6($6)
	.loc 1 197 38 view .LVU138
	lw	$3,%lo(uart4_rx_s)($7)
	.loc 1 197 49 view .LVU139
	andi	$5,$5,0xffff
	.loc 1 197 38 view .LVU140
	lbux	$3,$5($3)
	.loc 1 196 14 view .LVU141
	addiu	$4,$4,1
.LVL26 = .
	.loc 1 197 19 view .LVU142
	sb	$3,-1($4)
	.loc 1 198 9 is_stmt 1 view .LVU143
	.loc 1 198 38 is_stmt 0 view .LVU144
	lhu	$3,6($6)
	.loc 1 198 44 view .LVU145
	addiu	$3,$3,1
	.loc 1 198 25 view .LVU146
	andi	$3,$3,0x7f
	sh	$3,6($6)
	.loc 1 196 14 is_stmt 1 view .LVU147
	bne	$8,$4,.L27
	nop

.LVL27 = .
	.loc 1 201 12 is_stmt 0 view .LVU148
	jr	$31
	andi	$2,$2,0x00ff

.LVL28 = .
.L28:
	.loc 1 201 5 is_stmt 1 view .LVU149
	.loc 1 202 1 is_stmt 0 view .LVU150
	jr	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	UART4_ReadBuffer
.LFE16:
	.size	UART4_ReadBuffer, .-UART4_ReadBuffer
	.section	.text.UART4_RX_Overflowed,"ax",@progbits
	.align	2
	.globl	UART4_RX_Overflowed
.LFB17 = .
	.loc 1 208 31 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_RX_Overflowed
	.type	UART4_RX_Overflowed, @function
UART4_RX_Overflowed:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 209 5 view .LVU152
	.loc 1 209 29 is_stmt 0 view .LVU153
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	.loc 1 210 44 view .LVU154
	andi	$2,$2,0x3
	.loc 1 211 1 view .LVU155
	jr	$31
	sltu	$2,$0,$2

	.set	macro
	.set	reorder
	.end	UART4_RX_Overflowed
.LFE17:
	.size	UART4_RX_Overflowed, .-UART4_RX_Overflowed
	.section	.text.UART4_RX_ErrorsGet,"ax",@progbits
	.align	2
	.globl	UART4_RX_ErrorsGet
.LFB18 = .
	.loc 1 213 34 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_RX_ErrorsGet
	.type	UART4_RX_ErrorsGet, @function
UART4_RX_ErrorsGet:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 214 5 view .LVU157
	.loc 1 214 12 is_stmt 0 view .LVU158
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	.loc 1 215 1 view .LVU159
	jr	$31
	andi	$2,$2,0x00ff

	.set	macro
	.set	reorder
	.end	UART4_RX_ErrorsGet
.LFE18:
	.size	UART4_RX_ErrorsGet, .-UART4_RX_ErrorsGet
	.section	.text.UART4_RX_ErrorsGetAndClear,"ax",@progbits
	.align	2
	.globl	UART4_RX_ErrorsGetAndClear
.LFB19 = .
	.loc 1 217 42 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_RX_ErrorsGetAndClear
	.type	UART4_RX_ErrorsGetAndClear, @function
UART4_RX_ErrorsGetAndClear:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 218 5 view .LVU161
	.loc 1 218 31 is_stmt 0 view .LVU162
	lui	$4,%hi(IEC5)
	.loc 1 219 13 view .LVU163
	li	$5,2048			# 0x800
	.loc 1 218 31 view .LVU164
	lw	$3,%lo(IEC5)($4)
.LVL29 = .
	.loc 1 219 5 is_stmt 1 view .LVU165
	.loc 1 219 13 is_stmt 0 view .LVU166
	sw	$5,%lo(IEC5CLR)($4)
	.loc 1 220 5 is_stmt 1 view .LVU167
	.loc 1 220 13 is_stmt 0 view .LVU168
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	.loc 1 218 14 view .LVU169
	andi	$3,$3,0x800
.LVL30 = .
	.loc 1 220 13 view .LVU170
	andi	$2,$2,0x00ff
.LVL31 = .
	.loc 1 221 5 is_stmt 1 view .LVU171
	.loc 1 221 21 is_stmt 0 view .LVU172
	sb	$0,%gp_rel(uart4_rx_errors)($28)
	.loc 1 222 5 is_stmt 1 view .LVU173
	.loc 1 222 8 is_stmt 0 view .LVU174
	bnel	$3,$0,.L37
	sw	$5,%lo(IEC5SET)($4)

	.loc 1 223 9 is_stmt 1 view .LVU175
	.loc 1 225 5 view .LVU176
.L37:
	.loc 1 226 1 is_stmt 0 view .LVU177
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_RX_ErrorsGetAndClear
.LFE19:
	.size	UART4_RX_ErrorsGetAndClear, .-UART4_RX_ErrorsGetAndClear
	.section	.text.UART4_RX_InterruptHandler,"ax",@progbits
	.align	2
	.globl	UART4_RX_InterruptHandler
.LFB20 = .
	.loc 1 234 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_RX_InterruptHandler
	.type	UART4_RX_InterruptHandler, @function
UART4_RX_InterruptHandler:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 235 5 view .LVU179
	.loc 1 235 13 is_stmt 0 view .LVU180
	li	$3,2048			# 0x800
.LBB16 = .
.LBB17 = .
	.loc 1 244 41 view .LVU181
	lui	$8,%hi(uart4_rx_s)
.LBE17 = .
.LBE16 = .
	.loc 1 235 13 view .LVU182
	lui	$2,%hi(IFS5CLR)
	sw	$3,%lo(IFS5CLR)($2)
	.loc 1 236 5 is_stmt 1 view .LVU183
.LBB25 = .
	.loc 1 236 10 view .LVU184
.LVL32 = .
	.loc 1 236 42 view .LVU185
	lui	$4,%hi(U4STA)
.LBE25 = .
	.loc 1 235 13 is_stmt 0 view .LVU186
	li	$3,8			# 0x8
	.loc 1 244 41 view .LVU187
	b	.L39
	addiu	$7,$8,%lo(uart4_rx_s)

.LVL33 = .
.L56:
.LBB26 = .
.LBB18 = .
	.loc 1 246 41 view .LVU188
	lhu	$9,4($7)
	.loc 1 246 30 view .LVU189
	lw	$5,%lo(uart4_rx_s)($8)
	.loc 1 246 41 view .LVU190
	andi	$9,$9,0xffff
.LBE18 = .
	.loc 1 236 42 view .LVU191
	addiu	$3,$3,-1
.LBB19 = .
	.loc 1 246 30 view .LVU192
	addu	$5,$5,$9
.LBE19 = .
	.loc 1 236 42 view .LVU193
	andi	$3,$3,0x00ff
.LBB20 = .
	.loc 1 246 48 view .LVU194
	sb	$6,0($5)
	.loc 1 247 13 is_stmt 1 view .LVU195
	.loc 1 247 29 is_stmt 0 view .LVU196
	sh	$2,4($7)
.LBE20 = .
	.loc 1 236 67 is_stmt 1 view .LVU197
	.loc 1 236 42 view .LVU198
	beq	$3,$0,.L47
	nop

.LVL34 = .
.L39:
.LBB21 = .
	.loc 1 237 9 view .LVU199
	.loc 1 238 13 view .LVU200
	.loc 1 240 9 view .LVU201
	.loc 1 241 13 view .LVU202
	.loc 1 243 9 view .LVU203
	.loc 1 246 13 view .LVU204
.LBE21 = .
	.loc 1 236 54 is_stmt 0 view .LVU205
	lw	$2,%lo(U4STA)($4)
	andi	$2,$2,0x1
	.loc 1 236 42 view .LVU206
	beq	$2,$0,.L47
	nop

.LBB22 = .
	.loc 1 237 22 view .LVU207
	lw	$2,%lo(U4STA)($4)
	ext	$2,$2,2,1
	.loc 1 237 12 view .LVU208
	beq	$2,$0,.L40
	nop

	.loc 1 238 29 view .LVU209
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	andi	$2,$2,0x00ff
	ori	$2,$2,0x4
	sb	$2,%gp_rel(uart4_rx_errors)($28)
.L40:
	.loc 1 240 22 view .LVU210
	lw	$2,%lo(U4STA)($4)
	ext	$2,$2,3,1
	.loc 1 240 12 view .LVU211
	beq	$2,$0,.L41
	nop

	.loc 1 241 29 view .LVU212
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	andi	$2,$2,0x00ff
	ori	$2,$2,0x8
	sb	$2,%gp_rel(uart4_rx_errors)($28)
.L41:
	.loc 1 243 17 view .LVU213
	lw	$6,%lo(U4RXREG)($4)
.LVL35 = .
	.loc 1 244 9 is_stmt 1 view .LVU214
	.loc 1 244 41 is_stmt 0 view .LVU215
	lhu	$2,4($7)
	.loc 1 245 36 view .LVU216
	lhu	$5,6($7)
	.loc 1 244 47 view .LVU217
	addiu	$2,$2,1
	.loc 1 244 18 view .LVU218
	andi	$2,$2,0x7f
.LVL36 = .
	.loc 1 245 9 is_stmt 1 view .LVU219
	.loc 1 245 36 is_stmt 0 view .LVU220
	andi	$5,$5,0xffff
	.loc 1 245 12 view .LVU221
	bne	$5,$2,.L56
	andi	$6,$6,0x00ff

	.loc 1 250 13 is_stmt 1 view .LVU222
	.loc 1 250 29 is_stmt 0 view .LVU223
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
.LVL37 = .
	.loc 1 250 29 view .LVU224
.LBE22 = .
	.loc 1 236 42 view .LVU225
	addiu	$3,$3,-1
.LBB23 = .
	.loc 1 250 29 view .LVU226
	andi	$2,$2,0x00ff
	ori	$2,$2,0x1
.LBE23 = .
	.loc 1 236 42 view .LVU227
	andi	$3,$3,0x00ff
.LBB24 = .
	.loc 1 250 29 view .LVU228
	sb	$2,%gp_rel(uart4_rx_errors)($28)
.LBE24 = .
	.loc 1 236 67 is_stmt 1 view .LVU229
	.loc 1 236 42 view .LVU230
	bne	$3,$0,.L39
	nop

.LVL38 = .
.L47:
	.loc 1 236 42 is_stmt 0 view .LVU231
.LBE26 = .
	.loc 1 254 5 is_stmt 1 view .LVU232
	.loc 1 254 18 is_stmt 0 view .LVU233
	lw	$2,%lo(U4STA)($4)
	ext	$2,$2,1,1
	.loc 1 254 8 view .LVU234
	bne	$2,$0,.L44
	nop

.L58:
	jr	$31
	nop

.L44:
	.loc 1 255 9 is_stmt 1 view .LVU235
	.loc 1 255 25 is_stmt 0 view .LVU236
	lbu	$2,%gp_rel(uart4_rx_errors)($28)
	andi	$2,$2,0x00ff
	ori	$2,$2,0x2
	sb	$2,%gp_rel(uart4_rx_errors)($28)
	.loc 1 256 9 is_stmt 1 view .LVU237
	.loc 1 256 23 is_stmt 0 view .LVU238
	lw	$2,%lo(U4STA)($4)
	andi	$2,$2,0x1
	.loc 1 256 12 view .LVU239
	bne	$2,$0,.L58
	li	$2,2			# 0x2

	.loc 1 257 13 is_stmt 1 view .LVU240
	.loc 1 257 22 is_stmt 0 view .LVU241
	sw	$2,%lo(U4STACLR)($4)
	.loc 1 260 1 view .LVU242
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_RX_InterruptHandler
.LFE20:
	.size	UART4_RX_InterruptHandler, .-UART4_RX_InterruptHandler
	.section	.text.UART4_WriteAvailable,"ax",@progbits
	.align	2
	.globl	UART4_WriteAvailable
.LFB22 = .
	.loc 1 304 32 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_WriteAvailable
	.type	UART4_WriteAvailable, @function
UART4_WriteAvailable:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 305 5 view .LVU244
	.loc 1 305 14 is_stmt 0 view .LVU245
	lui	$2,%hi(uart4_tx_s)
	addiu	$2,$2,%lo(uart4_tx_s)
	lhu	$3,4($2)
	.loc 1 306 14 view .LVU246
	lhu	$2,6($2)
	.loc 1 305 14 view .LVU247
	andi	$3,$3,0xffff
.LVL39 = .
	.loc 1 306 5 is_stmt 1 view .LVU248
	.loc 1 306 14 is_stmt 0 view .LVU249
	andi	$2,$2,0xffff
.LVL40 = .
	.loc 1 307 5 is_stmt 1 view .LVU250
	.loc 1 307 8 is_stmt 0 view .LVU251
	sltu	$4,$3,$2
.LVL41 = .
	.loc 1 307 8 view .LVU252
	beq	$4,$0,.L60
	subu	$2,$2,$3

	.loc 1 308 9 is_stmt 1 view .LVU253
	.loc 1 308 28 is_stmt 0 view .LVU254
	jr	$31
	addiu	$2,$2,-1

.L60:
	.loc 1 310 9 is_stmt 1 view .LVU255
	.loc 1 311 1 is_stmt 0 view .LVU256
	jr	$31
	addiu	$2,$2,127

	.set	macro
	.set	reorder
	.end	UART4_WriteAvailable
.LFE22:
	.size	UART4_WriteAvailable, .-UART4_WriteAvailable
	.section	.text.UART4_TryWriteByte,"ax",@progbits
	.align	2
	.globl	UART4_TryWriteByte
.LVL42 = .
.LFB23 = .
	.loc 1 318 38 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_TryWriteByte
	.type	UART4_TryWriteByte, @function
UART4_TryWriteByte:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 319 5 view .LVU258
	.loc 1 319 37 is_stmt 0 view .LVU259
	lui	$7,%hi(uart4_tx_s)
	addiu	$5,$7,%lo(uart4_tx_s)
	lhu	$3,4($5)
	.loc 1 320 32 view .LVU260
	lhu	$2,6($5)
	.loc 1 319 43 view .LVU261
	addiu	$3,$3,1
	.loc 1 319 14 view .LVU262
	andi	$3,$3,0x7f
.LVL43 = .
	.loc 1 320 5 is_stmt 1 view .LVU263
	.loc 1 320 32 is_stmt 0 view .LVU264
	andi	$2,$2,0xffff
	.loc 1 320 8 view .LVU265
	beq	$2,$3,.L64
	nop

	.loc 1 323 5 is_stmt 1 view .LVU266
	.loc 1 323 33 is_stmt 0 view .LVU267
	lhu	$6,4($5)
	.loc 1 323 22 view .LVU268
	lw	$2,%lo(uart4_tx_s)($7)
	.loc 1 323 33 view .LVU269
	andi	$6,$6,0xffff
	.loc 1 325 13 view .LVU270
	lui	$7,%hi(IEC5SET)
	li	$8,4096			# 0x1000
	.loc 1 323 22 view .LVU271
	addu	$2,$2,$6
	.loc 1 323 40 view .LVU272
	sb	$4,0($2)
	.loc 1 324 5 is_stmt 1 view .LVU273
	.loc 1 324 21 is_stmt 0 view .LVU274
	sh	$3,4($5)
	.loc 1 325 5 is_stmt 1 view .LVU275
	.loc 1 327 11 is_stmt 0 view .LVU276
	li	$2,1			# 0x1
	.loc 1 325 13 view .LVU277
	sw	$8,%lo(IEC5SET)($7)
	.loc 1 326 5 is_stmt 1 view .LVU278
	.loc 1 326 13 is_stmt 0 view .LVU279
	sw	$8,%lo(IFS5SET)($7)
	.loc 1 327 5 is_stmt 1 view .LVU280
	.loc 1 327 11 is_stmt 0 view .LVU281
	jr	$31
	nop

.L64:
	.loc 1 328 1 view .LVU282
	jr	$31
	move	$2,$0

	.set	macro
	.set	reorder
	.end	UART4_TryWriteByte
.LFE23:
	.size	UART4_TryWriteByte, .-UART4_TryWriteByte
	.section	.text.UART4_Write,"ax",@progbits
	.align	2
	.globl	UART4_Write
.LVL44 = .
.LFB25 = .
	.loc 1 340 53 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_Write
	.type	UART4_Write, @function
UART4_Write:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 341 5 view .LVU284
.LBB32 = .
	.loc 1 341 9 view .LVU285
	.loc 1 341 27 view .LVU286
	beq	$5,$0,.L74
	lui	$11,%hi(uart4_tx_s)

	addu	$10,$4,$5
	lui	$7,%hi(IEC5SET)
	addiu	$5,$11,%lo(uart4_tx_s)
.LVL45 = .
.LBB33 = .
.LBB34 = .
.LBB35 = .
.LBB36 = .
	.loc 1 325 13 is_stmt 0 view .LVU287
	li	$8,4096			# 0x1000
.LVL46 = .
	.loc 1 325 13 view .LVU288
.LBE36 = .
.LBE35 = .
.LBE34 = .
.LBE33 = .
	.loc 1 342 9 is_stmt 1 view .LVU289
	lbu	$9,0($4)
.LVL47 = .
.LBB43 = .
.LBI33 = .
	.loc 1 330 13 view .LVU290
.LBB41 = .
	.loc 1 331 5 view .LVU291
.L67:
	.loc 1 332 5 view .LVU292
	.loc 1 331 12 view .LVU293
.LBB39 = .
.LBI35 = .
	.loc 1 318 5 view .LVU294
.LBB37 = .
	.loc 1 319 5 view .LVU295
	.loc 1 319 37 is_stmt 0 view .LVU296
	lhu	$2,4($5)
	.loc 1 320 32 view .LVU297
	lhu	$3,6($5)
	.loc 1 319 43 view .LVU298
	addiu	$2,$2,1
	.loc 1 319 14 view .LVU299
	andi	$2,$2,0x7f
.LVL48 = .
	.loc 1 320 5 is_stmt 1 view .LVU300
	.loc 1 320 32 is_stmt 0 view .LVU301
	andi	$3,$3,0xffff
	.loc 1 320 8 view .LVU302
	beq	$2,$3,.L67
	nop

	.loc 1 323 5 is_stmt 1 view .LVU303
	.loc 1 323 33 is_stmt 0 view .LVU304
	lhu	$6,4($5)
	.loc 1 323 22 view .LVU305
	lw	$3,%lo(uart4_tx_s)($11)
	.loc 1 323 33 view .LVU306
	andi	$6,$6,0xffff
	.loc 1 323 22 view .LVU307
	addu	$3,$3,$6
.LBE37 = .
.LBE39 = .
.LBE41 = .
.LBE43 = .
	.loc 1 341 27 view .LVU308
	addiu	$4,$4,1
.LVL49 = .
.LBB44 = .
.LBB42 = .
.LBB40 = .
.LBB38 = .
	.loc 1 323 40 view .LVU309
	sb	$9,0($3)
	.loc 1 324 5 is_stmt 1 view .LVU310
	.loc 1 324 21 is_stmt 0 view .LVU311
	sh	$2,4($5)
	.loc 1 325 5 is_stmt 1 view .LVU312
	.loc 1 325 13 is_stmt 0 view .LVU313
	sw	$8,%lo(IEC5SET)($7)
	.loc 1 326 5 is_stmt 1 view .LVU314
	.loc 1 326 13 is_stmt 0 view .LVU315
	sw	$8,%lo(IFS5SET)($7)
	.loc 1 327 5 is_stmt 1 view .LVU316
.LVL50 = .
	.loc 1 327 5 is_stmt 0 view .LVU317
.LBE38 = .
.LBE40 = .
.LBE42 = .
.LBE44 = .
	.loc 1 341 34 is_stmt 1 view .LVU318
	.loc 1 341 27 view .LVU319
	bnel	$4,$10,.L67
	lbu	$9,0($4)

.LBE32 = .
	.loc 1 345 5 view .LVU320
	.loc 1 345 13 is_stmt 0 view .LVU321
	li	$2,4096			# 0x1000
	sw	$2,%lo(IEC5SET)($7)
	.loc 1 346 1 view .LVU322
	jr	$31
	nop

.LVL51 = .
.L74:
	.loc 1 346 1 view .LVU323
	lui	$7,%hi(IEC5SET)
	.loc 1 345 5 is_stmt 1 view .LVU324
	.loc 1 345 13 is_stmt 0 view .LVU325
	li	$2,4096			# 0x1000
	sw	$2,%lo(IEC5SET)($7)
	.loc 1 346 1 view .LVU326
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_Write
.LFE25:
	.size	UART4_Write, .-UART4_Write
	.section	.text.UART4_TransmitReadBuffer,"ax",@progbits
	.align	2
	.globl	UART4_TransmitReadBuffer
.LFB21 = .
	.loc 1 269 37 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_TransmitReadBuffer
	.type	UART4_TransmitReadBuffer, @function
UART4_TransmitReadBuffer:
	.frame	$sp,152,$31		# vars= 128, regs= 1/0, args= 16, gp= 0
	.mask	0x80000000,-4
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 270 5 view .LVU328
.LBB45 = .
.LBI45 = .
	.loc 1 133 5 view .LVU329
.LBB46 = .
	.loc 1 134 5 view .LVU330
	.loc 1 134 14 is_stmt 0 view .LVU331
	lui	$8,%hi(uart4_rx_s)
	addiu	$11,$8,%lo(uart4_rx_s)
	lhu	$2,4($11)
	.loc 1 135 14 view .LVU332
	lhu	$3,6($11)
	.loc 1 134 14 view .LVU333
	andi	$2,$2,0xffff
.LVL52 = .
	.loc 1 135 5 is_stmt 1 view .LVU334
	.loc 1 135 14 is_stmt 0 view .LVU335
	andi	$3,$3,0xffff
.LVL53 = .
	.loc 1 138 5 is_stmt 1 view .LVU336
	.loc 1 138 8 is_stmt 0 view .LVU337
	sltu	$4,$2,$3
.LVL54 = .
	.loc 1 138 8 view .LVU338
	beq	$4,$0,.L77
	subu	$2,$2,$3

	.loc 1 141 9 is_stmt 1 view .LVU339
	.loc 1 141 20 is_stmt 0 view .LVU340
	addiu	$2,$2,128
.L77:
.LVL55 = .
	.loc 1 141 20 view .LVU341
.LBE46 = .
.LBE45 = .
	.loc 1 271 5 is_stmt 1 view .LVU342
	.loc 1 271 8 is_stmt 0 view .LVU343
	beq	$2,$0,.L93
	nop

	.loc 1 274 5 is_stmt 1 view .LVU344
	.loc 1 274 14 is_stmt 0 view .LVU345
	lhu	$7,6($11)
	.loc 1 275 14 view .LVU346
	lhu	$5,4($11)
	.loc 1 274 14 view .LVU347
	andi	$7,$7,0xffff
.LVL56 = .
	.loc 1 275 5 is_stmt 1 view .LVU348
	.loc 1 275 14 is_stmt 0 view .LVU349
	andi	$5,$5,0xffff
.LVL57 = .
	.loc 1 276 5 is_stmt 1 view .LVU350
	.loc 1 269 37 is_stmt 0 view .LVU351
	addiu	$sp,$sp,-152
.LCFI0 = .
	.loc 1 279 8 view .LVU352
	sltu	$2,$5,$7
.LVL58 = .
	.loc 1 276 14 view .LVU353
	lhu	$6,8($11)
.LVL59 = .
	.loc 1 277 5 is_stmt 1 view .LVU354
	.loc 1 279 5 view .LVU355
	.loc 1 279 8 is_stmt 0 view .LVU356
	beq	$2,$0,.L92
	sw	$31,148($sp)

.LCFI1 = .
	.loc 1 282 9 is_stmt 1 view .LVU357
	.loc 1 282 20 is_stmt 0 view .LVU358
	subu	$5,$6,$7
.LVL60 = .
	.loc 1 282 20 view .LVU359
	andi	$5,$5,0xffff
.LVL61 = .
.L80:
	.loc 1 285 5 is_stmt 1 view .LVU360
	.loc 1 287 5 view .LVU361
	.loc 1 287 13 is_stmt 0 view .LVU362
	lui	$12,%hi(IEC5CLR)
	li	$2,2048			# 0x800
	sw	$2,%lo(IEC5CLR)($12)
	.loc 1 289 5 is_stmt 1 view .LVU363
.LBB47 = .
	.loc 1 289 10 view .LVU364
.LVL62 = .
	.loc 1 289 28 view .LVU365
	beq	$5,$0,.L83
	addiu	$4,$sp,16

	.loc 1 290 29 is_stmt 0 view .LVU366
	lw	$10,%lo(uart4_rx_s)($8)
	addu	$9,$4,$5
	move	$3,$4
	subu	$8,$7,$4
.LVL63 = .
.L82:
	.loc 1 290 9 is_stmt 1 view .LVU367
	.loc 1 290 43 is_stmt 0 view .LVU368
	addu	$2,$8,$3
	.loc 1 290 48 view .LVU369
	div	$0,$2,$6
	teq	$6,$0,7
	.loc 1 289 28 view .LVU370
	addiu	$3,$3,1
.LVL64 = .
	.loc 1 290 48 view .LVU371
	mfhi	$2
	.loc 1 290 36 view .LVU372
	lbux	$2,$2($10)
	.loc 1 289 42 is_stmt 1 view .LVU373
.LVL65 = .
	.loc 1 289 28 view .LVU374
	bne	$9,$3,.L82
	sb	$2,-1($3)

.L83:
.LBE47 = .
	.loc 1 292 5 view .LVU375
	.loc 1 292 29 is_stmt 0 view .LVU376
	addu	$7,$5,$7
.LVL66 = .
	.loc 1 292 43 view .LVU377
	div	$0,$7,$6
	teq	$6,$0,7
	.loc 1 293 13 view .LVU378
	li	$2,2048			# 0x800
	.loc 1 292 43 view .LVU379
	mfhi	$7
	.loc 1 292 21 view .LVU380
	andi	$7,$7,0xffff
	sh	$7,6($11)
.LVL67 = .
	.loc 1 293 5 is_stmt 1 view .LVU381
	.loc 1 293 13 is_stmt 0 view .LVU382
	sw	$2,%lo(IEC5SET)($12)
	.loc 1 296 5 is_stmt 1 view .LVU383
	jal	UART4_Write
	nop

.LVL68 = .
	.loc 1 297 1 is_stmt 0 view .LVU384
	lw	$31,148($sp)
	jr	$31
	addiu	$sp,$sp,152

.LCFI2 = .
.LVL69 = .
.L92:
	.loc 1 280 9 is_stmt 1 view .LVU385
	.loc 1 280 20 is_stmt 0 view .LVU386
	subu	$5,$5,$7
.LVL70 = .
	.loc 1 280 20 view .LVU387
	b	.L80
	andi	$5,$5,0xffff

.LVL71 = .
.L93:
.LCFI3 = .
	.loc 1 280 20 view .LVU388
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_TransmitReadBuffer
.LFE21:
	.size	UART4_TransmitReadBuffer, .-UART4_TransmitReadBuffer
	.section	.text.UART4_TX_InterruptHandler,"ax",@progbits
	.align	2
	.globl	UART4_TX_InterruptHandler
.LFB26 = .
	.loc 1 355 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_TX_InterruptHandler
	.type	UART4_TX_InterruptHandler, @function
UART4_TX_InterruptHandler:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 357 5 view .LVU390
	.loc 1 357 35 view .LVU391
	.loc 1 357 22 is_stmt 0 view .LVU392
	lui	$5,%hi(U4STA)
	lw	$2,%lo(U4STA)($5)
	ext	$2,$2,9,1
	.loc 1 357 35 view .LVU393
	bne	$2,$0,.L101
	lui	$3,%hi(uart4_tx_s)

	.loc 1 358 28 view .LVU394
	lw	$6,%lo(uart4_tx_s)($3)
	b	.L98
	addiu	$3,$3,%lo(uart4_tx_s)

.L100:
	.loc 1 358 46 view .LVU395
	lhu	$2,6($3)
	andi	$2,$2,0xffff
	.loc 1 358 35 view .LVU396
	lbux	$2,$2($6)
	.loc 1 358 16 view .LVU397
	sw	$2,%lo(U4TXREG)($5)
	.loc 1 359 9 is_stmt 1 view .LVU398
	.loc 1 359 38 is_stmt 0 view .LVU399
	lhu	$2,6($3)
	.loc 1 359 44 view .LVU400
	addiu	$2,$2,1
	.loc 1 359 25 view .LVU401
	andi	$2,$2,0x7f
	sh	$2,6($3)
	.loc 1 357 35 is_stmt 1 view .LVU402
	.loc 1 357 22 is_stmt 0 view .LVU403
	lw	$2,%lo(U4STA)($5)
	ext	$2,$2,9,1
	.loc 1 357 35 view .LVU404
	bne	$2,$0,.L99
	nop

.L98:
	.loc 1 358 8 is_stmt 1 view .LVU405
	.loc 1 357 49 is_stmt 0 view .LVU406
	lhu	$4,4($3)
	.loc 1 357 68 view .LVU407
	lhu	$2,6($3)
	.loc 1 357 49 view .LVU408
	andi	$4,$4,0xffff
	.loc 1 357 68 view .LVU409
	andi	$2,$2,0xffff
	.loc 1 357 35 view .LVU410
	bne	$4,$2,.L100
	nop

.L99:
	.loc 1 362 5 is_stmt 1 view .LVU411
	.loc 1 362 18 is_stmt 0 view .LVU412
	lhu	$4,4($3)
	.loc 1 362 37 view .LVU413
	lhu	$2,6($3)
	.loc 1 362 18 view .LVU414
	andi	$3,$4,0xffff
	.loc 1 362 37 view .LVU415
	andi	$2,$2,0xffff
	.loc 1 362 7 view .LVU416
	beq	$3,$2,.L96
	lui	$2,%hi(IEC5CLR)

	.loc 1 365 5 is_stmt 1 view .LVU417
	.loc 1 365 13 is_stmt 0 view .LVU418
	li	$3,4096			# 0x1000
	sw	$3,%lo(IFS5CLR)($2)
	.loc 1 366 1 view .LVU419
	jr	$31
	nop

.L96:
	.loc 1 363 9 is_stmt 1 view .LVU420
	.loc 1 363 17 is_stmt 0 view .LVU421
	li	$3,4096			# 0x1000
	sw	$3,%lo(IEC5CLR)($2)
	.loc 1 365 5 is_stmt 1 view .LVU422
	.loc 1 365 13 is_stmt 0 view .LVU423
	li	$3,4096			# 0x1000
	sw	$3,%lo(IFS5CLR)($2)
	.loc 1 366 1 view .LVU424
	jr	$31
	nop

.L101:
	b	.L99
	addiu	$3,$3,%lo(uart4_tx_s)

	.set	macro
	.set	reorder
	.end	UART4_TX_InterruptHandler
.LFE26:
	.size	UART4_TX_InterruptHandler, .-UART4_TX_InterruptHandler
	.section	.text.UART4_FAULT_InterruptHandler,"ax",@progbits
	.align	2
	.globl	UART4_FAULT_InterruptHandler
.LFB27 = .
	.loc 1 374 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_FAULT_InterruptHandler
	.type	UART4_FAULT_InterruptHandler, @function
UART4_FAULT_InterruptHandler:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.loc 1 376 5 view .LVU426
	.loc 1 376 13 is_stmt 0 view .LVU427
	lui	$2,%hi(IFS5CLR)
	li	$3,1024			# 0x400
	sw	$3,%lo(IFS5CLR)($2)
	.loc 1 377 1 view .LVU428
	jr	$31
	nop

	.set	macro
	.set	reorder
	.end	UART4_FAULT_InterruptHandler
.LFE27:
	.size	UART4_FAULT_InterruptHandler, .-UART4_FAULT_InterruptHandler
	.globl	uart4_tx_s
	.section	.data.uart4_tx_s,"aw"
	.align	2
	.type	uart4_tx_s, @object
	.size	uart4_tx_s, 12
uart4_tx_s:
	.word	uart4_tx_buffer
	.half	0
	.half	0
	.half	128
	.byte	0
	.space	1
	.globl	uart4_rx_s
	.section	.data.uart4_rx_s,"aw"
	.align	2
	.type	uart4_rx_s, @object
	.size	uart4_rx_s, 12
uart4_rx_s:
	.word	uart4_rx_buffer
	.half	0
	.half	0
	.half	128
	.byte	0
	.space	1
	.section	.sbss.uart4_rx_errors,"aw",@nobits
	.type	uart4_rx_errors, @object
	.size	uart4_rx_errors, 1
uart4_rx_errors:
	.space	1
	.section	.bss.uart4_rx_buffer,"aw",@nobits
	.align	2
	.type	uart4_rx_buffer, @object
	.size	uart4_rx_buffer, 128
uart4_rx_buffer:
	.space	128
	.section	.bss.uart4_tx_buffer,"aw",@nobits
	.align	2
	.type	uart4_tx_buffer, @object
	.size	uart4_tx_buffer, 128
uart4_tx_buffer:
	.space	128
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
	.4byte	.LFB22
	.4byte	.LFE22-.LFB22
	.align	2
.LEFDE18:
.LSFDE20:
	.4byte	.LEFDE20-.LASFDE20
.LASFDE20:
	.4byte	.Lframe0
	.4byte	.LFB23
	.4byte	.LFE23-.LFB23
	.align	2
.LEFDE20:
.LSFDE22:
	.4byte	.LEFDE22-.LASFDE22
.LASFDE22:
	.4byte	.Lframe0
	.4byte	.LFB25
	.4byte	.LFE25-.LFB25
	.align	2
.LEFDE22:
.LSFDE24:
	.4byte	.LEFDE24-.LASFDE24
.LASFDE24:
	.4byte	.Lframe0
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.byte	0x4
	.4byte	.LCFI0-.LFB21
	.byte	0xe
	.uleb128 0x98
	.byte	0x4
	.4byte	.LCFI1-.LCFI0
	.byte	0x9f
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI2-.LCFI1
	.byte	0xa
	.byte	0xe
	.uleb128 0
	.byte	0xb
	.byte	0x4
	.4byte	.LCFI3-.LCFI2
	.byte	0xe
	.uleb128 0
	.byte	0xdf
	.align	2
.LEFDE24:
.LSFDE26:
	.4byte	.LEFDE26-.LASFDE26
.LASFDE26:
	.4byte	.Lframe0
	.4byte	.LFB26
	.4byte	.LFE26-.LFB26
	.align	2
.LEFDE26:
.LSFDE28:
	.4byte	.LEFDE28-.LASFDE28
.LASFDE28:
	.4byte	.Lframe0
	.4byte	.LFB27
	.4byte	.LFE27-.LFB27
	.align	2
.LEFDE28:
	.text
.Letext0:
	.file 2 "C:/Program Files/Microchip/xc32/v5.10/pic32m/include/musl/bits/alltypes.h"
	.file 3 "C:/Program Files/Microchip/MPLABX/v6.20/packs/Microchip/PIC32MZ-EF_DFP/1.4.168/include/proc/p32mz2048efh100.h"
	.file 4 "../incs/peripheral/uart4.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0xc0b
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF112
	.byte	0xc
	.4byte	.LASF113
	.4byte	.LASF114
	.4byte	.Ldebug_ranges0+0xa8
	.4byte	0
	.4byte	0
	.4byte	.Ldebug_line0
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.4byte	.LASF0
	.uleb128 0x2
	.byte	0x2
	.byte	0x7
	.4byte	.LASF1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF2
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF3
	.uleb128 0x3
	.byte	0x4
	.byte	0x5
	.ascii	"int\000"
	.uleb128 0x4
	.4byte	.LASF5
	.byte	0x2
	.byte	0xb9
	.byte	0x15
	.4byte	0x58
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF4
	.uleb128 0x4
	.4byte	.LASF6
	.byte	0x2
	.byte	0xc7
	.byte	0x13
	.4byte	0x6b
	.uleb128 0x2
	.byte	0x2
	.byte	0x5
	.4byte	.LASF7
	.uleb128 0x2
	.byte	0x8
	.byte	0x5
	.4byte	.LASF8
	.uleb128 0x4
	.4byte	.LASF9
	.byte	0x2
	.byte	0xff
	.byte	0x17
	.4byte	0x8f
	.uleb128 0x5
	.4byte	0x79
	.uleb128 0x6
	.4byte	0x79
	.uleb128 0x2
	.byte	0x1
	.byte	0x8
	.4byte	.LASF10
	.uleb128 0x7
	.4byte	.LASF11
	.byte	0x2
	.2byte	0x10d
	.byte	0x1c
	.4byte	0x30
	.uleb128 0x5
	.4byte	0x96
	.uleb128 0x7
	.4byte	.LASF12
	.byte	0x2
	.2byte	0x11b
	.byte	0x16
	.4byte	0x37
	.uleb128 0x5
	.4byte	0xa8
	.uleb128 0x8
	.4byte	.LASF13
	.byte	0x3
	.2byte	0x787
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF14
	.byte	0x3
	.2byte	0x788
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF15
	.byte	0x3
	.2byte	0x882
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF16
	.byte	0x3
	.2byte	0x8aa
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF17
	.byte	0x3
	.2byte	0x8ab
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0xc90
	.byte	0x3
	.4byte	0x1ad
	.uleb128 0xa
	.4byte	.LASF18
	.byte	0x3
	.2byte	0xc91
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF19
	.byte	0x3
	.2byte	0xc92
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF20
	.byte	0x3
	.2byte	0xc94
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF21
	.byte	0x3
	.2byte	0xc95
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF22
	.byte	0x3
	.2byte	0xc97
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF23
	.byte	0x3
	.2byte	0xc98
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF24
	.byte	0x3
	.2byte	0xc9a
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF25
	.byte	0x3
	.2byte	0xc9b
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x3
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0xc9d
	.byte	0x3
	.4byte	0x1c9
	.uleb128 0xb
	.ascii	"w\000"
	.byte	0x3
	.2byte	0xc9e
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.byte	0x3
	.2byte	0xc8f
	.byte	0x9
	.4byte	0x1de
	.uleb128 0xd
	.4byte	0x10a
	.uleb128 0xd
	.4byte	0x1ad
	.byte	0
	.uleb128 0x7
	.4byte	.LASF26
	.byte	0x3
	.2byte	0xca0
	.byte	0x3
	.4byte	0x1c9
	.uleb128 0x5
	.4byte	0x1de
	.uleb128 0xe
	.4byte	.LASF36
	.byte	0x3
	.2byte	0xca1
	.byte	0x1f
	.4byte	.LASF38
	.4byte	0x1eb
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0xca8
	.byte	0x3
	.4byte	0x2a7
	.uleb128 0xa
	.4byte	.LASF27
	.byte	0x3
	.2byte	0xca9
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF28
	.byte	0x3
	.2byte	0xcaa
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF29
	.byte	0x3
	.2byte	0xcac
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF30
	.byte	0x3
	.2byte	0xcad
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF31
	.byte	0x3
	.2byte	0xcaf
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0xe
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF32
	.byte	0x3
	.2byte	0xcb0
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0xb
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF33
	.byte	0x3
	.2byte	0xcb2
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x6
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF34
	.byte	0x3
	.2byte	0xcb3
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x3
	.byte	0x3
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0xcb5
	.byte	0x3
	.4byte	0x2c3
	.uleb128 0xb
	.ascii	"w\000"
	.byte	0x3
	.2byte	0xcb6
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.byte	0x3
	.2byte	0xca7
	.byte	0x9
	.4byte	0x2d8
	.uleb128 0xd
	.4byte	0x204
	.uleb128 0xd
	.4byte	0x2a7
	.byte	0
	.uleb128 0x7
	.4byte	.LASF35
	.byte	0x3
	.2byte	0xcb8
	.byte	0x3
	.4byte	0x2c3
	.uleb128 0x5
	.4byte	0x2d8
	.uleb128 0xe
	.4byte	.LASF37
	.byte	0x3
	.2byte	0xcb9
	.byte	0x1f
	.4byte	.LASF39
	.4byte	0x2e5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF40
	.byte	0x3
	.2byte	0x1edf
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF41
	.byte	0x3
	.2byte	0x1f2a
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF42
	.byte	0x3
	.2byte	0x1f2c
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0x1f33
	.byte	0x3
	.4byte	0x469
	.uleb128 0xa
	.4byte	.LASF43
	.byte	0x3
	.2byte	0x1f34
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1f
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF44
	.byte	0x3
	.2byte	0x1f35
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1e
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF45
	.byte	0x3
	.2byte	0x1f36
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1d
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF46
	.byte	0x3
	.2byte	0x1f37
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1c
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF47
	.byte	0x3
	.2byte	0x1f38
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1b
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF48
	.byte	0x3
	.2byte	0x1f39
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x1a
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF49
	.byte	0x3
	.2byte	0x1f3a
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF50
	.byte	0x3
	.2byte	0x1f3b
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x17
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF51
	.byte	0x3
	.2byte	0x1f3c
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x16
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF52
	.byte	0x3
	.2byte	0x1f3d
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x15
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF53
	.byte	0x3
	.2byte	0x1f3e
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x14
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF54
	.byte	0x3
	.2byte	0x1f3f
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x13
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF55
	.byte	0x3
	.2byte	0x1f40
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x12
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF56
	.byte	0x3
	.2byte	0x1f41
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF57
	.byte	0x3
	.2byte	0x1f42
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x8
	.byte	0x8
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF58
	.byte	0x3
	.2byte	0x1f43
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x7
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0x1f45
	.byte	0x3
	.4byte	0x4c0
	.uleb128 0xa
	.4byte	.LASF59
	.byte	0x3
	.2byte	0x1f47
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x19
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF60
	.byte	0x3
	.2byte	0x1f48
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x18
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF61
	.byte	0x3
	.2byte	0x1f4a
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x11
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0xa
	.4byte	.LASF62
	.byte	0x3
	.2byte	0x1f4b
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x1
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0x1f4d
	.byte	0x3
	.4byte	0x4de
	.uleb128 0xa
	.4byte	.LASF63
	.byte	0x3
	.2byte	0x1f4f
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x2
	.byte	0x10
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0x9
	.byte	0x4
	.byte	0x3
	.2byte	0x1f51
	.byte	0x3
	.4byte	0x4fa
	.uleb128 0xb
	.ascii	"w\000"
	.byte	0x3
	.2byte	0x1f52
	.byte	0xe
	.4byte	0xa8
	.byte	0x4
	.byte	0x20
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.byte	0
	.uleb128 0xc
	.byte	0x4
	.byte	0x3
	.2byte	0x1f32
	.byte	0x9
	.4byte	0x519
	.uleb128 0xd
	.4byte	0x32e
	.uleb128 0xd
	.4byte	0x469
	.uleb128 0xd
	.4byte	0x4c0
	.uleb128 0xd
	.4byte	0x4de
	.byte	0
	.uleb128 0x7
	.4byte	.LASF64
	.byte	0x3
	.2byte	0x1f54
	.byte	0x3
	.4byte	0x4fa
	.uleb128 0x5
	.4byte	0x519
	.uleb128 0xe
	.4byte	.LASF65
	.byte	0x3
	.2byte	0x1f55
	.byte	0x1f
	.4byte	.LASF66
	.4byte	0x526
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF67
	.byte	0x3
	.2byte	0x1f7c
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF68
	.byte	0x3
	.2byte	0x1f7e
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF69
	.byte	0x3
	.2byte	0x1f83
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF70
	.byte	0x3
	.2byte	0x1f87
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x8
	.4byte	.LASF71
	.byte	0x3
	.2byte	0x1f8b
	.byte	0x1a
	.4byte	0xb5
	.byte	0x1
	.byte	0x1
	.byte	0x1
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF72
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF73
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF74
	.uleb128 0xf
	.4byte	.LASF115
	.byte	0xc
	.byte	0x4
	.byte	0x30
	.byte	0x8
	.4byte	0x621
	.uleb128 0x10
	.4byte	.LASF75
	.byte	0x4
	.byte	0x31
	.byte	0x17
	.4byte	0x621
	.byte	0x2
	.byte	0x23
	.uleb128 0
	.uleb128 0x10
	.4byte	.LASF76
	.byte	0x4
	.byte	0x32
	.byte	0x17
	.4byte	0xa3
	.byte	0x2
	.byte	0x23
	.uleb128 0x4
	.uleb128 0x10
	.4byte	.LASF77
	.byte	0x4
	.byte	0x33
	.byte	0x17
	.4byte	0xa3
	.byte	0x2
	.byte	0x23
	.uleb128 0x6
	.uleb128 0x10
	.4byte	.LASF78
	.byte	0x4
	.byte	0x34
	.byte	0xe
	.4byte	0x96
	.byte	0x2
	.byte	0x23
	.uleb128 0x8
	.uleb128 0x10
	.4byte	.LASF79
	.byte	0x4
	.byte	0x35
	.byte	0xc
	.4byte	0x4c
	.byte	0x2
	.byte	0x23
	.uleb128 0xa
	.uleb128 0x11
	.4byte	.LASF80
	.byte	0x4
	.byte	0x36
	.byte	0xd
	.4byte	0x79
	.byte	0x1
	.byte	0x1
	.byte	0x7
	.byte	0x2
	.byte	0x23
	.uleb128 0xb
	.uleb128 0x11
	.4byte	.LASF81
	.byte	0x4
	.byte	0x37
	.byte	0xd
	.4byte	0x79
	.byte	0x1
	.byte	0x7
	.byte	0
	.byte	0x2
	.byte	0x23
	.uleb128 0xb
	.byte	0
	.uleb128 0x12
	.byte	0x4
	.4byte	0x85
	.uleb128 0x13
	.4byte	0x85
	.4byte	0x637
	.uleb128 0x14
	.4byte	0x37
	.byte	0x7f
	.byte	0
	.uleb128 0x5
	.4byte	0x627
	.uleb128 0x15
	.4byte	.LASF82
	.byte	0x1
	.byte	0x16
	.byte	0x19
	.4byte	0x637
	.byte	0x5
	.byte	0x3
	.4byte	uart4_tx_buffer
	.uleb128 0x15
	.4byte	.LASF83
	.byte	0x1
	.byte	0x17
	.byte	0x19
	.4byte	0x637
	.byte	0x5
	.byte	0x3
	.4byte	uart4_rx_buffer
	.uleb128 0x15
	.4byte	.LASF84
	.byte	0x1
	.byte	0x19
	.byte	0x19
	.4byte	0x85
	.byte	0x5
	.byte	0x3
	.4byte	uart4_rx_errors
	.uleb128 0x16
	.4byte	.LASF85
	.byte	0x1
	.byte	0x2b
	.byte	0x16
	.4byte	0x5a4
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s
	.uleb128 0x16
	.4byte	.LASF86
	.byte	0x1
	.byte	0x33
	.byte	0x16
	.4byte	0x5a4
	.byte	0x1
	.byte	0x5
	.byte	0x3
	.4byte	uart4_tx_s
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF87
	.byte	0x1
	.2byte	0x175
	.byte	0x1c
	.byte	0x1
	.4byte	.LFB27
	.4byte	.LFE27
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x17
	.byte	0x1
	.4byte	.LASF88
	.byte	0x1
	.2byte	0x162
	.byte	0x1c
	.byte	0x1
	.4byte	.LFB26
	.4byte	.LFE26
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x18
	.byte	0x1
	.4byte	.LASF92
	.byte	0x1
	.2byte	0x154
	.byte	0x6
	.byte	0x1
	.4byte	.LFB25
	.4byte	.LFE25
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x77c
	.uleb128 0x19
	.4byte	.LASF89
	.byte	0x1
	.2byte	0x154
	.byte	0x21
	.4byte	0x77c
	.4byte	.LLST23
	.4byte	.LVUS23
	.uleb128 0x1a
	.ascii	"len\000"
	.byte	0x1
	.2byte	0x154
	.byte	0x30
	.4byte	0x96
	.4byte	.LLST24
	.4byte	.LVUS24
	.uleb128 0x1b
	.4byte	.LBB32
	.4byte	.LBE32
	.uleb128 0x1c
	.ascii	"i\000"
	.byte	0x1
	.2byte	0x155
	.byte	0x12
	.4byte	0x96
	.4byte	.LLST25
	.4byte	.LVUS25
	.uleb128 0x1d
	.4byte	0x782
	.4byte	.LBI33
	.byte	.LVU290
	.4byte	.Ldebug_ranges0+0x68
	.byte	0x1
	.2byte	0x156
	.byte	0x9
	.uleb128 0x1e
	.4byte	0x791
	.4byte	.LLST26
	.4byte	.LVUS26
	.uleb128 0x1d
	.4byte	0x79f
	.4byte	.LBI35
	.byte	.LVU294
	.4byte	.Ldebug_ranges0+0x88
	.byte	0x1
	.2byte	0x14b
	.byte	0xd
	.uleb128 0x1e
	.4byte	0x7b3
	.4byte	.LLST27
	.4byte	.LVUS27
	.uleb128 0x1f
	.4byte	.Ldebug_ranges0+0x88
	.uleb128 0x20
	.4byte	0x7c0
	.4byte	.LLST28
	.4byte	.LVUS28
	.byte	0
	.byte	0
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0x12
	.byte	0x4
	.4byte	0x8a
	.uleb128 0x21
	.4byte	.LASF116
	.byte	0x1
	.2byte	0x14a
	.byte	0xd
	.byte	0x1
	.byte	0x1
	.4byte	0x79f
	.uleb128 0x22
	.4byte	.LASF90
	.byte	0x1
	.2byte	0x14a
	.byte	0x25
	.4byte	0x79
	.byte	0
	.uleb128 0x23
	.byte	0x1
	.4byte	.LASF109
	.byte	0x1
	.2byte	0x13e
	.byte	0x5
	.byte	0x1
	.4byte	0x7ce
	.byte	0x1
	.4byte	0x7ce
	.uleb128 0x22
	.4byte	.LASF90
	.byte	0x1
	.2byte	0x13e
	.byte	0x20
	.4byte	0x79
	.uleb128 0x24
	.4byte	.LASF98
	.byte	0x1
	.2byte	0x13f
	.byte	0xe
	.4byte	0x96
	.byte	0
	.uleb128 0x2
	.byte	0x1
	.byte	0x2
	.4byte	.LASF91
	.uleb128 0x25
	.byte	0x1
	.4byte	.LASF99
	.byte	0x1
	.2byte	0x130
	.byte	0x5
	.byte	0x1
	.4byte	0x45
	.4byte	.LFB22
	.4byte	.LFE22
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x81f
	.uleb128 0x26
	.4byte	.LASF76
	.byte	0x1
	.2byte	0x131
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST20
	.4byte	.LVUS20
	.uleb128 0x26
	.4byte	.LASF77
	.byte	0x1
	.2byte	0x132
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST21
	.4byte	.LVUS21
	.byte	0
	.uleb128 0x27
	.byte	0x1
	.4byte	.LASF93
	.byte	0x1
	.2byte	0x10d
	.byte	0x6
	.byte	0x1
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	.LLST29
	.byte	0x1
	.4byte	0x915
	.uleb128 0x1c
	.ascii	"len\000"
	.byte	0x1
	.2byte	0x10e
	.byte	0x9
	.4byte	0x45
	.4byte	.LLST30
	.4byte	.LVUS30
	.uleb128 0x26
	.4byte	.LASF77
	.byte	0x1
	.2byte	0x112
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST31
	.4byte	.LVUS31
	.uleb128 0x26
	.4byte	.LASF76
	.byte	0x1
	.2byte	0x113
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST32
	.4byte	.LVUS32
	.uleb128 0x26
	.4byte	.LASF78
	.byte	0x1
	.2byte	0x114
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST33
	.4byte	.LVUS33
	.uleb128 0x26
	.4byte	.LASF94
	.byte	0x1
	.2byte	0x115
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST34
	.4byte	.LVUS34
	.uleb128 0x28
	.4byte	.LASF95
	.byte	0x1
	.2byte	0x11d
	.byte	0xd
	.4byte	0x915
	.byte	0x3
	.byte	0x91
	.sleb128 -136
	.uleb128 0x29
	.4byte	.LBB47
	.4byte	.LBE47
	.4byte	0x8d6
	.uleb128 0x1c
	.ascii	"i\000"
	.byte	0x1
	.2byte	0x121
	.byte	0x13
	.4byte	0x96
	.4byte	.LLST37
	.4byte	.LVUS37
	.byte	0
	.uleb128 0x2a
	.4byte	0xb76
	.4byte	.LBI45
	.byte	.LVU329
	.4byte	.LBB45
	.4byte	.LBE45
	.byte	0x1
	.2byte	0x10e
	.byte	0xf
	.4byte	0x90b
	.uleb128 0x20
	.4byte	0xb89
	.4byte	.LLST35
	.4byte	.LVUS35
	.uleb128 0x20
	.4byte	0xb95
	.4byte	.LLST36
	.4byte	.LVUS36
	.byte	0
	.uleb128 0x2b
	.4byte	.LVL68
	.4byte	0x6c6
	.byte	0
	.uleb128 0x13
	.4byte	0x79
	.4byte	0x925
	.uleb128 0x14
	.4byte	0x37
	.byte	0x7f
	.byte	0
	.uleb128 0x2c
	.byte	0x1
	.4byte	.LASF96
	.byte	0x1
	.byte	0xe9
	.byte	0x1b
	.byte	0x1
	.4byte	.LFB20
	.4byte	.LFE20
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x987
	.uleb128 0x1f
	.4byte	.Ldebug_ranges0+0
	.uleb128 0x2d
	.4byte	.LASF97
	.byte	0x1
	.byte	0xec
	.byte	0x12
	.4byte	0x79
	.4byte	.LLST17
	.4byte	.LVUS17
	.uleb128 0x1f
	.4byte	.Ldebug_ranges0+0x20
	.uleb128 0x2e
	.ascii	"ch\000"
	.byte	0x1
	.byte	0xf3
	.byte	0x11
	.4byte	0x79
	.4byte	.LLST18
	.4byte	.LVUS18
	.uleb128 0x2d
	.4byte	.LASF98
	.byte	0x1
	.byte	0xf4
	.byte	0x12
	.4byte	0x96
	.4byte	.LLST19
	.4byte	.LVUS19
	.byte	0
	.byte	0
	.byte	0
	.uleb128 0x2f
	.byte	0x1
	.4byte	.LASF100
	.byte	0x1
	.byte	0xd9
	.byte	0x9
	.byte	0x1
	.4byte	0x79
	.4byte	.LFB19
	.4byte	.LFE19
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0x9ce
	.uleb128 0x2d
	.4byte	.LASF101
	.byte	0x1
	.byte	0xda
	.byte	0xe
	.4byte	0xa8
	.4byte	.LLST15
	.4byte	.LVUS15
	.uleb128 0x2d
	.4byte	.LASF102
	.byte	0x1
	.byte	0xdc
	.byte	0xd
	.4byte	0x79
	.4byte	.LLST16
	.4byte	.LVUS16
	.byte	0
	.uleb128 0x30
	.byte	0x1
	.4byte	.LASF103
	.byte	0x1
	.byte	0xd5
	.byte	0x9
	.byte	0x1
	.4byte	0x79
	.4byte	.LFB18
	.4byte	.LFE18
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x30
	.byte	0x1
	.4byte	.LASF104
	.byte	0x1
	.byte	0xd0
	.byte	0x5
	.byte	0x1
	.4byte	0x7ce
	.4byte	.LFB17
	.4byte	.LFE17
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x2f
	.byte	0x1
	.4byte	.LASF105
	.byte	0x1
	.byte	0xbe
	.byte	0xa
	.byte	0x1
	.4byte	0x79
	.4byte	.LFB16
	.4byte	.LFE16
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0xa9f
	.uleb128 0x31
	.4byte	.LASF89
	.byte	0x1
	.byte	0xbe
	.byte	0x24
	.4byte	0xa9f
	.4byte	.LLST9
	.4byte	.LVUS9
	.uleb128 0x32
	.ascii	"len\000"
	.byte	0x1
	.byte	0xbe
	.byte	0x32
	.4byte	0x96
	.4byte	.LLST10
	.4byte	.LVUS10
	.uleb128 0x2d
	.4byte	.LASF106
	.byte	0x1
	.byte	0xbf
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST11
	.4byte	.LVUS11
	.uleb128 0x2e
	.ascii	"i\000"
	.byte	0x1
	.byte	0xc0
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST12
	.4byte	.LVUS12
	.uleb128 0x33
	.4byte	0xb76
	.4byte	.LBI14
	.byte	.LVU118
	.4byte	.LBB14
	.4byte	.LBE14
	.byte	0x1
	.byte	0xbf
	.byte	0x24
	.uleb128 0x20
	.4byte	0xb89
	.4byte	.LLST13
	.4byte	.LVUS13
	.uleb128 0x20
	.4byte	0xb95
	.4byte	.LLST14
	.4byte	.LVUS14
	.byte	0
	.byte	0
	.uleb128 0x12
	.byte	0x4
	.4byte	0x79
	.uleb128 0x2f
	.byte	0x1
	.4byte	.LASF107
	.byte	0x1
	.byte	0xa3
	.byte	0x9
	.byte	0x1
	.4byte	0x5f
	.4byte	.LFB15
	.4byte	.LFE15
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0xb43
	.uleb128 0x32
	.ascii	"ch\000"
	.byte	0x1
	.byte	0xa3
	.byte	0x31
	.4byte	0x77c
	.4byte	.LLST3
	.4byte	.LVUS3
	.uleb128 0x2d
	.4byte	.LASF76
	.byte	0x1
	.byte	0xa4
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST4
	.4byte	.LVUS4
	.uleb128 0x2d
	.4byte	.LASF77
	.byte	0x1
	.byte	0xa5
	.byte	0xe
	.4byte	0x96
	.4byte	.LLST5
	.4byte	.LVUS5
	.uleb128 0x2d
	.4byte	.LASF97
	.byte	0x1
	.byte	0xa6
	.byte	0x9
	.4byte	0x45
	.4byte	.LLST6
	.4byte	.LVUS6
	.uleb128 0x33
	.4byte	0xb76
	.4byte	.LBI12
	.byte	.LVU104
	.4byte	.LBB12
	.4byte	.LBE12
	.byte	0x1
	.byte	0xa9
	.byte	0x10
	.uleb128 0x20
	.4byte	0xb89
	.4byte	.LLST7
	.4byte	.LVUS7
	.uleb128 0x20
	.4byte	0xb95
	.4byte	.LLST8
	.4byte	.LVUS8
	.byte	0
	.byte	0
	.uleb128 0x2f
	.byte	0x1
	.4byte	.LASF108
	.byte	0x1
	.byte	0x94
	.byte	0x9
	.byte	0x1
	.4byte	0x5f
	.4byte	.LFB14
	.4byte	.LFE14
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0xb76
	.uleb128 0x2d
	.4byte	.LASF90
	.byte	0x1
	.byte	0x98
	.byte	0xd
	.4byte	0x79
	.4byte	.LLST2
	.4byte	.LVUS2
	.byte	0
	.uleb128 0x34
	.byte	0x1
	.4byte	.LASF110
	.byte	0x1
	.byte	0x85
	.byte	0x5
	.byte	0x1
	.4byte	0x45
	.byte	0x1
	.4byte	0xba2
	.uleb128 0x35
	.4byte	.LASF76
	.byte	0x1
	.byte	0x86
	.byte	0xe
	.4byte	0x96
	.uleb128 0x35
	.4byte	.LASF77
	.byte	0x1
	.byte	0x87
	.byte	0xe
	.4byte	0x96
	.byte	0
	.uleb128 0x36
	.byte	0x1
	.4byte	.LASF111
	.byte	0x1
	.byte	0x40
	.byte	0x6
	.byte	0x1
	.4byte	.LFB12
	.4byte	.LFE12
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x37
	.4byte	0xb76
	.4byte	.LFB13
	.4byte	.LFE13
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.4byte	0xbe8
	.uleb128 0x20
	.4byte	0xb89
	.4byte	.LLST0
	.4byte	.LVUS0
	.uleb128 0x20
	.4byte	0xb95
	.4byte	.LLST1
	.4byte	.LVUS1
	.byte	0
	.uleb128 0x38
	.4byte	0x79f
	.4byte	.LFB23
	.4byte	.LFE23
	.byte	0x2
	.byte	0x8d
	.sleb128 0
	.byte	0x1
	.uleb128 0x39
	.4byte	0x7b3
	.byte	0x1
	.byte	0x54
	.uleb128 0x20
	.4byte	0x7c0
	.4byte	.LLST22
	.4byte	.LVUS22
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
	.uleb128 0xb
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
	.uleb128 0x5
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
	.uleb128 0xc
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
	.uleb128 0xd
	.uleb128 0xd
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0xe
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
	.uleb128 0xf
	.uleb128 0x13
	.byte	0x1
	.uleb128 0x3
	.uleb128 0xe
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
	.uleb128 0x10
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
	.uleb128 0x11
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
	.uleb128 0x12
	.uleb128 0xf
	.byte	0
	.uleb128 0xb
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x13
	.uleb128 0x1
	.byte	0x1
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x14
	.uleb128 0x21
	.byte	0
	.uleb128 0x49
	.uleb128 0x13
	.uleb128 0x2f
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x15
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
	.uleb128 0x16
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
	.uleb128 0x5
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
	.uleb128 0x5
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
	.uleb128 0x19
	.uleb128 0x5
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
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1a
	.uleb128 0x5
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
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1b
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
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
	.uleb128 0x5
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
	.uleb128 0x1d
	.byte	0x1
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
	.uleb128 0x5
	.uleb128 0x57
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x1e
	.uleb128 0x5
	.byte	0
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x1f
	.uleb128 0xb
	.byte	0x1
	.uleb128 0x55
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x20
	.uleb128 0x34
	.byte	0
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x21
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x20
	.uleb128 0xb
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
	.uleb128 0x5
	.uleb128 0x39
	.uleb128 0xb
	.uleb128 0x49
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x23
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
	.uleb128 0x20
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x24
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
	.byte	0
	.byte	0
	.uleb128 0x25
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
	.uleb128 0x26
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
	.uleb128 0x2
	.uleb128 0x6
	.uleb128 0x2137
	.uleb128 0x6
	.byte	0
	.byte	0
	.uleb128 0x27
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
	.uleb128 0x28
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
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.uleb128 0x29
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
	.uleb128 0x2a
	.uleb128 0x1d
	.byte	0x1
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x52
	.uleb128 0x1
	.uleb128 0x2138
	.uleb128 0xb
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x58
	.uleb128 0xb
	.uleb128 0x59
	.uleb128 0x5
	.uleb128 0x57
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x2b
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x2c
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
	.uleb128 0x2d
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
	.uleb128 0x2e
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
	.uleb128 0x2f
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
	.uleb128 0x30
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
	.uleb128 0x31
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
	.uleb128 0x32
	.uleb128 0x5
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
	.uleb128 0x33
	.uleb128 0x1d
	.byte	0x1
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x52
	.uleb128 0x1
	.uleb128 0x2138
	.uleb128 0xb
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x12
	.uleb128 0x1
	.uleb128 0x58
	.uleb128 0xb
	.uleb128 0x59
	.uleb128 0xb
	.uleb128 0x57
	.uleb128 0xb
	.byte	0
	.byte	0
	.uleb128 0x34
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
	.uleb128 0x20
	.uleb128 0xb
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x35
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
	.uleb128 0x36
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
	.uleb128 0x37
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x1
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x38
	.uleb128 0x2e
	.byte	0x1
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
	.uleb128 0x39
	.uleb128 0x5
	.byte	0
	.uleb128 0x31
	.uleb128 0x13
	.uleb128 0x2
	.uleb128 0xa
	.byte	0
	.byte	0
	.byte	0
	.section	.debug_loc,"",@progbits
.Ldebug_loc0:
.LVUS23:
	.uleb128 0
	.uleb128 .LVU288
	.uleb128 .LVU288
	.uleb128 .LVU323
	.uleb128 .LVU323
	.uleb128 0
.LLST23:
	.4byte	.LVL44
	.4byte	.LVL46
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL46
	.4byte	.LVL51
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x37
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	.LVL51
	.4byte	.LFE25
	.2byte	0x1
	.byte	0x54
	.4byte	0
	.4byte	0
.LVUS24:
	.uleb128 0
	.uleb128 .LVU287
	.uleb128 .LVU287
	.uleb128 .LVU323
	.uleb128 .LVU323
	.uleb128 0
.LLST24:
	.4byte	.LVL44
	.4byte	.LVL45
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL45
	.4byte	.LVL51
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
	.4byte	.LVL51
	.4byte	.LFE25
	.2byte	0x1
	.byte	0x55
	.4byte	0
	.4byte	0
.LVUS25:
	.uleb128 .LVU286
	.uleb128 .LVU288
	.uleb128 .LVU288
	.uleb128 .LVU309
	.uleb128 .LVU309
	.uleb128 .LVU319
	.uleb128 .LVU323
	.uleb128 0
.LLST25:
	.4byte	.LVL44
	.4byte	.LVL46
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL46
	.4byte	.LVL49
	.2byte	0xd
	.byte	0x74
	.sleb128 0
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x1c
	.byte	0x9f
	.4byte	.LVL49
	.4byte	.LVL50
	.2byte	0xd
	.byte	0x74
	.sleb128 -1
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x1c
	.byte	0x9f
	.4byte	.LVL51
	.4byte	.LFE25
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS26:
	.uleb128 .LVU290
	.uleb128 .LVU317
.LLST26:
	.4byte	.LVL47
	.4byte	.LVL50
	.2byte	0x1
	.byte	0x59
	.4byte	0
	.4byte	0
.LVUS27:
	.uleb128 .LVU294
	.uleb128 .LVU317
.LLST27:
	.4byte	.LVL47
	.4byte	.LVL50
	.2byte	0x1
	.byte	0x59
	.4byte	0
	.4byte	0
.LVUS28:
	.uleb128 .LVU300
	.uleb128 .LVU317
.LLST28:
	.4byte	.LVL48
	.4byte	.LVL50
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS20:
	.uleb128 .LVU248
	.uleb128 0
.LLST20:
	.4byte	.LVL39
	.4byte	.LFE22
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS21:
	.uleb128 .LVU250
	.uleb128 .LVU252
	.uleb128 .LVU252
	.uleb128 0
.LLST21:
	.4byte	.LVL40
	.4byte	.LVL41
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL41
	.4byte	.LFE22
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_tx_s+6
	.4byte	0
	.4byte	0
.LLST29:
	.4byte	.LFB21
	.4byte	.LCFI0
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI0
	.4byte	.LCFI3
	.2byte	0x3
	.byte	0x8d
	.sleb128 152
	.4byte	.LCFI3
	.4byte	.LFE21
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LVUS30:
	.uleb128 .LVU341
	.uleb128 .LVU353
	.uleb128 .LVU388
	.uleb128 0
.LLST30:
	.4byte	.LVL55
	.4byte	.LVL58
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL71
	.4byte	.LFE21
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS31:
	.uleb128 .LVU348
	.uleb128 .LVU377
	.uleb128 .LVU377
	.uleb128 .LVU381
	.uleb128 .LVU385
	.uleb128 .LVU388
.LLST31:
	.4byte	.LVL56
	.4byte	.LVL66
	.2byte	0x1
	.byte	0x57
	.4byte	.LVL66
	.4byte	.LVL67
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+6
	.4byte	.LVL69
	.4byte	.LVL71
	.2byte	0x1
	.byte	0x57
	.4byte	0
	.4byte	0
.LVUS32:
	.uleb128 .LVU350
	.uleb128 .LVU359
	.uleb128 .LVU359
	.uleb128 .LVU384
	.uleb128 .LVU385
	.uleb128 .LVU387
	.uleb128 .LVU387
	.uleb128 .LVU388
.LLST32:
	.4byte	.LVL57
	.4byte	.LVL60
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL60
	.4byte	.LVL68-1
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	.LVL69
	.4byte	.LVL70
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL70
	.4byte	.LVL71
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	0
	.4byte	0
.LVUS33:
	.uleb128 .LVU354
	.uleb128 .LVU384
	.uleb128 .LVU385
	.uleb128 .LVU388
.LLST33:
	.4byte	.LVL59
	.4byte	.LVL68-1
	.2byte	0x1
	.byte	0x56
	.4byte	.LVL69
	.4byte	.LVL71
	.2byte	0x1
	.byte	0x56
	.4byte	0
	.4byte	0
.LVUS34:
	.uleb128 .LVU360
	.uleb128 .LVU384
	.uleb128 .LVU387
	.uleb128 .LVU388
.LLST34:
	.4byte	.LVL61
	.4byte	.LVL68-1
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL70
	.4byte	.LVL71
	.2byte	0x1
	.byte	0x55
	.4byte	0
	.4byte	0
.LVUS37:
	.uleb128 .LVU365
	.uleb128 .LVU367
	.uleb128 .LVU367
	.uleb128 .LVU371
	.uleb128 .LVU371
	.uleb128 .LVU374
.LLST37:
	.4byte	.LVL62
	.4byte	.LVL63
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL63
	.4byte	.LVL64
	.2byte	0x7
	.byte	0x73
	.sleb128 0
	.byte	0x91
	.sleb128 -136
	.byte	0x1c
	.byte	0x9f
	.4byte	.LVL64
	.4byte	.LVL65
	.2byte	0x7
	.byte	0x73
	.sleb128 -1
	.byte	0x91
	.sleb128 -136
	.byte	0x1c
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS35:
	.uleb128 .LVU334
	.uleb128 .LVU338
	.uleb128 .LVU338
	.uleb128 .LVU341
.LLST35:
	.4byte	.LVL52
	.4byte	.LVL54
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL54
	.4byte	.LVL55
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	0
	.4byte	0
.LVUS36:
	.uleb128 .LVU336
	.uleb128 .LVU341
.LLST36:
	.4byte	.LVL53
	.4byte	.LVL55
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS17:
	.uleb128 .LVU185
	.uleb128 .LVU188
.LLST17:
	.4byte	.LVL32
	.4byte	.LVL33
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS18:
	.uleb128 .LVU188
	.uleb128 .LVU199
	.uleb128 .LVU214
	.uleb128 .LVU231
.LLST18:
	.4byte	.LVL33
	.4byte	.LVL34
	.2byte	0x1
	.byte	0x56
	.4byte	.LVL35
	.4byte	.LVL38
	.2byte	0x1
	.byte	0x56
	.4byte	0
	.4byte	0
.LVUS19:
	.uleb128 .LVU188
	.uleb128 .LVU199
	.uleb128 .LVU219
	.uleb128 .LVU224
	.uleb128 .LVU224
	.uleb128 .LVU231
.LLST19:
	.4byte	.LVL33
	.4byte	.LVL34
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL36
	.4byte	.LVL37
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL37
	.4byte	.LVL38
	.2byte	0x11
	.byte	0x3
	.4byte	uart4_rx_s+4
	.byte	0x94
	.byte	0x2
	.byte	0xa
	.2byte	0xffff
	.byte	0x1a
	.byte	0x23
	.uleb128 0x1
	.byte	0x8
	.byte	0x7f
	.byte	0x1a
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS15:
	.uleb128 .LVU165
	.uleb128 .LVU170
	.uleb128 .LVU170
	.uleb128 0
.LLST15:
	.4byte	.LVL29
	.4byte	.LVL30
	.2byte	0x7
	.byte	0x73
	.sleb128 0
	.byte	0xa
	.2byte	0x800
	.byte	0x1a
	.byte	0x9f
	.4byte	.LVL30
	.4byte	.LFE19
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS16:
	.uleb128 .LVU171
	.uleb128 0
.LLST16:
	.4byte	.LVL31
	.4byte	.LFE19
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS9:
	.uleb128 0
	.uleb128 .LVU136
	.uleb128 .LVU136
	.uleb128 .LVU149
	.uleb128 .LVU149
	.uleb128 0
.LLST9:
	.4byte	.LVL18
	.4byte	.LVL25
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL25
	.4byte	.LVL28
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x37
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	.LVL28
	.4byte	.LFE16
	.2byte	0x1
	.byte	0x54
	.4byte	0
	.4byte	0
.LVUS10:
	.uleb128 0
	.uleb128 .LVU135
	.uleb128 .LVU135
	.uleb128 .LVU148
.LLST10:
	.4byte	.LVL18
	.4byte	.LVL24
	.2byte	0x1
	.byte	0x55
	.4byte	.LVL24
	.4byte	.LVL27
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS11:
	.uleb128 .LVU130
	.uleb128 .LVU134
.LLST11:
	.4byte	.LVL22
	.4byte	.LVL23
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS12:
	.uleb128 .LVU132
	.uleb128 .LVU136
	.uleb128 .LVU136
	.uleb128 .LVU137
	.uleb128 .LVU137
	.uleb128 .LVU142
	.uleb128 .LVU142
	.uleb128 .LVU149
	.uleb128 .LVU149
	.uleb128 0
.LLST12:
	.4byte	.LVL22
	.4byte	.LVL25
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL25
	.4byte	.LVL25
	.2byte	0xd
	.byte	0x74
	.sleb128 0
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x1c
	.byte	0x9f
	.4byte	.LVL25
	.4byte	.LVL26
	.2byte	0xf
	.byte	0x74
	.sleb128 0
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x1c
	.byte	0x23
	.uleb128 0x1
	.byte	0x9f
	.4byte	.LVL26
	.4byte	.LVL28
	.2byte	0xf
	.byte	0x74
	.sleb128 -1
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x30
	.byte	0xf7
	.uleb128 0
	.byte	0x1c
	.byte	0x23
	.uleb128 0x1
	.byte	0x9f
	.4byte	.LVL28
	.4byte	.LFE16
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS13:
	.uleb128 .LVU123
	.uleb128 .LVU127
	.uleb128 .LVU127
	.uleb128 .LVU130
.LLST13:
	.4byte	.LVL19
	.4byte	.LVL21
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL21
	.4byte	.LVL22
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	0
	.4byte	0
.LVUS14:
	.uleb128 .LVU125
	.uleb128 .LVU130
.LLST14:
	.4byte	.LVL20
	.4byte	.LVL22
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS3:
	.uleb128 0
	.uleb128 .LVU93
	.uleb128 .LVU93
	.uleb128 .LVU103
	.uleb128 .LVU103
	.uleb128 .LVU113
	.uleb128 .LVU113
	.uleb128 0
.LLST3:
	.4byte	.LVL5
	.4byte	.LVL7
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL7
	.4byte	.LVL12
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x37
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	.LVL12
	.4byte	.LVL16
	.2byte	0x1
	.byte	0x54
	.4byte	.LVL16
	.4byte	.LFE15
	.2byte	0xa
	.byte	0xf3
	.uleb128 0x3
	.byte	0xf5
	.uleb128 0x4
	.uleb128 0x29
	.byte	0xf7
	.uleb128 0x37
	.byte	0xf7
	.uleb128 0
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS4:
	.uleb128 .LVU86
	.uleb128 0
.LLST4:
	.4byte	.LVL6
	.4byte	.LFE15
	.2byte	0x1
	.byte	0x55
	.4byte	0
	.4byte	0
.LVUS5:
	.uleb128 .LVU87
	.uleb128 .LVU100
	.uleb128 .LVU102
	.uleb128 .LVU108
	.uleb128 .LVU108
	.uleb128 0
.LLST5:
	.4byte	.LVL6
	.4byte	.LVL10
	.2byte	0x1
	.byte	0x53
	.4byte	.LVL11
	.4byte	.LVL13
	.2byte	0x1
	.byte	0x53
	.4byte	.LVL13
	.4byte	.LFE15
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+6
	.4byte	0
	.4byte	0
.LVUS6:
	.uleb128 .LVU88
	.uleb128 .LVU93
	.uleb128 .LVU93
	.uleb128 .LVU100
	.uleb128 .LVU103
	.uleb128 0
.LLST6:
	.4byte	.LVL6
	.4byte	.LVL7
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	.LVL7
	.4byte	.LVL10
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL12
	.4byte	.LFE15
	.2byte	0x2
	.byte	0x30
	.byte	0x9f
	.4byte	0
	.4byte	0
.LVUS7:
	.uleb128 .LVU109
	.uleb128 .LVU113
	.uleb128 .LVU113
	.uleb128 .LVU115
.LLST7:
	.4byte	.LVL14
	.4byte	.LVL16
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL16
	.4byte	.LVL17
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	0
	.4byte	0
.LVUS8:
	.uleb128 .LVU111
	.uleb128 .LVU115
.LLST8:
	.4byte	.LVL15
	.4byte	.LVL17
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS2:
	.uleb128 .LVU73
	.uleb128 .LVU80
.LLST2:
	.4byte	.LVL3
	.4byte	.LVL4
	.2byte	0x1
	.byte	0x52
	.4byte	0
	.4byte	0
.LVUS0:
	.uleb128 .LVU52
	.uleb128 .LVU56
	.uleb128 .LVU56
	.uleb128 0
.LLST0:
	.4byte	.LVL0
	.4byte	.LVL2
	.2byte	0x1
	.byte	0x52
	.4byte	.LVL2
	.4byte	.LFE13
	.2byte	0x5
	.byte	0x3
	.4byte	uart4_rx_s+4
	.4byte	0
	.4byte	0
.LVUS1:
	.uleb128 .LVU54
	.uleb128 0
.LLST1:
	.4byte	.LVL1
	.4byte	.LFE13
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
.LVUS22:
	.uleb128 .LVU263
	.uleb128 0
.LLST22:
	.4byte	.LVL43
	.4byte	.LFE23
	.2byte	0x1
	.byte	0x53
	.4byte	0
	.4byte	0
	.section	.debug_aranges,"",@progbits
	.4byte	0x8c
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
	.4byte	.LFB22
	.4byte	.LFE22-.LFB22
	.4byte	.LFB23
	.4byte	.LFE23-.LFB23
	.4byte	.LFB25
	.4byte	.LFE25-.LFB25
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.4byte	.LFB26
	.4byte	.LFE26-.LFB26
	.4byte	.LFB27
	.4byte	.LFE27-.LFB27
	.4byte	0
	.4byte	0
	.section	.debug_ranges,"",@progbits
.Ldebug_ranges0:
	.4byte	.LBB16
	.4byte	.LBE16
	.4byte	.LBB25
	.4byte	.LBE25
	.4byte	.LBB26
	.4byte	.LBE26
	.4byte	0
	.4byte	0
	.4byte	.LBB17
	.4byte	.LBE17
	.4byte	.LBB18
	.4byte	.LBE18
	.4byte	.LBB19
	.4byte	.LBE19
	.4byte	.LBB20
	.4byte	.LBE20
	.4byte	.LBB21
	.4byte	.LBE21
	.4byte	.LBB22
	.4byte	.LBE22
	.4byte	.LBB23
	.4byte	.LBE23
	.4byte	.LBB24
	.4byte	.LBE24
	.4byte	0
	.4byte	0
	.4byte	.LBB33
	.4byte	.LBE33
	.4byte	.LBB43
	.4byte	.LBE43
	.4byte	.LBB44
	.4byte	.LBE44
	.4byte	0
	.4byte	0
	.4byte	.LBB35
	.4byte	.LBE35
	.4byte	.LBB39
	.4byte	.LBE39
	.4byte	.LBB40
	.4byte	.LBE40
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
	.4byte	.LFB22
	.4byte	.LFE22
	.4byte	.LFB23
	.4byte	.LFE23
	.4byte	.LFB25
	.4byte	.LFE25
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	.LFB26
	.4byte	.LFE26
	.4byte	.LFB27
	.4byte	.LFE27
	.4byte	0
	.4byte	0
	.section	.debug_line,"",@progbits
.Ldebug_line0:
	.section	.debug_str,"MS",@progbits,1
.LASF36:
	.ascii	"IPC42bits\000"
.LASF115:
	.ascii	"UART_X_Buffer\000"
.LASF113:
	.ascii	"peripheral/uart4.c\000"
.LASF17:
	.ascii	"IEC5SET\000"
.LASF45:
	.ascii	"FERR\000"
.LASF70:
	.ascii	"U4RXREG\000"
.LASF53:
	.ascii	"UTXBRK\000"
.LASF41:
	.ascii	"U4MODECLR\000"
.LASF5:
	.ascii	"int8_t\000"
.LASF29:
	.ascii	"I2C4BIS\000"
.LASF56:
	.ascii	"UTXISEL\000"
.LASF34:
	.ascii	"I2C4MIP\000"
.LASF7:
	.ascii	"short int\000"
.LASF80:
	.ascii	"has_data\000"
.LASF57:
	.ascii	"ADDR\000"
.LASF14:
	.ascii	"IFS5SET\000"
.LASF0:
	.ascii	"long long unsigned int\000"
.LASF23:
	.ascii	"U4EIP\000"
.LASF67:
	.ascii	"U4STACLR\000"
.LASF22:
	.ascii	"U4EIS\000"
.LASF52:
	.ascii	"UTXEN\000"
.LASF103:
	.ascii	"UART4_RX_ErrorsGet\000"
.LASF18:
	.ascii	"PREIS\000"
.LASF90:
	.ascii	"byte\000"
.LASF105:
	.ascii	"UART4_ReadBuffer\000"
.LASF21:
	.ascii	"SQI1IP\000"
.LASF40:
	.ascii	"U4MODE\000"
.LASF107:
	.ascii	"UART4_ReadAvailableUntil\000"
.LASF55:
	.ascii	"UTXINV\000"
.LASF76:
	.ascii	"head\000"
.LASF9:
	.ascii	"uint8_t\000"
.LASF35:
	.ascii	"__IPC43bits_t\000"
.LASF85:
	.ascii	"uart4_rx_s\000"
.LASF64:
	.ascii	"__U4STAbits_t\000"
.LASF37:
	.ascii	"IPC43bits\000"
.LASF83:
	.ascii	"uart4_rx_buffer\000"
.LASF101:
	.ascii	"rx_enabled\000"
.LASF116:
	.ascii	"UART4_WriteByte\000"
.LASF109:
	.ascii	"UART4_TryWriteByte\000"
.LASF48:
	.ascii	"ADDEN\000"
.LASF95:
	.ascii	"temp\000"
.LASF43:
	.ascii	"URXDA\000"
.LASF51:
	.ascii	"UTXBF\000"
.LASF82:
	.ascii	"uart4_tx_buffer\000"
.LASF28:
	.ascii	"U4TXIP\000"
.LASF73:
	.ascii	"long int\000"
.LASF44:
	.ascii	"OERR\000"
.LASF27:
	.ascii	"U4TXIS\000"
.LASF60:
	.ascii	"URXISEL1\000"
.LASF93:
	.ascii	"UART4_TransmitReadBuffer\000"
.LASF47:
	.ascii	"RIDLE\000"
.LASF58:
	.ascii	"ADM_EN\000"
.LASF30:
	.ascii	"I2C4BIP\000"
.LASF108:
	.ascii	"UART4_ReadByte\000"
.LASF96:
	.ascii	"UART4_RX_InterruptHandler\000"
.LASF26:
	.ascii	"__IPC42bits_t\000"
.LASF62:
	.ascii	"UTXISEL1\000"
.LASF31:
	.ascii	"I2C4SIS\000"
.LASF106:
	.ascii	"available\000"
.LASF10:
	.ascii	"unsigned char\000"
.LASF87:
	.ascii	"UART4_FAULT_InterruptHandler\000"
.LASF77:
	.ascii	"tail\000"
.LASF4:
	.ascii	"signed char\000"
.LASF81:
	.ascii	"reserved\000"
.LASF92:
	.ascii	"UART4_Write\000"
.LASF12:
	.ascii	"uint32_t\000"
.LASF13:
	.ascii	"IFS5CLR\000"
.LASF2:
	.ascii	"unsigned int\000"
.LASF11:
	.ascii	"uint16_t\000"
.LASF32:
	.ascii	"I2C4SIP\000"
.LASF1:
	.ascii	"short unsigned int\000"
.LASF63:
	.ascii	"UTXSEL\000"
.LASF46:
	.ascii	"PERR\000"
.LASF74:
	.ascii	"char\000"
.LASF91:
	.ascii	"_Bool\000"
.LASF54:
	.ascii	"URXEN\000"
.LASF42:
	.ascii	"U4MODESET\000"
.LASF88:
	.ascii	"UART4_TX_InterruptHandler\000"
.LASF6:
	.ascii	"int16_t\000"
.LASF114:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF15:
	.ascii	"IEC5\000"
.LASF38:
	.ascii	"IPC42\000"
.LASF39:
	.ascii	"IPC43\000"
.LASF89:
	.ascii	"data\000"
.LASF75:
	.ascii	"buffer\000"
.LASF69:
	.ascii	"U4TXREG\000"
.LASF84:
	.ascii	"uart4_rx_errors\000"
.LASF72:
	.ascii	"long unsigned int\000"
.LASF110:
	.ascii	"UART4_ReadAvailable\000"
.LASF3:
	.ascii	"double\000"
.LASF94:
	.ascii	"max_contig\000"
.LASF86:
	.ascii	"uart4_tx_s\000"
.LASF20:
	.ascii	"SQI1IS\000"
.LASF16:
	.ascii	"IEC5CLR\000"
.LASF19:
	.ascii	"PREIP\000"
.LASF78:
	.ascii	"size\000"
.LASF8:
	.ascii	"long long int\000"
.LASF66:
	.ascii	"U4STA\000"
.LASF97:
	.ascii	"count\000"
.LASF111:
	.ascii	"UART4_Initialize\000"
.LASF104:
	.ascii	"UART4_RX_Overflowed\000"
.LASF50:
	.ascii	"TRMT\000"
.LASF61:
	.ascii	"UTXISEL0\000"
.LASF25:
	.ascii	"U4RXIP\000"
.LASF102:
	.ascii	"errors\000"
.LASF24:
	.ascii	"U4RXIS\000"
.LASF71:
	.ascii	"U4BRG\000"
.LASF100:
	.ascii	"UART4_RX_ErrorsGetAndClear\000"
.LASF79:
	.ascii	"error\000"
.LASF112:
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
.LASF98:
	.ascii	"next_head\000"
.LASF65:
	.ascii	"U4STAbits\000"
.LASF49:
	.ascii	"URXISEL\000"
.LASF33:
	.ascii	"I2C4MIS\000"
.LASF99:
	.ascii	"UART4_WriteAvailable\000"
.LASF59:
	.ascii	"URXISEL0\000"
.LASF68:
	.ascii	"U4STASET\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

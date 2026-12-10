	.section .mdebug.abi32
	.previous
	.nan	legacy
	.module	fp=64
	.module	oddspreg
	.module	arch=mips32r2
	.module	dspr2
	.text
.Ltext0:
	.file 1 "interrupts.c"
	.section	.vector_0,"ax",@progbits
	.align	2
	.globl	__vector_dispatch_0
.LFB12 = .
	.loc 1 18 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	__vector_dispatch_0
	.type	__vector_dispatch_0, @function
__vector_dispatch_0:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noreorder
	j	CORE_TIMER_Handler
	nop
	.set	macro
	.set	reorder
	.end	__vector_dispatch_0
.LFE12:
	.size	__vector_dispatch_0, .-__vector_dispatch_0
	.section	.text.CORE_TIMER_Handler,"ax",@progbits
	.align	2
	.globl	CORE_TIMER_Handler
.LFB13 = .
	.loc 1 18 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	CORE_TIMER_Handler
	.type	CORE_TIMER_Handler, @function
CORE_TIMER_Handler:
	.frame	$sp,280,$31		# vars= 0, regs= 0/26, args= 16, gp= 0
	.mask	0x00000000,0
	.fmask	0xaaafffff,-64
	.set	noreorder
	.set	nomacro
	.set	noat
	rdpgpr	$sp,$sp
	mfc0	$27,$12
	addiu	$sp,$sp,-280
.LCFI0 = .
	mfc0	$26,$12,2
	sw	$27,272($sp)
.LCFI1 = .
	ins	$27,$0,1,15
	ori	$27,$27,0x1c00
	sw	$26,268($sp)
	mtc0	$27,$12
	mflo	$2
	mfhi	$3
	sw	$2,260($sp)
	sw	$3,256($sp)
	mflo	$2,$ac1
	mfhi	$3,$ac1
	sw	$2,252($sp)
	sw	$3,248($sp)
	mflo	$2,$ac2
	mfhi	$3,$ac2
	sw	$2,244($sp)
	sw	$3,240($sp)
	mflo	$2,$ac3
	mfhi	$3,$ac3
	sdc1	$f31,216($sp)
	sdc1	$f29,208($sp)
	sdc1	$f27,200($sp)
	sdc1	$f25,192($sp)
	sdc1	$f23,184($sp)
	sdc1	$f21,176($sp)
	sdc1	$f19,168($sp)
	sdc1	$f18,160($sp)
	sdc1	$f17,152($sp)
	sdc1	$f16,144($sp)
	sdc1	$f15,136($sp)
	sdc1	$f14,128($sp)
	sdc1	$f13,120($sp)
	sdc1	$f12,112($sp)
	sdc1	$f11,104($sp)
	sdc1	$f10,96($sp)
	sdc1	$f9,88($sp)
	sdc1	$f8,80($sp)
	sdc1	$f7,72($sp)
	sdc1	$f6,64($sp)
	sdc1	$f5,56($sp)
	sdc1	$f4,48($sp)
	sdc1	$f3,40($sp)
	sdc1	$f2,32($sp)
	sdc1	$f1,24($sp)
	sdc1	$f0,16($sp)
	sw	$2,236($sp)
	sw	$3,232($sp)
	rddsp	$3,63
	sw	$3,264($sp)
	cfc1	$2,$31
	sw	$2,228($sp)
.LCFI2 = .
	.loc 1 19 5 view .LVU2
	jal	CORE_TIMER_InterruptHandler
	nop

.LVL0 = .
	.loc 1 20 1 is_stmt 0 view .LVU3
	lw	$2,228($sp)
	ctc1	$2,$31
	lw	$5,252($sp)
	lw	$3,264($sp)
	mtlo	$5,$ac1
	lw	$5,248($sp)
	lw	$2,260($sp)
	mthi	$5,$ac1
	lw	$5,244($sp)
	ldc1	$f31,216($sp)
	mtlo	$5,$ac2
	lw	$5,240($sp)
	ldc1	$f29,208($sp)
	mthi	$5,$ac2
	lw	$5,236($sp)
	ldc1	$f27,200($sp)
	ldc1	$f25,192($sp)
	ldc1	$f23,184($sp)
	ldc1	$f21,176($sp)
	ldc1	$f19,168($sp)
	ldc1	$f18,160($sp)
	ldc1	$f17,152($sp)
	ldc1	$f16,144($sp)
	ldc1	$f15,136($sp)
	ldc1	$f14,128($sp)
	ldc1	$f13,120($sp)
	ldc1	$f12,112($sp)
	ldc1	$f11,104($sp)
	ldc1	$f10,96($sp)
	ldc1	$f9,88($sp)
	ldc1	$f8,80($sp)
	ldc1	$f7,72($sp)
	ldc1	$f6,64($sp)
	ldc1	$f5,56($sp)
	ldc1	$f4,48($sp)
	ldc1	$f3,40($sp)
	mtlo	$5,$ac3
	wrdsp	$3,63
	lw	$5,232($sp)
	lw	$3,256($sp)
	ldc1	$f2,32($sp)
	ldc1	$f1,24($sp)
	ldc1	$f0,16($sp)
	mtlo	$2
	lw	$26,268($sp)
	lw	$27,272($sp)
	mthi	$3
	mthi	$5,$ac3
	mtc0	$26,$12,2
	addiu	$sp,$sp,280
.LCFI3 = .
	wrpgpr	$sp,$sp
	mtc0	$27,$12
	eret
	.set	macro
	.set	reorder
	.set	at
	.end	CORE_TIMER_Handler
.LFE13:
	.size	CORE_TIMER_Handler, .-CORE_TIMER_Handler
	.section	.vector_171,"ax",@progbits
	.align	2
	.globl	__vector_dispatch_171
.LFB14 = .
	.loc 1 23 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	__vector_dispatch_171
	.type	__vector_dispatch_171, @function
__vector_dispatch_171:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noreorder
	j	UART4_RX_Handler
	nop
	.set	macro
	.set	reorder
	.end	__vector_dispatch_171
.LFE14:
	.size	__vector_dispatch_171, .-__vector_dispatch_171
	.section	.text.UART4_RX_Handler,"ax",@progbits
	.align	2
	.globl	UART4_RX_Handler
.LFB15 = .
	.loc 1 23 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_RX_Handler
	.type	UART4_RX_Handler, @function
UART4_RX_Handler:
	.frame	$sp,280,$31		# vars= 0, regs= 0/26, args= 16, gp= 0
	.mask	0x00000000,0
	.fmask	0xaaafffff,-64
	.set	noreorder
	.set	nomacro
	.set	noat
	rdpgpr	$sp,$sp
	mfc0	$26,$14
	mfc0	$27,$12
	addiu	$sp,$sp,-280
.LCFI4 = .
	sw	$26,276($sp)
.LCFI5 = .
	mfc0	$26,$12,2
	sw	$27,272($sp)
.LCFI6 = .
	ins	$27,$0,1,15
	ori	$27,$27,0x800
	sw	$26,268($sp)
	mtc0	$27,$12
	mflo	$2
	mfhi	$3
	sw	$2,260($sp)
	sw	$3,256($sp)
	mflo	$2,$ac1
	mfhi	$3,$ac1
	sw	$2,252($sp)
	sw	$3,248($sp)
	mflo	$2,$ac2
	mfhi	$3,$ac2
	sw	$2,244($sp)
	sw	$3,240($sp)
	mflo	$2,$ac3
	mfhi	$3,$ac3
	sdc1	$f31,216($sp)
	sdc1	$f29,208($sp)
	sdc1	$f27,200($sp)
	sdc1	$f25,192($sp)
	sdc1	$f23,184($sp)
	sdc1	$f21,176($sp)
	sdc1	$f19,168($sp)
	sdc1	$f18,160($sp)
	sdc1	$f17,152($sp)
	sdc1	$f16,144($sp)
	sdc1	$f15,136($sp)
	sdc1	$f14,128($sp)
	sdc1	$f13,120($sp)
	sdc1	$f12,112($sp)
	sdc1	$f11,104($sp)
	sdc1	$f10,96($sp)
	sdc1	$f9,88($sp)
	sdc1	$f8,80($sp)
	sdc1	$f7,72($sp)
	sdc1	$f6,64($sp)
	sdc1	$f5,56($sp)
	sdc1	$f4,48($sp)
	sdc1	$f3,40($sp)
	sdc1	$f2,32($sp)
	sdc1	$f1,24($sp)
	sdc1	$f0,16($sp)
	sw	$2,236($sp)
	sw	$3,232($sp)
	rddsp	$3,63
	sw	$3,264($sp)
	cfc1	$2,$31
	sw	$2,228($sp)
.LCFI7 = .
	.loc 1 24 5 view .LVU6
	jal	UART4_RX_InterruptHandler
	nop

.LVL1 = .
	.loc 1 25 1 is_stmt 0 view .LVU7
	lw	$2,228($sp)
	ctc1	$2,$31
	lw	$5,252($sp)
	lw	$3,264($sp)
	mtlo	$5,$ac1
	lw	$5,248($sp)
	lw	$2,260($sp)
	mthi	$5,$ac1
	lw	$5,244($sp)
	ldc1	$f31,216($sp)
	mtlo	$5,$ac2
	lw	$5,240($sp)
	ldc1	$f29,208($sp)
	mthi	$5,$ac2
	lw	$5,236($sp)
	ldc1	$f27,200($sp)
	ldc1	$f25,192($sp)
	ldc1	$f23,184($sp)
	ldc1	$f21,176($sp)
	ldc1	$f19,168($sp)
	ldc1	$f18,160($sp)
	ldc1	$f17,152($sp)
	ldc1	$f16,144($sp)
	ldc1	$f15,136($sp)
	ldc1	$f14,128($sp)
	ldc1	$f13,120($sp)
	ldc1	$f12,112($sp)
	ldc1	$f11,104($sp)
	ldc1	$f10,96($sp)
	ldc1	$f9,88($sp)
	ldc1	$f8,80($sp)
	ldc1	$f7,72($sp)
	ldc1	$f6,64($sp)
	ldc1	$f5,56($sp)
	ldc1	$f4,48($sp)
	ldc1	$f3,40($sp)
	mtlo	$5,$ac3
	wrdsp	$3,63
	lw	$5,232($sp)
	lw	$3,256($sp)
	ldc1	$f2,32($sp)
	ldc1	$f1,24($sp)
	ldc1	$f0,16($sp)
	mtlo	$2
	mthi	$3
	mthi	$5,$ac3
	di
	ehb
	lw	$27,268($sp)
	lw	$26,276($sp)
	mtc0	$27,$12,2
	lw	$27,272($sp)
	mtc0	$26,$14
	addiu	$sp,$sp,280
.LCFI8 = .
	wrpgpr	$sp,$sp
	mtc0	$27,$12
	eret
	.set	macro
	.set	reorder
	.set	at
	.end	UART4_RX_Handler
.LFE15:
	.size	UART4_RX_Handler, .-UART4_RX_Handler
	.section	.vector_172,"ax",@progbits
	.align	2
	.globl	__vector_dispatch_172
.LFB16 = .
	.loc 1 28 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	__vector_dispatch_172
	.type	__vector_dispatch_172, @function
__vector_dispatch_172:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noreorder
	j	UART4_TX_Handler
	nop
	.set	macro
	.set	reorder
	.end	__vector_dispatch_172
.LFE16:
	.size	__vector_dispatch_172, .-__vector_dispatch_172
	.section	.text.UART4_TX_Handler,"ax",@progbits
	.align	2
	.globl	UART4_TX_Handler
.LFB17 = .
	.loc 1 28 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_TX_Handler
	.type	UART4_TX_Handler, @function
UART4_TX_Handler:
	.frame	$sp,280,$31		# vars= 0, regs= 0/26, args= 16, gp= 0
	.mask	0x00000000,0
	.fmask	0xaaafffff,-64
	.set	noreorder
	.set	nomacro
	.set	noat
	rdpgpr	$sp,$sp
	mfc0	$26,$14
	mfc0	$27,$12
	addiu	$sp,$sp,-280
.LCFI9 = .
	sw	$26,276($sp)
.LCFI10 = .
	mfc0	$26,$12,2
	sw	$27,272($sp)
.LCFI11 = .
	ins	$27,$0,1,15
	ori	$27,$27,0x800
	sw	$26,268($sp)
	mtc0	$27,$12
	mflo	$2
	mfhi	$3
	sw	$2,260($sp)
	sw	$3,256($sp)
	mflo	$2,$ac1
	mfhi	$3,$ac1
	sw	$2,252($sp)
	sw	$3,248($sp)
	mflo	$2,$ac2
	mfhi	$3,$ac2
	sw	$2,244($sp)
	sw	$3,240($sp)
	mflo	$2,$ac3
	mfhi	$3,$ac3
	sdc1	$f31,216($sp)
	sdc1	$f29,208($sp)
	sdc1	$f27,200($sp)
	sdc1	$f25,192($sp)
	sdc1	$f23,184($sp)
	sdc1	$f21,176($sp)
	sdc1	$f19,168($sp)
	sdc1	$f18,160($sp)
	sdc1	$f17,152($sp)
	sdc1	$f16,144($sp)
	sdc1	$f15,136($sp)
	sdc1	$f14,128($sp)
	sdc1	$f13,120($sp)
	sdc1	$f12,112($sp)
	sdc1	$f11,104($sp)
	sdc1	$f10,96($sp)
	sdc1	$f9,88($sp)
	sdc1	$f8,80($sp)
	sdc1	$f7,72($sp)
	sdc1	$f6,64($sp)
	sdc1	$f5,56($sp)
	sdc1	$f4,48($sp)
	sdc1	$f3,40($sp)
	sdc1	$f2,32($sp)
	sdc1	$f1,24($sp)
	sdc1	$f0,16($sp)
	sw	$2,236($sp)
	sw	$3,232($sp)
	rddsp	$3,63
	sw	$3,264($sp)
	cfc1	$2,$31
	sw	$2,228($sp)
.LCFI12 = .
	.loc 1 29 5 view .LVU10
	jal	UART4_TX_InterruptHandler
	nop

.LVL2 = .
	.loc 1 30 1 is_stmt 0 view .LVU11
	lw	$2,228($sp)
	ctc1	$2,$31
	lw	$5,252($sp)
	lw	$3,264($sp)
	mtlo	$5,$ac1
	lw	$5,248($sp)
	lw	$2,260($sp)
	mthi	$5,$ac1
	lw	$5,244($sp)
	ldc1	$f31,216($sp)
	mtlo	$5,$ac2
	lw	$5,240($sp)
	ldc1	$f29,208($sp)
	mthi	$5,$ac2
	lw	$5,236($sp)
	ldc1	$f27,200($sp)
	ldc1	$f25,192($sp)
	ldc1	$f23,184($sp)
	ldc1	$f21,176($sp)
	ldc1	$f19,168($sp)
	ldc1	$f18,160($sp)
	ldc1	$f17,152($sp)
	ldc1	$f16,144($sp)
	ldc1	$f15,136($sp)
	ldc1	$f14,128($sp)
	ldc1	$f13,120($sp)
	ldc1	$f12,112($sp)
	ldc1	$f11,104($sp)
	ldc1	$f10,96($sp)
	ldc1	$f9,88($sp)
	ldc1	$f8,80($sp)
	ldc1	$f7,72($sp)
	ldc1	$f6,64($sp)
	ldc1	$f5,56($sp)
	ldc1	$f4,48($sp)
	ldc1	$f3,40($sp)
	mtlo	$5,$ac3
	wrdsp	$3,63
	lw	$5,232($sp)
	lw	$3,256($sp)
	ldc1	$f2,32($sp)
	ldc1	$f1,24($sp)
	ldc1	$f0,16($sp)
	mtlo	$2
	mthi	$3
	mthi	$5,$ac3
	di
	ehb
	lw	$27,268($sp)
	lw	$26,276($sp)
	mtc0	$27,$12,2
	lw	$27,272($sp)
	mtc0	$26,$14
	addiu	$sp,$sp,280
.LCFI13 = .
	wrpgpr	$sp,$sp
	mtc0	$27,$12
	eret
	.set	macro
	.set	reorder
	.set	at
	.end	UART4_TX_Handler
.LFE17:
	.size	UART4_TX_Handler, .-UART4_TX_Handler
	.section	.vector_170,"ax",@progbits
	.align	2
	.globl	__vector_dispatch_170
.LFB18 = .
	.loc 1 33 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	__vector_dispatch_170
	.type	__vector_dispatch_170, @function
__vector_dispatch_170:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noreorder
	j	UART4_FAULT_Handler
	nop
	.set	macro
	.set	reorder
	.end	__vector_dispatch_170
.LFE18:
	.size	__vector_dispatch_170, .-__vector_dispatch_170
	.section	.text.UART4_FAULT_Handler,"ax",@progbits
	.align	2
	.globl	UART4_FAULT_Handler
.LFB19 = .
	.loc 1 33 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	UART4_FAULT_Handler
	.type	UART4_FAULT_Handler, @function
UART4_FAULT_Handler:
	.frame	$sp,280,$31		# vars= 0, regs= 0/26, args= 16, gp= 0
	.mask	0x00000000,0
	.fmask	0xaaafffff,-64
	.set	noreorder
	.set	nomacro
	.set	noat
	rdpgpr	$sp,$sp
	mfc0	$26,$14
	mfc0	$27,$12
	addiu	$sp,$sp,-280
.LCFI14 = .
	sw	$26,276($sp)
.LCFI15 = .
	mfc0	$26,$12,2
	sw	$27,272($sp)
.LCFI16 = .
	ins	$27,$0,1,15
	ori	$27,$27,0x800
	sw	$26,268($sp)
	mtc0	$27,$12
	mflo	$2
	mfhi	$3
	sw	$2,260($sp)
	sw	$3,256($sp)
	mflo	$2,$ac1
	mfhi	$3,$ac1
	sw	$2,252($sp)
	sw	$3,248($sp)
	mflo	$2,$ac2
	mfhi	$3,$ac2
	sw	$2,244($sp)
	sw	$3,240($sp)
	mflo	$2,$ac3
	mfhi	$3,$ac3
	sdc1	$f31,216($sp)
	sdc1	$f29,208($sp)
	sdc1	$f27,200($sp)
	sdc1	$f25,192($sp)
	sdc1	$f23,184($sp)
	sdc1	$f21,176($sp)
	sdc1	$f19,168($sp)
	sdc1	$f18,160($sp)
	sdc1	$f17,152($sp)
	sdc1	$f16,144($sp)
	sdc1	$f15,136($sp)
	sdc1	$f14,128($sp)
	sdc1	$f13,120($sp)
	sdc1	$f12,112($sp)
	sdc1	$f11,104($sp)
	sdc1	$f10,96($sp)
	sdc1	$f9,88($sp)
	sdc1	$f8,80($sp)
	sdc1	$f7,72($sp)
	sdc1	$f6,64($sp)
	sdc1	$f5,56($sp)
	sdc1	$f4,48($sp)
	sdc1	$f3,40($sp)
	sdc1	$f2,32($sp)
	sdc1	$f1,24($sp)
	sdc1	$f0,16($sp)
	sw	$2,236($sp)
	sw	$3,232($sp)
	rddsp	$3,63
	sw	$3,264($sp)
	cfc1	$2,$31
	sw	$2,228($sp)
.LCFI17 = .
	.loc 1 34 5 view .LVU14
	jal	UART4_FAULT_InterruptHandler
	nop

.LVL3 = .
	.loc 1 35 1 is_stmt 0 view .LVU15
	lw	$2,228($sp)
	ctc1	$2,$31
	lw	$5,252($sp)
	lw	$3,264($sp)
	mtlo	$5,$ac1
	lw	$5,248($sp)
	lw	$2,260($sp)
	mthi	$5,$ac1
	lw	$5,244($sp)
	ldc1	$f31,216($sp)
	mtlo	$5,$ac2
	lw	$5,240($sp)
	ldc1	$f29,208($sp)
	mthi	$5,$ac2
	lw	$5,236($sp)
	ldc1	$f27,200($sp)
	ldc1	$f25,192($sp)
	ldc1	$f23,184($sp)
	ldc1	$f21,176($sp)
	ldc1	$f19,168($sp)
	ldc1	$f18,160($sp)
	ldc1	$f17,152($sp)
	ldc1	$f16,144($sp)
	ldc1	$f15,136($sp)
	ldc1	$f14,128($sp)
	ldc1	$f13,120($sp)
	ldc1	$f12,112($sp)
	ldc1	$f11,104($sp)
	ldc1	$f10,96($sp)
	ldc1	$f9,88($sp)
	ldc1	$f8,80($sp)
	ldc1	$f7,72($sp)
	ldc1	$f6,64($sp)
	ldc1	$f5,56($sp)
	ldc1	$f4,48($sp)
	ldc1	$f3,40($sp)
	mtlo	$5,$ac3
	wrdsp	$3,63
	lw	$5,232($sp)
	lw	$3,256($sp)
	ldc1	$f2,32($sp)
	ldc1	$f1,24($sp)
	ldc1	$f0,16($sp)
	mtlo	$2
	mthi	$3
	mthi	$5,$ac3
	di
	ehb
	lw	$27,268($sp)
	lw	$26,276($sp)
	mtc0	$27,$12,2
	lw	$27,272($sp)
	mtc0	$26,$14
	addiu	$sp,$sp,280
.LCFI18 = .
	wrpgpr	$sp,$sp
	mtc0	$27,$12
	eret
	.set	macro
	.set	reorder
	.set	at
	.end	UART4_FAULT_Handler
.LFE19:
	.size	UART4_FAULT_Handler, .-UART4_FAULT_Handler
	.section	.vector_4,"ax",@progbits
	.align	2
	.globl	__vector_dispatch_4
.LFB20 = .
	.loc 1 38 1 is_stmt 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	__vector_dispatch_4
	.type	__vector_dispatch_4, @function
__vector_dispatch_4:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
	.set	noreorder
	.set	nomacro
	.set	noreorder
	j	TMR1_Handler
	nop
	.set	macro
	.set	reorder
	.end	__vector_dispatch_4
.LFE20:
	.size	__vector_dispatch_4, .-__vector_dispatch_4
	.section	.text.TMR1_Handler,"ax",@progbits
	.align	2
	.globl	TMR1_Handler
.LFB21 = .
	.loc 1 38 1 view -0
	.set	nomips16
	.set	nomicromips
	.ent	TMR1_Handler
	.type	TMR1_Handler, @function
TMR1_Handler:
	.frame	$sp,280,$31		# vars= 0, regs= 0/26, args= 16, gp= 0
	.mask	0x00000000,0
	.fmask	0xaaafffff,-64
	.set	noreorder
	.set	nomacro
	.set	noat
	rdpgpr	$sp,$sp
	mfc0	$26,$14
	mfc0	$27,$12
	addiu	$sp,$sp,-280
.LCFI19 = .
	sw	$26,276($sp)
.LCFI20 = .
	mfc0	$26,$12,2
	sw	$27,272($sp)
.LCFI21 = .
	ins	$27,$0,1,15
	ori	$27,$27,0x1400
	sw	$26,268($sp)
	mtc0	$27,$12
	mflo	$2
	mfhi	$3
	sw	$2,260($sp)
	sw	$3,256($sp)
	mflo	$2,$ac1
	mfhi	$3,$ac1
	sw	$2,252($sp)
	sw	$3,248($sp)
	mflo	$2,$ac2
	mfhi	$3,$ac2
	sw	$2,244($sp)
	sw	$3,240($sp)
	mflo	$2,$ac3
	mfhi	$3,$ac3
	sdc1	$f31,216($sp)
	sdc1	$f29,208($sp)
	sdc1	$f27,200($sp)
	sdc1	$f25,192($sp)
	sdc1	$f23,184($sp)
	sdc1	$f21,176($sp)
	sdc1	$f19,168($sp)
	sdc1	$f18,160($sp)
	sdc1	$f17,152($sp)
	sdc1	$f16,144($sp)
	sdc1	$f15,136($sp)
	sdc1	$f14,128($sp)
	sdc1	$f13,120($sp)
	sdc1	$f12,112($sp)
	sdc1	$f11,104($sp)
	sdc1	$f10,96($sp)
	sdc1	$f9,88($sp)
	sdc1	$f8,80($sp)
	sdc1	$f7,72($sp)
	sdc1	$f6,64($sp)
	sdc1	$f5,56($sp)
	sdc1	$f4,48($sp)
	sdc1	$f3,40($sp)
	sdc1	$f2,32($sp)
	sdc1	$f1,24($sp)
	sdc1	$f0,16($sp)
	sw	$2,236($sp)
	sw	$3,232($sp)
	rddsp	$3,63
	sw	$3,264($sp)
	cfc1	$2,$31
	sw	$2,228($sp)
.LCFI22 = .
	.loc 1 39 5 view .LVU18
	jal	TMR1_InterruptHandler
	nop

.LVL4 = .
	.loc 1 40 1 is_stmt 0 view .LVU19
	lw	$2,228($sp)
	ctc1	$2,$31
	lw	$5,252($sp)
	lw	$3,264($sp)
	mtlo	$5,$ac1
	lw	$5,248($sp)
	lw	$2,260($sp)
	mthi	$5,$ac1
	lw	$5,244($sp)
	ldc1	$f31,216($sp)
	mtlo	$5,$ac2
	lw	$5,240($sp)
	ldc1	$f29,208($sp)
	mthi	$5,$ac2
	lw	$5,236($sp)
	ldc1	$f27,200($sp)
	ldc1	$f25,192($sp)
	ldc1	$f23,184($sp)
	ldc1	$f21,176($sp)
	ldc1	$f19,168($sp)
	ldc1	$f18,160($sp)
	ldc1	$f17,152($sp)
	ldc1	$f16,144($sp)
	ldc1	$f15,136($sp)
	ldc1	$f14,128($sp)
	ldc1	$f13,120($sp)
	ldc1	$f12,112($sp)
	ldc1	$f11,104($sp)
	ldc1	$f10,96($sp)
	ldc1	$f9,88($sp)
	ldc1	$f8,80($sp)
	ldc1	$f7,72($sp)
	ldc1	$f6,64($sp)
	ldc1	$f5,56($sp)
	ldc1	$f4,48($sp)
	ldc1	$f3,40($sp)
	mtlo	$5,$ac3
	wrdsp	$3,63
	lw	$5,232($sp)
	lw	$3,256($sp)
	ldc1	$f2,32($sp)
	ldc1	$f1,24($sp)
	ldc1	$f0,16($sp)
	mtlo	$2
	mthi	$3
	mthi	$5,$ac3
	di
	ehb
	lw	$27,268($sp)
	lw	$26,276($sp)
	mtc0	$27,$12,2
	lw	$27,272($sp)
	mtc0	$26,$14
	addiu	$sp,$sp,280
.LCFI23 = .
	wrpgpr	$sp,$sp
	mtc0	$27,$12
	eret
	.set	macro
	.set	reorder
	.set	at
	.end	TMR1_Handler
.LFE21:
	.size	TMR1_Handler, .-TMR1_Handler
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
	.uleb128 0x118
	.byte	0x4
	.4byte	.LCFI1-.LCFI0
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.4byte	.LCFI2-.LCFI1
	.byte	0x9a
	.uleb128 0x3
	.byte	0x5
	.uleb128 0x41
	.uleb128 0xf
	.byte	0x5
	.uleb128 0x40
	.uleb128 0x6
	.byte	0x5
	.uleb128 0xd1
	.uleb128 0x7
	.byte	0x5
	.uleb128 0xd0
	.uleb128 0x8
	.byte	0x5
	.uleb128 0xd3
	.uleb128 0x9
	.byte	0x5
	.uleb128 0xd2
	.uleb128 0xa
	.byte	0xbf
	.uleb128 0x10
	.byte	0xbd
	.uleb128 0x12
	.byte	0xbe
	.uleb128 0x11
	.byte	0xbb
	.uleb128 0x14
	.byte	0xbc
	.uleb128 0x13
	.byte	0xb9
	.uleb128 0x16
	.byte	0xba
	.uleb128 0x15
	.byte	0xb7
	.uleb128 0x18
	.byte	0xb8
	.uleb128 0x17
	.byte	0xb5
	.uleb128 0x1a
	.byte	0xb6
	.uleb128 0x19
	.byte	0xb3
	.uleb128 0x1d
	.byte	0xb4
	.uleb128 0x1b
	.byte	0xb2
	.uleb128 0x1f
	.byte	0xb1
	.uleb128 0x21
	.byte	0xb0
	.uleb128 0x23
	.byte	0xaf
	.uleb128 0x25
	.byte	0xae
	.uleb128 0x27
	.byte	0xad
	.uleb128 0x29
	.byte	0xac
	.uleb128 0x2b
	.byte	0xab
	.uleb128 0x2d
	.byte	0xaa
	.uleb128 0x2f
	.byte	0xa9
	.uleb128 0x31
	.byte	0xa8
	.uleb128 0x33
	.byte	0xa7
	.uleb128 0x35
	.byte	0xa6
	.uleb128 0x37
	.byte	0xa5
	.uleb128 0x39
	.byte	0xa4
	.uleb128 0x3b
	.byte	0xa3
	.uleb128 0x3d
	.byte	0xa2
	.uleb128 0x3f
	.byte	0xa1
	.uleb128 0x41
	.byte	0xa0
	.uleb128 0x42
	.byte	0x5
	.uleb128 0xd5
	.uleb128 0xb
	.byte	0x5
	.uleb128 0xd4
	.uleb128 0xc
	.byte	0x83
	.uleb128 0x4
	.byte	0x82
	.uleb128 0xd
	.byte	0x4
	.4byte	.LCFI3-.LCFI2
	.byte	0xe
	.uleb128 0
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
	.byte	0x4
	.4byte	.LCFI4-.LFB15
	.byte	0xe
	.uleb128 0x118
	.byte	0x4
	.4byte	.LCFI5-.LCFI4
	.byte	0x9a
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI6-.LCFI5
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.4byte	.LCFI7-.LCFI6
	.byte	0x9a
	.uleb128 0x3
	.byte	0x5
	.uleb128 0x41
	.uleb128 0xf
	.byte	0x5
	.uleb128 0x40
	.uleb128 0x6
	.byte	0x5
	.uleb128 0xd1
	.uleb128 0x7
	.byte	0x5
	.uleb128 0xd0
	.uleb128 0x8
	.byte	0x5
	.uleb128 0xd3
	.uleb128 0x9
	.byte	0x5
	.uleb128 0xd2
	.uleb128 0xa
	.byte	0xbf
	.uleb128 0x10
	.byte	0xbd
	.uleb128 0x12
	.byte	0xbe
	.uleb128 0x11
	.byte	0xbb
	.uleb128 0x14
	.byte	0xbc
	.uleb128 0x13
	.byte	0xb9
	.uleb128 0x16
	.byte	0xba
	.uleb128 0x15
	.byte	0xb7
	.uleb128 0x18
	.byte	0xb8
	.uleb128 0x17
	.byte	0xb5
	.uleb128 0x1a
	.byte	0xb6
	.uleb128 0x19
	.byte	0xb3
	.uleb128 0x1d
	.byte	0xb4
	.uleb128 0x1b
	.byte	0xb2
	.uleb128 0x1f
	.byte	0xb1
	.uleb128 0x21
	.byte	0xb0
	.uleb128 0x23
	.byte	0xaf
	.uleb128 0x25
	.byte	0xae
	.uleb128 0x27
	.byte	0xad
	.uleb128 0x29
	.byte	0xac
	.uleb128 0x2b
	.byte	0xab
	.uleb128 0x2d
	.byte	0xaa
	.uleb128 0x2f
	.byte	0xa9
	.uleb128 0x31
	.byte	0xa8
	.uleb128 0x33
	.byte	0xa7
	.uleb128 0x35
	.byte	0xa6
	.uleb128 0x37
	.byte	0xa5
	.uleb128 0x39
	.byte	0xa4
	.uleb128 0x3b
	.byte	0xa3
	.uleb128 0x3d
	.byte	0xa2
	.uleb128 0x3f
	.byte	0xa1
	.uleb128 0x41
	.byte	0xa0
	.uleb128 0x42
	.byte	0x5
	.uleb128 0xd5
	.uleb128 0xb
	.byte	0x5
	.uleb128 0xd4
	.uleb128 0xc
	.byte	0x83
	.uleb128 0x4
	.byte	0x82
	.uleb128 0xd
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
	.byte	0x4
	.4byte	.LCFI9-.LFB17
	.byte	0xe
	.uleb128 0x118
	.byte	0x4
	.4byte	.LCFI10-.LCFI9
	.byte	0x9a
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI11-.LCFI10
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.4byte	.LCFI12-.LCFI11
	.byte	0x9a
	.uleb128 0x3
	.byte	0x5
	.uleb128 0x41
	.uleb128 0xf
	.byte	0x5
	.uleb128 0x40
	.uleb128 0x6
	.byte	0x5
	.uleb128 0xd1
	.uleb128 0x7
	.byte	0x5
	.uleb128 0xd0
	.uleb128 0x8
	.byte	0x5
	.uleb128 0xd3
	.uleb128 0x9
	.byte	0x5
	.uleb128 0xd2
	.uleb128 0xa
	.byte	0xbf
	.uleb128 0x10
	.byte	0xbd
	.uleb128 0x12
	.byte	0xbe
	.uleb128 0x11
	.byte	0xbb
	.uleb128 0x14
	.byte	0xbc
	.uleb128 0x13
	.byte	0xb9
	.uleb128 0x16
	.byte	0xba
	.uleb128 0x15
	.byte	0xb7
	.uleb128 0x18
	.byte	0xb8
	.uleb128 0x17
	.byte	0xb5
	.uleb128 0x1a
	.byte	0xb6
	.uleb128 0x19
	.byte	0xb3
	.uleb128 0x1d
	.byte	0xb4
	.uleb128 0x1b
	.byte	0xb2
	.uleb128 0x1f
	.byte	0xb1
	.uleb128 0x21
	.byte	0xb0
	.uleb128 0x23
	.byte	0xaf
	.uleb128 0x25
	.byte	0xae
	.uleb128 0x27
	.byte	0xad
	.uleb128 0x29
	.byte	0xac
	.uleb128 0x2b
	.byte	0xab
	.uleb128 0x2d
	.byte	0xaa
	.uleb128 0x2f
	.byte	0xa9
	.uleb128 0x31
	.byte	0xa8
	.uleb128 0x33
	.byte	0xa7
	.uleb128 0x35
	.byte	0xa6
	.uleb128 0x37
	.byte	0xa5
	.uleb128 0x39
	.byte	0xa4
	.uleb128 0x3b
	.byte	0xa3
	.uleb128 0x3d
	.byte	0xa2
	.uleb128 0x3f
	.byte	0xa1
	.uleb128 0x41
	.byte	0xa0
	.uleb128 0x42
	.byte	0x5
	.uleb128 0xd5
	.uleb128 0xb
	.byte	0x5
	.uleb128 0xd4
	.uleb128 0xc
	.byte	0x83
	.uleb128 0x4
	.byte	0x82
	.uleb128 0xd
	.byte	0x4
	.4byte	.LCFI13-.LCFI12
	.byte	0xe
	.uleb128 0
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
	.byte	0x4
	.4byte	.LCFI14-.LFB19
	.byte	0xe
	.uleb128 0x118
	.byte	0x4
	.4byte	.LCFI15-.LCFI14
	.byte	0x9a
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI16-.LCFI15
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.4byte	.LCFI17-.LCFI16
	.byte	0x9a
	.uleb128 0x3
	.byte	0x5
	.uleb128 0x41
	.uleb128 0xf
	.byte	0x5
	.uleb128 0x40
	.uleb128 0x6
	.byte	0x5
	.uleb128 0xd1
	.uleb128 0x7
	.byte	0x5
	.uleb128 0xd0
	.uleb128 0x8
	.byte	0x5
	.uleb128 0xd3
	.uleb128 0x9
	.byte	0x5
	.uleb128 0xd2
	.uleb128 0xa
	.byte	0xbf
	.uleb128 0x10
	.byte	0xbd
	.uleb128 0x12
	.byte	0xbe
	.uleb128 0x11
	.byte	0xbb
	.uleb128 0x14
	.byte	0xbc
	.uleb128 0x13
	.byte	0xb9
	.uleb128 0x16
	.byte	0xba
	.uleb128 0x15
	.byte	0xb7
	.uleb128 0x18
	.byte	0xb8
	.uleb128 0x17
	.byte	0xb5
	.uleb128 0x1a
	.byte	0xb6
	.uleb128 0x19
	.byte	0xb3
	.uleb128 0x1d
	.byte	0xb4
	.uleb128 0x1b
	.byte	0xb2
	.uleb128 0x1f
	.byte	0xb1
	.uleb128 0x21
	.byte	0xb0
	.uleb128 0x23
	.byte	0xaf
	.uleb128 0x25
	.byte	0xae
	.uleb128 0x27
	.byte	0xad
	.uleb128 0x29
	.byte	0xac
	.uleb128 0x2b
	.byte	0xab
	.uleb128 0x2d
	.byte	0xaa
	.uleb128 0x2f
	.byte	0xa9
	.uleb128 0x31
	.byte	0xa8
	.uleb128 0x33
	.byte	0xa7
	.uleb128 0x35
	.byte	0xa6
	.uleb128 0x37
	.byte	0xa5
	.uleb128 0x39
	.byte	0xa4
	.uleb128 0x3b
	.byte	0xa3
	.uleb128 0x3d
	.byte	0xa2
	.uleb128 0x3f
	.byte	0xa1
	.uleb128 0x41
	.byte	0xa0
	.uleb128 0x42
	.byte	0x5
	.uleb128 0xd5
	.uleb128 0xb
	.byte	0x5
	.uleb128 0xd4
	.uleb128 0xc
	.byte	0x83
	.uleb128 0x4
	.byte	0x82
	.uleb128 0xd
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
	.align	2
.LEFDE16:
.LSFDE18:
	.4byte	.LEFDE18-.LASFDE18
.LASFDE18:
	.4byte	.Lframe0
	.4byte	.LFB21
	.4byte	.LFE21-.LFB21
	.byte	0x4
	.4byte	.LCFI19-.LFB21
	.byte	0xe
	.uleb128 0x118
	.byte	0x4
	.4byte	.LCFI20-.LCFI19
	.byte	0x9a
	.uleb128 0x1
	.byte	0x4
	.4byte	.LCFI21-.LCFI20
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.4byte	.LCFI22-.LCFI21
	.byte	0x9a
	.uleb128 0x3
	.byte	0x5
	.uleb128 0x41
	.uleb128 0xf
	.byte	0x5
	.uleb128 0x40
	.uleb128 0x6
	.byte	0x5
	.uleb128 0xd1
	.uleb128 0x7
	.byte	0x5
	.uleb128 0xd0
	.uleb128 0x8
	.byte	0x5
	.uleb128 0xd3
	.uleb128 0x9
	.byte	0x5
	.uleb128 0xd2
	.uleb128 0xa
	.byte	0xbf
	.uleb128 0x10
	.byte	0xbd
	.uleb128 0x12
	.byte	0xbe
	.uleb128 0x11
	.byte	0xbb
	.uleb128 0x14
	.byte	0xbc
	.uleb128 0x13
	.byte	0xb9
	.uleb128 0x16
	.byte	0xba
	.uleb128 0x15
	.byte	0xb7
	.uleb128 0x18
	.byte	0xb8
	.uleb128 0x17
	.byte	0xb5
	.uleb128 0x1a
	.byte	0xb6
	.uleb128 0x19
	.byte	0xb3
	.uleb128 0x1d
	.byte	0xb4
	.uleb128 0x1b
	.byte	0xb2
	.uleb128 0x1f
	.byte	0xb1
	.uleb128 0x21
	.byte	0xb0
	.uleb128 0x23
	.byte	0xaf
	.uleb128 0x25
	.byte	0xae
	.uleb128 0x27
	.byte	0xad
	.uleb128 0x29
	.byte	0xac
	.uleb128 0x2b
	.byte	0xab
	.uleb128 0x2d
	.byte	0xaa
	.uleb128 0x2f
	.byte	0xa9
	.uleb128 0x31
	.byte	0xa8
	.uleb128 0x33
	.byte	0xa7
	.uleb128 0x35
	.byte	0xa6
	.uleb128 0x37
	.byte	0xa5
	.uleb128 0x39
	.byte	0xa4
	.uleb128 0x3b
	.byte	0xa3
	.uleb128 0x3d
	.byte	0xa2
	.uleb128 0x3f
	.byte	0xa1
	.uleb128 0x41
	.byte	0xa0
	.uleb128 0x42
	.byte	0x5
	.uleb128 0xd5
	.uleb128 0xb
	.byte	0x5
	.uleb128 0xd4
	.uleb128 0xc
	.byte	0x83
	.uleb128 0x4
	.byte	0x82
	.uleb128 0xd
	.byte	0x4
	.4byte	.LCFI23-.LCFI22
	.byte	0xe
	.uleb128 0
	.align	2
.LEFDE18:
	.text
.Letext0:
	.file 2 "../incs/peripheral/tmr1.h"
	.file 3 "../incs/peripheral/uart4.h"
	.file 4 "../incs/peripheral/plib_coretimer.h"
	.section	.debug_info,"",@progbits
.Ldebug_info0:
	.4byte	0x16d
	.2byte	0x2
	.4byte	.Ldebug_abbrev0
	.byte	0x4
	.uleb128 0x1
	.4byte	.LASF21
	.byte	0xc
	.4byte	.LASF22
	.4byte	.LASF23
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
	.uleb128 0x2
	.byte	0x8
	.byte	0x7
	.4byte	.LASF7
	.uleb128 0x2
	.byte	0x4
	.byte	0x7
	.4byte	.LASF8
	.uleb128 0x2
	.byte	0x4
	.byte	0x5
	.4byte	.LASF9
	.uleb128 0x2
	.byte	0x1
	.byte	0x6
	.4byte	.LASF10
	.uleb128 0x2
	.byte	0x8
	.byte	0x4
	.4byte	.LASF11
	.uleb128 0x4
	.byte	0x1
	.4byte	.LASF12
	.byte	0x2
	.byte	0x43
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x4
	.byte	0x1
	.4byte	.LASF13
	.byte	0x3
	.byte	0x6a
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x4
	.byte	0x1
	.4byte	.LASF14
	.byte	0x3
	.byte	0x4c
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x4
	.byte	0x1
	.4byte	.LASF15
	.byte	0x3
	.byte	0x67
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x4
	.byte	0x1
	.4byte	.LASF16
	.byte	0x4
	.byte	0x34
	.byte	0x6
	.byte	0x1
	.byte	0x1
	.uleb128 0x5
	.byte	0x1
	.4byte	.LASF17
	.byte	0x1
	.byte	0x25
	.byte	0x3b
	.byte	0x1
	.4byte	.LFB21
	.4byte	.LFE21
	.4byte	.LLST4
	.byte	0x1
	.4byte	0xe0
	.uleb128 0x6
	.4byte	.LVL4
	.4byte	0x84
	.byte	0
	.uleb128 0x5
	.byte	0x1
	.4byte	.LASF18
	.byte	0x1
	.byte	0x20
	.byte	0x3f
	.byte	0x1
	.4byte	.LFB19
	.4byte	.LFE19
	.4byte	.LLST3
	.byte	0x1
	.4byte	0x105
	.uleb128 0x6
	.4byte	.LVL3
	.4byte	0x8f
	.byte	0
	.uleb128 0x5
	.byte	0x1
	.4byte	.LASF19
	.byte	0x1
	.byte	0x1b
	.byte	0x3c
	.byte	0x1
	.4byte	.LFB17
	.4byte	.LFE17
	.4byte	.LLST2
	.byte	0x1
	.4byte	0x12a
	.uleb128 0x6
	.4byte	.LVL2
	.4byte	0x9a
	.byte	0
	.uleb128 0x5
	.byte	0x1
	.4byte	.LASF20
	.byte	0x1
	.byte	0x16
	.byte	0x3c
	.byte	0x1
	.4byte	.LFB15
	.4byte	.LFE15
	.4byte	.LLST1
	.byte	0x1
	.4byte	0x14f
	.uleb128 0x6
	.4byte	.LVL1
	.4byte	0xa5
	.byte	0
	.uleb128 0x7
	.byte	0x1
	.4byte	.LASF24
	.byte	0x1
	.byte	0x11
	.byte	0x3e
	.byte	0x1
	.4byte	.LFB13
	.4byte	.LFE13
	.4byte	.LLST0
	.byte	0x1
	.uleb128 0x6
	.4byte	.LVL0
	.4byte	0xb0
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
	.uleb128 0x5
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
	.uleb128 0x6
	.uleb128 0x4109
	.byte	0
	.uleb128 0x11
	.uleb128 0x1
	.uleb128 0x31
	.uleb128 0x13
	.byte	0
	.byte	0
	.uleb128 0x7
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
	.byte	0
	.byte	0
	.byte	0
	.section	.debug_loc,"",@progbits
.Ldebug_loc0:
.LLST4:
	.4byte	.LFB21
	.4byte	.LCFI19
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI19
	.4byte	.LCFI23
	.2byte	0x3
	.byte	0x8d
	.sleb128 280
	.4byte	.LCFI23
	.4byte	.LFE21
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST3:
	.4byte	.LFB19
	.4byte	.LCFI14
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI14
	.4byte	.LCFI18
	.2byte	0x3
	.byte	0x8d
	.sleb128 280
	.4byte	.LCFI18
	.4byte	.LFE19
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST2:
	.4byte	.LFB17
	.4byte	.LCFI9
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI9
	.4byte	.LCFI13
	.2byte	0x3
	.byte	0x8d
	.sleb128 280
	.4byte	.LCFI13
	.4byte	.LFE17
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST1:
	.4byte	.LFB15
	.4byte	.LCFI4
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI4
	.4byte	.LCFI8
	.2byte	0x3
	.byte	0x8d
	.sleb128 280
	.4byte	.LCFI8
	.4byte	.LFE15
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	0
	.4byte	0
.LLST0:
	.4byte	.LFB13
	.4byte	.LCFI0
	.2byte	0x2
	.byte	0x8d
	.sleb128 0
	.4byte	.LCFI0
	.4byte	.LCFI3
	.2byte	0x3
	.byte	0x8d
	.sleb128 280
	.4byte	.LCFI3
	.4byte	.LFE13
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
.LASF4:
	.ascii	"long long int\000"
.LASF6:
	.ascii	"short unsigned int\000"
.LASF12:
	.ascii	"TMR1_InterruptHandler\000"
.LASF1:
	.ascii	"unsigned int\000"
.LASF19:
	.ascii	"UART4_TX_Handler\000"
.LASF18:
	.ascii	"UART4_FAULT_Handler\000"
.LASF16:
	.ascii	"CORE_TIMER_InterruptHandler\000"
.LASF15:
	.ascii	"UART4_RX_InterruptHandler\000"
.LASF8:
	.ascii	"long unsigned int\000"
.LASF21:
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
.LASF13:
	.ascii	"UART4_FAULT_InterruptHandler\000"
.LASF7:
	.ascii	"long long unsigned int\000"
.LASF5:
	.ascii	"unsigned char\000"
.LASF10:
	.ascii	"char\000"
.LASF24:
	.ascii	"CORE_TIMER_Handler\000"
.LASF23:
	.ascii	"C://Users//davec//GIT//Pic32mzCNC_xc32//srcs\000"
.LASF0:
	.ascii	"double\000"
.LASF22:
	.ascii	"interrupts.c\000"
.LASF17:
	.ascii	"TMR1_Handler\000"
.LASF2:
	.ascii	"signed char\000"
.LASF9:
	.ascii	"long int\000"
.LASF20:
	.ascii	"UART4_RX_Handler\000"
.LASF14:
	.ascii	"UART4_TX_InterruptHandler\000"
.LASF11:
	.ascii	"long double\000"
.LASF3:
	.ascii	"short int\000"
	.ident	"GCC: (Microchip XC32 Compiler v5.10) 13.2.1 20231009"

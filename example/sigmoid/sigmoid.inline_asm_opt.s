	.file	"sigmoid.inline_asm_opt.cpp"
	.option pic
	.attribute arch, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	1
	.type	_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf, @function
_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf:
.LFB1359:
	.cfi_startproc
	flw	fa5,.LC1,a5
	addi	sp,sp,-32
	.cfi_def_cfa_offset 32
	fsd	fs0,8(sp)
	.cfi_offset 40, -24
	fmv.s	fs0,fa0
	fmul.s	fa0,fa0,fa5
	sd	ra,24(sp)
	.cfi_offset 1, -8
	call	nearbyintf@plt
	flw	fa4,.LC2,a5
	fcvt.w.s a5,fa0,rtz
	li	a3,127
	fcvt.s.w	fa5,a5
	sext.w	a4,a5
	fnmsub.s	fa0,fa5,fa4,fs0
	bgt	a4,a3,.L3
	li	a2,-126
	mv	a3,zero
	blt	a4,a2,.L2
	addi	a5,a5,127
	slli	a3,a5,23
.L2:
	flw	fa4,.LC4,a5
	flw	fa5,.LC3,a5
	flw	fa1,.LC5,a5
	flw	fa2,.LC6,a5
	fmadd.s	fa5,fa0,fa5,fa4
	flw	fa3,.LC7,a5
	flw	fa4,.LC8,a5
	ld	ra,24(sp)
	.cfi_remember_state
	.cfi_restore 1
	fld	fs0,8(sp)
	.cfi_restore 40
	fmadd.s	fa5,fa0,fa5,fa1
	addi	sp,sp,32
	.cfi_def_cfa_offset 0
	fmadd.s	fa5,fa0,fa5,fa2
	fmadd.s	fa5,fa0,fa5,fa3
	fmadd.s	fa5,fa0,fa5,fa4
	fmadd.s	fa0,fa0,fa5,fa4
	fmv.s.x	fa5,a3
	fmul.s	fa0,fa5,fa0
	jr	ra
.L3:
	.cfi_restore_state
	lw	a3,.LC0
	j	.L2
	.cfi_endproc
.LFE1359:
	.size	_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf, .-_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf
	.align	1
	.globl	_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf
	.type	_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf, @function
_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf:
.LFB1362:
	.cfi_startproc
	feq.s	a5,fa0,fa0
	beq	a5,zero,.L11
	flw	fa4,.LC0,a5
	feq.s	a5,fa0,fa4
	bne	a5,zero,.L12
	flw	fa3,.LC10,a5
	fmv.s.x	fa4,zero
	feq.s	a5,fa0,fa3
	bne	a5,zero,.L19
	fge.s	a5,fa0,fa4
	addi	sp,sp,-16
	.cfi_def_cfa_offset 16
	sd	ra,8(sp)
	.cfi_offset 1, -8
	bne	a5,zero,.L22
	call	_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf
	flw	fa5,.LC8,a5
	ld	ra,8(sp)
	.cfi_restore 1
	fadd.s	fa5,fa0,fa5
	addi	sp,sp,16
	.cfi_def_cfa_offset 0
	fdiv.s	fa4,fa0,fa5
	fmv.s	fa0,fa4
	jr	ra
.L12:
	flw	fa4,.LC8,a5
.L19:
	fmv.s	fa0,fa4
	ret
.L22:
	.cfi_def_cfa_offset 16
	.cfi_offset 1, -8
	fsub.s	fa0,fa4,fa0
	call	_ZN7example7sigmoid12_GLOBAL__N_117exp_approx_scalarEf
	flw	fa4,.LC8,a5
	ld	ra,8(sp)
	.cfi_restore 1
	fadd.s	fa0,fa0,fa4
	addi	sp,sp,16
	.cfi_def_cfa_offset 0
	fdiv.s	fa4,fa4,fa0
	fmv.s	fa0,fa4
	jr	ra
.L11:
	flw	fa4,.LC9,a5
	fmv.s	fa0,fa4
	ret
	.cfi_endproc
.LFE1362:
	.size	_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf, .-_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf
	.align	1
	.globl	_ZN7example7sigmoid22sigmoid_inline_asm_optEPKfPfm
	.type	_ZN7example7sigmoid22sigmoid_inline_asm_optEPKfPfm, @function
_ZN7example7sigmoid22sigmoid_inline_asm_optEPKfPfm:
.LFB1363:
	.cfi_startproc
	beq	a2,zero,.L40
	addi	sp,sp,-176
	.cfi_def_cfa_offset 176
	fsd	fs0,72(sp)
	fsd	fs1,64(sp)
	fsd	fs2,56(sp)
	fsd	fs3,48(sp)
	fsd	fs4,40(sp)
	fsd	fs5,32(sp)
	fsd	fs6,24(sp)
	fsd	fs7,16(sp)
	fsd	fs8,8(sp)
	fsd	fs9,0(sp)
	.cfi_offset 40, -104
	.cfi_offset 41, -112
	.cfi_offset 50, -120
	.cfi_offset 51, -128
	.cfi_offset 52, -136
	.cfi_offset 53, -144
	.cfi_offset 54, -152
	.cfi_offset 55, -160
	.cfi_offset 56, -168
	.cfi_offset 57, -176
	flw	fs0,.LC11,a5
	fmv.s.x	fs9,zero
	flw	fs8,.LC1,a5
	flw	fs7,.LC2,a5
	flw	fs6,.LC3,a5
	flw	fs5,.LC4,a5
	flw	fs4,.LC5,a5
	flw	fs3,.LC6,a5
	flw	fs2,.LC7,a5
	flw	fs1,.LC8,a5
	sd	s1,152(sp)
	sd	s2,144(sp)
	sd	s3,136(sp)
	sd	s4,128(sp)
	sd	s5,120(sp)
	sd	s6,112(sp)
	sd	s9,88(sp)
	sd	ra,168(sp)
	sd	s0,160(sp)
	sd	s7,104(sp)
	sd	s8,96(sp)
	.cfi_offset 9, -24
	.cfi_offset 18, -32
	.cfi_offset 19, -40
	.cfi_offset 20, -48
	.cfi_offset 21, -56
	.cfi_offset 22, -64
	.cfi_offset 25, -88
	.cfi_offset 1, -8
	.cfi_offset 8, -16
	.cfi_offset 23, -72
	.cfi_offset 24, -80
	mv	s3,a2
	mv	s4,a0
	mv	s2,a1
	mv	s1,a0
	li	s9,0
	li	s5,64
	li	s6,127
.L30:
	sub	a2,s3,s9
	mv	s0,a2
	bleu	a2,s5,.L26
	li	s0,64
.L26:
	add	s0,s0,s9
	slli	s0,s0,2
	add	s0,s4,s0
	mv	a5,s1
.L28:
	flw	fa5,0(a5)
	fabs.s	fa5,fa5
	frflags	a3
	fle.s	a4,fa5,fs0
	fsflags	a3
	addi	a5,a5,4
	beq	a4,zero,.L33
	bne	a5,s0,.L28
	vsetvli zero, a2, e32, m4, ta, ma
	vle32.v v4, (s1)
	vsetvli zero, zero, e32, m4, ta, ma
	vfmv.v.f v8, fs9
	vsetvli zero, a2, e32, m4, ta, ma
	vfsub.vv v8, v8, v4
	vsetvli zero, zero, e32, m4, ta, ma
	vfmv.v.f v4, fs8
	vsetvli zero, a2, e32, m4, ta, ma
	vfmul.vv v4, v8, v4
	vfcvt.x.f.v v4, v4
	vfcvt.f.x.v v12, v4
	vsetvli zero, zero, e32, m4, ta, ma
	vfmv.v.f v16, fs7
	vsetvli zero, a2, e32, m4, ta, ma
	vfmul.vv v12, v12, v16
	vfsub.vv v8, v8, v12
	vadd.vx v4, v4, s6
	vsll.vi v4, v4, 23
	vmv.v.v v4, v4
	vsetvli zero, zero, e32, m4, ta, ma
	vfmv.v.f v0, fs6
	vfmv.v.f v28, fs5
	vfmv.v.f v24, fs4
	vfmv.v.f v20, fs3
	vfmv.v.f v12, fs2
	vfmv.v.f v16, fs1
	vsetvli zero, a2, e32, m4, ta, ma
	vfmul.vv v0, v8, v0
	vfadd.vv v28, v28, v0
	vfmul.vv v28, v8, v28
	vfadd.vv v24, v24, v28
	vfmul.vv v24, v8, v24
	vfadd.vv v20, v20, v24
	vfmul.vv v20, v8, v20
	vfadd.vv v12, v12, v20
	vfmul.vv v12, v8, v12
	vfadd.vv v12, v16, v12
	vfmul.vv v8, v8, v12
	vfadd.vv v16, v16, v8
	vfmul.vv v4, v4, v16
	vsetvli zero, zero, e32, m4, ta, ma
	vfmv.v.f v8, fs1
	vsetvli zero, a2, e32, m4, ta, ma
	vfadd.vv v4, v8, v4
	vfdiv.vv v8, v8, v4
	vse32.v v8, (s2)
.L32:
	addi	s9,s9,64
	addi	s1,s1,256
	addi	s2,s2,256
	bgtu	s3,s9,.L30
	ld	ra,168(sp)
	.cfi_remember_state
	.cfi_restore 1
	ld	s0,160(sp)
	.cfi_restore 8
	ld	s1,152(sp)
	.cfi_restore 9
	ld	s2,144(sp)
	.cfi_restore 18
	ld	s3,136(sp)
	.cfi_restore 19
	ld	s4,128(sp)
	.cfi_restore 20
	ld	s5,120(sp)
	.cfi_restore 21
	ld	s6,112(sp)
	.cfi_restore 22
	ld	s7,104(sp)
	.cfi_restore 23
	ld	s8,96(sp)
	.cfi_restore 24
	ld	s9,88(sp)
	.cfi_restore 25
	fld	fs0,72(sp)
	.cfi_restore 40
	fld	fs1,64(sp)
	.cfi_restore 41
	fld	fs2,56(sp)
	.cfi_restore 50
	fld	fs3,48(sp)
	.cfi_restore 51
	fld	fs4,40(sp)
	.cfi_restore 52
	fld	fs5,32(sp)
	.cfi_restore 53
	fld	fs6,24(sp)
	.cfi_restore 54
	fld	fs7,16(sp)
	.cfi_restore 55
	fld	fs8,8(sp)
	.cfi_restore 56
	fld	fs9,0(sp)
	.cfi_restore 57
	addi	sp,sp,176
	.cfi_def_cfa_offset 0
	jr	ra
.L33:
	.cfi_restore_state
	mv	s8,s2
	mv	s7,s1
.L27:
	flw	fa0,0(s7)
	addi	s7,s7,4
	addi	s8,s8,4
	call	_ZN7example7sigmoid29sigmoid_scalar_inline_asm_optEf
	fsw	fa0,-4(s8)
	bne	s7,s0,.L27
	j	.L32
.L40:
	.cfi_def_cfa_offset 0
	.cfi_restore 1
	.cfi_restore 8
	.cfi_restore 9
	.cfi_restore 18
	.cfi_restore 19
	.cfi_restore 20
	.cfi_restore 21
	.cfi_restore 22
	.cfi_restore 23
	.cfi_restore 24
	.cfi_restore 25
	.cfi_restore 40
	.cfi_restore 41
	.cfi_restore 50
	.cfi_restore 51
	.cfi_restore 52
	.cfi_restore 53
	.cfi_restore 54
	.cfi_restore 55
	.cfi_restore 56
	.cfi_restore 57
	ret
	.cfi_endproc
.LFE1363:
	.size	_ZN7example7sigmoid22sigmoid_inline_asm_optEPKfPfm, .-_ZN7example7sigmoid22sigmoid_inline_asm_optEPKfPfm
	.section	.rodata.cst4,"aM",@progbits,4
	.align	2
.LC0:
	.word	2139095040
	.align	2
.LC1:
	.word	1069066811
	.align	2
.LC2:
	.word	1060205080
	.align	2
.LC3:
	.word	985008993
	.align	2
.LC4:
	.word	1007192201
	.align	2
.LC5:
	.word	1026206379
	.align	2
.LC6:
	.word	1042983595
	.align	2
.LC7:
	.word	1056964608
	.align	2
.LC8:
	.word	1065353216
	.align	2
.LC9:
	.word	2143289344
	.align	2
.LC10:
	.word	-8388608
	.align	2
.LC11:
	.word	2139095039
	.section	.note.GNU-stack,"",@progbits

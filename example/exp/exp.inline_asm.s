	.file	"exp.inline_asm.cpp"
	.option pic
	.attribute arch, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	1
	.globl	_ZN7example3exp21exp_scalar_inline_asmEf
	.type	_ZN7example3exp21exp_scalar_inline_asmEf, @function
_ZN7example3exp21exp_scalar_inline_asmEf:
.LFB1359:
	.cfi_startproc
	feq.s	a5,fa0,fa0
	addi	sp,sp,-48
	.cfi_def_cfa_offset 48
	sd	ra,40(sp)
	fsd	fs2,8(sp)
	.cfi_offset 1, -8
	.cfi_offset 50, -40
	beq	a5,zero,.L4
	fsd	fs1,16(sp)
	.cfi_offset 41, -32
	flw	fs1,.LC0,a5
	fsd	fs0,24(sp)
	.cfi_offset 40, -24
	fmv.s	fs2,fa0
	feq.s	a5,fa0,fs1
	fmv.s	fs0,fa0
	bne	a5,zero,.L14
	flw	fa5,.LC2,a5
	fmv.s.x	fs2,zero
	feq.s	a5,fa0,fa5
	bne	a5,zero,.L14
	flw	fa0,.LC3,a5
	fmul.s	fa0,fs0,fa0
	call	nearbyintf@plt
	fcvt.w.s a4,fa0,rtz
	flw	fa5,.LC4,a5
	li	a2,127
	fcvt.s.w	fa4,a4
	sext.w	a3,a4
	fmv.x.s	a5,fs1
	fnmsub.s	fa4,fa4,fa5,fs0
	bgt	a3,a2,.L3
	li	a2,-126
	fmv.x.s	a5,fs2
	blt	a3,a2,.L3
	addi	a4,a4,127
	slli	a5,a4,23
.L3:
	flw	fa3,.LC6,a4
	flw	fa5,.LC5,a4
	flw	fa0,.LC7,a4
	flw	fa1,.LC8,a4
	fmadd.s	fa5,fa4,fa5,fa3
	flw	fa2,.LC9,a4
	flw	fa3,.LC10,a4
	ld	ra,40(sp)
	.cfi_remember_state
	.cfi_restore 1
	fld	fs0,24(sp)
	.cfi_restore 40
	fmadd.s	fa5,fa4,fa5,fa0
	fld	fs1,16(sp)
	.cfi_restore 41
	fmadd.s	fa5,fa4,fa5,fa1
	fmadd.s	fa5,fa4,fa5,fa2
	fmadd.s	fa5,fa4,fa5,fa3
	fmadd.s	fa4,fa4,fa5,fa3
	fmv.s.x	fa5,a5
	fmul.s	fs2,fa5,fa4
	fmv.s	fa0,fs2
	fld	fs2,8(sp)
	.cfi_restore 50
	addi	sp,sp,48
	.cfi_def_cfa_offset 0
	jr	ra
.L14:
	.cfi_restore_state
	ld	ra,40(sp)
	.cfi_restore 1
	fld	fs0,24(sp)
	.cfi_restore 40
	fld	fs1,16(sp)
	.cfi_restore 41
	fmv.s	fa0,fs2
	fld	fs2,8(sp)
	.cfi_restore 50
	addi	sp,sp,48
	.cfi_def_cfa_offset 0
	jr	ra
.L4:
	.cfi_def_cfa_offset 48
	.cfi_offset 1, -8
	.cfi_offset 50, -40
	flw	fs2,.LC1,a5
	ld	ra,40(sp)
	.cfi_restore 1
	fmv.s	fa0,fs2
	fld	fs2,8(sp)
	.cfi_restore 50
	addi	sp,sp,48
	.cfi_def_cfa_offset 0
	jr	ra
	.cfi_endproc
.LFE1359:
	.size	_ZN7example3exp21exp_scalar_inline_asmEf, .-_ZN7example3exp21exp_scalar_inline_asmEf
	.align	1
	.globl	_ZN7example3exp14exp_inline_asmEPKfPfm
	.type	_ZN7example3exp14exp_inline_asmEPKfPfm, @function
_ZN7example3exp14exp_inline_asmEPKfPfm:
.LFB1360:
	.cfi_startproc
	.cfi_personality 0x9b,DW.ref.__gxx_personality_v0
	beq	a2,zero,.L33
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
	.cfi_offset 40, -104
	.cfi_offset 41, -112
	.cfi_offset 50, -120
	.cfi_offset 51, -128
	.cfi_offset 52, -136
	.cfi_offset 53, -144
	.cfi_offset 54, -152
	.cfi_offset 55, -160
	.cfi_offset 56, -168
	flw	fs0,.LC11,a5
	flw	fs8,.LC3,a5
	flw	fs7,.LC4,a5
	flw	fs6,.LC5,a5
	flw	fs5,.LC6,a5
	flw	fs4,.LC7,a5
	flw	fs3,.LC8,a5
	flw	fs2,.LC9,a5
	flw	fs1,.LC10,a5
	sd	s1,152(sp)
	sd	s2,144(sp)
	sd	s3,136(sp)
	sd	s4,128(sp)
	sd	s5,120(sp)
	sd	s6,112(sp)
	sd	s7,104(sp)
	sd	ra,168(sp)
	sd	s0,160(sp)
	sd	s8,96(sp)
	sd	s9,88(sp)
	.cfi_offset 9, -24
	.cfi_offset 18, -32
	.cfi_offset 19, -40
	.cfi_offset 20, -48
	.cfi_offset 21, -56
	.cfi_offset 22, -64
	.cfi_offset 23, -72
	.cfi_offset 1, -8
	.cfi_offset 8, -16
	.cfi_offset 24, -80
	.cfi_offset 25, -88
	mv	s4,a2
	mv	s5,a0
	mv	s3,a1
	mv	s2,a0
	li	s1,0
	li	s6,64
	li	s7,127
.L23:
	sub	a2,s4,s1
	mv	s0,a2
	bleu	a2,s6,.L19
	li	s0,64
.L19:
	add	s0,s0,s1
	slli	s0,s0,2
	add	s0,s5,s0
	mv	a5,s2
.L21:
	flw	fa5,0(a5)
	fabs.s	fa5,fa5
	frflags	a3
	fle.s	a4,fa5,fs0
	fsflags	a3
	beq	a4,zero,.L26
	addi	a5,a5,4
	bne	a5,s0,.L21
#APP
# 255 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, a2, e32, m4, ta, ma
# 0 "" 2
# 257 "example/exp/exp.inline_asm.cpp" 1
	vle32.v v8, (s2)
# 0 "" 2
# 147 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 149 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v4, fs8
# 0 "" 2
# 151 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 153 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v4, v8, v4
# 0 "" 2
# 155 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, a2, e32, m4, ta, ma
# 0 "" 2
# 157 "example/exp/exp.inline_asm.cpp" 1
	vfcvt.x.f.v v4, v4
# 0 "" 2
# 159 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, a2, e32, m4, ta, ma
# 0 "" 2
# 161 "example/exp/exp.inline_asm.cpp" 1
	vfcvt.f.x.v v12, v4
# 0 "" 2
# 163 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 165 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v16, fs7
# 0 "" 2
# 167 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 169 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v12, v12, v16
# 0 "" 2
# 171 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 173 "example/exp/exp.inline_asm.cpp" 1
	vfsub.vv v8, v8, v12
# 0 "" 2
# 175 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, a2, e32, m4, ta, ma
# 0 "" 2
# 177 "example/exp/exp.inline_asm.cpp" 1
	vadd.vx v4, v4, s7
# 0 "" 2
# 179 "example/exp/exp.inline_asm.cpp" 1
	vsll.vi v4, v4, 23
# 0 "" 2
# 181 "example/exp/exp.inline_asm.cpp" 1
	vmv.v.v v4, v4
# 0 "" 2
# 48 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 50 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v0, fs6
# 0 "" 2
# 52 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 54 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v28, fs5
# 0 "" 2
# 56 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 58 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v24, fs4
# 0 "" 2
# 60 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 62 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v20, fs3
# 0 "" 2
# 64 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 66 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v12, fs2
# 0 "" 2
# 68 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 70 "example/exp/exp.inline_asm.cpp" 1
	vfmv.v.f v16, fs1
# 0 "" 2
# 73 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 75 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v0, v8, v0
# 0 "" 2
# 77 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 79 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v28, v28, v0
# 0 "" 2
# 81 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 83 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v28, v8, v28
# 0 "" 2
# 85 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 87 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v24, v24, v28
# 0 "" 2
# 89 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 91 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v24, v8, v24
# 0 "" 2
# 93 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 95 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v20, v20, v24
# 0 "" 2
# 97 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 99 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v20, v8, v20
# 0 "" 2
# 101 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 103 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v12, v12, v20
# 0 "" 2
# 105 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 107 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v12, v8, v12
# 0 "" 2
# 109 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 111 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v12, v16, v12
# 0 "" 2
# 113 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 115 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v8, v8, v12
# 0 "" 2
# 117 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 119 "example/exp/exp.inline_asm.cpp" 1
	vfadd.vv v16, v16, v8
# 0 "" 2
# 184 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, zero, e32, m4, ta, ma
# 0 "" 2
# 186 "example/exp/exp.inline_asm.cpp" 1
	vfmul.vv v4, v4, v16
# 0 "" 2
# 260 "example/exp/exp.inline_asm.cpp" 1
	vsetvli zero, a2, e32, m4, ta, ma
# 0 "" 2
# 261 "example/exp/exp.inline_asm.cpp" 1
	vse32.v v4, (s3)
# 0 "" 2
#NO_APP
.L25:
	addi	s1,s1,64
	addi	s2,s2,256
	addi	s3,s3,256
	bgtu	s4,s1,.L23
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
	addi	sp,sp,176
	.cfi_def_cfa_offset 0
	jr	ra
.L26:
	.cfi_restore_state
	mv	s9,s3
	mv	s8,s2
.L20:
	flw	fa0,0(s8)
	addi	s8,s8,4
	addi	s9,s9,4
	call	_ZN7example3exp21exp_scalar_inline_asmEf
	fsw	fa0,-4(s9)
	bne	s8,s0,.L20
	j	.L25
.L33:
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
	ret
	.cfi_endproc
.LFE1360:
	.size	_ZN7example3exp14exp_inline_asmEPKfPfm, .-_ZN7example3exp14exp_inline_asmEPKfPfm
	.section	.rodata.cst4,"aM",@progbits,4
	.align	2
.LC0:
	.word	2139095040
	.align	2
.LC1:
	.word	2143289344
	.align	2
.LC2:
	.word	-8388608
	.align	2
.LC3:
	.word	1069066811
	.align	2
.LC4:
	.word	1060205080
	.align	2
.LC5:
	.word	985008993
	.align	2
.LC6:
	.word	1007192201
	.align	2
.LC7:
	.word	1026206379
	.align	2
.LC8:
	.word	1042983595
	.align	2
.LC9:
	.word	1056964608
	.align	2
.LC10:
	.word	1065353216
	.align	2
.LC11:
	.word	2139095039
	.hidden	DW.ref.__gxx_personality_v0
	.weak	DW.ref.__gxx_personality_v0
	.section	.data.rel.local.DW.ref.__gxx_personality_v0,"awG",@progbits,DW.ref.__gxx_personality_v0,comdat
	.align	3
	.type	DW.ref.__gxx_personality_v0, @object
	.size	DW.ref.__gxx_personality_v0, 8
DW.ref.__gxx_personality_v0:
	.dword	__gxx_personality_v0
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits

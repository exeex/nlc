	.text
	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"exp.intrinsic.cpp"
	.section	.srodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function _ZN7example3exp20exp_scalar_intrinsicEf
.LCPI0_0:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI0_1:
	.word	0xbf317218                      # float -0.693147182
.LCPI0_2:
	.word	0x3ab60b61                      # float 0.00138888892
.LCPI0_3:
	.word	0x3c088889                      # float 0.00833333377
.LCPI0_4:
	.word	0x3d2aaaab                      # float 0.0416666679
.LCPI0_5:
	.word	0x3e2aaaab                      # float 0.166666672
	.text
	.globl	_ZN7example3exp20exp_scalar_intrinsicEf
	.p2align	1
	.type	_ZN7example3exp20exp_scalar_intrinsicEf,@function
_ZN7example3exp20exp_scalar_intrinsicEf: # @_ZN7example3exp20exp_scalar_intrinsicEf
	.cfi_startproc
# %bb.0:
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_12
# %bb.1:
	lui	a0, 522240
	fmv.w.x	fa5, a0
	feq.s	a0, fa0, fa5
	beqz	a0, .LBB0_3
# %bb.2:
	fmv.s	fa0, fa5
	ret
.LBB0_3:
	lui	a0, 1046528
	fmv.w.x	fa5, a0
	feq.s	a0, fa0, fa5
	beqz	a0, .LBB0_5
# %bb.4:
	fmv.w.x	fa0, zero
	ret
.LBB0_5:
	addi	sp, sp, -16
	.cfi_def_cfa_offset 16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	fsd	fs0, 0(sp)                      # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset fs0, -16
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi0)(a0)
	fmul.s	fa5, fa0, fa5
	fmv.s	fs0, fa0
	fmv.s	fa0, fa5
	call	nearbyintf
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa5, %pcrel_lo(.Lpcrel_hi1)(a0)
	fcvt.w.s	a0, fa0, rtz
	fcvt.s.w	fa4, a0
	fmul.s	fa5, fa4, fa5
	li	a1, 127
	fadd.s	fa5, fs0, fa5
	bge	a1, a0, .LBB0_7
# %bb.6:
	lui	a0, 522240
	j	.LBB0_10
.LBB0_7:
	li	a1, -126
	bge	a0, a1, .LBB0_9
# %bb.8:
	fmv.w.x	fa4, zero
	j	.LBB0_11
.LBB0_9:
	slli	a0, a0, 23
	lui	a1, 260096
	add	a0, a0, a1
.LBB0_10:
	fmv.w.x	fa4, a0
.LBB0_11:
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	flw	fa3, %pcrel_lo(.Lpcrel_hi2)(a0)
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa2, %pcrel_lo(.Lpcrel_hi3)(a0)
	fmul.s	fa3, fa5, fa3
	fadd.s	fa3, fa3, fa2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_4)
	flw	fa2, %pcrel_lo(.Lpcrel_hi4)(a0)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(.LCPI0_5)
	flw	fa1, %pcrel_lo(.Lpcrel_hi5)(a0)
	fmul.s	fa3, fa5, fa3
	fadd.s	fa3, fa3, fa2
	fmul.s	fa3, fa5, fa3
	fadd.s	fa3, fa3, fa1
	fmul.s	fa3, fa5, fa3
	lui	a0, 258048
	fmv.w.x	fa2, a0
	fadd.s	fa3, fa3, fa2
	fmul.s	fa3, fa5, fa3
	lui	a0, 260096
	fmv.w.x	fa2, a0
	fadd.s	fa3, fa3, fa2
	fmul.s	fa5, fa5, fa3
	fadd.s	fa5, fa5, fa2
	fmul.s	fa5, fa5, fa4
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	fld	fs0, 0(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 16
	fmv.s	fa0, fa5
	ret
.LBB0_12:
	lui	a0, 523264
	fmv.w.x	fa0, a0
	ret
.Lfunc_end0:
	.size	_ZN7example3exp20exp_scalar_intrinsicEf, .Lfunc_end0-_ZN7example3exp20exp_scalar_intrinsicEf
	.cfi_endproc
                                        # -- End function
	.section	.srodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function _ZN7example3exp13exp_intrinsicEPKfPfm
.LCPI1_0:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI1_1:
	.word	0x3f317218                      # float 0.693147182
.LCPI1_2:
	.word	0x3ab60b61                      # float 0.00138888892
.LCPI1_3:
	.word	0x3c088889                      # float 0.00833333377
.LCPI1_4:
	.word	0x3d2aaaab                      # float 0.0416666679
.LCPI1_5:
	.word	0x3e2aaaab                      # float 0.166666672
.LCPI1_6:
	.word	0xbf317218                      # float -0.693147182
	.text
	.globl	_ZN7example3exp13exp_intrinsicEPKfPfm
	.p2align	1
	.type	_ZN7example3exp13exp_intrinsicEPKfPfm,@function
_ZN7example3exp13exp_intrinsicEPKfPfm:  # @_ZN7example3exp13exp_intrinsicEPKfPfm
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -272
	.cfi_def_cfa_offset 272
	sd	ra, 264(sp)                     # 8-byte Folded Spill
	sd	s0, 256(sp)                     # 8-byte Folded Spill
	sd	s1, 248(sp)                     # 8-byte Folded Spill
	sd	s2, 240(sp)                     # 8-byte Folded Spill
	sd	s3, 232(sp)                     # 8-byte Folded Spill
	sd	s4, 224(sp)                     # 8-byte Folded Spill
	sd	s5, 216(sp)                     # 8-byte Folded Spill
	sd	s6, 208(sp)                     # 8-byte Folded Spill
	sd	s7, 200(sp)                     # 8-byte Folded Spill
	sd	s8, 192(sp)                     # 8-byte Folded Spill
	sd	s9, 184(sp)                     # 8-byte Folded Spill
	sd	s10, 176(sp)                    # 8-byte Folded Spill
	sd	s11, 168(sp)                    # 8-byte Folded Spill
	fsd	fs0, 160(sp)                    # 8-byte Folded Spill
	fsd	fs1, 152(sp)                    # 8-byte Folded Spill
	fsd	fs2, 144(sp)                    # 8-byte Folded Spill
	fsd	fs3, 136(sp)                    # 8-byte Folded Spill
	fsd	fs4, 128(sp)                    # 8-byte Folded Spill
	fsd	fs5, 120(sp)                    # 8-byte Folded Spill
	fsd	fs6, 112(sp)                    # 8-byte Folded Spill
	fsd	fs7, 104(sp)                    # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
	.cfi_offset s4, -48
	.cfi_offset s5, -56
	.cfi_offset s6, -64
	.cfi_offset s7, -72
	.cfi_offset s8, -80
	.cfi_offset s9, -88
	.cfi_offset s10, -96
	.cfi_offset s11, -104
	.cfi_offset fs0, -112
	.cfi_offset fs1, -120
	.cfi_offset fs2, -128
	.cfi_offset fs3, -136
	.cfi_offset fs4, -144
	.cfi_offset fs5, -152
	.cfi_offset fs6, -160
	.cfi_offset fs7, -168
	csrr	a3, vlenb
	slli	a3, a3, 2
	sub	sp, sp, a3
	.cfi_escape 0x0f, 0x0e, 0x72, 0x00, 0x11, 0x90, 0x02, 0x22, 0x11, 0x04, 0x92, 0xa2, 0x38, 0x00, 0x1e, 0x22 # sp + 272 + 4 * vlenb
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	beqz	a2, .LBB1_30
# %bb.1:
	mv	s0, a2
	li	s10, 0
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	sub	a0, a2, a3
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	addi	a5, a3, 4
	csrr	a0, vlenb
	slli	s5, a0, 1
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	srli	t2, a0, 1
	lui	a0, 523264
	fmv.w.x	fs0, a0
	lui	a4, 522240
	fmv.w.x	fs1, a4
	lui	a1, 1046528
	fmv.w.x	fs2, a1
	fmv.w.x	fs3, zero
	li	t3, 127
	lui	a1, 258048
	fmv.w.x	fs4, a1
	lui	a1, 260096
	fmv.w.x	fs5, a1
	vsetvli	a1, zero, e32, m2, ta, ma
	vmv.v.x	v20, a4
	lui	a1, 307200
	fmv.w.x	fs6, a1
	vmv.v.x	v22, a0
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	mv	a1, s0
	csrr	a0, vlenb
	slli	a0, a0, 1
	add	a0, a0, sp
	addi	a0, a0, 96
	vs2r.v	v20, (a0)                       # Unknown-size Folded Spill
	addi	a0, sp, 96
	vs2r.v	v22, (a0)                       # Unknown-size Folded Spill
	sd	t2, 40(sp)                      # 8-byte Folded Spill
.Lpcrel_hi6:
	auipc	s3, %pcrel_hi(.LCPI1_0)
.Lpcrel_hi8:
	auipc	s6, %pcrel_hi(.LCPI1_2)
.Lpcrel_hi9:
	auipc	s11, %pcrel_hi(.LCPI1_3)
.Lpcrel_hi10:
	auipc	s9, %pcrel_hi(.LCPI1_4)
.Lpcrel_hi11:
	auipc	s4, %pcrel_hi(.LCPI1_5)
	j	.LBB1_4
.LBB1_2:                                #   in Loop: Header=BB1_4 Depth=1
	flw	fa5, %pcrel_lo(.Lpcrel_hi6)(s3)
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vle32.v	v8, (a4)
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v12, fa5
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v12, v8, v12
	#NO_APP
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vfcvt.x.f.v	v12, v12
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a0)
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vfcvt.f.x.v	v16, v12
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v20, fa5
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v16, v16, v20
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfsub.vv	v8, v8, v16
	#NO_APP
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vadd.vx	v12, v12, t3
	#NO_APP
	#APP
	vsll.vi	v12, v12, 23
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi8)(s6)
	#APP
	vmv.v.v	v12, v12
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	flw	fa4, %pcrel_lo(.Lpcrel_hi9)(s11)
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi10)(s9)
	#APP
	vfmv.v.f	v0, fa4
	#NO_APP
	flw	fa4, %pcrel_lo(.Lpcrel_hi11)(s4)
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v28, fa5
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v24, fa4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v20, fs4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v16, fs5
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v4, v8, v4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v4, v0, v4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v4, v8, v4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v28, v28, v4
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v28, v8, v28
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v24, v24, v28
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v24, v8, v24
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v20, v20, v24
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v20, v8, v20
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v20, v16, v20
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v8, v8, v20
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfadd.vv	v8, v16, v8
	#NO_APP
	#APP
	vsetvli	zero, zero, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmul.vv	v8, v12, v8
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a6, a6, a0
	#APP
	vsetvli	zero, a7, e32, m4, ta, ma
	#NO_APP
	#APP
	vse32.v	v8, (a6)
	#NO_APP
.LBB1_3:                                #   in Loop: Header=BB1_4 Depth=1
	addi	s10, s10, 64
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, -64
	ld	a5, 64(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 256
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	t2, 40(sp)                      # 8-byte Folded Reload
	li	t3, 127
	bgeu	s10, s0, .LBB1_30
.LBB1_4:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB1_10 Depth 2
                                        #     Child Loop BB1_28 Depth 2
                                        #     Child Loop BB1_21 Depth 2
	li	a0, 64
	mv	a3, a1
	bltu	a1, a0, .LBB1_6
# %bb.5:                                #   in Loop: Header=BB1_4 Depth=1
	li	a3, 64
.LBB1_6:                                #   in Loop: Header=BB1_4 Depth=1
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	addi	a0, s10, 128
	sub	a7, s0, s10
	li	a0, 64
	mv	t1, a7
	bltu	a7, a0, .LBB1_8
# %bb.7:                                #   in Loop: Header=BB1_4 Depth=1
	li	t1, 64
.LBB1_8:                                #   in Loop: Header=BB1_4 Depth=1
	slli	a6, s10, 2
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, a6
	flw	fa5, 0(a4)
	fclass.s	a0, fa5
	andi	a1, a0, 897
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(.LCPI1_1)
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	bnez	a1, .LBB1_13
# %bb.9:                                #   in Loop: Header=BB1_4 Depth=1
	mv	t0, s0
	li	a1, 1
	mv	a2, a5
.LBB1_10:                               #   Parent Loop BB1_4 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	mv	s1, a1
	beq	a3, a1, .LBB1_12
# %bb.11:                               #   in Loop: Header=BB1_10 Depth=2
	flw	fa5, 0(a2)
	fclass.s	a1, fa5
	andi	s0, a1, 897
	addi	a1, s1, 1
	addi	a2, a2, 4
	beqz	s0, .LBB1_10
.LBB1_12:                               #   in Loop: Header=BB1_4 Depth=1
	mv	s0, t0
	bgeu	s1, t1, .LBB1_2
.LBB1_13:                               #   in Loop: Header=BB1_4 Depth=1
	li	s1, 127
	li	a1, 8
	mv	a2, t2
	bltu	a1, t2, .LBB1_15
# %bb.14:                               #   in Loop: Header=BB1_4 Depth=1
	li	a2, 8
.LBB1_15:                               #   in Loop: Header=BB1_4 Depth=1
	seqz	a1, a3
	add	a7, a3, a1
	csrr	a1, vlenb
	slli	a1, a1, 1
	add	a1, a1, sp
	addi	a1, a1, 96
	vl2r.v	v20, (a1)                       # Unknown-size Folded Reload
	addi	a1, sp, 96
	vl2r.v	v22, (a1)                       # Unknown-size Folded Reload
	bltu	a3, a2, .LBB1_17
# %bb.16:                               #   in Loop: Header=BB1_4 Depth=1
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	bgeu	a2, s5, .LBB1_27
.LBB1_17:                               #   in Loop: Header=BB1_4 Depth=1
	li	t0, 0
.LBB1_18:                               #   in Loop: Header=BB1_4 Depth=1
	sub	s2, a7, t0
	add	a2, t0, s10
	slli	a2, a2, 2
	ld	s7, 32(sp)                      # 8-byte Folded Reload
	add	s7, s7, a2
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	add	s8, s8, a2
	j	.LBB1_21
.LBB1_19:                               #   in Loop: Header=BB1_21 Depth=2
.Lpcrel_hi12:
	auipc	a1, %pcrel_hi(.LCPI1_6)
	flw	fa4, %pcrel_lo(.Lpcrel_hi12)(a1)
	fcvt.s.w	fa3, a0
	flw	fa2, %pcrel_lo(.Lpcrel_hi8)(s6)
	fmul.s	fa4, fa3, fa4
	flw	fa3, %pcrel_lo(.Lpcrel_hi9)(s11)
	fadd.s	fa4, fs7, fa4
	fmul.s	fa2, fa4, fa2
	flw	fa1, %pcrel_lo(.Lpcrel_hi10)(s9)
	fadd.s	fa3, fa2, fa3
	flw	fa2, %pcrel_lo(.Lpcrel_hi11)(s4)
	fmul.s	fa3, fa4, fa3
	fadd.s	fa3, fa3, fa1
	fmul.s	fa3, fa4, fa3
	fadd.s	fa3, fa3, fa2
	fmul.s	fa3, fa4, fa3
	fadd.s	fa3, fa3, fs4
	fmul.s	fa3, fa4, fa3
	fadd.s	fa3, fa3, fs5
	fmul.s	fa4, fa4, fa3
	fadd.s	fa4, fa4, fs5
	fmul.s	fa5, fa4, fa5
.LBB1_20:                               #   in Loop: Header=BB1_21 Depth=2
	fsw	fa5, 0(s7)
	addi	s2, s2, -1
	addi	s7, s7, 4
	addi	s8, s8, 4
	beqz	s2, .LBB1_3
.LBB1_21:                               #   Parent Loop BB1_4 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fs7, 0(s8)
	feq.s	a0, fs7, fs7
	fmv.s	fa5, fs0
	beqz	a0, .LBB1_20
# %bb.22:                               #   in Loop: Header=BB1_21 Depth=2
	feq.s	a0, fs7, fs1
	fmv.s	fa5, fs1
	bnez	a0, .LBB1_20
# %bb.23:                               #   in Loop: Header=BB1_21 Depth=2
	feq.s	a0, fs7, fs2
	fmv.s	fa5, fs3
	bnez	a0, .LBB1_20
# %bb.24:                               #   in Loop: Header=BB1_21 Depth=2
	flw	fa5, %pcrel_lo(.Lpcrel_hi6)(s3)
	fmul.s	fa0, fs7, fa5
	call	nearbyintf
	fcvt.w.s	a0, fa0, rtz
	fmv.s	fa5, fs1
	blt	s1, a0, .LBB1_19
# %bb.25:                               #   in Loop: Header=BB1_21 Depth=2
	fmv.s	fa5, fs3
	li	a1, -126
	blt	a0, a1, .LBB1_19
# %bb.26:                               #   in Loop: Header=BB1_21 Depth=2
	slli	a1, a0, 23
	lui	a2, 260096
	add	a1, a1, a2
	fmv.w.x	fa5, a1
	j	.LBB1_19
.LBB1_27:                               #   in Loop: Header=BB1_4 Depth=1
	mv	a6, s0
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	srli	a2, a2, 1
	neg	a2, a2
	and	t0, a7, a2
	mv	a3, t0
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	lui	t1, 522240
	li	a1, 127
	lui	a2, 260096
	li	s0, -126
.LBB1_28:                               #   Parent Loop BB1_4 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	vl2re32.v	v10, (a4)
	flw	fa5, %pcrel_lo(.Lpcrel_hi6)(s3)
	vsetvli	s1, zero, e32, m2, ta, ma
	vfmul.vf	v12, v10, fa5
	vfabs.v	v8, v12
	vmflt.vf	v0, v8, fs6
	frflags	s1
	vfcvt.x.f.v	v14, v12, v0.t
	vmfeq.vv	v8, v10, v10
	vmflt.vf	v9, v10, fs1
	vmfgt.vf	v16, v10, fs1
	vmor.mm	v16, v16, v9
	vmfeq.vf	v17, v10, fs2
	vmfne.vf	v9, v10, fs2
	vmand.mm	v9, v16, v9
	vfcvt.f.x.v	v14, v14, v0.t
	fsflags	s1
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a0)
	vsetvli	zero, zero, e32, m2, ta, mu
	vfsgnj.vv	v12, v14, v12, v0.t
	vfcvt.rtz.x.f.v	v14, v12
	vfcvt.f.x.v	v12, v14
	vfmul.vf	v12, v12, fa5
	vfsub.vv	v12, v10, v12
	flw	fa5, %pcrel_lo(.Lpcrel_hi8)(s6)
	vmsle.vx	v10, v14, a1
	vmand.mm	v10, v9, v10
	vmslt.vx	v11, v14, s0
	vfmul.vf	v18, v12, fa5
	flw	fa5, %pcrel_lo(.Lpcrel_hi9)(s11)
	vmand.mm	v0, v10, v11
	vmsgt.vx	v10, v14, a1
	vsll.vi	v14, v14, 23
	vfadd.vf	v18, v18, fa5
	flw	fa5, %pcrel_lo(.Lpcrel_hi10)(s9)
	vadd.vx	v14, v14, a2
	vmand.mm	v10, v9, v10
	vfmul.vv	v18, v12, v18
	vfadd.vf	v18, v18, fa5
	flw	fa5, %pcrel_lo(.Lpcrel_hi11)(s4)
	vmerge.vim	v14, v14, 0, v0
	vmv1r.v	v0, v10
	vmerge.vxm	v10, v14, t1, v0
	vfmul.vv	v14, v12, v18
	vfadd.vf	v14, v14, fa5
	vfmul.vv	v14, v12, v14
	vfadd.vf	v14, v14, fs4
	vfmul.vv	v14, v12, v14
	vfadd.vf	v14, v14, fs5
	vfmul.vv	v12, v12, v14
	vmand.mm	v0, v16, v17
	vfadd.vf	v12, v12, fs5
	vmerge.vim	v14, v20, 0, v0
	vmv1r.v	v0, v9
	vfmul.vv	v14, v12, v10, v0.t
	vmv1r.v	v0, v8
	vmerge.vvm	v8, v22, v14, v0
	vs2r.v	v8, (a5)
	add	a5, a5, s5
	sub	a3, a3, t2
	add	a4, a4, s5
	bnez	a3, .LBB1_28
# %bb.29:                               #   in Loop: Header=BB1_4 Depth=1
	li	s1, 127
	mv	s0, a6
	beq	a7, t0, .LBB1_3
	j	.LBB1_18
.LBB1_30:
	csrr	a0, vlenb
	slli	a0, a0, 2
	add	sp, sp, a0
	ld	ra, 264(sp)                     # 8-byte Folded Reload
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	s4, 224(sp)                     # 8-byte Folded Reload
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	ld	s6, 208(sp)                     # 8-byte Folded Reload
	ld	s7, 200(sp)                     # 8-byte Folded Reload
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	ld	s9, 184(sp)                     # 8-byte Folded Reload
	ld	s10, 176(sp)                    # 8-byte Folded Reload
	ld	s11, 168(sp)                    # 8-byte Folded Reload
	fld	fs0, 160(sp)                    # 8-byte Folded Reload
	fld	fs1, 152(sp)                    # 8-byte Folded Reload
	fld	fs2, 144(sp)                    # 8-byte Folded Reload
	fld	fs3, 136(sp)                    # 8-byte Folded Reload
	fld	fs4, 128(sp)                    # 8-byte Folded Reload
	fld	fs5, 120(sp)                    # 8-byte Folded Reload
	fld	fs6, 112(sp)                    # 8-byte Folded Reload
	fld	fs7, 104(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 272
	ret
.Lfunc_end1:
	.size	_ZN7example3exp13exp_intrinsicEPKfPfm, .Lfunc_end1-_ZN7example3exp13exp_intrinsicEPKfPfm
	.cfi_endproc
                                        # -- End function
	.section	".linker-options","e",@llvm_linker_options
	.ident	"Debian clang version 19.1.7 (3+b1)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym __gxx_personality_v0

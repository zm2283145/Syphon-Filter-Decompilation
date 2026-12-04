# iegsGetFaceUVs - retail SCUS_942.40 0x800D5624, 92 bytes (AUTHORED name (SF3 guess; prototype static, no SIPHON.MAP entry))
#
# Judged hand-written assembly: same routine as the Syphon Filter 3 hand-written match iegs_get_face_uvs.s (SF3 156 bytes, 59% similar), which was judged
# hand-written (raw cop2 commands with pipeline nops, non-ABI register interfaces, trapping add/sub, frames without the
# argument home area gcc 2.7.2 always reserves). SF1 evidence (agents/_wip/integrator/asm/evid_sf1.py, calibrated over the
# C-matched SF1 functions): trap=0|at_arith=0|bgez0=0|t-no-v1=True|addi_sp=0|gte=0|calls=0|frame=False|nonABI_inputs=['$3']|first=lw $24,944($3)
# Converted from the SF1 retail disassembly with a dis2s.py port (labels, ABI register names, GTE command names,
# named call targets); per-instruction commentary still to be added.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	iegsGetFaceUVs
	.ent	iegsGetFaceUVs
iegsGetFaceUVs:
	lw	$t8, 944($v1)
	lw	$t1, 948($v1)
	lw	$t2, 952($v1)
	srl	$t0, $t1, 0x16
	andi	$t0, $t0, 0x3fc
	srl	$t1, $t2, 0xe
	andi	$t1, $t1, 0x3fc
	sll	$t9, $t2, 0x2
	andi	$t9, $t9, 0x3fc
	srl	$t2, $t2, 0x16
	andi	$t2, $t2, 0x3fc
	addu	$t0, $t0, $v1
	addu	$t1, $t1, $v1
	addu	$t2, $t2, $v1
	addu	$t9, $t9, $v1
	lh	$t4, 4($t0)
	lh	$t5, 4($t1)
	lh	$t6, 4($t2)
	bgez	$t8, .LiegsGetFaceUVs_5678
	addu	$t7, $zero, $zero
	lh	$t7, 4($t9)
.LiegsGetFaceUVs_5678:
	jr	$ra
	nop
	.end	iegsGetFaceUVs

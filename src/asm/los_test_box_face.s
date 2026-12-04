# Retail LOS box-face helper at 0x800770F8. The prototype counterpart at
# 0x80076A9C is unnamed. gLOSFace is the writable selector just before it.
# The caller supplies three indices in s1..s3 and a base in s4. The helper
# replaces those registers without saving them, uses trapping add on addresses,
# and reads/writes live GTE registers. The stack frame is only 28 bytes.
    .set noreorder
    .set noat
    .text

    .macro copy_vertex index, dest
    sll   \index, \index, 3
    add   \index, \index, $s4
    lw    $t7, 4(\index)
    lw    $t8, 8(\index)
    sw    $t7, \dest($s0)
    sw    $t8, \dest+4($s0)
    .endm

    .globl SfLosTestBoxFace
    .ent SfLosTestBoxFace
SfLosTestBoxFace:
    addiu $sp, $sp, -28
    sw    $ra, 24($sp)
    lui   $t0, 0x1f80
    lw    $t0, 12($t0)
    nop
    bgtz  $t0, .Lclip
    nop
    # Reverse the projected winding and the corresponding endpoint indices.
    mfc2  $v0, $12
    mfc2  $t0, $14
    mtc2  $v0, $14
    mtc2  $t0, $12
    addu  $t0, $s1, $zero
    addu  $s1, $s3, $zero
    addu  $s3, $t0, $zero
.Lclip:
    cop2  0x1400006         # NCLIP
    addu  $v0, $zero, $zero
    mfc2  $t0, $24           # MAC0, signed projected triangle area
    nop
    blez  $t0, .Lreturn
    nop
    mfc2  $t0, $12
    mfc2  $t1, $13
    mfc2  $t2, $14
    # At least one vertex must be on each side of both screen axes.
    xor   $t3, $t0, $t1
    bltz  $t3, .Lcheck_x
    xor   $t3, $t0, $t2
    bgez  $t3, .Lreturn
    nop
.Lcheck_x:
    sll   $t0, $t0, 16
    sll   $t1, $t1, 16
    sll   $t2, $t2, 16
    xor   $t3, $t0, $t1
    bltz  $t3, .Lface
    xor   $t3, $t0, $t2
    bgez  $t3, .Lreturn
    nop
.Lface:
    copy_vertex $s1, 48
    copy_vertex $s2, 56
    copy_vertex $s3, 64
    lui   $t7, %hi(losAnimFace)
    addiu $t7, $t7, %lo(losAnimFace)
    addiu $t8, $s0, 48
    sw    $t8, 20($t7)
    addiu $t8, $t8, 8
    sw    $t8, 24($t7)
    addiu $t8, $t8, 8
    sw    $t8, 28($t7)
    lui   $t7, %hi(gTestHit)
    lw    $t7, %lo(gTestHit)($t7)
    nop
    lw    $t8, 72($t7)
    lui   $t7, %hi(gEGSIdentityMatrix)
    addiu $t7, $t7, %lo(gEGSIdentityMatrix)
    beq   $t8, $zero, .Lintersect
    nop
    lw    $t8, 12($t8)
    nop
    beq   $t7, $t8, .Lintersect
    nop
    lui   $a0, %hi(losAnimFace)
    addiu $a0, $a0, %lo(losAnimFace)
    jal   LosTransformFaceToWorld
    addu  $a1, $t8, $zero
.Lintersect:
    lui   $a0, %hi(gTestRay)
    lw    $a0, %lo(gTestRay)($a0)
    lui   $t7, %hi(gTestHit)
    lw    $t7, %lo(gTestHit)($t7)
    lui   $a1, %hi(losAnimFace)
    addiu $a1, $a1, %lo(losAnimFace)
    addiu $a2, $t7, 32
    jal   LOSGeometry_GetIntersectLine2AnimFacePlane
    addiu $a3, $t7, 16
    beq   $v0, $zero, .Lrestore
    addiu $v0, $zero, 1
    addu  $v0, $zero, $zero
.Lrestore:
    lw    $ra, 24($sp)
.Lreturn:
    addiu $sp, $sp, 28
    jr    $ra
    nop
    .end SfLosTestBoxFace

# EGSDeviceProtectedCall - SF1 retail SCUS_942.40 0x800C77F4, 212 bytes. Port of the SF2/SF3 assembly source
# (SF2 src/asm/egs_device_protected_call.s, SF2 SYPHON.MAP name; the SF1 prototype SIPHON.MAP has no entry for it).
# Same instructions as SF2/SF3 except the SF1 global addresses (lui 0x8011 with 26008/26024/26028/26032/26036/26044,
# i.e. 0x80116598 (read), 0x801165A8/AC/B0/B4 (saved state, sp, ra, a2) and byte 0x801165BC). SF1 has no _patch1Array/_Patch1 after the pair: the partner
# EGSDeviceProtectReturn (egs_device_protect_return.s) is followed directly by compiled C at 0x800C7940.
#
# Judged hand-written assembly: saves every s-register plus fp AND its argument registers a0-a3, stores sp/ra into
# globals through $at so EGSDeviceProtectReturn can unwind from anywhere (it reloads sp from a global and restores the
# saved registers - a setjmp/longjmp pair), and calls through jalr t0. Called from 0x800CA874; EGSDeviceProtectReturn's
# address is taken at 0x800D884C.
# Globals are left as numeric addresses (no confirmed names).
#
# void EGSDeviceProtectedCall(void (*fn)(void *) /*a0*/, uint8_t flag /*a1*/, int a2, void *arg /*a3*/): calls fn(arg)
# with the protect-return context armed, then clears it.
# Matched as an assembly source file (user decision 2026-12-03 10:44, second).
	.set	noreorder
	.set	noat
	.text
	.globl	EGSDeviceProtectedCall
	.ent	EGSDeviceProtectedCall
EGSDeviceProtectedCall:
	addiu	$sp, $sp, -80
	sw	$s0, 24($sp)
	sw	$s1, 28($sp)
	sw	$s2, 32($sp)
	sw	$s3, 36($sp)
	sw	$s4, 40($sp)
	sw	$s5, 44($sp)
	sw	$s6, 48($sp)
	sw	$s7, 52($sp)
	sw	$fp, 56($sp)
	sw	$a0, 60($sp)
	sw	$a1, 64($sp)
	sw	$a2, 68($sp)
	sw	$a3, 72($sp)
	sw	$ra, 76($sp)
	lui	$t0, 0x8011
	lw	$t0, 26008($t0)
	lui	$at, 0x8011
	sw	$sp, 26028($at)
	lui	$at, 0x8011
	sw	$ra, 26032($at)
	lui	$at, 0x8011
	sw	$t0, 26024($at)
	lui	$at, 0x8011
	sb	$a1, 26044($at)
	lui	$at, 0x8011
	sw	$a2, 26036($at)
	addu	$t0, $a0, $zero
	jalr	$t0
	addu	$a0, $a3, $zero
	lw	$ra, 76($sp)
	lw	$s0, 24($sp)
	lw	$s1, 28($sp)
	lw	$s2, 32($sp)
	lw	$s3, 36($sp)
	lw	$s4, 40($sp)
	lw	$s5, 44($sp)
	lw	$s6, 48($sp)
	lw	$s7, 52($sp)
	lw	$fp, 56($sp)
	lw	$a0, 60($sp)
	lw	$a1, 64($sp)
	lw	$a2, 68($sp)
	lw	$a3, 72($sp)
	addiu	$sp, $sp, 80
	lui	$at, 0x8011
	sw	$zero, 26028($at)
	lui	$at, 0x8011
	sw	$zero, 26032($at)
	lui	$at, 0x8011
	sw	$zero, 26024($at)
	jr	$ra
	nop
	.end	EGSDeviceProtectedCall

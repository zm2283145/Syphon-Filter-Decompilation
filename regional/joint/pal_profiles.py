"""Fixed evidence sets for the five PAL joint builds.

The Italian review has several callers that are absent from other C
ledgers. A missing required caller must fail its build. Never auto-filter
the list based on a failed comparison or an incomplete checkout.
"""
from dataclasses import dataclass


@dataclass(frozen=True)
class Profile:
    omitted_vectors: frozenset = frozenset()
    omitted_assembly: frozenset = frozenset()
    omitted_sdk: frozenset = frozenset()
    omitted_arrays: frozenset = frozenset()
    omitted_objects: frozenset = frozenset()
    omitted_readers: frozenset = frozenset()
    omitted_words: frozenset = frozenset()
    omitted_aliases: frozenset = frozenset()


ITALIAN = 'SCES_019.13_MAIN'
OTHER = dict(
    omitted_vectors=frozenset({'ParticleSparkSphere', 'ParticleFuse', 'ParticleHitSnow', 'iParticleExplosion',
                               'EGSGeometryFIX_VectorProjectOnPlaneAlongY'}),
    omitted_assembly=frozenset({'EGSDisplayOnScreen', 'EGSDisplayTMDOnScreen', 'EGSDisplaySectorOnScreen'}),
    omitted_sdk=frozenset({'GsSortOt', 'srand', 'SetDrawTPage'}),
    omitted_arrays=frozenset({'SetupSound', 'SysInitSound', 'ParticleInit', 'NPCInit', 'SysFlushMsgQueue'}),
    omitted_objects=frozenset({'hmdMin', 'hmdMax'}),
    omitted_readers=frozenset({'EGSAnimHMDCreate', 'PlayerReinit'}),
    omitted_aliases=frozenset({'D_80116058'}),
)
# These are US initializer label names. All addresses are recovered
# from each selected ledger and verified again against its original.
UNREVIEWED = frozenset({
    'D_80115C74', 'D_80115CC4', 'D_80115E54', 'D_80115E58', 'D_80115E5C', 'D_80115E60',
    'D_80115E64', 'D_80115F28', 'D_80115FE4', 'D_80116394', 'D_80116398', 'D_8011639C',
    'D_801163A0', 'D_801163DC', 'D_801163E0', 'D_801163E4', 'D_80116404', 'D_8011640C',
    'D_8011649C', 'D_801164AC', 'D_80116520', 'D_80116524', 'D_801165D4', 'D_8011661C', 'gCollideXZ',
})
SHARED = Profile(**OTHER, omitted_words=UNREVIEWED | {'D_801163E8', 'D_801163EC'})
PROFILES = {
    'SCES_019.10_MAIN': Profile(**OTHER, omitted_words=UNREVIEWED),
    'SCES_019.11_MAIN': SHARED,
    'SCES_019.12_MAIN': SHARED,
    ITALIAN: Profile(),
    'SCES_019.14_MAIN': SHARED,
}


def reviewed(entries, omitted):
    if not omitted <= entries.keys():
        raise ValueError('Unrecognized profile omission')
    return {name: entry for name, entry in entries.items() if name not in omitted}

#include "sf/recovered.h"

void ParticleInitEmitterPoint(const SfOffset4 *point)
{
    sf_particle_emitter_kind=0;
#ifdef SF_PS1_MATCHING
    sf_particle_emitter_point=*point;
#else
    uint32_t x,y,z,fourth;
    x=PARTICLE_INPUT(const SfOffset4,point)->word[0];
    y=PARTICLE_INPUT(const SfOffset4,point)->word[1];
    z=PARTICLE_INPUT(const SfOffset4,point)->word[2];
    PARTICLE_POINT(0)=x;PARTICLE_POINT(1)=y;PARTICLE_POINT(2)=z;
    fourth=PARTICLE_INPUT(const SfOffset4,point)->word[3];
    PARTICLE_POINT(3)=fourth;
 #endif
}

void ParticleInitLifeColorNoInfrared(uint32_t life,uint32_t color)
{
    sf_particle_life_word=life;
    sf_particle_color_word=color;
    sf_particle_fade_word=0;
}

void ParticleInitDirection(const SfVector3 *direction,int32_t spread,uint32_t mode)
{
    uint32_t z,result;
    PARTICLE_DIRECTION(0)=PARTICLE_INPUT(const SfVector3,direction)->word[0]-PARTICLE_SRA(spread,1);
    PARTICLE_DIRECTION(1)=PARTICLE_INPUT(const SfVector3,direction)->word[1]-PARTICLE_SRA(spread,1);
    z=PARTICLE_INPUT(const SfVector3,direction)->word[2];
    sf_particle_spread_word=PARTICLE_SRA(spread,8);
    sf_particle_direction_mode=mode;
    result=z-PARTICLE_SRA(spread,1);PARTICLE_DIRECTION(2)=result;
}

void ParticleInitNegativeDirection(const SfVector3 *direction,int32_t spread,uint32_t mode)
{
    uint32_t z,result;
    PARTICLE_DIRECTION(0)=(0u-PARTICLE_INPUT(const SfVector3,direction)->word[0])-PARTICLE_SRA(spread,1);
    PARTICLE_DIRECTION(1)=(0u-PARTICLE_INPUT(const SfVector3,direction)->word[1])-PARTICLE_SRA(spread,1);
    z=PARTICLE_INPUT(const SfVector3,direction)->word[2];
    sf_particle_spread_word=PARTICLE_SRA(spread,8);
    sf_particle_direction_mode=mode;
    result=(0u-z)-PARTICLE_SRA(spread,1);PARTICLE_DIRECTION(2)=result;
}

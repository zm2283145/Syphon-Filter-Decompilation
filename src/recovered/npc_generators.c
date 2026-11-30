#include "sf/recovered.h"

uint32_t NPCInitTerrainGenerator(uint32_t index)
{
    uint32_t record=generatorInfo[0]+16u*index;
    uint32_t count,result;
    {
        uint32_t flags=SF_NPC_RECORD(record)->flags;
        if ((flags&0x7ffu)==0)
            SF_NPC_RECORD(record)->flags=(uint16_t)(flags|0x7ffu);
    }
    count=npcNumGenerators;
    result=SF_NPC_RECORD(record)->flags;
    ++count;
    result&=0xbfffu;
    SF_NPC_RECORD(record)->flags=(uint16_t)result;
    npcNumGenerators=(uint16_t)count;
    return result;
}

uint32_t NPCDisableGenerator(uint32_t index)
{
    uint32_t record=16u*index+generatorInfo[0];
    uint32_t flags=SF_NPC_RECORD(record)->flags;
    int32_t count=(int32_t)sf_npc_enabled_count;
    uint32_t result=flags&0xbfffu;
    SF_NPC_RECORD(record)->flags=(uint16_t)result;
    if (count>0) {
        result=(uint32_t)count-1u;
        sf_npc_enabled_count=result;
    }
    return result;
}

uint32_t NPCEnableGenerator(uint32_t index)
{
    uint32_t record=generatorInfo[0]+16u*index;
    uint32_t flags=SF_NPC_RECORD(record)->flags;
    if (flags&0x4000u)
        return flags&0x7ffu;
    if (flags&0x7ffu) {
        uint32_t count=sf_npc_enabled_count;
        uint32_t result=(flags&0xc7ffu)|0x4000u;
        SF_NPC_RECORD(record)->flags=(uint16_t)result;
        sf_npc_enabled_count=count+1u;
        return result;
    }
    return flags&0xc7ffu;
}

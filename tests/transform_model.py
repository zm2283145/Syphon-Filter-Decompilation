"""Scoped transform contracts; numeric GTE arithmetic is unverified."""
from mips_leaf import execute

def perform(kind,a,b,c,read,write,events,frame,point,output,case,normalized,produced,mutation,translation_mutation):
    if kind==1:
        assert a==b
        values=tuple(read(a+4*i,4) for i in range(3))
        assert values[1]==0
        events.append((kind,values))
        for i,value in enumerate(normalized):write(b+4*i,value,4)
        if case%3==0:
            for i,value in enumerate(mutation):write(frame+20+4*i,value,4)
        return 0xaca00000|case
    assert kind==2 and b==point and c==output
    rotation=tuple(read(a+2*i,2) for i in range(9))
    translation=tuple(read(a+20+4*i,4) for i in range(3))
    inputs=tuple(read(b+4*i,4) for i in range(3))
    events.append((kind,rotation,translation,inputs))
    for i,value in enumerate(produced):write(c+4*i,value,4)
    if case%4==0:
        for i,value in enumerate(translation_mutation):write(a+20+4*i,value,4)
    return 0xbab00000|case

def expected_rotation(frame_bytes,normalized):
    import struct
    raw=struct.unpack_from('<9h',frame_bytes)
    forward=[raw[2],(((-raw[5]+32768)&65535)-32768),raw[8]]
    if forward[1]:forward=normalized
    return tuple(value&65535 for value in [forward[2],0,forward[0],0,4096,forward[1],-forward[0],0,forward[2]])

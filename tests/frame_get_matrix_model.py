"""Authored state model + explicit math contracts; no original constants/data."""
import struct
MASK=0xffffffff
class State:
    def __init__(self,heap,base,identity,identity_address):self.heap,self.base,self.identity,self.identity_address=heap,base,identity,identity_address
    def locate(self,address):
        if self.identity_address<=address<self.identity_address+32:return self.identity,address-self.identity_address
        return self.heap,address-self.base
    def read(self,address,width=4):
        data,offset=self.locate(address);return int.from_bytes(data[offset:offset+width],'little')
    def write(self,address,value,width=4):
        data,offset=self.locate(address);data[offset:offset+width]=(value&((1<<(8*width))-1)).to_bytes(width,'little')
    def copy(self,destination,source,group):
        offset=0
        while offset<8:
            count=min(group,8-offset);values=[self.read(source+4*(offset+i))for i in range(count)]
            for i,value in enumerate(values):self.write(destination+4*(offset+i),value)
            offset+=count
    def mutate(self,address,value):
        if address:
            for i in range(8):self.write(address+4*i,self.read(address+4*i)^value^i)
    def semantic(self,address):return[self.read(address+2*i,2)for i in range(9)]+[self.read(address+20+4*i)for i in range(3)]
def contracts(state,owners,seed,flags,returns,events):
    frame,relative,output=owners
    def invert(arguments,memory=None,memory_base=None):
        source,destination=arguments[:2];values=[state.read(source+4*i)for i in range(8)]
        events.append([1,source,destination,0,*values,*([0]*4),*([0]*16)])
        if flags&1:state.mutate(source,seed^0x12340000)
        if flags&2:state.mutate(frame,seed^0x56780000)
        if flags&4:state.mutate(output,seed^0x9abc0000)
        for i in range(9):state.write(destination+2*i,values[i%8]^seed^(i*0x104),2)
        for i in range(3):state.write(destination+20+4*i,values[5+i]^seed^(0x11110000+i))
        if flags&8:state.write(destination+18,seed^0xabcd,2)
        return returns[0]
    def compose(arguments,memory=None,memory_base=None):
        left,right,destination=arguments[:3];a=state.semantic(left);b=[state.read(right+4*i)for i in range(8)]
        events.append([2,left,right,destination,*a,*b,*([0]*8)])
        if flags&16:
            for i in range(9):state.write(left+2*i,state.read(left+2*i,2)^(seed^i),2)
            for i in range(3):state.write(left+20+4*i,state.read(left+20+4*i)^(seed+i))
        if flags&32:state.mutate(right,seed^0xdef00000)
        for i in range(9):state.write(destination+2*i,((a[i]+b[i%8])&MASK)^seed^(0x321*i),2)
        for i in range(3):state.write(destination+20+4*i,a[9+i]^b[5+i]^seed)
        if flags&64:state.write(destination+18,seed^0xdcba,2)
        if flags&128:state.mutate(relative,seed^0xfedc0000)
        return returns[1]
    return invert,compose
def model(state,frame,relative,output,inverse,functions):
    invert,compose=functions
    if relative==frame:state.copy(output,state.identity_address,3)
    elif relative==0:state.copy(output,frame,4)
    elif frame==0:invert([relative,output])
    else:invert([relative,inverse]);compose([inverse,frame,output])
    for offset in[2,6,10,14]:state.write(output+offset,-state.read(output+offset,2),2)
    state.write(output+24,-state.read(output+24));return 0

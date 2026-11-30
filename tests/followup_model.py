"""Versioned original-order models; bounded traversal is test filtering only."""
from list_model import Memory,clone,normalize,u32,make_state

class AssertionContract:
    def __init__(self,memory,state,head,base,case):
        self.memory,self.state,self.head,self.base,self.case=memory,state,head,base,case
        self.events=[]
    def invoke(self,args):
        assert args==[1,0,0x80013854,91]
        self.events.append(tuple(args));m=self.memory;c=self.case
        if c%4==1:m.write(self.state,self.base+0x1080)
        elif c%4==2:m.write(8,self.base+0x10c0);m.write(self.state+4,0xffff,2)
        elif c%4==3:
            m.write(self.head,self.base+0x1140);m.write(self.state,self.base+0x1080);m.write(8,self.base+0x10c0)
        return 0x76543210

def add_to_end(memory,state,head,after,data,prototype,assertion):
    log=[]
    def read(a,width=4):a=u32(a);log.append(('read',a,width));return memory.read(a,width)
    def write(a,v,width=4):a=u32(a);log.append(('write',a,width));memory.write(a,v,width)
    node=read(state)
    if node==0:
        if prototype:assertion.invoke([1,0,0x80013854,91])
        else:return 0,log
    next=read(node+8);write(state,next);write(next+4,0)
    write(node,data);write(node+8,0);write(node+4,0)
    old=read(head)
    if old==0:write(head,node)
    else:
        if after==0:
            after=old;steps=0
            while read(after+8)!=0:
                after=read(after+8);steps+=1
                if steps>32:raise ValueError('test domain excludes cyclic traversal')
        write(after+8,node);write(node+4,after)
    count=read(state+4,2);write(state+4,count+1,2)
    return read(head),log

def make_add(base,size,state,case,prototype,rng,dispatch):
    buffers,head,data,args,result=make_state(base,size,state,case,prototype,rng,False)
    m=Memory(buffers)
    choices=[0,0,base+0x1000,base+0x1040,base+0x1080,state,state+4,state-8,0x10,0x80000010]
    after=choices[(case//4)%len(choices)]
    if dispatch:
        if case%8==0:head=args
        m.write(args,head);m.write(args+4,after);m.write(args+8,data)
    return buffers,head,after,data,args,result

class RemoveContract:
    def __init__(self,memory,state,base,case):
        self.memory,self.state,self.base,self.case=memory,state,base,case;self.events=[]
    def invoke(self,args):
        head,node=args;m=self.memory;self.events.append(tuple(args));mode=self.case%7
        if mode==1:m.write(head,self.base+0x1140)
        elif mode==2:m.write(node+8,0)
        elif mode==3:m.write(node+8,self.base+0x10c0)
        elif mode==4:m.write(self.base+0x1040+8,0)
        elif mode==5:
            m.write(self.state,self.base+0x1080);m.write(self.state+4,0xffff-len(self.events),2);m.write(4,node)
        elif mode==6:
            m.write(head,0);m.write(node+4,head);m.write(self.state,node)
        return u32(0x13579bdf+self.case+len(self.events))

def flush(memory,head,remove):
    log=[]
    def read(a):a=u32(a);log.append(('read',a,4));return memory.read(a)
    node=read(head);steps=0
    while node!=0:
        next=read(node+8);remove.invoke([head,node]);node=next;steps+=1
        if steps>32:raise ValueError('test domain excludes cyclic traversal')
    log.append(('write',u32(head),4));memory.write(head,0)
    return log

def make_flush(base,size,state,case,rng,dispatch):
    ram=bytearray(rng.randbytes(0x100));region=state-0x40
    buffers={base:bytearray(rng.randbytes(size)),region:bytearray(rng.randbytes(0x100)),0:ram,0x80000000:ram,0x80013854:bytearray(b's/egsmisc.c\0')}
    m=Memory(buffers);nodes=[base+0x1000+0x40*i for i in range(6)]
    if case%11==1:nodes[0]=0x10
    if case%11==2:nodes[0]=0x80000010
    if case%11==3:nodes[0]=state
    if case%11==4:nodes[0]=state+4
    count=(case//11)%5
    for i,node in enumerate(nodes):
        m.write(node,rng.getrandbits(32));m.write(node+4,nodes[i-1] if i else 0);m.write(node+8,nodes[i+1] if i+1<count else 0)
    heads=[base+0x100,state,state+4,state-4,nodes[0],nodes[0]+4,nodes[0]+8,0,4,8]
    head=heads[(case//55)%len(heads)];m.write(head,nodes[0] if count else 0)
    args=base+0x300;result=[base+0x380,head,state,state+4,4,nodes[0],nodes[0]+8][(case//3)%7]
    if dispatch:
        if case%8==0:head=args
        m.write(args,head)
        if head==args:m.write(head,args)
    return buffers,head,args,result

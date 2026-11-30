"""Independent authored stream/list contracts and observed register projection.

Nothing here seeds original stream data or models a CD implementation.
"""
import ctypes
def norm(a):return a|0x80000000 if 0<=a<0x200000 else a
class Memory:
    def __init__(self,ram,arena,base,physical=False):self.ram,self.arena,self.base,self.physical=ram,arena,base,physical
    def locate(self,a,width):
        a=norm(a&0xffffffff)
        if a%width:raise ValueError('unaligned access')
        if 0x80000000<=a and a+width<=0x80200000:return self.ram,a-0x80000000
        if self.base<=a and a+width<=self.base+len(self.arena)-0x100:return self.arena,a-self.base
        raise ValueError(('outside authored data',hex(a),width))
    def read(self,a,width=4):
        buf,off=self.locate(a,width)
        raw=ctypes.string_at(norm(a),width)if self.physical else buf[off:off+width]
        return int.from_bytes(raw,'little')
    def write(self,a,v,width=4):
        buf,off=self.locate(a,width);raw=(v&((1<<(8*width))-1)).to_bytes(width,'little')
        if self.physical:ctypes.memmove(norm(a),raw,width)
        else:buf[off:off+width]=raw
    def clone(self):return Memory(self.ram.copy(),self.arena.copy(),self.base)

def slots(proto):
    return (0x8010f610,0x80110338,0x80110448,0x8010fa0c,0x8007efc8,0x8007fed0)if proto else(0x80115c78,0x80116a08,0x80116b3c,0x8011609c,0x80152d58,0x80080750)

class Contracts:
    def __init__(self,memory,proto,case,owner,real=False):
        self.m,self.proto,self.case,self.owner,self.real=memory,proto,case,owner,real
        self.events=[];self.calls=0
    def cd(self,command,parameter):
        assert(command,parameter)==(9,0)
        m=self.m;state,run,pause,active,_,_=slots(self.proto)
        self.events.append(('cd',command,parameter,m.read(state),m.read(run),m.read(pause),m.read(active),m.read(active+4,1)))
        if self.case%4:
            m.write(state,[0,1,0xffffffff][self.case%3])
            m.write(active,0x80020240);m.write(active+4,0xe7,1)
            if self.case%4==2:m.write(run,m.read(pause))
            if self.case%4==3:m.write(pause,m.read(run))
        return (0xcdd00000+self.case)&0xffffffff
    def remove(self,head,node):
        m=self.m;state,run,pause,active,_,_=slots(self.proto)
        self.calls+=1
        if self.calls>24:raise ValueError('bounded contract loop')
        request=m.read(node)
        self.events.append(('remove',head,node,m.read(head),request,m.read(node+8),m.read(state),m.read(active)))
        if self.real:
            # Independent memory projection of already matched EGSListRemove.
            if node==0:return 0xffffffff
            if m.read(head)==0:return 0
            if not self.proto:
                if node>>24!=0x80:return 0x00ff0000
                if (((node&0xffffff)-0x10000)&0xffffffff)>0x1f0000:return node&3
                if node&3:return node&3
            previous=m.read(node+4);next=m.read(node+8)
            if previous:m.write(previous+8,next)
            else:m.write(head,next)
            if next:m.write(next+4,m.read(node+4))
            list_state=0x8010ff38 if self.proto else 0x801165f8
            free=m.read(list_state);count=(m.read(list_state+4,2)-1)&0xffffffff
            m.write(list_state,node);m.write(free+4,node);m.write(node+4,0);m.write(node+8,free);m.write(list_state+4,count,2)
            return count
        mode=self.case%5
        if mode in[1,2,3,4]:m.write(node+8,0)
        if mode in[2,3,4]:
            m.write(state,0 if m.read(state)else 0xffffffff)
            m.write(head,0)
            # The caller must write captured request.status after this mutation.
            if request!=0:
                m.write(request+28,0x11223344);m.write(request+24,self.owner^1)
                m.write(request+16,0x55667788)
        if mode==3:m.write(active,0)
        if mode==4:
            other=pause if norm(head)==run else run
            m.write(other,0)
        return (0xa1000000+self.calls*0x100+self.case)&0xffffffff

def model(name,m,proto,head_or_owner,ambient,contract):
    state,run,pause,active,protected,replacement=slots(proto);log=[];v0=ambient
    def read(a,width=4):log.append(('read',a,width));return m.read(a,width)
    def write(a,v,width=4):log.append(('write',a,width));m.write(a,v,width)
    def flush(head,initial):
        node=read(head);result=initial;seen=0
        while node!=0:
            seen+=1
            if seen>16:raise ValueError('bounded model loop')
            next=read(node+8);result=contract.remove(head,node);node=next
        return result
    if name=='FlushStreamReqList':v0=flush(head_or_owner,v0)
    elif name=='FlushAllStreamRequests':
        contract.cd(9,0);v0=read(state);head=run if v0==0 else pause
        v0=flush(head,v0);write(active,0);write(active+4,0,1)
    else:
        owner=head_or_owner;v0=read(state);node=read(run if v0==0 else pause);v0=read(active)
        if v0!=0:
            request=read(v0);v0=read(request+24)
            if v0==owner:
                callback=read(request+16);v0=protected
                if callback!=protected:
                    write(request+16,replacement);v0=0xffffffff;write(request+28,v0);write(active,0)
        seen=0
        while node!=0:
            seen+=1
            if seen>16:raise ValueError('bounded model loop')
            request=read(node);v0=read(request+24);next=read(node+8)
            if v0==owner:
                v0=read(state);head=run if v0==0 else pause
                v0=contract.remove(head,node);write(request+28,0xffffffff)
            node=next
    return v0,log

def authored_state(base,length,proto,name,case,rng,real=False):
    m=Memory(bytearray(0x200000),bytearray(rng.randbytes(length)),base)
    state,run,pause,active,protected,replacement=slots(proto)
    owner=[0,1,0xffffffff,0x12345678][case%4]
    nodes=[0x80020000+i*0x60 for i in range(5)]
    requests=[0x80021000+i*0x60 for i in range(5)]
    # All original bytes remain unknown; initialize authored guard neighborhoods.
    for a in[state-0x40,run-0x40,pause-0x40,active-0x40,0x80020000,0x80021000]:
        m.ram[a-0x80000000:a-0x80000000+0x100]=rng.randbytes(0x100)
    alias_class=case%14
    if not real:
        node_aliases=[nodes[0],run-8,pause-8,active-4,state-8,0x10]
        if alias_class<6:nodes[0]=node_aliases[alias_class]
        request_aliases=[requests[0],active-16,active-24,run-28,pause-16,state-28,nodes[0]-16,nodes[0]-24]
        if alias_class>=6:requests[0]=request_aliases[alias_class-6]
        if case%4==1:
            requests[4]=[run-28,run-16,state-28,active-16,pause-28][(case//4)%5]
    count=case%5
    for i,(node,request)in enumerate(zip(nodes,requests)):
        m.write(node,request);m.write(node+4,nodes[i-1]if i and i<count else 0)
        m.write(node+8,nodes[i+1]if i+1<count else 0)
        m.write(request+16,protected if case%3==0 else replacement^4)
        m.write(request+24,owner if(i+case)%3 else owner^1)
        m.write(request+28,0xdead0000+i)
    m.write(state,0 if case%2==0 else[1,0xffffffff,0x80000000][case%3])
    m.write(run,nodes[0]if count else 0);m.write(pause,nodes[1]if count>1 else 0)
    m.write(active,nodes[4]if case%6 else 0);m.write(active+4,0x5d,1)
    head_options=[base+0x100,run,pause,active,state,nodes[0]+4,4]
    head=head_options[(case//7)%len(head_options)]if not real else base+0x100
    if name=='FlushStreamReqList':m.write(head,nodes[0]if count else 0)
    if case%11==0 and not real:
        # Physical view of one nonzero pointer; zero sentinel itself stays zero.
        if name=='FlushStreamReqList'and m.read(head)!=0:m.write(head,m.read(head)&0x1fffff)
        elif m.read(run)!=0:m.write(run,m.read(run)&0x1fffff)
    if real:
        list_state=0x8010ff38 if proto else 0x801165f8
        m.write(list_state,0 if case%7==0 else 0x80023000)
        m.write(list_state+4,[0,1,0xffff,9][case%4],2)
    args=base+0x300;result_choices=[base+0x380,active,active+4,state,run,pause,nodes[0]+8,requests[0]+28]
    result=result_choices[(case//3)%len(result_choices)]
    arg=head if name=='FlushStreamReqList'else owner
    m.write(args,arg)
    return m,arg,args,result,owner,alias_class

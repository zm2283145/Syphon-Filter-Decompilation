"""Verbatim independent authored lookup model from frozen Hog package."""
from chain_model import u,s
def model(name,m,args,contract):
 log=[]
 def read(a,width=4):a=u(a);log.append(('read',a,width));return m.read(a,width)
 def write(a,v,width=4):a=u(a);log.append(('write',a,width));m.write(a,v,width)
 handle,query,output=args
 if handle==0:return 1,log
 image=read(handle)
 if image==0:return 1,log
 if name=='EGSHogGetBlock':
    if output==0:return 1,log
    if s(query)<0:return 14,log
    if s(query)>=s(read(image+4)):return 14,log
    entry_address=u(image+read(image+8)+4*query);payload=u(image+read(image+16));entry=read(entry_address)
    write(output,u(payload+entry));return 0,log
 if query==0 or output==0:return 1,log
 offset=index=0
 if s(read(image+4))<=0:return 5,log
 for iteration in range(16):
    image=read(handle);names=u(image+read(image+12))
    if contract.compare(query,u(names+offset))==0:break
    image=read(handle);names=u(image+read(image+12));byte=read(names+offset,1);offset=u(offset+1)
    if byte:
        cursor=u(names+offset)
        for _ in range(64):
            byte=read(cursor,1);cursor=u(cursor+1);offset=u(offset+1)
            if byte==0:break
        else:raise ValueError('bounded name skip')
    image=read(handle);count=s(read(image+4));index+=1
    if index>=count:break
 else:raise ValueError('bounded archive traversal')
 image=read(handle)
 if index>=s(read(image+4)):return 5,log
 entry_address=u(image+read(image+8)+4*index);payload=u(image+read(image+16));entry=read(entry_address)
 write(output,u(payload+entry));return 0,log

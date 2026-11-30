"""Observation-only factory over the reviewed functional numeric subset.

Adds optional transfer/read traces and final30/31 state. No cycle/cache model
or shared edits. Root can pass its patched shared interpreter source directly.
"""
from types import SimpleNamespace
def once(source,old,new):
    if source.count(old)!=1:raise RuntimeError('GTE observation anchor changed; review interpreter')
    return source.replace(old,new,1)
def build_observer(base_source,overflow_type):
    source=once(base_source,'hook_arg_counts=None, access_log=None):',
     'hook_arg_counts=None, access_log=None, gte_trace=None, gte_state_out=None):')
    source=once(source,'    gte_lzc_count = gte_lzc_ready_step = None\n\n    def storage',
     '    gte_lzc_count = gte_lzc_ready_step = None\n    gte_lzc_source = None\n\n    def storage')
    source=once(source,'    def read(address, width):\n',
     '    def read(address, width):\n        if gte_trace is not None: gte_trace.append(("memory",address,width))\n')
    source=once(source,'            return registers[2], memory\n',
     '            if gte_state_out is not None: gte_state_out.update({30:gte_lzc_source,31:gte_lzc_count})\n'
     '            return registers[2], memory\n')
    source=once(source,'                gte_lzc_count = 32 - scan.bit_length()\n',
     '                gte_lzc_count = 32 - scan.bit_length()\n'
     '                gte_lzc_source = value\n'
     '                if gte_trace is not None: gte_trace.append(("write",30,value))\n')
    source=once(source,'                load = (rt, gte_lzc_count)\n',
     '                if gte_trace is not None: gte_trace.append(("read",31,gte_lzc_count))\n'
     '                load = (rt, gte_lzc_count)\n')
    scope={'__name__':'private_gte_state_observer','MipsArithmeticOverflow':overflow_type}
    exec(compile(source,'original GTE functional state observation','exec'),scope)
    return SimpleNamespace(execute=scope['execute'])

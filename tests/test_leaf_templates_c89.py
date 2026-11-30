"""Authored alternating-memory fixtures: C89 syntax and original access order.

Hermetic: no compiler, original inputs, dependency bootstrap or network use.
"""
from pathlib import Path
import re,struct,sys
import pytest
ROOT=next(p for p in Path(__file__).resolve().parents if(p/'config/ps1_matching.json').is_file())
sys.path.insert(0,str(ROOT/'tools'))
import leaf_templates as leaf

def i(op,rs=0,rt=0,offset=0):return op<<26|rs<<21|rt<<16|(offset&65535)
RETURN=31<<21|8
def code(*values):return struct.pack('<'+'I'*len(values),*values)
def body_lines(source):
    return[line.strip()for line in source.split('{\n',1)[1].rsplit('}',1)[0].splitlines()if line.strip()]

def assert_c89_declaration_prefix(source):
    """Check the relevant C89 rule independently of analysis metadata shape."""
    statements_started=False;declared=[]
    for line in body_lines(source):
        declaration=re.fullmatch(r'uint32_t\s+(value_\d+)\s*(?:=\s*(.*))?;',line)
        if declaration:
            assert not statements_started,'C89 declaration emitted after a statement: '+line
            declared.append(declaration[1])
        else:
            assert not re.match(r'(?:u?int(?:8|16|32)_t|int|unsigned)\b',line),'Unexpected local declaration: '+line
            statements_started=True
    return declared

def effect_lines(source):
    # A legal leading initialized declaration is also a memory effect. Keep
    # it in order rather than requiring one particular declaration style.
    return[re.sub(r'^uint32_t\s+(value_\d+)\s*=',r'\1 =',line)
           for line in body_lines(source)if not re.fullmatch(r'uint32_t\s+value_\d+\s*;',line)]

@pytest.mark.parametrize('count',[2,3])
@pytest.mark.parametrize('load,store,width,signed',[(35,43,4,False),(33,41,2,True),(36,40,1,False)])
def test_alternating_load_store_declarations_precede_all_memory_effects(count,load,store,width,signed):
    instructions=[]
    for index in range(count):
        instructions += [i(load,4,2,index*width),0,i(store,5,2,index*width)]
    instructions += [RETURN,0]
    analysis=leaf.analyze(code(*instructions),0x80120000)
    source=leaf.generate('AuthoredAlternatingAccessor',analysis)
    declarations=assert_c89_declaration_prefix(source)
    assert declarations==['value_'+str(n)for n in range(count)]
    statements=effect_lines(source)
    # Each memory read remains immediately before its corresponding write.
    # Hoisting later reads as well as declarations would violate this oracle.
    for index in range(count):
        assignment,write=statements[index*2:index*2+2]
        assert assignment.startswith('value_'+str(index)+' = (uint32_t)*(')
        assert 'arg0'in assignment and leaf.ctype(width,signed)in assignment
        assert write.startswith('*(')and 'arg1'in write and 'value_'+str(index)in write
    assert statements[-1]=='return value_'+str(count-1)+';'
    assert analysis['loads']==analysis['stores']==count

def test_later_pointer_dependent_load_stays_after_the_first_store():
    # read pointer -> read pointed word -> store -> read next pointed word -> store
    original=code(i(35,4,8),0,i(35,8,2),0,i(43,5,2),i(35,8,2,4),0,RETURN,i(43,5,2,4))
    source=leaf.generate('AuthoredPointerChain',leaf.analyze(original,0x80120000))
    declarations=assert_c89_declaration_prefix(source);assert len(declarations)==3
    operations=effect_lines(source)
    assert operations[0].startswith('value_0 =')and operations[1].startswith('value_1 =')
    assert operations[2].startswith('*(')and operations[3].startswith('value_2 =')
    assert 'value_0'in operations[1]and 'value_0'in operations[3]
    assert operations[4].startswith('*(')and operations[5]=='return value_2;'

def test_delayed_load_keeps_old_store_value_with_declarations_hoisted():
    original=code(i(9,0,2,7),i(35,4,2),i(43,5,2),RETURN,0)
    source=leaf.generate('AuthoredDelayedAccessor',leaf.analyze(original,0x80120000))
    assert assert_c89_declaration_prefix(source)==['value_0']
    operations=effect_lines(source)
    assert operations[0].startswith('value_0 =')and '0x00000007u'in operations[1]
    assert operations[2]=='return value_0;'

def test_no_load_setter_has_no_fabricated_local_or_read():
    source=leaf.generate('AuthoredSetter',leaf.analyze(code(RETURN,i(43,4,5)),0x80120000))
    assert assert_c89_declaration_prefix(source)==[]
    assert len(body_lines(source))==1 and body_lines(source)[0].startswith('*(')

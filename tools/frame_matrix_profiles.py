"""Explicit owner/profile selection for host GetMatrix dependency boundaries."""
def frame_matrix_profile(*,caller_contract=False,sdk_math_contract=False,getter_math_contract=False):
    if any(type(value)is not bool for value in[caller_contract,sdk_math_contract,getter_math_contract]):raise ValueError('Matrix profile options must be booleans')
    if getter_math_contract and(caller_contract or sdk_math_contract):raise ValueError('Getter math contracts require the real getter and one numerical owner')
    defines=[]
    if caller_contract:defines.append('SF_GET_MATRIX_CALLER_CONTRACT_TEST')
    if sdk_math_contract:defines.append('SF_SDK_GET_POSITION_CONTRACT_TEST')
    if getter_math_contract:defines.append('SF_FRAME_GET_MATRIX_CONTRACT_TEST')
    return dict(stubbed=['EGSFrameGetMatrix']if caller_contract else[],defines=defines,
        suffix='_'.join(label for enabled,label in[(caller_contract,'get_matrix_caller_contract'),(sdk_math_contract,'sdk_math_contract'),(getter_math_contract,'get_matrix_math_contract')]if enabled),
        sources=['tools/host_compat/frame_matrix_dependencies.c']+(['tools/host_compat/frame_get_matrix_contract.c']if getter_math_contract else[]),
        owners=dict(getter='caller_contract'if caller_contract else'real',invert='getter_contract'if getter_math_contract else'sdk_contract'if sdk_math_contract else'callback',compose='getter_contract'if getter_math_contract else'callback'))

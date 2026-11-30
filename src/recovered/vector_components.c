#include "sf/recovered.h"

int32_t EGSMathFIX_VectorGetXZComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[0],(int32_t)input->word[0]);
    int32_t z=(int32_t)input->word[2];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(z,z);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t z;
    squared[0]=EGSMathFIXMul(x,x);
    z=(int32_t)((const volatile uint32_t *)input->word)[2];
    squared[1]=EGSMathFIXMul(z,z);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetXZComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[0]*(int32_t)input->word[0])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[2]*(int32_t)input->word[2])));
#else
    uint32_t x=((const volatile uint32_t *)input->word)[0];
    uint32_t z=((const volatile uint32_t *)input->word)[2];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(x*x+z*z));
#endif
    return 0;
}

int32_t EGSMathFIX_VectorGetXYComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[0],(int32_t)input->word[0]);
    int32_t y=(int32_t)input->word[1];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(y,y);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t x=(int32_t)((const volatile uint32_t *)input->word)[0];
    int32_t y;
    squared[0]=EGSMathFIXMul(x,x);
    y=(int32_t)((const volatile uint32_t *)input->word)[1];
    squared[1]=EGSMathFIXMul(y,y);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathFIX_VectorGetYZComponent(SfOffset4 *input,int32_t *output)
{
    int32_t squared[2];
#ifdef SF_PS1_MATCHING
    int32_t first=EGSMathFIXMul((int32_t)input->word[1],(int32_t)input->word[1]);
    int32_t z=(int32_t)input->word[2];
    squared[0]=first;
    squared[1]=EGSMathFIXMul(z,z);
    *output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#else
    int32_t y=(int32_t)((const volatile uint32_t *)input->word)[1];
    int32_t z;
    squared[0]=EGSMathFIXMul(y,y);
    z=(int32_t)((const volatile uint32_t *)input->word)[2];
    squared[1]=EGSMathFIXMul(z,z);
    *(volatile int32_t *)output=SquareRoot12((int32_t)((uint32_t)squared[0]+(uint32_t)squared[1]));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetXYComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[0]*(int32_t)input->word[0])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[1]*(int32_t)input->word[1])));
#else
    uint32_t x=((const volatile uint32_t *)input->word)[0];
    uint32_t y=((const volatile uint32_t *)input->word)[1];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(x*x+y*y));
#endif
    return 0;
}

int32_t EGSMathINT_VectorGetYZComponent(SfOffset4 *input,int32_t *output)
{
#ifdef SF_PS1_MATCHING
    *output=SquareRoot0((int32_t)((uint32_t)((SfVectorProduct64)(int32_t)input->word[1]*(int32_t)input->word[1])+
                                (uint32_t)((SfVectorProduct64)(int32_t)input->word[2]*(int32_t)input->word[2])));
#else
    uint32_t y=((const volatile uint32_t *)input->word)[1];
    uint32_t z=((const volatile uint32_t *)input->word)[2];
    *(volatile int32_t *)output=SquareRoot0((int32_t)(y*y+z*z));
#endif
    return 0;
}

#ifndef SF_PS1_STDDEF_H
#define SF_PS1_STDDEF_H
typedef unsigned int size_t;
#define NULL ((void *)0)
#define offsetof(type, member) ((size_t)&(((type *)0)->member))
#endif

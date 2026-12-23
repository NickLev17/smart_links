#pragma once
#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* (*create_rule_fn)();        
typedef void  (*destroy_rule_fn)(void*);  

void* create_rule();                      
void  destroy_rule(void* r);

#ifdef __cplusplus
}
#endif
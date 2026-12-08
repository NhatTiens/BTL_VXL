#ifndef SELF_TEST_H
#define SELF_TEST_H
#include <stdint.h>
extern volatile uint32_t self_flags,self_done,self_pass,self_one_count,self_tie_count,self_cancel_count;
uint8_t self_test_schedule(void);
#endif

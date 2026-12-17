// Force-included into the generated game code on the 3DS.
// fix-recompiled.sh rule F puts `if (bar_consume_yield(rdram)) yield_self_1ms(rdram);` at every
// function entry (the desktop's 500 Hz cooperative preemption). On the 3DS the runtime's own
// preemption (rt64-3ds nmr patch 0025) takes that slot: a plain load of ultramodern_preempt_pending,
// and ultramodern_preempt delivers queued events and switches to a woken higher-priority thread.
#pragma once
#include <stdint.h>
extern uint32_t ultramodern_preempt_pending;
extern void ultramodern_preempt(uint8_t* rdram);
static inline int bar3ds_preempt_check(uint8_t* rdram) {
    if (__builtin_expect(*(volatile uint32_t*)&ultramodern_preempt_pending, 0)) ultramodern_preempt(rdram);
    return 0;
}
#define bar_consume_yield(r) bar3ds_preempt_check(r)

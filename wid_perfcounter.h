#ifndef __WID_PERFCOUNTER_H
#define __WID_PERFCOUNTER_H

#include "widget.h"

typedef struct {
    Widget v;
    uint32_t next_frame;
    uint64_t perf_freq;
    uint32_t calls_panel;
    uint32_t calls_app_loop;
    uint32_t calls_app_criticalloop;
    uint32_t calls_app_audio;
} WidgetPerfCounter;

void wPerfCounterInit(
    WidgetPerfCounter* v,
    uint16_t x,
    uint16_t y,
    SDL_Renderer* rend);

#endif // __WID_FRAMECOUNTER_H
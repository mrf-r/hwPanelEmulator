#include "wid_perfcounter.h"
#include "wid_graphics.h"

#define PERFCOUNTER_PERIOD_CLK_CYCLES 1000

PerfStats perfstats_panel;
PerfStats perfstats_app_loop;
PerfStats perfstats_app_criticalloop;
PerfStats perfstats_app_audio;

static void perfStatsInit(PerfStats *pss) {
    pss->calls = 0;
    pss->last_cycle = 0;
    pss->max_cycles = 0;
    pss->min_cycles = INT32_MAX;
}

static void perfStatsInitAll() {
    perfStatsInit(&perfstats_panel);
    perfStatsInit(&perfstats_app_loop);
    perfStatsInit(&perfstats_app_criticalloop);
    perfStatsInit(&perfstats_app_audio);
}

static void wPerfCounterProcess(void* wid, uint32_t clock)
{
    WidgetPerfCounter* v = (WidgetPerfCounter*)wid;
    if (clock - v->next_frame < INT32_MAX) {
        v->next_frame += PERFCOUNTER_PERIOD_CLK_CYCLES;
        v->v.need_redraw = 1;
    }
}

extern volatile uint32_t fps_counter;

static void wPerfCounterRedraw(void* wid)
{
    WidgetPerfCounter* v = (WidgetPerfCounter*)wid;
    SDL_FillRect(v->v.surface, 0, 0);
    drawOutline(&v->v, panel.widget_color_released);

    uint16_t ypos = 2;
    int32_t calls;
    drawU32(&v->v, 2, ypos, (uint32_t)v->perf_freq, panel.widget_color_helptext);
    ypos += 8;
    // panel
    drawString(&v->v, 2, ypos, "pnl:", panel.widget_color_helptext);
    calls = perfstats_panel.calls - v->calls_panel;
    v->calls_panel = perfstats_panel.calls;
    drawU16(&v->v, 30, ypos, (uint16_t)calls, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_panel.last_cycle, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_panel.max_cycles, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_panel.min_cycles, panel.widget_color_helptext);
    ypos += 8;
    // app_loop
    drawString(&v->v, 2, ypos, "alp:", panel.widget_color_helptext);
    calls = perfstats_app_loop.calls - v->calls_app_loop;
    v->calls_app_loop = perfstats_app_loop.calls;
    drawU16(&v->v, 30, ypos, (uint16_t)calls, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_loop.last_cycle, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_loop.max_cycles, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_loop.min_cycles, panel.widget_color_helptext);
    ypos += 8;
    // app_criticalloop
    drawString(&v->v, 2, ypos, "acl:", panel.widget_color_helptext);
    calls = perfstats_app_criticalloop.calls - v->calls_app_criticalloop;
    v->calls_app_criticalloop = perfstats_app_criticalloop.calls;
    drawU16(&v->v, 30, ypos, (uint16_t)calls, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_criticalloop.last_cycle, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_criticalloop.max_cycles, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_criticalloop.min_cycles, panel.widget_color_helptext);
    ypos += 8;
    // app_audio
    drawString(&v->v, 2, ypos, "acl:", panel.widget_color_helptext);
    calls = perfstats_app_audio.calls - v->calls_app_audio;
    v->calls_app_audio = perfstats_app_audio.calls;
    drawU16(&v->v, 30, ypos, (uint16_t)calls, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_audio.last_cycle, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_audio.max_cycles, panel.widget_color_helptext);
    ypos += 8;
    drawU32(&v->v, 2, ypos, perfstats_app_audio.min_cycles, panel.widget_color_helptext);
    ypos += 8;
}

static WidgetApi wPerfCounterApi = {
    .redraw = wPerfCounterRedraw,
    .process = wPerfCounterProcess,
    .keyboard = 0,
    .touchMove = 0,
    .touchClick = 0, // wEncMouseClick, TODO: reset max ?
    .mouseWheel = 0,
    .terminate = 0
};

void wPerfCounterInit(
    WidgetPerfCounter* v,
    uint16_t x,
    uint16_t y,
    SDL_Renderer* rend)
{
    widgetInit(&v->v, (void*)v, &wPerfCounterApi, x, y, 60, 140, 1, rend);
    v->next_frame = SDL_GetTicks() + PERFCOUNTER_PERIOD_CLK_CYCLES;
    v->perf_freq = SDL_GetPerformanceFrequency();
    perfStatsInitAll();
    v->calls_panel = 0;
    v->calls_app_loop = 0;
    v->calls_app_criticalloop = 0;
    v->calls_app_audio = 0;
}

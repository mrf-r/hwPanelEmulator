#ifndef __PANEL_H
#define __PANEL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "wid_button.h"
#include "wid_pot.h"
#include "wid_encoder.h"
#include "wid_framecounter.h"
#include "wid_perfcounter.h"
#include "wid_display_character.h"
#include "wid_display_mono.h"
#include "wid_display_multi.h"
#include "wid_midi.h"
#include "wid_audio.h"
#include "wid_eeprom.h"
#include "wid_piano.h"

// exposed for custom bspDelayMs-like blocking methods
uint32_t panelCriticalLoop(void);
uint32_t bspGetMs(void);
void bspDelayMs(const uint32_t time_ms);
void bspAudioStart(void);
void bspAudioStop(void);

#ifdef __cplusplus
}
#endif

#endif // __PANEL_H
#ifndef __WID_AUDIO_H
#define __WID_AUDIO_H

#include "widget.h"

#define WIDAUDIO_NAMELENGTH 32
#define PANEL_AUDIO_PROCESSING_IN_PORTAUDIO

typedef enum {
    WAUDIO_OFF = 0,
    WAUDIO_NOTFOUND,
    WAUDIO_ERROR,
    WAUDIO_ACTIVE
} WidAudioStatus;

#ifndef WIDAUDIO_16BIT
typedef int32_t WAudioT;
#else
typedef int16_t WAudioT;
#endif
typedef void PanelAudioProcessCallbackT(const WAudioT* const input, WAudioT* const output, const unsigned frameCount);

#ifndef PANEL_AUDIO_PROCESSING_IN_PORTAUDIO
#ifndef WIDAUDIO_HW_BUFFER_SIZE
#define WIDAUDIO_HW_BUFFER_SIZE 2048
#endif // WIDAUDIO_HW_BUFFER_SIZE
#endif // PANEL_AUDIO_PROCESSING_IN_PORTAUDIO
#define WIDAUDIO_HW_IN_CNANNELS 2
#define WIDAUDIO_HW_OUT_CNANNELS 2

typedef struct {
    Widget v;
    uint8_t pointed;
    char name_in[WIDAUDIO_NAMELENGTH];
    char name_out[WIDAUDIO_NAMELENGTH];
    uint32_t samplerate;
    uint32_t blocksize;
    void* instance;
    uint8_t status;
    // debug information
#ifdef DEBUG
    uint16_t lastblocksize;
    uint16_t blockcounter;
    uint16_t errorcounter;
    uint16_t error_last;
    uint16_t errorcounter_prev;
#endif // DEBUG
#ifndef PANEL_AUDIO_PROCESSING_IN_PORTAUDIO
    // 3 buffers for unaligned
    WAudioT audio_out[WIDAUDIO_HW_BUFFER_SIZE * WIDAUDIO_HW_OUT_CNANNELS * 3];
    WAudioT audio_in[WIDAUDIO_HW_BUFFER_SIZE * WIDAUDIO_HW_IN_CNANNELS * 3];
    volatile uint32_t audio_head;
    volatile uint32_t audio_tail;
#endif // PANEL_AUDIO_PROCESSING_IN_PORTAUDIO
    PanelAudioProcessCallbackT* process_callback;
} WidgetAudio;

void wAudioInit(
    WidgetAudio* v,
    uint16_t x,
    uint16_t y,
    SDL_Renderer* rend,
    const char* dev_name_in,
    const char* dev_name_out,
    uint32_t samplerate, // same for hw and app
    uint32_t blocksize, // application blocksize may differ from hw buffer
    PanelAudioProcessCallbackT* process_callback);

#endif // __WID_AUDIO_H
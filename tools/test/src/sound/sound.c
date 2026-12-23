// Test data for tools/plant.c, not project source. The project's own code is in src/.

#define sound_ExecDelay sound_ExecDelay_with_prototype    // the original called it without one
#include "common.h"
#undef sound_ExecDelay

static SoundData sound_data;
static Sound sound;
static SoundStreamInfo sound_stream_info;

void Sound_ReadyStream(int index, int loop)
{
    int i = 0;

    while (Sound_IsCdReading() && i < 10000) {
        i++;
    }

    strcpy(sound_stream_info.data_name, sound_data.str_data[index].name);
    sound_stream_info.loop = loop;
    sound_stream_info.data_type = sound_data.str_data[index].type;
    sound_stream_info.dma = 1;
    sound_Rpc(1, 0x9020, (int) &sound_stream_info);

    sound.setted_stream_index = index;
}

void Sound_Exec(void)
{
    sound_ExecVag();
    sound_ExecDelay();
}

/* $Id: sound.h,v 1.4 2003-12-24 02:38:15 stpohle Exp $ */
/* include file for the sound */

#ifndef _SOUND_H_
#define _SOUND_H_

#include "bomberclone.h"

#if HAVE_SDL_MIXER
#include <SDL3_mixer/SDL_mixer.h>
#else
#define MIX_Audio void
#endif

enum _soundsample {
	SND_dead = 0,
	SND_explode,
	SND_bombdrop,
	
	SND_max
};

struct __snd {
	unsigned char inited;

	MIX_Audio *sample[SND_max]; // henqvist
	MIX_Audio *music; // henqvist

    int audio_rate;
    Uint16 audio_format;
    int audio_channels;
	int playmusic;
	int playsound;
	
} typedef _snd;

extern _snd snd;

void snd_play(int samplenr);
void snd_music_start();
void snd_music_stop();
void snd_init();
void snd_load(char *tilesetname);
void snd_free ();
void snd_options ();
void snd_shutdown ();

#endif

/* $Id: sound.c,v 1.8 2005-07-06 13:11:56 stpohle Exp $ */
/* sound */

#include "sound.h"

_snd snd;

#if HAVE_SDL_MIXER
#define SND_TRACKS 16
/* the gains match the old Mix_Volume (96) and Mix_VolumeMusic (48) of 128 */
#define SND_GAIN_SAMPLE (96.0f / 128.0f)
#define SND_GAIN_MUSIC  (48.0f / 128.0f)

static MIX_Mixer *mixer = NULL;
static MIX_Track *sfx_track[SND_TRACKS];
static MIX_Track *music_track = NULL;
#endif


/* display the sound options */
void
snd_options () {
/*    int menuselect = 0;
    _menu menu[] = {
        {1, "Music Play"},
        {1, "Sound Play"},
        {2, "Return To Main Menu"},
        {-1, ""}
    };

    while (menuselect != -1 && bman.state != GS_quit) {
		if (snd.playmusic)
	        sprintf (menu[0].text, "Music Play ON");
		else
			sprintf (menu[0].text, "Music Play OFF");
		
		if (snd.playsound)
	        sprintf (menu[1].text, "Sound Play ON");
		else
			sprintf (menu[1].text, "Sound Play OFF");
		
        menuselect = menu_loop ("Audio Options", menu, menuselect);
        switch (menuselect) {
        case (0):              // Play Music
            snd.playmusic = 1-snd.playmusic;
            break;
        case (1):              // Play Sound
            snd.playsound = 1-snd.playsound;
            break;
		case (2):
			menuselect = -1;
			break;
		}
	} */
};


/* play an soundsample SND_* */
void
snd_play (int samplenr)
{
#if HAVE_SDL_MIXER
    int i;

    if (samplenr < SND_max && snd.inited && snd.sample[samplenr] != NULL && snd.playsound) {
        /* use the first idle track, drop the sound if all are busy */
        for (i = 0; i < SND_TRACKS; i++)
            if (sfx_track[i] != NULL && !MIX_TrackPlaying (sfx_track[i])) {
                if (!MIX_SetTrackAudio (sfx_track[i], snd.sample[samplenr])
                    || !MIX_PlayTrack (sfx_track[i], 0))
                    fprintf (stderr, "BomberClone: MIX_PlayTrack failed: %s\n", SDL_GetError ());
                break;
            }
    }
#endif
};


/* start playing music */
void
snd_music_start ()
{
#if HAVE_SDL_MIXER
    if (snd.inited && music_track != NULL && snd.music != NULL && snd.playmusic) {
        SDL_PropertiesID props = SDL_CreateProperties ();

        SDL_SetNumberProperty (props, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
        if (!MIX_SetTrackAudio (music_track, snd.music) || !MIX_PlayTrack (music_track, props))
            fprintf (stderr, "BomberClone: MIX_PlayTrack failed: %s\n", SDL_GetError ());
        SDL_DestroyProperties (props);
    }
#endif
};

/* stop playing music */
void
snd_music_stop ()
{
#if HAVE_SDL_MIXER
    if (snd.inited && music_track != NULL)
        MIX_StopTrack (music_track, 0);
#endif
};

/* init audio, sdl_mixer */
void
snd_init ()
{
#if HAVE_SDL_MIXER
    SDL_AudioSpec spec;
    int i, n;

    if (!MIX_Init ()) {
        fprintf (stderr, "BomberClone: Couldn't init the audio mixer: %s\n", SDL_GetError ());
        snd.inited = 0;
        return;
    }

    spec.freq = snd.audio_rate;
    spec.format = (SDL_AudioFormat) snd.audio_format;
    spec.channels = snd.audio_channels;

    mixer = MIX_CreateMixerDevice (SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (mixer == NULL) {
        fprintf (stderr, "BomberClone: Couldn't open audio mixer: %s\n", SDL_GetError ());
        MIX_Quit ();
        snd.inited = 0;
        return;
    }

    if (MIX_GetMixerFormat (mixer, &spec)) {
        snd.audio_rate = spec.freq;
        snd.audio_format = spec.format;
        snd.audio_channels = spec.channels;
    }
    fprintf (stderr, "BomberClone: audio %d Hz %d bit %s\n",
             snd.audio_rate, (int) SDL_AUDIO_BITSIZE (snd.audio_format),
             (snd.audio_channels > 1 ? "stereo" : "mono"));

    n = MIX_GetNumAudioDecoders ();
    fprintf (stderr, "BomberClone: audio decoders (%d):", n);
    for (i = 0; i < n; i++)
        fprintf (stderr, " %s", MIX_GetAudioDecoder (i));
    fprintf (stderr, "\n");

    for (i = 0; i < SND_TRACKS; i++) {
        sfx_track[i] = MIX_CreateTrack (mixer);
        if (sfx_track[i] != NULL)
            MIX_SetTrackGain (sfx_track[i], SND_GAIN_SAMPLE);
    }
    music_track = MIX_CreateTrack (mixer);
    if (music_track != NULL)
        MIX_SetTrackGain (music_track, SND_GAIN_MUSIC);

    snd.inited = 1;
#endif
    return;
};


void
snd_shutdown () {
#if HAVE_SDL_MIXER
	int i;

	if (snd.inited) {
		snd.inited = 0;
		/* destroying the mixer also destroys its tracks */
		MIX_DestroyMixer (mixer);
		mixer = NULL;
		music_track = NULL;
		for (i = 0; i < SND_TRACKS; i++)
			sfx_track[i] = NULL;
		MIX_Quit ();
	}
#endif
	return;
};


static int
is_music_file (const char *name)
{
    const char *ext = strrchr (name, '.');
    if (ext == NULL) return 0;
    ext++;
    return (strcmp (ext, "xm")   == 0 || strcmp (ext, "mod")  == 0 ||
            strcmp (ext, "ogg")  == 0 || strcmp (ext, "mp3")  == 0 ||
            strcmp (ext, "wav")  == 0 || strcmp (ext, "it")   == 0 ||
            strcmp (ext, "s3m")  == 0 || strcmp (ext, "flac") == 0 ||
            strcmp (ext, "mid")  == 0 || strcmp (ext, "midi") == 0);
}


/* load the audio files */
void
snd_load (char *tilesetname)
{
#if HAVE_SDL_MIXER
    char fullname[LEN_PATHFILENAME];
    char filename[LEN_FILENAME];
	_direntry *destart, *de;
    int i, max, sel;

    if (!snd.inited)
        return;

    // load samples
    d_printf ("Loading Audioset\n");

    for (i = 0; i < SND_max; i++) {
        switch (i) {
        case (SND_dead):
            sprintf (filename, "dead.wav");
            break;
        case (SND_explode):
            sprintf (filename, "explode.wav");
            break;
        default:
            sprintf (filename, "drop.wav");
            break;
        }

        /* try loading the sample from the tileset or the default */
        snprintf (fullname, sizeof (fullname), "%s/tileset/%s/%s", bman.datapath, tilesetname, filename);
        if ((snd.sample[i] = MIX_LoadAudio (mixer, fullname, true)) == NULL) {
            snprintf (fullname, sizeof (fullname), "%s/tileset/default/%s", bman.datapath, filename);
            if ((snd.sample[i] = MIX_LoadAudio (mixer, fullname, true)) == NULL)
                fprintf (stderr, "BomberClone: couldn't load %s: %s\n", fullname, SDL_GetError ());
        }
    }


	/* random selection of a music file; fall back through all files if chosen one fails */
	snprintf (fullname, sizeof (fullname), "%s/music", bman.datapath);
	destart = s_getdir (fullname);

	for (max = 0, de = destart; de != NULL; de = de->next)
		if (de->name[0] != '.' && (de->flags & DF_file) == DF_file && is_music_file (de->name))
			max++;

	if (max > 0) {
		sel = s_random (max);
		for (i = 0; i < max && snd.music == NULL; i++) {
			int target = (sel + i) % max;
			int cnt = 0;
			for (de = destart; de != NULL; de = de->next) {
				if (de->name[0] != '.' && (de->flags & DF_file) == DF_file && is_music_file (de->name)) {
					if (cnt++ == target) {
						snprintf (fullname, sizeof (fullname), "%s/music/%s", bman.datapath, de->name);
						snd.music = MIX_LoadAudio (mixer, fullname, false);
						if (snd.music != NULL)
							fprintf (stderr, "BomberClone: music %s\n", fullname);
						break;
					}
				}
			}
		}
		if (snd.music == NULL)
			fprintf (stderr, "BomberClone: No music could be loaded from data/music/: %s\n",
			         SDL_GetError ());
	}

#endif
    return;
};


void
snd_free ()
{
#if HAVE_SDL_MIXER
    int i;

    for (i = 0; i < SND_max; i++) {
        if (snd.sample[i] != NULL)
            MIX_DestroyAudio (snd.sample[i]);
        snd.sample[i] = NULL;
    }

    if (snd.music != NULL)
        MIX_DestroyAudio (snd.music);
    snd.music = NULL;
#endif
};

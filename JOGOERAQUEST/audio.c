#include "audio.h"
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

static ALLEGRO_AUDIO_STREAM* musica = NULL;

bool iniciarAudio(void) {
    if (!al_install_audio())
        return false;

    if (!al_init_acodec_addon())
        return false;

    if (!al_reserve_samples(1))
        return false;

    musica = al_load_audio_stream("musica.ogg", 4, 1024);

    if (!musica)
        return false;

    al_set_audio_stream_playmode(musica, ALLEGRO_PLAYMODE_LOOP);

    al_set_audio_stream_gain(musica, 0.3f);

    return al_attach_audio_stream_to_mixer(
        musica, al_get_default_mixer()
    );
}

void finalizarAudio(void) {
    if (musica) {
        al_destroy_audio_stream(musica);
        musica = NULL;
    }

    if (al_is_audio_installed())
        al_uninstall_audio();
}
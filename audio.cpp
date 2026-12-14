#include "audio.h"

game_audio load_game_audio()
{
    game_audio result;

    // Actions
    result.place_miner = load_sound_effect("miner", "place_miner.wav");
    result.place_belt = load_sound_effect("belt", "place_belt.wav");
    result.place_core = load_sound_effect("core", "place_core.wav");
    result.delete_item = load_sound_effect("delete", "delete.wav");
    result.reset = load_sound_effect("reset", "reset.wav");
    result.save_load = load_sound_effect("save", "save.ogg");
    result.error = load_sound_effect("error", "error.wav");
    result.rotate = load_sound_effect("rot", "rotate.wav");

    // Simulations (These need the flag system)
    result.conveyor_move = load_sound_effect("move", "conveyor.wav");
    result.core_eat = load_sound_effect("eat", "crunch.wav");
    result.alarm = load_sound_effect("alarm", "alarm.wav");
    result.explosion = load_sound_effect("boom", "explosion.wav");

    // Music
    result.background_music = load_music("bg_music", "background.wav");

    return result;
}

void play_sfx(const game_audio &audio, string name)
{

    // User Actions (Regular volume)
    if (name == "miner")
        play_sound_effect(audio.place_miner, 0.8f);
    if (name == "belt")
        play_sound_effect(audio.place_belt, 0.8f);
    if (name == "core")
        play_sound_effect(audio.place_core, 0.8f);
    if (name == "delete")
        play_sound_effect(audio.delete_item, 0.8f);
    if (name == "reset")
        play_sound_effect(audio.reset, 0.8f);
    if (name == "save")
        play_sound_effect(audio.save_load, 1.0f);
    if (name == "rot")
        play_sound_effect(audio.rotate, 0.6f);

    // Simulation Events (Lower Volume & Checked)
    if (name == "move")
        play_sound_effect(audio.conveyor_move, 0.4f); // Queiter else annoying
    if (name == "eat")
        play_sound_effect(audio.core_eat, 0.7f);
    if (name == "boom")
        play_sound_effect(audio.explosion, 1.0f);

    // Loops (Alarm)
    if (name == "alarm")
    {
        if (!sound_effect_playing(audio.alarm))
            play_sound_effect(audio.alarm, 0.6f);
    }
}

void start_music(const game_audio &audio)
{
    if (!music_playing())
    {
        set_music_volume(0.3f); // Background volume should be low
        play_music(audio.background_music, -1);
    }
}
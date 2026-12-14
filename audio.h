#ifndef AUDIO_H
#define AUDIO_H

#include "splashkit.h"
#include <string>
using std::string;

/**
 * Struct to hold all game audio assets
 * 
 */
struct game_audio
{
    sound_effect place_miner;
    sound_effect place_belt;
    sound_effect place_core;
    sound_effect delete_item;
    sound_effect error;
    sound_effect reset;
    sound_effect explosion;
    sound_effect save;
    sound_effect load;
    sound_effect ore_consumed;
    sound_effect conveyor_move; 
    sound_effect core_eat;      
    sound_effect rotate;        
    sound_effect save_load;     
    sound_effect alarm;         
    
    music background_music;
};

/**
 * Loads all sound files from Resources/sounds and Resources/music
 */
game_audio load_game_audio();

/**
 * Helper to play specific SFX
 */
void play_sfx(const game_audio &audio, string name);

/**
 * Starts the background music loop
 */
void start_music(const game_audio &audio);
#endif
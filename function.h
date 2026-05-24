#pragma once
#include "struct.h"
SONG* createArray(char path[], size_t& len_arr);
void addSong(char path[], SONG*& arr, size_t& len_arr);
void deleteSong(char path[], SONG*& arr, size_t& len_arr);
void showSongText(SONG* arr, size_t len_arr, int& no_line);
void editSongText(SONG*& arr, size_t len_arr);
void searchByAuthor(SONG* arr, size_t len_arr);
void searchByWord(SONG* arr, size_t len_arr);
void showSongList(SONG* arr, size_t len_arr);
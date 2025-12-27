#ifndef HAMMURABI_H
#define HAMMURABI_H

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib> // Для rand() и srand()
#include <ctime>   // Для time()
#include <fstream> // Для работы с файлами
#include <limits>  // Для numeric_limits

// --- Глобальные переменные для состояния игры ---
extern int years_passed;
extern int grain_store;
extern int acres_owned;
extern int population;
extern int harvested_this_year;
extern int deaths_from_starvation;
extern int births;
extern int plague_deaths;
extern int bushels_eaten_by_rats;
extern int current_land_price; // Текущая цена земли

// --- Константы ---
const int MAX_YEARS = 10;
const int STARTING_PRICE_PER_ACRE = 10;
const int MAX_PRICE_CHANGE = 5;
const int GRAIN_PER_PERSON = 20; // Норма потребления зерна на человека
const int MAX_GRAIN_FOR_FEEDING = 10000; // Макс. сколько можно потратить на кормление за ход
const int MAX_ACRES_TO_SELL = 10000; // Макс. сколько можно продать
const int MAX_ACRES_TO_BUY = 10000; // Макс. сколько можно купить

// --- Объявления функций ---
void print_status();
void handle_harvest();
void handle_starvation();
void handle_rats();
void handle_births();
void handle_plague();
void get_player_input();
bool is_game_over();
void print_end_game_message();
void change_land_price();

// Функции для сохранения и загрузки
bool save_game(const std::string& filename);
bool load_game(const std::string& filename);
void reset_game_state(); // Для начала новой игры

// Вспомогательная функция для очистки буфера ввода
void clear_input_buffer();

#endif // HAMMURABI_H
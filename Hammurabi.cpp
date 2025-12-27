#include "Hammurabi.h"


int years_passed = 0;
int grain_store = 1000;
int acres_owned = 1000;
int population = 100;
int harvested_this_year = 0;
int deaths_from_starvation = 0;
int births = 0;
int plague_deaths = 0;
int bushels_eaten_by_rats = 0;
int current_land_price = STARTING_PRICE_PER_ACRE;

const std::string SAVE_FILENAME = "hammurabi_save.dat";



bool save_game(const std::string& filename) 
{
    std::ofstream outfile(filename);
    if (!outfile.is_open()) 
    {
        std::cerr << "Ошибка: Не удалось открыть файл для сохранения: " << filename << std::endl;
        return false;
    }

    outfile << years_passed << std::endl;
    outfile << grain_store << std::endl;
    outfile << acres_owned << std::endl;
    outfile << population << std::endl;
    outfile << current_land_price << std::endl;
    outfile << harvested_this_year << std::endl;
    outfile << deaths_from_starvation << std::endl;
    outfile << births << std::endl;
    outfile << plague_deaths << std::endl;
    outfile << bushels_eaten_by_rats << std::endl;

    outfile.close();
    std::cout << "Игра успешно сохранена в файл: " << filename << std::endl;
    return true;
}

bool load_game(const std::string& filename) 
{
    std::ifstream infile(filename);
    if (!infile.is_open()) 
    {
       
        return false;
    }

    infile >> years_passed;
    infile >> grain_store;
    infile >> acres_owned;
    infile >> population;
    infile >> current_land_price;
    infile >> harvested_this_year;
    infile >> deaths_from_starvation;
    infile >> births;
    infile >> plague_deaths;
    infile >> bushels_eaten_by_rats;

    infile.close();
    std::cout << "Игра успешно загружена из файла: " << filename << std::endl;
    return true;
}

void reset_game_state() 
{
    years_passed = 0;
    grain_store = 1000;
    acres_owned = 1000;
    population = 100;
    harvested_this_year = 0;
    deaths_from_starvation = 0;
    births = 0;
    plague_deaths = 0;
    bushels_eaten_by_rats = 0;
    current_land_price = STARTING_PRICE_PER_ACRE;
    std::cout << "Состояние игры сброшено. Начинаем новую партию!" << std::endl;
}


void clear_input_buffer() 
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


void print_status() 
{
    std::cout << "\n--- Год " << years_passed + 1 << " из " << MAX_YEARS << " ---\n";
    std::cout << "Население: " << population << " человек\n";
    std::cout << "Земля: " << acres_owned << " акров\n";
    std::cout << "Зерно: " << grain_store << " бушелей\n";
    std::cout << "Цена земли: " << current_land_price << " бушелей/акр\n";
    std::cout << "------------------------------------------------------------\n";
}


void change_land_price()
{
    int change = rand() % (2 * MAX_PRICE_CHANGE + 1) - MAX_PRICE_CHANGE;
    current_land_price += change;
   
    if (current_land_price < 1)  
        current_land_price = 1;
    
}

void handle_harvest() 
{

    int yield_per_acre = rand() % 3 + 1;
    harvested_this_year = acres_owned * yield_per_acre;
    grain_store += harvested_this_year;
    std::cout << "Урожай этого года составил " << harvested_this_year << " бушелей.\n";
}


void handle_starvation() 
{
  
    int required_grain = population * GRAIN_PER_PERSON;
    int fed_grain = 0; 

    std::cout << "Для пропитания всего населения требуется " << required_grain << " бушелей.\n";
    std::cout << "У вас есть " << grain_store << " бушелей.\n";

    int amount_to_feed = 0;
   
    if (grain_store < required_grain) 
    {
        fed_grain = grain_store; 
        grain_store = 0;
        deaths_from_starvation = population - (fed_grain / GRAIN_PER_PERSON);
        if (deaths_from_starvation < 0) deaths_from_starvation = 0;
        population -= deaths_from_starvation;
        std::cout << "Зерна не хватило для всех. " << deaths_from_starvation << " человек умерло от голода.\n";
    } else 
    {
       
        fed_grain = required_grain;
        grain_store -= fed_grain;
        deaths_from_starvation = 0;
        std::cout << "Все жители получили свою порцию еды.\n";
    }


    if (fed_grain == 0 && population > 0 && required_grain > 0) 
    {
        deaths_from_starvation = population;
        population = 0;
        std::cout << "Не было выделено зерно на кормление, и все ваши жители погибли от голода.\n";
    }
}

void handle_rats() 
{
    if (grain_store > 0) 
    {
        bushels_eaten_by_rats = grain_store / 100; // 1%
        grain_store -= bushels_eaten_by_rats;
        if (bushels_eaten_by_rats > 0) 
            std::cout << "Крысы съели " << bushels_eaten_by_rats << " бушелей зерна.\n";
        
    }
}

void handle_births() 
{
    if (population > 0) 
    {
        int available_grain_per_person = (grain_store > 0) ? (grain_store / population) : 0;

        if (available_grain_per_person >= GRAIN_PER_PERSON) 
            births = population * (rand() % 5 + 1) / 100; 
        
        else if (available_grain_per_person >= GRAIN_PER_PERSON / 2)  
            births = population * (rand() % 2 + 1) / 100; 
        
        else  
            births = 0;
        

        population += births;
        if (births > 0) 
            std::cout << "Родилось новых детей: " << births << ". Население теперь " << population << ".\n";
        
    }
}

void handle_plague() {
   
    if ((rand() % 10 + 1) == 1) 
    { 
        plague_deaths = population / 3; 
        population -= plague_deaths;
        std::cout << "Ужасная чума прошла по земле. Погибло " << plague_deaths << " человек.\n";
    }
}


void get_player_input() 
{
    int choice = 0;
    int amount = 0;

    std::cout << "Выберите ваше действие:\n";
    std::cout << "1. Купить землю\n";
    std::cout << "2. Продать землю\n";
    std::cout << "3. Накормить народ\n";
    std::cout << "4. Продолжить ход (автоматический сбор урожая и другие события)\n";
    std::cout << "5. Сохранить игру и выйти\n";
    std::cout << "6. Выйти без сохранения\n";
    std::cout << "Введите число от 1 до 6: ";

   
    while (!(std::cin >> choice) || choice < 1 || choice > 6) 
    {
        std::cout << "Некорректный ввод. Пожалуйста, введите число от 1 до 6: ";
        std::cin.clear(); 
        clear_input_buffer(); 
    }
    clear_input_buffer(); 

    switch (choice) 
    {
    case 1: 
        std::cout << "Сколько акров земли вы хотите купить? ";
        
        while (!(std::cin >> amount) || amount < 0 || amount > MAX_ACRES_TO_BUY) 
        {
            std::cout << "Некорректное количество. Введите число от 0 до " << MAX_ACRES_TO_BUY << ": ";
            std::cin.clear();
            clear_input_buffer();
        }
        clear_input_buffer();
        if (amount > 0) 
        {
            int cost = amount * current_land_price;
            if (grain_store >= cost) 
            {
                grain_store -= cost;
                acres_owned += amount;
                std::cout << "Вы купили " << amount << " акров за " << cost << " бушелей.\n";
            }
            else 
                std::cout << "Недостаточно зерна для покупки такого количества земли.\n";
        }
        else 
            std::cout << "Вы решили не покупать землю.\n";
        break;

    case 2: 
        std::cout << "Сколько акров земли вы хотите продать? ";
        while (!(std::cin >> amount) || amount < 0 || amount > acres_owned) 
        {
            std::cout << "Некорректное количество. Введите число от 0 до " << acres_owned << ": ";
            std::cin.clear();
            clear_input_buffer();
        }
        clear_input_buffer();
        if (amount > 0) 
        {
            int revenue = amount * current_land_price;
            grain_store += revenue;
            acres_owned -= amount;
            std::cout << "Вы продали " << amount << " акров за " << revenue << " бушелей.\n";
        }
        else 
            std::cout << "Вы решили не продавать землю.\n";
        break;

    case 3: 
        std::cout << "Сколько бушелей зерна вы хотите выделить на кормление? (У вас " << grain_store << ")\n";
        std::cout << "Требуется " << population * GRAIN_PER_PERSON << " для полного обеспечения.\n";
        std::cout << "Введите количество (0 - не кормить, " << MAX_GRAIN_FOR_FEEDING << " - макс.): ";
        
        while (!(std::cin >> amount) || amount < 0 || amount > MAX_GRAIN_FOR_FEEDING) 
        {
            std::cout << "Некорректное количество. Введите число от 0 до " << MAX_GRAIN_FOR_FEEDING << ": ";
            std::cin.clear();
            clear_input_buffer();
        }
        clear_input_buffer();

        if (amount > 0) 
        {
            if (grain_store >= amount) 
            {
                grain_store -= amount;
               
                std::cout << "Вы выделили " << amount << " бушелей на кормление.\n";
            }
            else 
            {
                std::cout << "Недостаточно зерна. Выделено только " << grain_store << " бушелей.\n";
                amount = grain_store; 
                grain_store = 0;
                
            }
        }
        else 
        {
            std::cout << "Вы решили не кормить народ в этом году.\n";
            
        }
        break;

    case 4: 
        std::cout << "Продолжаем ход...\n";
        
        break;

    case 5: 
        save_game(SAVE_FILENAME);
        exit(0); 

    case 6: 
        std::cout << "Вы уверены, что хотите выйти без сохранения? (y/n): ";
        char confirm;
        std::cin >> confirm;
        clear_input_buffer();
        if (confirm == 'y' || confirm == 'Y')
        {
            std::cout << "До свидания!\n";
            exit(0); 
        }
        else 
        {
            std::cout << "Продолжаем игру.\n";
           
            get_player_input(); 
        }
        break;
    }
}


bool is_game_over() {
    if (population <= 0) 
    {
        std::cout << "Ваши люди погибли. Ваше правление окончено.\n";
        return true;
    }
    if (acres_owned < (1000 * 0.1) && years_passed > 0)
    {
        std::cout << "У вас слишком мало земли для поддержания королевства!\n";
        return true;
    }
    if (years_passed >= MAX_YEARS)
    {
        
        return true;
    }
    return false;
}


void print_end_game_message() 
{
    std::cout << "\n--- Игра окончена ---\n";
    if (population <= 0) 
        std::cout << "Ваше правление завершилось полным крахом.\n";
    
    else if (acres_owned < (1000 * 0.1) && years_passed > 0) 
        std::cout << "Ваше королевство распалось из-за недостатка земли.\n";
    
    else if (years_passed >= MAX_YEARS) 
    {
        std::cout << "Вы правили " << MAX_YEARS << " лет!\n";
        int score = (population * 2) + (acres_owned * 3) + (grain_store / 5);
        std::cout << "Финальный счет: " << score << "\n";
        if (score >= 1500)
        {
            std::cout << "Поздравляем! Вы были мудрым и процветающим правителем!\n";
        }
        else if (score >= 1000) 
            std::cout << "Вы сумели выжить, но есть куда стремиться.\n";
        
        else 
            std::cout << "Ваше правление было трудным, но вы смогли удержать королевство на плаву.\n";
    }
}


int main() 
{
    srand(static_cast<unsigned int>(time(0)));

    std::cout << "Добро пожаловать в Хаммураби!\n";
    std::cout << "Вы правитель земли на протяжении " << MAX_YEARS << " лет.\n";
    std::cout << "Управляйте ресурсами мудро, чтобы сохранить свой народ живым и счастливым.\n";
    std::cout << "------------------------------------------------------------\n";

    bool load_success = load_game(SAVE_FILENAME);

    if (load_success) 
    {
        std::cout << "Хотите продолжить предыдущую игру? (y/n): ";
        char choice;
        std::cin >> choice;
        clear_input_buffer();
        
        if (choice == 'y' || choice == 'Y')
            std::cout << "Продолжаем вашу предыдущую игру.\n";
        else 
            reset_game_state(); 
        
    }
    else 
    {
        std::cout << "Файл сохранения не найден. Начинаем новую игру.\n";
        reset_game_state(); 
    }

   
    while (!is_game_over()) 
    {
        print_status();
        get_player_input(); 
        handle_harvest(); 
        handle_rats();
        handle_starvation(); 
        handle_births();
        handle_plague();

        change_land_price();
        years_passed++;

        if (is_game_over()) {
            break;
        }
    }

    print_end_game_message();

    return 0;
}
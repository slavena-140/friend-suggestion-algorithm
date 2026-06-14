#include <cs50.h>  // Чете входни данни от потребителя (get_...)
#include <ctype.h> // Позволява работа с функции за преобразуване на символи (tolower, isspace и др.)
#include <math.h>  // Позволява работа с математически функции (sqrt, pow и др.)
#include <stdbool.h> // Работа с булеви типове
#include <stdio.h>   // Позволява вход/изход (printf, scanf, fopen и др.)
#include <stdlib.h>  // Осигурява функции за работа с памет и файлове (malloc, free и др.)
#include <string.h>  // Позволява работа със стрингове (strcmp, strcpy, strlen, memmove и др.)

//  Максимален брой потребители и интереси, които програмата може да обработва
#define MAX_USERS 100
#define MAX_INTERESTS 5
#define USERS_MAX_INTERESTS 3

// Потребители
typedef struct
{
    char name[50];                     // Име
    int age;                           // Години
    char location[50];                 // Местоположение
    char interests[MAX_INTERESTS][50]; // Масив с интересите
    int num_interests;                 // Брой интереси
} user;

user users[MAX_USERS]; // Данните за всички потребители
int num_users = 0;     // Колко потребители са заредени в масива
user input_user;       // Променлива за съхранение на данните на текущия потребител

// Съхранява сходството между потребителите
typedef struct
{
    int index;      // Индекс в масива users
    int similarity; // Точки за сходство
} user_similarity;

// Деклариране на функциите
void normalize_text(char *text);
void strtrim(char *str);
void read_data_from_file(const char *filename);
void display_users(void);
void menu(void);
int calculate_similarity(user a, user b);
void input_user_data(void);
void find_and_print_top_matches(user input);

/* Дефиниране на функциите */

// Нормализира текста
void normalize_text(char *text)
{
    strtrim(text); // Премахва интервали

    // Преобразува в малки букви
    for (int i = 0; text[i]; i++)
    {
        text[i] = tolower(text[i]);
    }
}

// Премахва интервали
void strtrim(char *str)
{
    char *start = str;                      // Начало на стринга
    while (isspace((unsigned char) *start)) // Докато символът е интервал
    {
        start++; // Премества начолото с един знак напред
    }

    char *end = start + strlen(start) - 1;               // Край на стринга
    while (end > start && isspace((unsigned char) *end)) // Докато символът е интервал
    {
        end--; // Премества края със знак назад
    }

    *(end + 1) = '\0'; // След последния символ слага \0 за край на низа

    // Преместване на изчистения текст в началото на оригиналния низ
    memmove(str, start, end - start + 2);
}

// Чете данни от файла
void read_data_from_file(const char *filename)
{
    // Отваря файла
    FILE *file = fopen(filename, "r");
    if (file == NULL) // Ако не се отвори
    {
        printf("Файлът не можа да бъде отворен.\n");
        return;
    }

    char line[256];              // Четене всеки ред
    bool has_valid_data = false; // Има ли валидниданни във файла

    /* Чете всеки ред от файла по един, като записва до 255 знака в масива line и чете до 100
       потребителя */
    while (fgets(line, sizeof(line), file) && num_users < MAX_USERS)
    {
        // Разбиване на всеки ред
        char name[50];
        int age;
        char location[50];
        char interests[USERS_MAX_INTERESTS][50];

        /* Извлича данни от низа line и ги записва в променливи с
        формат: име,години,локация,интерес1;интерес2;интерес3 */
        int scanned = sscanf(line, "%49[^,],%i,%49[^,],%49[^;];%49[^;];%49[^;]", name, &age,
                             location, interests[0], interests[1], interests[2]);
        /* %49[^,] - да се извлекат до 49 знака за името и локацията, като спират при запетая/при
        точка с запетая Всеки интерес се съхранява в съответния елемент на масива interests. */

        // Проверява валидни ли са данните
        if (scanned < 4)
        {
            printf("Предупреждение: Некоректен формат на реда: %s", line);
            continue;
        }

        if (age <= 0 || age > 150)
        {
            printf("Предупреждение: Невалидна възраст за потребител: %s\n", name);
            continue;
        }

        normalize_text(location);

        // Записване на информацията
        strcpy(users[num_users].name, name);         // Копира името в name
        users[num_users].age = age;                  // Записва възрастта
        strcpy(users[num_users].location, location); // Копира локацията в location

        for (int i = 0; i < USERS_MAX_INTERESTS; i++)
        {
            if (i < scanned - 3) // Ако е извлечен интерес
            {
                normalize_text(interests[i]);
                strcpy(users[num_users].interests[i], interests[i]); // Копира интереса в interests
            }
            else
            {
                strcpy(users[num_users].interests[i], ""); // Празен интерес
            }
        }

        users[num_users].num_interests = USERS_MAX_INTERESTS; // Брой интереси на новия потребител

        num_users++;           // Записан е един нов потребител
        has_valid_data = true; // Валидни данни

        // Проверка за достигнат максимелн брой потребители
        if (num_users > MAX_USERS)
        {
            printf("Прочетени са максималният брой потребители (100).\n");
            break;
        }
    }

    if (!has_valid_data) // Ако няма валидни данни се принтира съобщение
    {
        printf("Грешка: Файлът не съдържа валидни данни.\n");
    }

    fclose(file); // Файлът се затваря
}

// Меню
void menu(void)
{
    printf("Меню:\n");
    printf("1. Въведете нов потребител\n");
    printf("2. Покажете съществуващите потребители\n");
    printf("3. Изход\n");
}

// Въвеждане на нов потребител
void input_user_data(void)
{
    // Въвеждане на данни за текущия потребител
    printf("Здравейте! За да получите предложения за потенциални приятели, попълнете следните "
           "данни: \n");
    /*Име*/
    string name = get_string("Име: ");
    strcpy(input_user.name, name); // Запазва името на потребителя в input_user.name

    /*Години*/
    // Проверка за валидни години 1 - 150 г.
    do
    {
        input_user.age = get_int("Години: ");
        if (input_user.age <= 0 || input_user.age > 150)
        {
            printf("Моля, въведете Вашите години.\n");
        }
    }
    while (input_user.age <= 0 || input_user.age > 150);

    /*Местоположение*/
    string location = get_string("Местоположение: ");
    normalize_text(location);
    strcpy(input_user.location, location);

    /*Интереси*/
    input_user.num_interests = 0;
    while (input_user.num_interests == 0) // Поне 1 интерес
    {

        for (int i = 0; i < MAX_INTERESTS; i++) // Запазва интересите в input_user.interests
        {
            string interest;
            if (i == 0)
            {
                interest = get_string("Интерес %i: ", i + 1); // Първи интерес
            }
            else
            {
                interest = get_string("Интерес %i (оставете празно за край): ",
                                      i + 1); // Втори до максималния брой
            }

            if (strlen(interest) == 0 && input_user.num_interests > 0) // Празно = Край
            {
                break;
            }
            else if (strlen(interest) == 0) // При липсващ първи интерес
            {
                printf("Моля, въведете поне един интерес.\n");
                continue;
            }

            normalize_text(interest);
            strcpy(input_user.interests[input_user.num_interests], interest);
            input_user.num_interests++;
        }
    }

    // Търси и показва съвпаденията
    find_and_print_top_matches(input_user);
}

// Показва потребителите от файла
void display_users(void)
{
    for (int i = 0; i < num_users; i++)
    {
        printf("Потребител %i: %s, Години: %i, Местоположение: %s\n", i + 1, users[i].name,
               users[i].age, users[i].location);
        printf("Интереси: ");
        for (int j = 0; j < users[i].num_interests; j++)
        {
            printf("%s", users[i].interests[j]);
            if (j < users[i].num_interests - 1)
            {
                printf(", ");
            }
        }
        printf("\n");
    }
}

// Изчислява сходството между двама потребители
int calculate_similarity(user a, user b)
{
    int score = 0;

    // Сравнява интереси
    for (int i = 0; i < a.num_interests; i++) // За всеки интерес на А
    {
        for (int j = 0; j < b.num_interests; j++) // За всеки интерес на В
        {
            if (strcmp(a.interests[i], b.interests[j]) == 0) // Съвпадение == 0
            {
                score += 2;
            }
        }
    }

    // Сравнява местоположения
    if (strcmp(a.location, b.location) == 0) // Съвпадение == 0
    {
        score += 2;
    }

    // Сравнява години
    if (abs(a.age - b.age) <= 5) // Съвпадение == 0
    {
        score += 2;
    }

    return score;
}

// Сортиране на потребителите по сходство
/* Приема два указателя към структури от тип user_similarity и ги сравнява. Целта е да подреди
 * потребителите в низходящ ред според сходството.*/
int compare(const void *a, const void *b)
{
    // Преобразуване на указателите a и b към тип user_similarity
    user_similarity *userA = (user_similarity *) a;
    user_similarity *userB = (user_similarity *) b;

    // Връщане на разликата между точките за сходство, за да се сортира в низходящ ред
    return userB->similarity - userA->similarity;
}

// Намира и показва топ съвпаденията
void find_and_print_top_matches(user input)
{
    // Съхранява сходствата между потребителя и всички останали
    user_similarity similarities[MAX_USERS];

    /* Изчислява точките за сходство за всеки потребител в масива, чрез функцията
    calculate_similarity */
    for (int i = 0; i < num_users; i++)
    {
        similarities[i].index = i; /* За всеки потребител си има индекс в масива, под който се
                                      записват точките му за сходство */
        similarities[i].similarity = calculate_similarity(input_user, users[i]);
    }

    // Сортира по сходство в низходящ ред
    qsort(similarities, num_users, sizeof(user_similarity), compare); /* масив, който ще се
     сортира; брой елементи(потребителите); размер на всеки елемент; функция за сравнение
     */

    // Показване на топ 10 съвпадения
    printf("Топ 10 съвпадения:\n");
    for (int i = 0; i < num_users && i < 10; i++)
    {
        int index = similarities[i].index;
        printf("Потребител: %s, Сходство: %i точки\n", users[index].name,
               similarities[i].similarity);
    }
}

/*Главна функция*/
int main(void)
{
    // Прочитане на данни от файла
    read_data_from_file("users.txt");

    while (true)
    {
        menu(); // Показва менюто
        int choice = get_int("Изберете опция: ");

        switch (choice)
        {
            case 1:
                input_user_data(); // Въвеждане от потребителя
                break;
            case 2:
                display_users(); // Покзва данните във файлла
                break;
            case 3:
                return 0; // Излиза от програмата
            default:
                printf("Невалиден избор. Моля, опитайте отново.\n");
        }
    }
}

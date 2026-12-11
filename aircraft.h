#ifndef AIRCRAFT_H
#define AIRCRAFT_H

// Структура самолета (узел односвязного списка)
typedef struct Aircraft {
    char model[50];
    char type[30];
    int year;
    int maxSpeed;
    struct Aircraft *next; // Указатель на следующий самолет
} Aircraft;

// Функции
Aircraft* loadFromFile();
void saveToFile(Aircraft* head);
Aircraft* addAircraft(Aircraft* head);
void printAll(Aircraft* head);
Aircraft* deleteAircraft(Aircraft* head);
void editAircraft(Aircraft* head);
void searchAircraft(Aircraft* head);

#endif

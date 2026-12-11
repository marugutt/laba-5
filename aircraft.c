#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aircraft.h"

// Загрузка из файла (читаем, пока есть данные)
Aircraft* loadFromFile() {
    FILE *f = fopen("airbase.txt", "r");
    if (f == NULL) return NULL; // Если файла нет — возвращаем пустой список

    Aircraft *head = NULL;
    Aircraft *tail = NULL;
    Aircraft temp;

    while (fscanf(f, "%49s %29s %d %d", temp.model, temp.type, &temp.year, &temp.maxSpeed) == 4) {
        Aircraft *newNode = (Aircraft*)malloc(sizeof(Aircraft));
        *newNode = temp;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(f);
    return head;
}

// Сохранение в файл
void saveToFile(Aircraft *head) {
    FILE *f = fopen("airbase.txt", "w");
    if (f == NULL) return;
    Aircraft *curr = head;
    while (curr != NULL) {
        fprintf(f, "%s %s %d %d\n", curr->model, curr->type, curr->year, curr->maxSpeed);
        curr = curr->next;
    }
    fclose(f);
}

// Добавление в конец списка
Aircraft* addAircraft(Aircraft *head) {
    Aircraft *newNode = (Aircraft*)malloc(sizeof(Aircraft));
    
    printf("Модель (без пробелов): ");
    scanf("%49s", newNode->model);
    printf("Тип: ");
    scanf("%29s", newNode->type);
    printf("Год: ");
    scanf("%d", &newNode->year);
    printf("Скорость: ");
    scanf("%d", &newNode->maxSpeed);
    newNode->next = NULL;

    // Если список пустой, новый самолет становится первым
    if (head == NULL) {
        return newNode;
    }

    // Иначе идем до конца и привязываем
    Aircraft *curr = head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = newNode;
    return head;
}

// Вывод на экран
void printAll(Aircraft *head) {
    if (head == NULL) {
        printf("База пуста.\n");
        return;
    }
    Aircraft *curr = head;
    while (curr != NULL) {
        printf("Модель: %s | Тип: %s | Год: %d | Скорость: %d\n", 
               curr->model, curr->type, curr->year, curr->maxSpeed);
        curr = curr->next;
    }
}

// Удаление по модели
Aircraft* deleteAircraft(Aircraft *head) {
    if (head == NULL) {
        printf("База пуста.\n");
        return NULL;
    }
    char key[50];
    printf("Введите модель для удаления: ");
    scanf("%49s", key);

    Aircraft *curr = head;
    Aircraft *prev = NULL;

    // Ищем нужный самолет
    while (curr != NULL && strcmp(curr->model, key) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Самолет не найден.\n");
        return head;
    }

    // Если удаляем первый (голову)
    if (prev == NULL) {
        head = head->next;
    } else {
        // Если удаляем из середины или конца
        prev->next = curr->next;
    }
    free(curr); // Очищаем память
    printf("Самолет удален.\n");
    return head;
}

// Редактирование
void editAircraft(Aircraft *head) {
    if (head == NULL) {
        printf("База пуста.\n");
        return;
    }
    char key[50];
    printf("Введите модель для редактирования: ");
    scanf("%49s", key);

    Aircraft *curr = head;
    while (curr != NULL && strcmp(curr->model, key) != 0) {
        curr = curr->next;
    }

    if (curr == NULL) {
        printf("Самолет не найден.\n");
        return;
    }

    // Меняем данные
    printf("Новая модель (было %s): ", curr->model);
    scanf("%49s", curr->model);
    printf("Новый тип (было %s): ", curr->type);
    scanf("%29s", curr->type);
    printf("Новый год (было %d): ", curr->year);
    scanf("%d", &curr->year);
    printf("Новая скорость (было %d): ", curr->maxSpeed);
    scanf("%d", &curr->maxSpeed);
    printf("Изменено.\n");
}

// Поиск по типу (как в ТЗ про 2 параметра)
void searchAircraft(Aircraft *head) {
    if (head == NULL) {
        printf("База пуста.\n");
        return;
    }
    char key[30];
    printf("Введите тип для поиска (например, истребитель): ");
    scanf("%29s", key);

    Aircraft *curr = head;
    int found = 0;
while (curr != NULL) {
        if (strcmp(curr->type, key) == 0) {
            printf("Модель: %s | Год: %d | Скорость: %d\n", 
                   curr->model, curr->year, curr->maxSpeed);
            found = 1;
        }
        curr = curr->next;
    }
    if (!found) printf("Ничего не найдено.\n");
}

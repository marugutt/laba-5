#include <stdio.h>
#include <stdlib.h>
#include "aircraft.h"

int main() {
    Aircraft *head = loadFromFile(); // Читаем файл при старте
    int choice;

    while (1) {
        printf("\n=== БАЗА САМОЛЕТОВ ===\n");
        printf("1. Показать все\n");
        printf("2. Добавить\n");
        printf("3. Удалить\n");
        printf("4. Редактировать\n");
        printf("5. Поиск по типу\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        
        scanf("%d", &choice);
        getchar(); // Очищаем буфер после ввода цифры

        if (choice == 1) {
            printAll(head);
        } else if (choice == 2) {
            head = addAircraft(head);
        } else if (choice == 3) {
            head = deleteAircraft(head);
        } else if (choice == 4) {
            editAircraft(head);
        } else if (choice == 5) {
            searchAircraft(head);
        } else if (choice == 0) {
            saveToFile(head); // Сохраняем файл
            
            // Очищаем память перед выходом (чтобы препод не ругался)
            Aircraft *temp;
            while (head != NULL) {
                temp = head;
                head = head->next;
                free(temp);
            }
            printf("Выход...\n");
            break;
        } else {
            printf("Неверный ввод!\n");
        }
    }
    return 0;
}

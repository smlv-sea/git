#include "2.h"

// Конструктор - билет с ограниченным сроком действия всегда имеет 1 поездку
Ticket_2::Ticket_2(int num, int saleT, int validity)
    : Ticket_1(num, saleT, 1), validityPeriod(validity) {
}

// Переопределение метода для попытки прохода контроля
bool Ticket_2::tryControl(int currentTime) {
    // Проверка на истечение срока действия
    if ((currentTime - getSaleTime()) > validityPeriod) {
        return false;
    }

    // Вызоваем метод из базового класса
    return Ticket_1::tryControl(currentTime);
}

// получаем срок действия
int Ticket_2::getValidityPeriod() const {
    return validityPeriod;
}
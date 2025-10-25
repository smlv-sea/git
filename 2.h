#ifndef TICKET_2_H
#define TICKET_2_H

#include "1.h"
// класс Ticket_2 является наследником класса Ticket_1
class Ticket_2 : public Ticket_1 {
private:
    int validityPeriod; // срок действия в секундах

public:
    // Конструктор - билет с ограниченным сроком действия. Считаем, что у этого билета есть только 1 поездка
    Ticket_2(int num, int saleT, int validity);

    // Переопределение метода для попытки прохода контроля
    bool tryControl(int currentTime) override;

    // срок действия
    int getValidityPeriod() const;
};

#endif

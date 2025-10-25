#include <cassert>
#include <iostream>
#include "1.h"
#include "2.h"

// Тесты для базового класса Ticket_1 (из дз 1)
void testTicket1() {
 
    // Создание билета
    Ticket_1 ticket1(12345, 1000, 5);
    assert(ticket1.getNumber() == 12345);
    assert(ticket1.getSaleTime() == 1000);
    assert(ticket1.getMaxTrips() == 5);
    assert(ticket1.getRemainingTrips() == 5);
    assert(ticket1.getLastControlTime() == -1);

    // Успешный проход контроля
    assert(ticket1.tryControl(1100) == true);
    assert(ticket1.getRemainingTrips() == 4);
    assert(ticket1.getLastControlTime() == 1100);

    // Слишком быстрый повторный проход
    assert(ticket1.tryControl(1102) == false); // прошло только 2 секунды
    assert(ticket1.getRemainingTrips() == 4);

    // Успешный проход после задержки
    assert(ticket1.tryControl(1105) == true); // прошло больше 3 секунд
    assert(ticket1.getRemainingTrips() == 3);

    // Проход с нулевым количеством поездок
    Ticket_1 ticket2(67890, 2000, 1);
    assert(ticket2.tryControl(2100) == true);
    assert(ticket2.tryControl(2200) == false); // количество поездок 0

    // Сравнение билетов по времени продажи
    Ticket_1 ticket3(11111, 1500, 3);
    Ticket_1 ticket4(22222, 1600, 3);

    assert(ticket3 < ticket4);
    assert(ticket3 <= ticket4);
    assert(!(ticket3 == ticket4));

    Ticket_1 ticket5(33333, 1500, 2);
    assert(ticket3 == ticket5);
    assert(ticket3 <= ticket5);

    std::cout << "Ticket_1 tests passed successfully!" << std::endl;
}

// Тесты для класса-наследника Ticket_2
void testTicket2() {
 
    // Создание билета с ограниченным сроком действия
    Ticket_2 timedTicket(99999, 1000, 3600); // Действует 1 час (3600 секунд)

    assert(timedTicket.getNumber() == 99999);
    assert(timedTicket.getSaleTime() == 1000);
    assert(timedTicket.getMaxTrips() == 1);
    assert(timedTicket.getRemainingTrips() == 1);
    assert(timedTicket.getValidityPeriod() == 3600);

    // Успешный проход в пределах срока действия
    assert(timedTicket.tryControl(1500) == true); // В пределах 1 часа
    assert(timedTicket.getRemainingTrips() == 0);

    // Создаем новый билет для теста истечения срока
    Ticket_2 expiredTicket(88888, 1000, 500); // Действует 500 секунд

    // Попытка прохода после истечения срока
    assert(expiredTicket.tryControl(1600) == false); // Прошло 600 секунд > 500
    assert(expiredTicket.getRemainingTrips() == 1); // Поездка не использована

    // Успешный проход в пределах срока
    Ticket_2 validTicket(77777, 2000, 1000); // Действует 1000 секунд
    assert(validTicket.tryControl(2500) == true); // Прошло 500 секунд < 1000
    assert(validTicket.getRemainingTrips() == 0);

    std::cout << "Ticket_2 tests passed successfully!" << std::endl;
}

// Тест совместного поведения
void testInteraction() {


    Ticket_1* ticket1 = new Ticket_1(11111, 1000, 3);
    Ticket_1* ticket2 = new Ticket_2(22222, 1000, 500);

    // Обычный билет - успешный проход
    assert(ticket1->tryControl(1100) == true);

    // Билет с ограниченным сроком - успешный проход (в пределах срока)
    assert(ticket2->tryControl(1100) == true);

    // Создаем еще один билет с истекшим сроком
    Ticket_1* expiredTicket = new Ticket_2(33333, 1000, 50);
    // Попытка прохода после истечения срока
    assert(expiredTicket->tryControl(1100) == false); // Прошло 100 секунд > 50

    delete ticket1;
    delete ticket2;
    delete expiredTicket;

    std::cout << "General interaction tests passed successfully!" << std::endl;
}

void runTests() {
    testTicket1();
    testTicket2();
    testInteraction();
    std::cout << "All tests passed successfully!" << std::endl;
}

int main() {
    runTests();
    return 0;
}